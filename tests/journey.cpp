#include "game.hpp"
#include "art.hpp"
#include <cstdio>
#include <fstream>
#include <stdexcept>
#include <memory>
#include <set>
using namespace rail;
static int ticks = 0;
static std::ofstream tape;
static Game g;
static void check(bool b, const char *what) {
    if (!b) {
        auto &r = g.r;
        printf("FAIL %s frame=%d page=%d row=%d station=%d xy=%.1f %.1f boss=%d hp=%d\n", what, ticks,
               int(g.page), g.choice, r.station, r.p.x, r.p.y, r.boss, r.hp);
        throw std::runtime_error(what);
    }
}
static std::set<int> pages;
static void step(unsigned held = 0, unsigned press = 0) {
    if (tape.is_open())
        tape << held << " " << press << "\n";
    g.tick({held, press});
    ticks++;
    if (pages.insert(int(g.page)).second || press) {
        int savedLanguage = g.cfg.en;
        for (int en : {0, 1}) {
            g.cfg.en = en;
            auto layoutInfo = layout(g);
            WrappedText text;
            text.append(g.body().c_str(), 14, 340);
            if (g.page != Page::Play && g.page != Page::Title) {
                check(!text.overflow && 75 + 20 * text.count <= layoutInfo.y + 5, "body layout");
                for (auto &row : g.rows())
                    check(measure(row.c_str(), 11) <= layoutInfo.w - 34, "row width");
            }
        }
        g.cfg.en = savedLanguage;
    }
    check(g.page != Page::Loss, "death");
}
static void tap(unsigned key = Use) {
    step(key, key);
}
static void choose(int row) {
    for (int n = 0; g.choice != row && n < 12; n++)
        tap(Down);
    check(g.choice == row, "selection");
    tap();
}
static void moveTo(int x, bool strike = true) {
    for (int n = 0; n < 920; n++) {
        float dx = x - g.r.p.x;
        if (abs(dx) < 2) {
            for (int h = 0; h < 11; h++)
                step(strike ? Strike : 0);
            return;
        }
        step((dx > 0 ? Right : Left) | (strike ? Strike : 0));
    }
    printf("walk target %d area %d\n", x, g.branch);
    check(false, "walk");
}
static void jumpTo(int x) {
    tap(Jump);
    moveTo(x);
    for (int j = 0; j < 110 && !g.r.coyote; j++)
        step(Strike);
}
static void hold(unsigned key, int n) {
    for (int i = 0; i < n; ++i)
        step(key);
}
static void extraArea(int leg) {
    moveTo(951, false);
    check(g.nearby() == Spot::Tunnel, "siding access");
    tap();
    if (!leg) {
        check(g.branch == 1, "mine");
        moveTo(192, false);
        hold(Up, 147);
        moveTo(265, false);
        check(g.nearby() == Spot::Winch, "winch");
        tap();
        moveTo(565, false);
        hold(Strike, 136);
        check(g.r.wall >= 3, "wood");
        moveTo(712, false);
        tap();
        check(g.r.survivor, "keeper");
        tap();
        moveTo(925, false);
        tap();
        check(g.r.tools & 1, "rope");
        tap();
        moveTo(485, false);
        hold(Up, 168);
        moveTo(522, false);
        tap();
        check(g.r.tools & 2, "respirator");
        tap();
    } else if (leg == 1) {
        check(g.branch == 2, "flood");
        moveTo(288, false);
        hold(Up, 93);
        hold(Down, 103);
        moveTo(581, false);
        tap();
        check(g.r.pump, "pump drained");
        moveTo(683, false);
        hold(Up, 168);
        moveTo(913, false);
        tap();
        check(g.r.tools & 4, "rotor");
        tap();
    } else {
        check(g.page == Page::Sidings, "sidings");
        choose(2);
        check(g.branch == 3, "blank platform");
        tap(Lamp);
        moveTo(345, false);
        tap(Lamp);
        jumpTo(362);
        jumpTo(465);
        jumpTo(572);
        jumpTo(666);
        tap(Lamp);
        moveTo(918, false);
        tap();
        check(g.r.finds & 4, "nameplate");
        tap();
    }
    tap(Map);
    check(g.branch == 0 && g.r.outside, "return to junction");
}
static void duty(int id) {
    tap(Log);
    choose(1);
    choose(0);
    check(g.page == Page::Profile, "crew file");
    if (id == Watch) {
        choose(6);
        choose(0);
        check(g.r.staff[1].helped, "personal goal");
    }
    choose(id);
    tap(Back);
    tap(Back);
    check(g.r.staff[1].duty == id && g.page == Page::Play, "assigned");
}
static void journey(int branch, int end, int passengers = 1, bool extended = false) {
    g = Game{};
    ticks = 0;
    tap();
    tap();
    choose(2);
    tap();
    check(g.page == Page::Play, "start");
    for (int leg = 0; leg < 4; leg++) {
        tap(Map);
        check(g.page == Page::Route, "map");
        choose(leg < 2 ? branch : 0);
        if (extended && leg == 1)
            tap(Up);
        bool fire = false;
        for (int i = 0; g.page != Page::Arrival && i < 15000; i++) {
            if (g.r.fire >= 0)
                fire = true;
            if (extended && leg == 1 && g.page == Page::Play && fire && g.r.fire < 0 && g.r.throttle == 3)
                tap(Down);
            if (g.page == Page::Inquiry) {
                choose(3);
                tap();
                choose(passengers == 2 ? 2 : g.r.echo - 1);
            } else if (g.page == Page::Incident)
                choose(1);
            else
                step();
        }
        if (extended && leg == 1)
            check(fire && g.r.staff[1].fatigue >= 18, "real fire response");
        check(g.page == Page::Arrival, "train arrival");
        tap();
        check(g.r.outside, "outside");
        moveTo(g.cacheX());
        tap();
        check(g.r.looted, "crate");
        if (leg == 3)
            break;
        auto p = g.platforms();
        moveTo(p[0].x + 25);
        jumpTo(p[0].x + 39);
        for (int k = 1; k < 4; k++) {
            int x = p[k].x + p[k].w / 2;
            moveTo(p[k - 1].x + p[k - 1].w - 10);
            jumpTo(p[k].x + 17);
            moveTo(x);
            if (x == g.noteX())
                break;
        }
        check(g.nearby() == Spot::Archive, "climb to document");
        tap();
        tap();
        if (g.page == Page::Relic)
            choose(1);
        for (int j = 0; j < 90; j++)
            step(Down | Strike);
        moveTo(623);
        check(g.nearby() == Spot::Person, "survivor");
        tap();
        choose(passengers ? 0 : 1);
        moveTo(821);
        jumpTo(824);
        check(g.nearby() == Spot::Key, "switch");
        tap();
        if (g.page == Page::Relay) {
            if (!(g.r.lamps & 1))
                choose(0);
            if (!(g.r.lamps & 4))
                choose(1);
            if (!(g.r.lamps & 2))
                choose(2);
            check(g.page == Page::Play, "interlock");
        }
        if (extended) {
            if (!leg)
                duty(Scout);
            extraArea(leg);
        }
        tap(Map);
        check(!g.r.outside, "return");
        if (!leg) {
            moveTo(516, false);
            tap();
            check(g.page == Page::Shop, "workshop");
            choose(3);
            choose(0);
            choose(8);
            check(g.r.weapon == 1, "mod");
            if (extended) {
                duty(Watch);
                tap(Log);
                choose(3);
                choose(4);
                choose(0);
                check(g.r.count == 5, "clinic");
                choose(0);
                choose(3);
                choose(1);
                choose(3);
                check(g.adjacent(Clinic, Coach), "clinic placement");
                tap(Back);
                moveTo(g.carX(Clinic) + 120, false);
                tap();
                check(g.page == Page::CarControl, "physical facility");
                tap(Back);
                tap(Back);
                moveTo(g.carX(Engine) + 121, false);
            }
        }
    }
    for (int phase = 0; phase < 2; phase++) {
        moveTo(g.bossLamp(), false);
        tap();
        check(g.r.expose > 0, "expose");
        moveTo(phase ? 682 : 604, false);
        for (int j = 0; j < 270 && g.r.boss > 3 * (1 - phase); j++)
            step(Strike);
        check(g.r.boss == 3 * (1 - phase), "boss phase");
    }
    check(g.page == Page::Note, "boss");
    tap();
    moveTo(930, false);
    tap();
    check(g.page == Page::Terminal, "clock");
    choose(end);
    check(g.page == Page::Ending, "ending");
    printf("input run %d ending=%d ticks=%d hp=%d km=%d\n", branch, g.r.ending, ticks, g.r.hp, g.r.km);
}
// Replay the same action stream with real disk checkpoints and discard the in-memory run at every stop.
static void resumeTape() {
    std::ifstream input("journey.txt");
    Input keys;
    Game play;
    Store files;
    files.dir = "journey-store";
    std::filesystem::create_directories(files.dir);
    int saves = 0;
    while (input >> keys.held >> keys.press) {
        play.tick(keys);
        bool stopping = play.saveRequest;
        files.update(play);
        if (!stopping)
            continue;
        ++saves;
        Game recovered;
        files.init(recovered, files.dir);
        check(files.load(recovered), "resume read");
        auto &r = play.r;
        auto &b = recovered.r;
        check(b.station == r.station && b.tools == r.tools && b.finds == r.finds && b.crew == r.crew &&
                  b.count == r.count && b.gear == r.gear && b.km == r.km,
              "stop data");
        for (int i = 0; i < r.count; i++)
            check(r.order[i] == b.order[i] && r.condition[i] == b.condition[i], "car data");
        for (int i = 1; i <= 5; i++)
            check(r.staff[i].duty == b.staff[i].duty && r.staff[i].trust == b.staff[i].trust &&
                      r.staff[i].fatigue == b.staff[i].fatigue,
                  "crew data");
        check(play.page == recovered.page, "post-load page");
        play = recovered;
    }
    check(saves == 8 && play.page == Page::Ending && play.r.ending == 5 && play.r.tools == 7 &&
              play.r.count == 5 && play.r.staff[1].helped,
          "resume finish");
    printf("eight real disk reloads / ending %d / tools %d / cars %d passed\n", play.r.ending, play.r.tools,
           play.r.count);
}
int main() {
    try {
        tape.open("journey.txt");
        journey(0, 3, 1, true);
        tape.close();
        resumeTape();
        journey(0, 3);
        check(g.r.ending == 5, "true ending");
        journey(1, 0);
        check(g.r.ending == 0, "dawn");
        journey(0, 0, 0);
        check(g.r.ending == 1, "empty");
        journey(1, 0, 2);
        check(g.r.ending == 3, "echo");
        journey(1, 1);
        check(g.r.ending == 2, "motion");
        journey(0, 2);
        check(g.r.ending == 4, "last train");
        for (int i = 1; i <= 256; i++) {
            g = Game{};
            g.mode = Challenge;
            g.editSeed = i;
            g.start();
            g.embark(g.next(i % 2));
            for (int j = 0; g.r.driving && j < 11000; j++)
                g.travel({});
            check(!g.r.driving && g.r.integrity > 70, "braking");
            check(g.cacheX() > 100 && g.cacheX() < 245, "cache bounds");
        }
        puts("256 seed simulations passed");
        Store s;
        s.init(g, "test-store");
        g.r.food = 1;
        check(s.save(g), "save");
        g.r.food = 2;
        check(s.save(g), "rotate");
        std::ofstream("test-store/line1.sav") << "invalid";
        check(s.load(g) && g.r.food == 1, "backup");
        check(s.save(g), "repaired");
        check(s.load(g) && g.r.food == 1, "reload");
        puts("backup recovery passed");
        auto legacy = s.dir / "line2.sav";
        std::filesystem::copy_file("legacy-v1.bin", legacy, std::filesystem::copy_options::overwrite_existing);
        g.slot = 1;
        check(s.load(g) && g.r.km == 12 && g.r.seed == 256 && g.r.food == 1 && g.r.count == 4, "legacy import");
        g.r.staff[1].trust = 84;
        g.r.bonds[1][4] = 11;
        g.r.condition[Works] = 51;
        check(s.save(g) && std::filesystem::file_size(legacy) == 636, "migration write");
        check(s.load(g) && g.r.staff[1].trust == 84 && g.r.bonds[4][1] == 11 && g.r.condition[Works] == 51,
              "extension read");
        std::ofstream(legacy) << "bad";
        check(s.load(g) && g.r.km == 12 && g.r.staff[1].trust == 55, "legacy backup");
        puts("v1 checkpoint migration, v2 roundtrip and legacy recovery passed");
        g = Game{};
        g.open(Page::Keys);
        tap();
        g.bind('D');
        check(g.waiting && g.cfg.keys[0][0] == 'A', "conflict");
        g.bind('Q');
        check(!g.waiting && g.key('Q') == Left, "rebind");
        g.open(Page::Options, 0);
        tap();
        check(g.cfg.en, "instant language");
        g.open(Page::Retrofit);
        g.r.scrap = 10;
        tap();
        check(g.fitted(0) && g.r.scrap == 6, "module");
        tap();
        check(g.r.scrap == 6, "duplicate module");
        g.mode = Endless;
        g.start();
        for (int i = 0; i < 2000; i++) {
            int a = g.next(0), b = g.next(1);
            check(a != b && a != g.r.station && b != g.r.station && a > 0 && b <= 5, "endless branch");
            g.r.station = a;
            ++g.r.step;
        }
        puts("bindings, language, upgrades and endless graph passed");
        return 0;
    } catch (...) {
        return 1;
    }
}
