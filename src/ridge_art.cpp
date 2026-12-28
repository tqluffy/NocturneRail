#include "lighting.hpp"
namespace rail {
namespace {
void eater(Canvas &c, const Game &g, int cam, float t) {
    auto &a = g.rescue;
    int x = ir(a.beast) - cam;
    int y = 251 - ir(7 * sin(t * 4)) - a.attack;
    Ink lamp = a.lock ? Blood : 0xf8a853;
    for (int j = 10; j >= 0; --j) {
        int u = x - 12 * j, h = y + ir(13 * sin(t * 3 - j * .6f)) + j * 3;
        c.oval(u, h, 15, 19, 0x050f19);
        c.ring(u, h, 14, 19, 0x46605f);
        c.line(u - 5, h - 11, u - 11, h - 31, Black);
        c.line(u - 4, h - 11, u - 10, h - 31, 0x55736c);
        c.line(u + 5, h + 6, u + 13, h + 18, Black);
        c.line(u + 13, h + 18, u + 9, Ground, Black);
        c.oval(u + 1, h - 6, 3, 2, 0xb1533c);
    }
    c.oval(x, y, 30, 32, 0x0a1018);
    c.ring(x, y, 27, 29, 0xb46843);
    c.ring(x, y, 21, 24, 0x675040);
    for (int i = 0; i < 18; i++) {
        float f = i * Tau / 18 + t * (a.lock ? 2.7f : .8f);
        int u = ir(cos(f) * 21), v = ir(sin(f) * 23);
        c.poly({{x + u, y + v}, {x + u + ir(6 * sin(f)), y + v - ir(6 * cos(f))}, {x + u / 2, y + v / 2}},
               i % 2 ? 0xb8805e : 0xfae7bb);
    }
    c.light(x, y, lamp, 298);
    c.glow(x, y, 49, lamp, 105);
    if (a.lock) {
        int mark = a.point - cam;
        c.line(x, y, mark, 253, Blood, 180);
        c.wash(mark - 61, 224, 122, 50, Blood, 58);
        c.h(mark - 61, 223, 122, Blood);
        c.ring(mark, 250, 10 + a.lock / 3, 10 + a.lock / 5, Blood);
    }
    if (a.attack)
        c.glow(a.point - cam, 245, 103, Amber, a.attack * 7);
}
} // namespace
void ridgeScene(Canvas &c, const Game &g, int cam, float t) {
    auto &r = g.r;
    c.grad(0, 0, W, H, 0x040916, 0x264649);
    Dice dice{649};
    for (int layer = 0; layer < 2; layer++)
        for (int j = 0; j < 72; j++) {
            int u = j * 27 - cam / (layer ? 2 : 4), h = dice.range(42, 147);
            c.poly({{u - 32, 0}, {u + 30, 0}, {u + 13, h - 19}, {u, h}}, layer ? 0x141c2b : 0x32454c);
            c.line(u, h, u + 14, h - 19, 0x495555);
        }
    for (int j = 0; j < 8; j++) {
        int x = 227 * j - cam / 2;
        c.oval(x, 259, 95, 167, 0x334451);
        c.oval(x, 259, 86, 158, 0x0a1926);
        for (int i = 0; i < 14; i++)
            c.v(x - 70 + i * 10, 181, 79, 0x142d39);
        c.glow(x, 235, 93, Teal, 52);
    }
    for (int j = 0; j < 11; j++) {
        int x = 177 * j - cam;
        c.rect(x, 63, 11, 213, Black);
        c.v(x + 2, 73, 186, 0x624242);
        for (int k = 0; k < 5; k++)
            c.line(x + 5 + k, 138, x + 54 + k, 66, Black);
        c.curve(x, 71, x + 74, 169, x + 177, 72, Black, 245, 3);
        c.curve(x, 60, x + 107, 137, x + 177, 71, 0x562c32);
        c.chain(x + 65, 36, x + 65, 108, 2, Black, 0x76878a);
        c.rect(x + 55, 106, 20, 5, Black);
        c.light(x + 65, 112, Gold, 158 + ir(39 * sin(t * 4 + j)));
        for (int h = 0; h < 125; h++)
            c.wash(x + 61 - h / 4, 113 + h, 9 + h / 2, 1, Gold, 39 - h / 4);
    }
    for (auto p : g.platforms()) {
        int x = p.x - cam;
        c.rect(x, p.y, p.w, 9, Black);
        c.h(x, p.y, p.w, 0xb89377);
        for (int u : {x + 9, x + p.w - 9}) {
            c.rect(u, p.y, 4, Ground - p.y, Black);
            c.line(u, p.y + 8, u + 17, p.y + 30, 0x472d31);
        }
    }
    if (r.tools & 1)
        for (int y = 170; y < 270; y += 6) {
            c.v(435 - cam, y, 6, Gold);
            c.h(433 - cam, y, 6, 0xa88d5c);
        }
    if (!r.read)
        fixture(c, 397 - cam, 170, 1, t);
    if (!r.bridge)
        fixture(c, 470 - cam, 170, 2, t);
    for (int j = 0; j < 6; j++)
        c.rect(550 + j * 8 - cam, 39, 5, r.bridge ? 73 : 233, 0x121623);
    c.light(570 - cam, r.bridge ? 114 : 232, r.bridge ? Ice : Blood);
    if (r.rock < 2) {
        for (int j = 0; j < 60; j++) {
            int x = 1009 - cam + dice.range(0, 67), y = dice.range(64, 277);
            c.oval(x, y, 21, 19, 0x3c3035);
            c.line(x - 18, y - 9, x + 5, y - 13, 0x8c6451);
        }
        for (int j = 0; j < 2 + r.rock; j++) {
            int x = 997 - cam + j * 19;
            c.line(x, 126, x + 17, 189, Amber);
            c.line(x + 17, 189, x - 5, 255, Gold);
        }
        eater(c, g, cam, t);
    }
    if (r.split) {
        int x = 1351 - cam;
        c.rect(x, 157, 313, 119, Black);
        c.grad(x + 5, 164, 294, 103, 0x573639, 0x1e202c);
        for (int i = 0; i < 6; i++) {
            c.rect(x + 12 + 45 * i, 184, 39, 45, 0x101626);
            if (i % 3 == 0)
                c.glow(x + 28 + i * 45, 212, 37, Blood, 107);
        }
        c.rect(x + 78, 177, 44, 96, 0x0a101b);
        c.box(x + 78, 177, 44, 96, 0xab7859);
        c.light(x + 99, 196, Blood, 240 + ir(60 * sin(t * 6)));
        c.micro(x + 100, 221, "SOS", Gold, Align::Center);
    }
    if (g.available(Linesman) && r.rock == 2) {
        int u = g.page == Page::Recruit ? 523 : 1258 - cam;
        actor(c, u, Ground, -1, 0, Linesman, 0, t);
        c.micro(u, 219, "...", Gold, Align::Center);
    }
    if (!r.looted)
        fixture(c, g.cacheX() - cam, Ground, 0, t);
    if (r.shortcut)
        fixture(c, 148 - cam, Ground, 2, t);
    signal(c, 66 - cam, Ground, false);
    track(c, cam, Ground);
    c.grad(0, 312, W, 48, 0x112631, Black);
    for (int i = 0; i < 82; i++)
        c.wash(dice.range(0, W), dice.range(315, H), dice.range(3, 29), 1, Teal, 78);
}
void winchGauge(Canvas &c, const Game &g, float t) {
    int tolerance = (g.r.tools & 1 || g.working(Rigger) || g.cfg.assist) ? 30 : 17;
    c.h(51, 166, 241, Dim);
    c.rect(171 - 2 * tolerance, 164, 4 * tolerance, 5, Gold);
    for (int j = 0; j <= 12; j++)
        c.v(51 + 20 * j, 168, 5, 0x8e765c);
    int x = 51 + g.ropeMeter() * 2;
    c.v(x, 147, 24, Ice);
    c.light(x, 149, Ice);
    for (int i = 0; i < 3; i++)
        ui::node(c, 141 + i * 30, 198, i < g.rescue.teeth, t);
}
} // namespace rail
