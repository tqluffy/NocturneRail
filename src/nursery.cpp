#include "art.hpp"
namespace rail {
namespace {
constexpr Platform racks[] = {
    {208, 225, 101}, {334, 179, 99}, {458, 133, 99}, {698, 225, 110}, {839, 178, 147}};
}
bool Game::seedPressure() const {
    return nursery.pressure > 0 || (nursery.posted && helper(Scout) && abs(nursery.scout - 180) < 6);
}
Spot Game::seedSpot() const {
    auto near = [&](int x, int y) { return abs(r.p.x - x) < 34 && abs(r.p.y - y) < 26; };
    if (near(65, Ground))
        return Spot::ExitTunnel;
    if (!r.mist && near(180, Ground))
        return Spot::Treadle;
    if (!r.mist && near(510, 133))
        return Spot::MistValve;
    if (r.mist && !r.seedBank && near(930, 178))
        return Spot::Seeds;
    return Spot::None;
}
Str Game::seedGoal() const {
    if (r.seedBank && r.pump)
        return label(Map) + tr(L" 返车后在种植车培育灯果", L" return / Grow lantern fruit on board");
    if (r.seedBank)
        return label(Map) + tr(L" 返站 · 去下层泵房找班次", L" return / Find the service at Floodworks");
    if (r.mist)
        return label(Lamp) + tr(L" 熄灯避开孢子，跳上东台取种", L" go dark / Collect seeds on the east rack");
    if (!seedPressure())
        return tr(L"先操作红踏板 · 随行者可持续压住", L"Use the red pedal. An escort can hold it.");
    return tr(L"跳上三层花架，开启喷淋   ", L"Climb three tiers. Start sprinklers   ") +
           (nursery.pressure ? to_wstring((nursery.pressure + 119) / 120) + L"s" : person(helper(Scout)));
}
void Game::seedUse() {
    switch (seedSpot()) {
    case Spot::ExitTunnel:
        leaveBranch();
        break;
    case Spot::Treadle:
        nursery.posted = helper(Scout) != 0;
        nursery.pressure = nursery.posted ? 0 : cfg.assist ? 1560 : 960;
        sound(Cue::Latch);
        notify(nursery.posted ? tr(L"同伴正赶往压板", L"Escort moving to the pedal.")
                              : tr(L"发条开始倒计时 · 可再次上弦", L"Spring running. Rewind here if needed."));
        break;
    case Spot::MistValve:
        if (!seedPressure()) {
            notify(tr(L"压板已弹起，返回地面重试", L"No pressure. Reset the pedal below."));
            break;
        }
        if (nursery.posted) {
            auto &p = r.staff[helper(Scout)];
            p.fatigue = std::min(100, p.fatigue + 10);
            p.trust = std::min(100, p.trust + 5);
        }
        r.mist = 1;
        nursery.posted = false;
        sound(Cue::Hiss);
        notify(tr(L"根墙松开了，东侧孢子会追光", L"Roots part. Eastern spores seek light."));
        break;
    case Spot::Seeds:
        r.seedBank = 1;
        r.water = std::min(9, r.water + 2);
        sound(Cue::Bell);
        open(Page::Salvage);
        break;
    default:
        break;
    }
}
void Game::seedStep(Input in) {
    auto &n = nursery;
    auto &p = r.p;
    if (n.pressure && !--n.pressure && !r.mist)
        sound(Cue::Brake);
    float oldY = p.y;
    walk(in);
    for (auto a : racks)
        if (!in.down(Down) && p.vy >= 0 && oldY <= a.y && p.y >= a.y && p.x >= a.x && p.x <= a.x + a.w) {
            p.y = float(a.y);
            p.vy = 0;
            r.coyote = 11;
        }
    if (!r.mist)
        p.x = std::min(567.f, p.x);
    float goal = n.posted ? 180.f : std::max(40.f, p.x - 45);
    n.velocity = clampf((goal - n.scout) * 12, -185, 185);
    n.scout += n.velocity * Step;
    if (abs(goal - n.scout) < 1)
        n.scout = goal;
    if (r.mist && !r.seedBank && r.lamp && p.x > 585 && p.x < 887) {
        if (++n.pulse == 55)
            sound(Cue::Warning);
        if (n.pulse >= 113) {
            injure(14);
            n.pulse = 0;
            notify(label(Lamp) + tr(L" 熄灯摆脱孢子", L" switch off to lose the spores"));
        }
    } else
        n.pulse = std::max(0, n.pulse - 4);
}
void Game::familyAction() {
    if (choice == 2 || !sisterWaiting()) {
        open(Page::Play);
        return;
    }
    if (choice == 1 && onProject(3)) {
        notify(tr(L"请在合班结束后再来", L"Finish the joint shift first."));
        return;
    }
    r.reunion = choice + 1;
    auto &fang = r.staff[3];
    if (!choice) {
        fang.trust = 100;
        fang.fatigue = 0;
    } else {
        leaveWard(3);
        r.crew &= ~(1 << 3);
        r.left |= 1 << 3;
        fang.bed = -1;
        fang.duty = Profession;
        r.food += 12;
        r.water = std::min(9, r.water + 4);
    }
    r.trust += 2;
    open(Page::Play);
    sound(Cue::Chime);
    notify(r.reunion == 1
               ? tr(L"方禾收好种子，粮食作物每茬多产一份", L"Fang stays. Food crops now yield one extra.")
               : tr(L"方禾留下照料新苗圃。她把存粮留给了列车。",
                    L"Fang stayed to rebuild. Her supplies are yours."));
}
void seedScene(Canvas &c, const Game &g, int cam, float t) {
    auto &n = g.nursery;
    landscape(c, t, float(cam), 3, false);
    c.wash(0, 0, W, H, 0x180e21, 97);
    Dice d{731};
    for (int j = 0; j < 13; j++) {
        int u = j * 89 - cam;
        c.rect(u, 74, 7, 202, 0x151626);
        c.line(u, 76, u + 92, 173, 0x362c39);
        c.h(u, 74, 90, 0x8a6861);
        for (int k = 0; k < 5; k++) {
            int v = u + d.range(6, 84), h = d.range(15, 98);
            c.v(v, 75, h, 0x314940);
            for (int a = 6; a < h; a += 8)
                c.oval(v + (a % 16 == 6 ? 3 : -3), 75 + a, 4, 2, 0x43584c);
            c.oval(v, 75 + h, 3, 5, 0xc75a50);
            c.glow(v, 75 + h, 17, Amber, 77);
        }
    }
    for (int i = 0; i < 170; i++) {
        int u = d.range(0, 1060) - cam;
        c.oval(u, 268, d.range(6, 23), d.range(5, 30), i % 2 ? 0x1e3131 : 0x263c35);
    }
    c.grad(0, Ground, W, 86, 0x362638, Black);
    for (int j = 0; j < 240; j++) {
        int x = d.range(0, 1060) - cam, y = d.range(275, 357);
        c.h(x, y, d.range(5, 65), j % 2 ? 0x231522 : 0x402737);
    }
    for (int j = 0; j < 20; j++) {
        int x = j * 56 - cam;
        c.line(x, Ground, x - 27, 333, 0x110f1c);
        c.line(x + 1, Ground, x - 26, 333, 0x673845);
        c.rect(x, 283, 5, 3, Black);
    }
    for (int y : {286, 311, 327})
        c.h(0, y, W, 0x130f1a);
    c.h(0, Ground, W, 0xcca574);
    for (auto a : racks) {
        int x = a.x - cam;
        for (int j : {6, a.w - 7}) {
            c.rect(x + j, a.y, 5, Ground - a.y, Black);
            c.v(x + j, a.y, Ground - a.y, 0x875b46);
        }
        c.rect(x, a.y, a.w, 10, Black);
        c.h(x, a.y, a.w, Gold);
        for (int k = 0; k < a.w; k += 11)
            c.rect(x + k, a.y + 2, 8, 4, 0x835b46);
    }
    bool live = g.seedPressure() || g.r.mist;
    int u = 180 - cam;
    c.rect(u - 22, 269, 44, 5, live ? Ice : Blood);
    c.glow(u, 266, 33, live ? Teal : Blood, 159);
    c.v(u - 8, 244, 25, Gold);
    c.ring(u - 8, 244, 7, 7, Gold);
    c.line(u + 22, 270, u + 65, 299, 0x527879);
    c.h(u + 65, 299, 265, 0x527879);
    c.v(u + 330, 130, 169, 0x527879);
    fixture(c, 510 - cam, 133, 2, t);
    c.light(510 - cam, 98, live ? Ice : Blood);
    if (!g.r.mist) {
        for (int k = 0; k < 13; k++) {
            int x = 581 - cam + k * 2;
            c.curve(x, 274, x + (k % 2 ? 44 : -44), 179, x, 75, k % 2 ? 0x753d40 : 0x371824, 255, 4);
            int side = k % 2 ? 1 : -1;
            int y = 259 - k * 13;
            c.line(x, y, x + side * 23, y - 10, 0xb24e46, 215);
            c.oval(x + side * 20, y - 10, 7, 4, 0x954141);
            c.oval(x + side * 18, y - 11, 4, 2, 0xec8b57);
            c.glow(x + side * 18, y - 11, 13, Blood, 114);
        }
    } else
        for (int j = 0; j < 87; j++) {
            int x = d.range(541, 634) - cam, y = 90 + (int(t * 270) + d.range(0, 184)) % 184;
            c.line(x, y, x - 1, y + 6, Ice, 132);
        }
    if (!g.r.seedBank) {
        for (int j = 0; j < 96; j++) {
            int x = d.range(585, 887), y = 260 - (int(t * 32) + d.range(0, 146)) % 146;
            x += ir((g.r.p.x - x) * n.pulse / 123.f);
            y += ir((g.r.p.y - 24 - y) * n.pulse / 123.f);
            c.dot(x - cam, y, Gold);
            if (j % 3 == 0)
                c.glow(x - cam, y, 12, Blood, 85 + n.pulse);
        }
        fixture(c, 930 - cam, 178, 0, t);
        c.glow(930 - cam, 158, 50, Gold, 150);
    }
    signal(c, 64 - cam, Ground, false);
    if (int id = g.helper(Scout))
        actor(c, ir(n.scout) - cam, Ground, n.velocity < 0 ? -1 : 1, abs(n.velocity) > 5 ? sin(t * 13) : 0, id,
              0, t);
}
} // namespace rail
