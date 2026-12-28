#include "scene.hpp"
#include "game.hpp"
namespace rail {
void tree(Canvas &c, int x, int y, int height, Ink color, int seed) {
    Dice d{uint32_t(seed)};
    c.rect(x - height / 85, y - height, 1 + height / 45, height, color);
    for (int j = 2; j < height * 8 / 9; j += 1 + height / 24) {
        for (int side : {-1, 1}) {
            int m = 1 + (j * 2 + height / 9) * d.range(6, 12) / 100;
            int rise = height / 28;
            for (int i = 0; i < m; i++) {
                int yy = y - height + j + i * 2 / 3 + rise;
                int h = 1 + (m - i) / 2 + d.range(0, 1 + height / 42);
                c.v(x + i * side, yy, h, color);
                if ((i + d.seed) % 4 == 0)
                    c.line(x + i * side, yy, x + (i + 3) * side, yy - 2, color);
            }
        }
    }
}
void signal(Canvas &c, int x, int y, bool stop) {
    c.rect(x - 2, y - 73, 5, 73, Black);
    c.v(x - 2, y - 70, 67, 0x53616a);
    for (int j = 0; j < 4; j++)
        c.rect(x - 2, y - 20 - 7 * j, 4, 3, 0xad8351);
    c.rect(x - 6, y - 5, 13, 5, Black);
    c.rect(x - 7, y - 88, 15, 31, Black);
    c.oval(x, y - 88, 7, 6, Black);
    c.box(x - 6, y - 87, 13, 29, 0x4c4850);
    for (int a = 0; a < 2; a++) {
        int h = y - 81 + 14 * a;
        c.oval(x, h, 5, 5, 0x232438);
        if (a != int(stop)) {
            Ink b = stop ? 0xff3617 : 0x51ffbb;
            c.oval(x, h, 3, 3, b);
            c.glow(x, h, 39, b, 100);
            c.light(x, h, b);
        }
    }
}
struct Sky {
    Ink night, air, horizon, rim, light;
};
constexpr Sky skies[] = {
    {0x090f21, 0x314463, 0xf98f67, 0x18233a, 0xffdfaa}, {0x070e1c, 0x23415e, 0x79c4bc, 0x152539, 0xb7ffda},
    {0x1a101a, 0x633141, 0xff7746, 0x301927, 0xffb44e}, {0x1c0f24, 0x723348, 0xeb7970, 0x34172a, 0xffada0},
    {0x0a1636, 0x38577c, 0x9ad4fa, 0x192741, 0xe2ffff}, {0x110e25, 0x423566, 0xc38aa6, 0x241833, 0xffcfad},
    {0x090f21, 0x314463, 0xf98f67, 0x18233a, 0xffdfaa}, {0x0d1428, 0x555979, 0xf9c482, 0x272438, 0xffe0a1},
    {0x061425, 0x174152, 0x87c7bd, 0x101a33, 0x95ffed}, {0x0b1421, 0x3b5157, 0xd1b97d, 0x1e2932, 0xffd689},
    {0x0c0e23, 0x3a275d, 0x75b6c7, 0x181935, 0xe596a0}, {0x1e1728, 0x713d49, 0xea9555, 0x432639, 0xffda81},
    {0x100e25, 0x352865, 0xa64a73, 0x201636, 0xffaf9d}, {0x071326, 0x203956, 0xcc8271, 0x1b1e38, 0xf2bd7c},
    {0x080f19, 0x273a43, 0x779686, 0x1a2035, 0xa8ffcc}, {0x14395e, 0xc27867, 0xffdb8b, 0x302a38, 0xffebbf}};
static_assert(std::size(skies) == StationCount + 1);
static float noise(int x, int k, int seed) {
    int a = (x + 100000) / k;
    float p = (x + 100000) % k / float(k);
    return ((mix(a + seed) & 255) * (1 - p) + (mix(a + 1 + seed) & 255) * p) / 255.f;
}
void landscape(Canvas &c, float t, float scroll, int biome, bool title) {
    auto s = skies[biome];
    int sun = title ? 452 : 413, sy = title ? 105 : 104, R = title ? 54 : 34;
    Dice d{83711};
    c.grad(0, 0, W, 107, s.night, s.air);
    c.grad(0, 107, W, 92, s.air, s.horizon);
    c.grad(0, 199, W, 161, s.horizon, s.night);
    for (int i = 0; i < 550; i++) {
        int x = d.range(0, 639), y = d.range(0, 138);
        c.dot(x, y, 0xd5fbff, d.range(30, 202));
        if (i % 79 == 0)
            c.glow(x, y, 5, 0x95caff, 80);
    }
    c.glow(sun, sy, 240, s.horizon, 95, 171);
    c.glow(sun, sy, 115, s.light, 134);
    for (int i = 0; i < 1200; i++) {
        float a = i * Tau / 1200.f;
        float f = R + d.range(0, 4) + sq(sin(a * 8 + t * .3f)) * d.range(0, 6);
        c.line(sun + ir(cos(a) * R), sy + ir(sin(a) * R), sun + ir(cos(a) * f), sy + ir(sin(a) * f), s.light,
               d.range(7, 60));
    }
    c.oval(sun, sy, R + 1, R + 1, s.light);
    c.oval(sun - 1, sy - 1, R, R, biome == StationCount ? 0xfffbe1 : s.night);
    if (biome == StationCount)
        c.glow(sun, sy, 196, 0xffa862, 127);
    c.glow(sun, sy + R, 72, s.horizon, 125, 50);
    c.light(sun + R * 4 / 5, sy + R * 3 / 5, s.light);
    for (int i = 0; i < 135; i++) {
        int x = (d.range(0, 869) + 870 - int(t * (1 + i % 4) + scroll * .05f) % 870) % 870 - 110;
        int y = d.range(25, 182), w = d.range(11, 109);
        Ink shade = tint(s.air, s.night, (180 - y) * 2 / 3);
        int a = d.range(12, 67);
        for (int j = 0; j < 6; j++)
            c.wash(x + d.range(-18, 17), y + d.range(-3, 2), d.range(w / 2, w), d.range(1, 3), shade, a);
        if (y > 75)
            c.wash(x, y + 4, w, 1, s.light, a);
    }
    for (int k = 0; k < 3; k++) {
        int base = 186 + k * 21, off = int(scroll * (.07f + k * .09f)) % 16384;
        Ink col = tint(s.rim, s.horizon, 98 - 37 * k);
        for (int x = 0; x < W; x++) {
            int u = x + off + 751 * k;
            float n = noise(u, 80, 63) * 48 + noise(u, 23, 34) * 17 + noise(u, 5, 19) * 6 + noise(u, 1, 8) * 3;
            int y = base - ir(n) + ir(std::max(0, 100 - abs(x - sun)) * .24f);
            c.v(x, y, 248 - y, col);
            if (k == 0)
                c.v(x, y, 1 + int(noise(u, 9, 68) * 5), tint(col, s.horizon, 50));
        }
        if (k == 1 && biome != 3) {
            for (int i = 0; i < 54; i++) {
                int x = (d.range(0, 799) + 800 - off % 800) % 800 - 80;
                int w = d.range(5, 26), y = 184 - d.range(3, 39);
                if (abs(x - sun) < 78)
                    y += 31;
                c.rect(x, y, w, 209 - y, col);
                c.rect(x + 3, y - 3, w / 2, 4, col);
                c.v(x + 4, y - d.range(3, 17), 20, col);
                if (i % 6 == 0) {
                    c.rect(x, y - 34, 5, 37, col);
                    c.h(x - 1, y - 34, 7, col);
                    c.dot(x + 2, y - 36, Blood);
                }
                for (int j = 0; j < 10; j++)
                    c.h(x + d.range(0, w - 2), y + d.range(1, 24), 2, s.horizon);
            }
        }
        if (k == 2) {
            for (int i = -1; i < 99; i++) {
                int x = i * 7 - off % 7;
                int h = 20 + mix(i + off / 7 + 113 * k) % 29 + (biome == 3 ? int(mix(i + off / 7) % 66) : 0);
                tree(c, x, 220, h, col, i + off / 7);
            }
        }
        c.glow(sun, 199 + 12 * k, 450, s.horizon, 42, 28);
    }
    for (int y = 216; y < H; y++) {
        int delta = ir(2 * sin(y * .6f + t * 2)) + d.range(-2, 3);
        for (int x = 0; x < W; x++)
            c.dot(x, y, tint(c.at(x + delta, 430 - y), s.night, 97 + (y - 216)));
        c.wash(sun + d.range(-38, 11), y, d.range(5, 53), 1, s.horizon, d.range(5, 83));
        for (int j = 0; j < 7; j++)
            c.wash(d.range(0, W), y, d.range(6, 46), 1, s.air, 91);
    }
}
void weather(Canvas &c, float t, int count, float speed, int biome) {
    Dice d{121};
    for (int i = 0; i < count; i++) {
        int f = d.range(15, 77);
        int x = (d.range(0, 660) + 660 - int(t * (speed + f * .5f)) % 660) % 660 - 10;
        int y = (d.range(0, 380) + int(t * f * (biome == 2 ? -1 : 1)) % 380 + 380) % 380 - 10;
        Ink a = (biome == 2 || biome == 3) ? 0xff6b3b : 0xc8e4ef;
        c.line(x, y, x - ir(speed * .03f), y + (biome == 1 ? 6 : 0), a, f * 2);
        if (i % 21 == 0)
            c.glow(x, y, 3, a, 76);
    }
}
static void viaduct(Canvas &c, int y, float t) {
    for (int i = 0; i < 10; i++) {
        int x = i * 71;
        c.rect(x, y, 7, 100, Black);
        c.rect(x - 5, y, 17, 28, Black);
        c.rect(x - 4, y + 29, 15, 4, Black);
        c.v(x + 1, y + 33, 49, 0x1a2331);
        for (int j = 0; j < 3; j++) {
            c.line(x, y + 8 + j, x + 71, y + 50 + j, Black);
            c.line(x, y + 50 + j, x + 71, y + 8 + j, Black);
        }
        c.h(x, y + 47, 71, Black);
    }
    c.rect(0, y, W, 10, Black);
    c.h(0, y, W, 0xb5724e);
    c.h(0, y + 3, W, 0x353749);
    int engine = 491 + ir(10 * sin(t * .22f));
    Dice d{288};
    for (int i = 0; i < 104; i++) {
        float z = fmodf(i * 1.97f + t * 15, 109);
        c.oval(engine - 32 - int(z * 1.7f), y - 30 - ir(3 * sqrt(z)) + d.range(-6, 1), 6 + int(z * .17f),
               4 + int(z * .07f), 0x10192c, 128 - int(z));
    }
    for (int i = 0; i < 7; i++) {
        int x = engine - i * 86;
        c.rect(x - 85, y - 13, 88, 6, Black);
        c.rect(x - 81, y - 24, 80, 19, Black);
        c.h(x - 80, y - 25, 78, 0x50505c);
        c.h(x - 81, y - 9, 79, 0x703433);
        if (i) {
            for (int j = 0; j < 9; j++) {
                int u = x - 76 + j * 8;
                c.rect(u, y - 20, 6, 7, d.range(0, 6) == 0 ? 0x573336 : 0xffba69);
                c.v(u + 3, y - 20, 7, 0x472c3b);
                c.glow(u + 3, y - 16, 13, 0xff882e, 51);
            }
        } else {
            c.rect(x - 39, y - 30, 26, 11, Black);
            c.rect(x - 35, y - 28, 17, 6, Gold);
            c.v(x - 28, y - 28, 6, Black);
            c.rect(x - 67, y - 28, 9, 5, Black);
            c.rect(x - 25, y - 33, 4, 4, Black);
            c.h(x - 80, y - 13, 79, Amber);
            for (int j = 0; j < 11; j++)
                c.v(x - 74 + j * 3, y - 21, 7, 0x323140);
            for (int j = 0; j < 146; j++)
                c.wash(x + j, y - 18 - j / 14, 1, 3 + j / 4, Gold, 135 - j * 9 / 10);
            c.light(x, y - 17, Gold, 410);
            c.glow(x, y - 17, 58, Amber, 96);
        }
        for (int j : {-71, -61, -23, -13}) {
            c.oval(x + j, y - 4, 5, 4, Black);
            c.ring(x + j, y - 4, 3, 3, 0x302637);
        }
    }
    for (int x = 10; x < W; x += 146) {
        c.rect(x, y - 66, 3, 66, Black);
        c.rect(x - 6, y - 63, 16, 2, Black);
        c.h(x - 4, y - 56, 12, Black);
        c.curve(x, y - 62, x + 74, y - 37, x + 146, y - 62, Black);
        c.curve(x, y - 56, x + 74, y - 28, x + 146, y - 56, Black);
    }
}
void cover(Canvas &c, float t, bool en, bool lettering) {
    landscape(c, t, 0, 0, true);
    viaduct(c, 244, t);
    for (int j = 0; j < 24; j++) {
        tree(c, 10 + j * 10, 380, 120 + mix(j) % 200, 0x070e1a, j);
        tree(c, 641 - j * 6, 380, int((24 - j) * (7 + mix(j) % 7)), Black, j);
    }
    signal(c, 565, 253, true);
    for (int x = 1; x < 640; x += 2) {
        int y = 328 + ir(37 * sin(x * .008f)) - int(mix(x) % 8);
        c.v(x, y, 69, Black);
        c.v(x + 1, y + 1, 68, Black);
    }
    for (int x = 0; x < 340; x++)
        c.wash(x, 0, 1, H, 0x050a16, clampi(246 - x * x / 397, 0, 249));
    weather(c, t, 195, 8, 0);
    if (!lettering)
        return;
    c.micro(49, 42, "EASTBOUND    /    07", Gold, Align::Left, 2);
    for (int i = 0; i < 172; i++)
        c.dot(49 + i, 55, Gold, 120 - i * 2 / 3);
    if (en) {
        c.text(46, 62, L"NOCTURNE", Pearl, 35);
        c.text(48, 102, L"RAIL", Gold, 27, Align::Left, 8);
    } else {
        c.text(43, 60, L"无灯线", Pearl, 57, Align::Left, 4);
        c.micro(51, 126, "NOCTURNE RAIL", Gold, Align::Left, 2);
    }
    c.micro(49, 330, "V0.1.6", Dim);
}
} // namespace rail
