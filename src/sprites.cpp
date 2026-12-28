#include "art.hpp"
namespace rail {
void actor(Canvas &c, int x, int y, int f, float walk, int role, int pose, float t) {
    const Ink coats[] = {0xc25b2d, 0xb2c3bc, 0x39758a, 0x8b9355, 0x7380a6, 0xa2545a,
                         0x78897b, 0x8097b7, 0xd2aa58, 0xab5978, 0x39517a, 0xce6e39};
    Ink coat = coats[role], edge = 0x080f1d, skin = role ? 0xd29a74 : 0xf2b27b;
    auto b = [&](int a, int u, int w, int h, Ink color) {
        c.rect(x + (f > 0 ? a : 1 - a - w), y + u, w, h, color);
    };
    if (pose == 4) {
        // Front crawl in a heavy coat. The pivot sits at the diver's shoulders.
        y -= 19;
        int kick = ir(4 * sin(t * 11)), stroke = ir(7 * cos(t * 6));
        for (int k : {-1, 1}) {
            int v = k * (kick + 2);
            c.line(x - f * 8, y + 2, x - f * 19, y + v, edge, 255);
            b(-21, v - 2, 10, 4, edge);
            b(-23, v - 4, 4, 6, 0x465367);
        }
        b(-15, -5, 20, 12, edge);
        b(-13, -4, 17, 9, coat);
        b(-14, -8, 14, 4, 0x485568);
        b(-10, -7, 7, 1, Bone);
        b(-7, -4, 2, 10, 0x8e533a);
        b(2, -12, 13, 13, edge);
        b(6, -9, 8, 7, skin);
        b(10, -8, 5, 4, 0x345571);
        b(11, -8, 4, 1, Ice);
        b(3, -13, 10, 3, 0x466578);
        b(3, -11, 14, 2, Gold);
        b(14, -4, 3, 3, 0x334855);
        b(-2, -2, 9, 5, 0x964331);
        c.line(x + f * 6, y + 1, x + f * 15, y + stroke, Gold);
        b(14, stroke - 1, 5, 3, Bone);
        for (int j = 0; j < 4; j++) {
            int v = int(t * 19 + j * 13) % 42;
            c.ring(x + f * (14 - v / 4) + ir(2 * sin(v * .26f)), y - 7 - v, 1 + j % 2, 1 + j % 2, Ice, 130);
        }
        return;
    }
    if (pose != 3)
        c.oval(x, y - 1, 12, 2, Black, 145);
    int step = ir(walk * 4);
    for (int s : {-1, 1}) {
        int k = s * step, foot = abs(step) > 1 && s == 1 ? 2 : 0;
        if (role == Guide) {
            b(-7, -39, 14, 4, 0xdab974);
            b(-7, -35, 3, 9, 0xb7874a);
            b(-9, -28, 17, 3, 0xf3d39c);
            b(-16 + step, -25, 11 - step, 2, 0xce8054);
        } else if (role == Rigger) {
            b(-6, -41, 11, 4, 0x873652);
            b(-8, -38, 16, 3, 0xd18171);
            b(1, -36, 6, 3, 0x3f4553);
            b(3, -36, 3, 2, 0xc6c5ad);
            b(-5, -16, 10, 2, 0xc78f55);
            c.ring(x - f * 9, y - 11, 4, 6, 0xeac282);
        }
        if (pose == 3) {
            k = s * 5;
            foot = 3 + ir(3 * s * sin(t * 10));
        }
        b(k - 3, -12, 6, 11 - foot, edge);
        b(k - 2, -11, 3, 7 - foot, s == 1 ? 0x444356 : 0x282837);
        b(k - 3, -3 - foot, 8, 3, edge);
        b(k + 2, -3 - foot, 3, 1, 0x805448);
    }
    y -= abs(step) / 3 + ir(sin(t * 3) * .6f);
    if (pose == 2)
        y += 6;
    b(-8, -27, 15, 18, edge);
    b(-7, -25, 12, 14, coat);
    b(-7, -21, 5, 10, scale(coat, 129));
    b(3, -25, 2, 13, scale(coat, 319));
    b(-8, -14, 14, 2, 0x493032);
    b(0, -14, 3, 2, Gold);
    b(-10, -23, 5, 11, edge);
    b(-9, -22, 3, 7, 0x555260);
    b(-9, -22, 3, 1, 0xb39360);
    b(-6, -37, 13, 12, edge);
    b(2, -34, 5, 6, skin);
    b(6, -31, 2, 2, skin);
    b(5, -33, 1, 2, edge);
    b(-5, -35, 6, 7, role == 3 ? 0xc7ac86 : 0x533942);
    b(-2, -31, 2, 3, skin);
    b(2, -28, 4, 2, role ? 0x9a6060 : 0xdfceb0);
    b(-6, -39, 13, 5, edge);
    b(-5, -39, 10, 2, role == 1 ? Bone : 0x466578);
    b(-6, -36, 12, 1, role ? coat : Gold);
    b(2, -35, 8, 2, edge);
    if (role == 1)
        b(-1, -39, 2, 4, Blood);
    b(-7, -27, 13, 3, role ? 0x495874 : 0xf6ac48);
    b(-14 + step, -26, 9 - step, 2, role ? 0x395368 : 0xb43d2b);
    if (role == Guide) {
        b(-7, -39, 14, 4, 0xdab974);
        b(-7, -35, 3, 9, 0xb7874a);
        b(-9, -28, 17, 3, 0xf3d39c);
        b(-16 + step, -25, 11 - step, 2, 0xce8054);
    } else if (role == Rigger) {
        b(-6, -41, 11, 4, 0x873652);
        b(-8, -38, 16, 3, 0xd18171);
        b(1, -36, 6, 3, 0x3f4553);
        b(3, -36, 3, 2, 0xc6c5ad);
        b(-5, -16, 10, 2, 0xc78f55);
        c.ring(x - f * 9, y - 11, 4, 6, 0xeac282);
    }
    if (pose == 3) {
        for (int k : {-1, 1}) {
            int lift = ir(5 * k * sin(t * 10));
            b(k * 7 - 2, -30 + lift, 5, 12 - lift, scale(coat, 181));
            b(k * 7 - 2, -32 + lift, 5, 4, Bone);
        }
    } else if (pose == 1) {
        b(4, -23, 14, 4, edge);
        b(5, -23, 10, 3, coat);
        b(15, -23, 4, 3, Gold);
        b(19, -24, 22, 4, 0x495460);
        b(20, -24, 22, 1, Bone);
        c.curve(x + f * 7, y - 48, x + f * 68, y - 29, x + f * 48, y - 9, Gold, 186, 2);
        c.curve(x + f * 13, y - 43, x + f * 62, y - 24, x + f * 47, y - 7, Pearl, 222);
    } else {
        b(-3 - step, -24, 6, 10, edge);
        b(-2 - step, -23, 4, 7, scale(coat, 196));
        b(-2 - step, -16, 4, 2, Gold);
        b(6, -20, 5, 4, edge);
        if (!role) {
            b(8, -21, 5, 2, Bone);
            c.light(x + f * 12, y - 20, Gold, 117);
        }
    }
}
void beast(Canvas &c, int x, int y, int k, float t, bool alert) {
    int lift = ir(2 * sin(t * 7 + x * .1f));
    Ink eye = alert ? 0xff4021 : k == 1 ? 0x6afacb : 0xff9747;
    c.oval(x, y - 1, 19, 3, Black, 140);
    for (int i = -2; i <= 2; i++) {
        int a = x + 7 * i, b = a + ir(7 * sin(t * 9 + i * 3.f));
        c.line(a, y - 17, b, y - 9, Black);
        c.line(b, y - 9, b + 4 * i, y, Black);
        c.line(a + 1, y - 17, b + 1, y - 9, Black);
    }
    y += lift;
    c.oval(x, y - 18, 16, 9, Black);
    c.oval(x - 2, y - 23, 10, 5, 0x252739);
    for (int j = 0; j < 5; j++)
        c.line(x - 11 + j * 4, y - 24, x - 9 + j * 4, y - 17, 0x716267);
    for (int f : {-1, 1}) {
        if (k == 0 || k == 2)
            c.curve(x + f * 6, y - 21, x + f * 29, y - 47, x + f * 23, y - 15, Black, 255, 2);
        if (k == 1)
            c.poly({{x, y - 17}, {x + f * 21, y - 40 - lift * 3}, {x + f * 13, y - 11}}, 0x132833);
        c.line(x + f * 9, y - 26, x + f * 14, y - 37, Black);
    }
    c.oval(x, y - 17, 9, 8, 0x1e1522);
    c.oval(x, y - 17, k == 2 ? 2 : 6, k == 2 ? 7 : 2, eye);
    c.light(x, y - 17, eye, 134);
    if (alert) {
        c.glow(x, y - 17, 44, Blood, 115);
        c.micro(x, y - 48, "!", Blood, Align::Center, 1, 2);
    }
}
void inspector(Canvas &c, int x, const Game &g, float t) {
    auto &r = g.r;
    int y = 204 + ir(4 * sin(t * 2));
    Ink light = r.expose ? Blood : Gold;
    for (int i = -3; i <= 3; i++) {
        int u = x + i * 46;
        c.curve(u, 0, x + i * 27, 158 + ir(sin(t + i) * 40), x + i * 10, y, Black, 255, 5);
        c.curve(u, 0, x + i * 27, 158 + ir(sin(t + i) * 40), x + i * 10, y, 0x4c3b48);
    }
    for (int f : {-1, 1}) {
        for (int j = 0; j < 4; j++) {
            int u = x + f * (72 + 19 * j), h = y - 70 + j * 27 + ir(11 * sin(t * 3 + j));
            c.chain(x + f * 25, y - 13, u, h, 4, Black, 0x976853);
            c.line(u, h, u + f * 11, h + 34, Black);
            c.rect(u - 5, h + 25, 11, 21, 0x141323);
            c.h(u - 4, h + 28, 9, Gold);
            c.v(u, h + 31, 14, 0xbca784);
        }
    }
    c.oval(x, y, 47, 60, Black);
    c.oval(x, y - 6, 42, 49, 0x392b38);
    for (int i = 0; i < 34; i++) {
        float a = Tau * i / 34 + t * .24f;
        int u = x + ir(cos(a) * 43), v = y - 6 + ir(sin(a) * 50);
        c.rect(u - 2, v - 3, 5, 7, 0x987159);
        c.rect(u - 1, v - 2, 3, 5, 0x312431);
    }
    c.oval(x, y - 6, 37, 44, Black);
    c.ring(x, y - 6, 34, 39, 0x7c5548);
    for (int i = -4; i <= 4; i++) {
        int h = y - 25 + abs(i) * 2 - (r.expose ? 14 : 0);
        c.rect(x + 6 * i - 2, h - 13, 5, 24, 0xab8b6d);
        c.rect(x + 6 * i - 2, h + 6, 4, 7, 0xfadfb3);
    }
    c.oval(x, y + 4, 20, 11, light);
    c.oval(x, y + 4, 14, 10, Black);
    c.oval(x, y + 4, 4, 9, Pearl);
    c.glow(x, y + 4, 65, light, 120);
    if (r.expose) {
        c.oval(x, 244, 17, 16, Blood);
        c.light(x, 244, Gold, 308);
        c.glow(x, 244, 56, Blood, 176);
    }
    if (r.bossHit > 15)
        c.glow(x, y, 115, Gold, 190);
    int until = g.bossPeriod() - r.cycle;
    if (until < 120) {
        int a = until <= 32 ? 230 : 55 + ir(35 * sin(t * 24));
        if (!r.pattern) {
            c.wash(0, Ground - 25, W, 25, Blood, a);
            c.h(0, Ground - 25, W, Gold);
        } else {
            c.wash(x - 49, 0, 98, Ground, Blood, a);
            c.v(x - 49, 0, Ground, Gold);
            c.v(x + 49, 0, Ground, Gold);
        }
    }
}
} // namespace rail
