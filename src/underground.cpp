#include "art.hpp"
namespace rail {
namespace {
void rope(Canvas &c, int x, int top, bool ladder) {
    if (ladder) {
        for (int i : {-10, 8}) {
            c.rect(x + i - 1, top - 10, 5, Ground - top + 10, Black);
            c.rect(x + i, top - 10, 2, Ground - top + 10, 0xc27c41);
        }
        for (int y = top + 3; y < Ground; y += 10) {
            c.h(x - 9, y, 18, 0xffcd85);
            c.h(x - 9, y + 1, 18, 0x503439);
        }
    } else {
        c.oval(x, top, 6, 6, Black);
        c.ring(x, top, 5, 5, Gold);
        for (int i = top; i < Ground - 3; i++) {
            c.h(x - 2, i, 5, Black);
            c.h(x - 1, i, 3, i % 5 < 2 ? 0x986444 : 0xe4b37d);
            if (i % 19 == 1)
                c.h(x - 3, i, 7, Gold);
        }
    }
}
void ledge(Canvas &c, int x, int y, int w, Ink rim) {
    c.rect(x, y, w, 10, Black);
    c.h(x, y, w, rim);
    c.h(x, y + 2, w, 0x655052);
    for (int i = x + 6; i < x + w - 3; i += 12)
        c.h(i, y + 5, 3, 0x91624e);
    for (int i : {x + 4, x + w - 10}) {
        c.rect(i, y + 10, 6, Ground - y - 10, Black);
        c.v(i + 1, y + 10, Ground - y - 10, 0x534149);
        c.line(i + 3, y + 41, i + (i == x + 4 ? 33 : -29), y + 10, Black);
    }
}
void wheel(Canvas &c, int x, int y, int radius, float spin, Ink ink) {
    for (int i = 0; i < 12; i++) {
        float a = i * Pi / 6 + spin;
        int xx = x + ir(radius * cos(a)), yy = y + ir(radius * sin(a));
        c.line(x, y, xx, yy, ink);
        c.line(x + 1, y, xx + 1, yy, ink);
        c.rect(xx - 2, yy - 2, 5, 5, ink);
    }
    c.ring(x, y, radius - 3, radius - 3, ink);
    c.ring(x, y, radius, radius, ink);
    c.ring(x, y, radius - 1, radius - 1, ink);
    c.oval(x, y, radius / 5 + 2, radius / 5 + 2, Black);
    c.ring(x, y, radius / 5 + 2, radius / 5 + 2, 0xb67c51);
}
void ceiling(Canvas &c, int cam, float t) {
    Dice d{471};
    for (int i = 0; i < 98; i++) {
        int x = i * 13 - cam / 2, y = d.range(15, 72);
        c.poly({{x - 23, 0}, {x + 17, 0}, {x + 10, y - 18}, {x, y}}, 0x0a0b16);
    }
    for (int i = 0; i < 7; i++) {
        int x = 37 + i * 192 - cam;
        c.rect(x, 37, 11, 243, 0x100f1a);
        c.v(x + 1, 70, 200, 0x52353b);
        for (int j = 0; j < 4; j++)
            c.line(x + j, 129, x + 50 + j, 59, 0x16111a);
        c.rect(x, 49, 192, 13, 0x130d17);
        c.h(x, 60, 192, 0x573738);
        c.curve(x, 64, x + 91, 132, x + 192, 64, Black, 255, 2);
        c.curve(x, 71, x + 102, 156, x + 192, 71, Black);
        int u = x + 78;
        c.chain(u, 52, u, 101, 2, 0x0a0d15, 0x695244);
        c.rect(u - 8, 99, 17, 4, 0x11121a);
        c.rect(u - 3, 103, 7, 6, Pearl);
        c.glow(u, 108, 76, Amber, 89);
        c.light(u, 105, Gold, 208 + ir(40 * sin(t * 4 + i)));
        for (int j = 0; j < 128; j++)
            c.wash(u - 4 - j / 3, j + 110, 9 + j * 2 / 3, 1, Gold, 28 - j / 5);
    }
}
void mine(Canvas &c, const Game &g, int cam, float t) {
    Dice d{313};
    c.grad(0, 0, W, H, 0x0c0c1b, 0x503032);
    c.glow(430 - cam / 4, 173, 477, 0xe25e20, 96, 158);
    for (int layer = 0; layer < 2; layer++) {
        Ink a = layer ? 0x251623 : 0x482532;
        for (int j = 0; j < 40; j++) {
            int x = j * 28 - cam / (4 - layer), b = d.range(1, 87);
            c.poly({{x - 16, 0}, {x + 26, 0}, {x + 19, 62}, {x, 64 + b}}, a);
            c.poly({{x - 26, 281}, {x + 10, 245 - b}, {x + 41, 283}}, a);
        }
    }
    for (int j = 0; j < 11; j++) {
        int x = j * 94 - cam / 2;
        int y = 199 - j * 5;
        c.rect(x, y, 7, 280 - y, 0x221527);
        c.line(x, y, x + 94, 268, 0x201323);
        c.line(x, 268, x + 94, y - 6, 0x201323);
        for (int k = 0; k < 6; k++)
            c.line(x, y + k, x + 94, y - 5 + k, k == 0 ? 0x985740 : 0x1d141f);
        if (j % 3 == 1) {
            c.poly({{x - 18, y - 21}, {x + 23, y - 21}, {x + 17, y - 4}, {x - 12, y - 4}}, 0x23151d);
            c.h(x - 18, y - 21, 42, 0xb46d4c);
            c.light(x + 20, y - 15, Amber, 95);
        }
    }
    for (int i = 0; i < 850; i++) {
        int x = d.range(-4, W + 3), y = d.range(15, 283);
        Ink stone = c.at(x, y);
        int l = d.range(2, 13);
        if (stone == 0x251623 || stone == 0x482532) {
            for (int j = 0; j < l; j++)
                c.h(x - j / 2, y + j, l - j, shift(stone, 5));
            c.line(x, y, x - l / 2, y + l, 0x93533b, 85);
        }
    }
    wheel(c, 325 - cam / 2, 162, 58, t * .13f, 0x291621);
    ceiling(c, cam, t);
    for (int j = 0; j < 150; j++) {
        int x = d.range(0, W - 1), y = (d.range(0, 400) + int(t * 12)) % 400;
        c.dot(x, y, Gold, d.range(32, 145));
    }
    track(c, cam, Ground);
    c.grad(0, 312, W, 48, 0x1c1220, 0x070a16);
    for (int j = 0; j < 97; j++) {
        int x = d.range(-24, 1080) - cam, h = d.range(3, 17);
        c.poly({{x - h, 318}, {x, 312 - h}, {x + h, 318}}, 0x0a0a12);
        c.line(x - h, 317, x, 312 - h, 0x3c2b2c);
    }
    for (int u : {88, 318, 640, 845}) {
        int x = u - cam;
        c.poly({{x - 28, 246}, {x + 28, 246}, {x + 20, 266}, {x - 20, 266}}, 0x241722);
        for (int j = 0; j < 16; j++)
            c.oval(x + d.range(-18, 18), 247 - d.range(1, 6), d.range(2, 6), 5, 0x171621);
        c.h(x - 28, 246, 56, 0x8f5440);
        c.h(x - 21, 263, 43, 0x844638);
        for (int a : {-14, 14}) {
            c.oval(x + a, 268, 6, 6, Black);
            c.ring(x + a, 268, 4, 4, 0x7f5445);
        }
    }
    ledge(c, 160 - cam, 151, 147, Gold);
    rope(c, 192 - cam, 151, true);
    ledge(c, 458 - cam, 132, 110, Gold);
    if (g.r.tools & 1)
        rope(c, 485 - cam, 132, false);
    if (!(g.r.tools & 2))
        fixture(c, 522 - cam, 132, 0, t);
    if (!g.r.mineSwitch)
        fixture(c, 265 - cam, 151, 2, t);
    int gate = 350 - cam;
    wheel(c, gate, 81, 25, g.r.mineSwitch ? t * .6f : 0, 0x75514b);
    int end = g.r.mineSwitch ? 122 : Ground;
    for (int i = -10; i <= 10; i += 5)
        c.rect(gate + i, 104, 3, end - 104, Black);
    c.rect(gate - 13, end - 10, 27, 10, 0x6b4136);
    c.light(gate, end - 7, g.r.mineSwitch ? Ice : Blood);
    int vent = 406 - cam;
    for (int i = -19; i < 20; i += 4)
        c.v(vent + i, Ground, 6, 0xba6732);
    if (g.phase > 235)
        c.glow(vent, 264, 47, Amber, 140);
    if (g.phase > 308)
        for (int i = 0; i < 19; i++) {
            int u = (g.phase * 2 + 7 * i) % 72;
            c.oval(vent + d.range(-10, 10), Ground - u, 5 + u / 6, 8, Bone, 94 - u);
        }
    if (g.r.wall < 3) {
        int u = 585 - cam;
        for (int i = 0; i < 3 - g.r.wall; i++) {
            c.rect(u - 12 + i * 9, 125, 9, 149, 0x523029);
            c.v(u - 11 + i * 9, 125, 148, 0xc38a56);
        }
        for (int j = 0; j < 5; j++) {
            c.line(u - 17, 166 + j, u + 17, 250 + j, 0x946447);
            c.line(u - 17, 250 + j, u + 17, 166 + j, 0x683b36);
        }
        c.h(u - 17, 206, 34, Gold);
    }
    if (!g.r.survivor) {
        actor(c, 712 - cam, Ground, -1, 0, 4, 2, t);
        c.light(695 - cam, 251, Gold);
        c.micro(712 - cam, 222, "SOS", Gold, Align::Center);
    }
    if (!(g.r.finds & 1))
        fixture(c, 925 - cam, Ground, 0, t);
}
void pumps(Canvas &c, const Game &g, int cam, float t) {
    landscape(c, t, float(cam), 4, false);
    c.wash(0, 0, W, H, 0x082034, 86);
    for (int j = 0; j < 8; j++) {
        int x = j * 153 - cam / 2;
        c.rect(x, 90, 12, 192, 0x112334);
        c.rect(x + 94, 50, 24, 221, 0x152738);
        c.rect(x + 90, 46, 32, 7, 0x223246);
        c.curve(x + 112, 62, x + 156, 133, x + 266, 63, 0x172132, 255, 2);
        for (int k = 0; k < 5; k++)
            c.h(x + 95, 62 + 19 * k, 22, 0x486168);
    }
    for (int i = 0; i < 3; i++) {
        int x = 287 + i * 312 - cam;
        c.oval(x, 218, 79, 79, 0x112537);
        wheel(c, x, 218, 72, g.r.pump ? t * .33f : 0, 0x315061);
        wheel(c, x, 218, 42, -t * .15f, 0x132333);
    }
    track(c, cam, Ground);
    for (int j = 0; j < 8; j++) {
        int u = 145 - cam + j * 131;
        c.rect(u, 95, 31, 9, 0x172e41);
        c.v(u + 4, 0, 95, 0x1d263b);
        c.v(u + 26, 0, 95, 0x1d263b);
        c.h(u + 4, 104, 23, Ice);
        for (int y = 0; y < 150; y++)
            c.wash(u - y / 4, 105 + y, 30 + y / 2, 1, Ice, 31 - y / 5);
        c.glow(u + 14, 104, 48, 0x88d9ee, 84);
    }
    if (!g.r.pump) {
        for (int n = 0; n < 3; n++) {
            int u = 355 - cam, v = 186 + n * 14;
            c.line(u - 6, v, u, v + 5, Ice);
            c.line(u, v + 5, u + 6, v, Ice);
        }
    }
    for (int i = 0; i < 5; i++) {
        int x = 393 + i * 10 - cam;
        c.rect(x, 0, 9, 213, 0x142636);
        c.v(x + 1, 0, 214, 0x495466);
    }
    c.rect(387 - cam, 204, 57, 11, 0x081326);
    for (int i = 0; i < 8; i++)
        c.line(389 - cam + 7 * i, 214, 393 - cam + 7 * i, 206, Gold);
    c.light(416 - cam, 214, Amber);
    c.rect(740 - cam, 133, 26, 141, 0x0a1224);
    for (int j = 0; j < 12; j++)
        c.h(740 - cam, 136 + j * 12, 25, 0x57666a);
    ledge(c, 659 - cam, 132, 119, Ice);
    if (g.r.pump && (g.r.tools & 1))
        rope(c, 683 - cam, 132, false);
    int x = 581 - cam;
    c.rect(x - 7, 235, 14, 39, Black);
    wheel(c, x, 240, 20, g.r.pump ? t : 0, 0xcd4636);
    c.light(x, 240, g.r.pump ? Ice : Blood, 228);
    if (!(g.r.tools & 4)) {
        wheel(c, 913 - cam, 248, 25, t * .9f, 0xc88b49);
        c.light(913 - cam, 248, Ice, 238);
    }
}
void blank(Canvas &c, const Game &g, int cam, float t) {
    landscape(c, t, float(-cam), 5, true);
    for (int j = 0; j < 11; j++) {
        int x = j * 114 - cam;
        c.rect(x, 0, 96, 33, Black);
        c.rect(x + 7, 32, 84, 7, 0x21162a);
        for (int i = 0; i < 7; i++)
            c.rect(x + 6 + i * 13, 9, 9, 14, 0x78414b);
        c.oval(x + 15, 42, 10, 10, Black);
        c.oval(x + 73, 42, 10, 10, Black);
        for (int u : {x + 15, x + 73}) {
            c.ring(u, 42, 7, 7, 0x654354);
            c.oval(u, 42, 2, 2, 0x915745);
        }
        c.h(x, 31, 96, 0xb16c61);
        c.h(x, 33, 96, 0x462a35);
        for (int i = 0; i < 7; i++) {
            int u = x + 6 + i * 13;
            c.v(u + 4, 9, 14, Black);
            c.h(u, 16, 9, Black);
        }
        c.chain(x + 31, 35, x + 31, 76 + j % 4 * 12, 2, Black, 0x87615c);
    }
    int v = 513 - cam;
    c.oval(v, 134, 62, 62, 0x160e22, 209);
    c.ring(v, 134, 58, 58, 0xcd9478);
    for (int i = 0; i < 12; i++) {
        float a = i * Pi / 6;
        c.line(v + ir(cos(a) * 48), 134 + ir(sin(a) * 48), v + ir(cos(a) * 55), 134 + ir(sin(a) * 55), Gold);
    }
    c.line(v, 134, v + ir(sin(t) * 42), 134 - ir(cos(t) * 42), Gold);
    c.line(v, 134, v - 27, 122, Bone);
    c.light(v, 134, Gold);
    for (int x : {245 - cam, 746 - cam}) {
        c.oval(x, 169, 25, 14, Black);
        c.oval(x, 169, 19, g.r.lamp ? 8 : 1, Blood);
        c.oval(x, 169, 4, 10, Black);
        if (g.r.lamp)
            for (int j = 0; j < 104; j++)
                c.wash(x - j / 3, 173 + j, 1 + 2 * j / 3, 1, Blood, 75);
    }
    for (int x = 0; x < 1050; x++)
        if (x < 390 || x > 618) {
            c.v(x - cam, Ground, 37, Black);
            c.dot(x - cam, Ground, Bone);
        }
    for (auto ledge : {Platform{337, 228, 93}, Platform{450, 187, 76}, Platform{557, 226, 88}}) {
        int x = ledge.x - cam;
        c.wash(x, ledge.y, ledge.w, 4, Ice, g.r.lamp ? 199 : 20);
        if (g.r.lamp)
            c.glow(x + ledge.w / 2, ledge.y, 55, Teal, 133, 21);
    }
    if (!(g.r.finds & 4))
        fixture(c, 918 - cam, Ground, 1, t);
}
} // namespace
void underground(Canvas &c, const Game &g, int cam, float t) {
    if (g.branch == 1)
        mine(c, g, cam, t);
    else if (g.branch == 2)
        pumps(c, g, cam, t);
    else
        blank(c, g, cam, t);
    signal(c, 60 - cam, Ground, false);
}
void underwater(Canvas &c, int cam, float t) {
    int start = std::max(0, 145 - cam);
    c.wash(start, 151, W - start, H - 151, 0x073146, 117);
    for (int x = start; x < W; x++) {
        int y = 151 + ir(2 * sin(t * 2 + x * .08f) + sin(t * 3 - x * .15f));
        c.dot(x, y, Ice, 154);
        for (int j = 1; j < 24; j++)
            c.dot(x, y + j, c.at(x, y - j), 105 - j * 4);
    }
    Dice d{65};
    for (int j = 0; j < 91; j++) {
        int x = d.range(start, W - 1);
        int y = 275 - (d.range(0, 118) + int(t * (12 + j % 23))) % 118;
        c.dot(x, y, Ice, 98);
        if (j % 7 == 0)
            c.ring(x, y, 2, 2, Ice, 100);
    }
    for (int n = 0; n < 8; n++) {
        int x = 150 + int(t * 22 + n * 115) % 890 - cam;
        int y = 186 + (n % 5) * 13 + ir(3 * sin(t + n));
        c.oval(x, y, 7, 2, 0x091a2b);
        c.poly({{x - 4, y}, {x - 10, y - 4}, {x - 10, y + 4}}, 0x091a2b);
        c.dot(x + 4, y, Ice, 160);
    }
    c.glow(581 - cam, 240, 63, Blood, 99);
}
} // namespace rail
