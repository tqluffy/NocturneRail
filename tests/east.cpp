#include "game.hpp"
#include "art.hpp"
#include <cstdio>
#include <stdexcept>
using namespace rail;
static void expect(bool x, const char *text) {
    if (!x)
        throw std::runtime_error(text);
}
static void pick(Game &g, int row) {
    for (int i = 0; i < 14 && g.choice != row; i++)
        g.tick({Down, Down});
    expect(g.choice == row, "cursor");
    g.tick({Use, Use});
}
static void stealthAndShield() {
    Game g;
    auto &r = g.r;
    r.station = Fort;
    g.explore();
    g.tick({Lamp, Lamp});
    for (int j = 0; j < 1160; j++)
        g.tick({Right | Down, 0});
    expect(r.p.x == 681 && r.alert == 0 && r.hp == 100, "unlit slow crossing");
    g.tick({Lamp, Lamp});
    for (int j = 0; j < 170; ++j)
        g.tick({Left, 0});
    g.tick({Right, Right});
    for (int j = 0; j < 1800 && !r.sentryOff; j++) {
        if (g.lab.lock == 13)
            g.tick({Guard, Guard});
        else if (g.combat.window)
            g.tick({Guard, 0});
        else
            g.tick({});
    }
    expect(r.pass == 2 && r.sentryOff == 2, "deflect tower twice");
    puts("dark crossing, two reflected locks passed");
    g = Game{};
    r.station = 1;
    g.explore();
    for (auto &m : r.mobs)
        m = {};
    r.inv = 0;
    r.mobs[0] = {r.p.x + 16, r.p.x + 16, 3, 0, 1, 1};
    g.tick({Guard, Guard});
    expect(r.hp == 100 && r.mobs[0].hp == 1 && r.parries == 1, "front parry");
    r.inv = 0;
    r.mobs[0] = {r.p.x - 16, r.p.x - 16, 3, 0, 1, 1};
    g.tick({Guard, 0});
    expect(r.hp < 100, "cannot parry behind");
}
static void equipment() {
    Game g;
    auto &r = g.r;
    g.open(Page::Arsenal);
    r.scrap = 14;
    pick(g, 0);
    pick(g, 1);
    pick(g, 2);
    expect(r.flares == 6 && r.guns == 7 && r.scrap == 0, "craft");
    r.station = 1;
    g.explore();
    r.ammo = 18;
    for (int i = 0; i < 3; i++)
        r.mobs[i] = {float(142 + 90 * i), float(142 + 90 * i), 8, 0, 0, 1};
    g.tick({Cycle, Cycle});
    g.tick({Shot, Shot});
    expect(r.ammo == 16 && r.magazine == 4 && r.mobs[0].hp == 3 && r.mobs[1].hp == 8, "scatter range");
    g.tick({Reload, Reload});
    for (int i = 0; i < 86; i++)
        g.tick({});
    expect(r.magazine == 6 && g.combat.reload == 0, "reload timing");
    g.tick({Cycle, Cycle});
    g.tick({Shot, Shot});
    expect(r.mobs[1].hp == 5 && r.mobs[2].hp == 5, "pulse piercing");
    g.tick({Flare, Flare});
    for (int j = 0; j < 115; j++)
        g.tick({});
    expect(g.combat.flareTime > 0 && g.combat.fy == 270 && r.flares == 5, "flare throw");
    g.open(Page::Keys);
    pick(g, 8);
    pick(g, 8);
    expect(g.bank == 2 && g.bindRows() == 3, "third key page");
    pick(g, 2);
    g.bind('T');
    expect(g.key('T') == Reload, "bind reload");
    g = Game{};
    r.station = 4;
    g.explore();
    r.p.x = 440;
    for (auto &m : r.mobs)
        m = {};
    g.tick({Shot, Shot, -1, 495, 145});
    expect(r.kite == 2, "mouse aim in world space");
    for (int n = 0; n < 27; n++)
        g.tick({});
    g.tick({Up | Shot, Shot});
    expect(!r.kite && g.hist.kills == 1, "keyboard aerial targeting");
    puts("directional defence, flare ballistics, mouse aim, kite lock, weapon stats and controls passed");
}
static void cables() {
    for (int way = 0; way < 3; way++) {
        Game g;
        auto &r = g.r;
        if (way == 0)
            r.crew = 1 << 4;
        g.embark(Fort);
        for (int j = 0; j < 1800 && !r.cut; j++)
            g.tick({});
        expect(r.cut && g.isolated(Cab) && g.online(Engine) && !g.online(Cab), "split train");
        if (!way) {
            for (int j = 0; j < 980 && r.cut; j++)
                g.tick({});
            expect(!r.cut && r.staff[4].fatigue == 20, "electrician repair");
        } else if (way == 1) {
            g.open(Page::Junction);
            pick(g, 1);
            expect(r.jumper && !r.cut, "jumper");
        } else {
            float before = r.integrity;
            g.arrive();
            expect(!r.cut && r.integrity <= before - 6, "unfixed cable");
        }
    }
    puts("section isolation, electrician, bypass and depot penalty passed");
}
static void decisions() {
    Game g;
    auto &r = g.r;
    r.station = Fort;
    g.open(Page::Recruit);
    pick(g, 1);
    expect(!r.crew && r.refused, "refuse sentry");
    g.open(Page::Transmit);
    pick(g, 1);
    expect(r.broadcast == 2 && !g.trueSignal(), "burn record");
    r.crew = (1 << (CrewLimit + 1)) - 2;
    r.notes = 0x7ff;
    for (int lang = 0; lang < 2; lang++) {
        g.cfg.en = lang;
        for (int id = 1; id <= CrewLimit; id++) {
            g.guest = id;
            for (auto p : {Page::Profile, Page::Testimony, Page::Manifest, Page::Survivors, Page::Archive,
                           Page::Medals, Page::Arsenal, Page::Manual}) {
                g.open(p);
                auto b = layout(g);
                WrappedText text;
                text.append(g.body().c_str(), 14, 340);
                if (text.overflow || 75 + 20 * text.count > b.y + 5)
                    printf("lang %d id %d page %d lines %d top %d\n", lang, id, int(p), text.count, b.y);
                expect(!text.overflow && 75 + 20 * text.count <= b.y + 5, "full-crew bilingual menu");
                expect(b.y + b.n * b.spacing <= 316, "menu bottom");
            }
        }
    }
    puts("refusal, tape destruction and full-roster bilingual layout passed");
}
int main() {
    try {
        stealthAndShield();
        equipment();
        cables();
        decisions();
    } catch (const std::exception &e) {
        printf("FAIL %s\n", e.what());
        return 1;
    }
}
