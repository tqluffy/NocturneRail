#include "lighting.hpp"
namespace rail {
namespace {
constexpr Ink night = 0x120f20, bronze = 0x915341, iron = 0x352330, cream = 0xffdfa2;
void beam(Canvas &c, int x, int y, int width, Ink lip) {
    c.rect(x, y, width, 10, night);
    c.h(x, y, width, lip);
    c.h(x, y + 2, width, 0x674249);
    for (int k = 3; k < width - 6; k += 10) {
        c.line(x + k, y + 8, x + k + 6, y + 3, 0x493346);
        c.dot(x + k, y + 3, lip);
    }
}
void bulbs(Canvas &c, int x, int y, int x2, int y2, int sag, float t) {
    int n = (x2 - x) / 14;
    int a = x, b = y;
    for (int j = 1; j <= n; j++) {
        float p = float(j) / n;
        int u = x + ir(p * (x2 - x)), v = y + ir(p * (y2 - y) + sag * 4 * p * (1 - p));
        c.line(a, b, u, v, 0x1c172c);
        Ink col = j % 3 == 0 ? 0xef6172 : j % 3 == 1 ? 0xffbd5f : 0x6be2cc;
        c.v(u, v, 4, Black);
        if ((j + int(t * 3)) % 7) {
            c.oval(u, v + 4, 1, 2, col);
            c.glow(u, v + 4, 10, col, 94);
        }
        a = u;
        b = v;
    }
}
void dunes(Canvas &c, int cam, float t) {
    Dice d{144};
    for (int layer = 0; layer < 3; layer++) {
        int prev = 0;
        for (int x = 0; x < W; x++) {
            float u = float(x + cam * (layer + 1) / 7);
            int y = ir(151 + 38 * layer + 16 * sin(u * .022f + layer * 3) + 12 * cos(u * .01f + layer));
            Ink a = layer == 0 ? 0xba6050 : layer == 1 ? 0x894243 : 0x462535;
            c.v(x, y, H - y, a);
            if (y >= prev)
                c.v(x, y, 1 + (layer == 1), tint(a, Gold, 76));
            for (int k = 0; k < 4; k++)
                c.dot(x, y + d.range(2, 42), 0xee8752, d.range(10, 55));
            prev = y;
        }
        if (!layer) {
            for (int i = 0; i < 11; i++) {
                int u = i * 76 - cam / 6, v = 187 - ir(21 * cos(i * 1.44f));
                c.rect(u, v - 48, 4, 66, 0x71323c);
                c.h(u - 6, v - 44, 15, 0x71323c);
                c.curve(u, v - 44, u + 34, v + 5, u + 76, 143 - ir(21 * cos((i + 1) * 1.44f)), 0x68333c);
            }
        }
    }
    for (int i = 0; i < 250; i++) {
        int x = 700 - (int(t * (16 + i % 17)) + d.range(0, 799)) % 800;
        c.wash(x, d.range(119, 274), d.range(3, 48), 1, Gold, d.range(4, 21));
    }
}
void windmill(Canvas &c, int x, int y, int r, float t) {
    for (int k = 0; k < 3; k++) {
        float a = t * .66f + k * Tau / 3;
        int dx = ir(r * cos(a)), dy = ir(r * sin(a));
        c.poly({{x, y},
                {x + dx / 3 - dy / 12, y + dy / 3 + dx / 12},
                {x + dx, y + dy},
                {x + dx / 3 + dy / 17, y + dy / 3 - dx / 17}},
               0x402031);
    }
    c.oval(x, y, 5, 5, night);
    c.light(x, y, Amber, 131);
    for (int j = -2; j <= 2; j++)
        c.line(x + j, y, x + 3 * j, 244, 0x462335);
}
void tower(Canvas &c, int x, int y, float t, bool open) {
    for (int side : {-1, 1}) {
        c.rect(x + side * 39, y + 42, 8, Ground - y - 42, night);
        c.v(x + side * 39 + 1, y + 42, Ground - y - 42, bronze);
        for (int j = y + 52; j < Ground - 26; j += 41)
            c.line(x + side * 39, j, x - side * 38, j + 38, iron);
    }
    c.rect(x - 51, y, 104, 61, night);
    c.rect(x - 46, y, 92, 52, 0x70433d);
    for (int j = -40; j <= 32; j += 8) {
        c.v(x + j, y, 53, 0x3b2630);
        c.v(x + j + 1, y, 53, 0xb5724a);
    }
    c.poly({{x - 63, y + 1}, {x, y - 34}, {x + 63, y + 1}}, iron);
    c.line(x, y - 34, x + 62, y, Gold);
    c.line(x - 61, y, x, y - 34, 0xae6260);
    for (int j = 0; j < 4; j++)
        beam(c, x - 51, y + j * 15, 104, 0xa76849);
    c.v(x, y - 56, 24, night);
    c.light(x, y - 55, Blood, 161);
    c.curve(x + 24, y + 52, x + 89, y + 46, x + 84, 226, Black, 255, 10);
    c.curve(x + 25, y + 53, x + 92, y + 45, x + 87, 226, 0x946047, 254, 3);
    c.rect(x - 19, y + 5, 37, 43, night);
    c.micro(x, y + 20, "07", cream, Align::Center, 1, 2);
    if (open) {
        for (int j = 0; j < 4; j++) {
            int a = int(t * 71 + j * 13) % 43;
            c.v(x + 88 + j, 226 + a, 5, Ice);
        }
        c.glow(x + 89, 264, 29, Teal, 111);
    }
}
void pump(Canvas &c, int x, int y, bool live, float t) {
    c.rect(x - 7, y - 34, 14, 34, Black);
    c.ring(x, y - 29, 14, 14, live ? Teal : Amber);
    for (int j = 0; j < 6; j++) {
        float a = j * Pi / 3 + (live ? t : 0);
        c.line(x, y - 29, x + ir(14 * cos(a)), y - 29 + ir(14 * sin(a)), live ? Teal : Gold);
    }
    c.light(x, y - 29, live ? Ice : Gold, 211);
    if (!live)
        c.micro(x - 2, y - 56, "!", Gold, Align::Center, 1, 2);
}
void spire(Canvas &c, const Game &g, int cam, float t) {
    const auto &r = g.r;
    dunes(c, cam, t);
    for (int j = 0; j < 4; j++)
        windmill(c, 108 + j * 274 - cam / 2, 109 + j % 2 * 37, 42 - j * 2, t + j);
    tower(c, 561 - cam, 101, t, r.valves == 3);
    c.curve(37 - cam, 102, 300 - cam, 239, 562 - cam, 92, Black, 255, 2);
    c.curve(563 - cam, 83, 701 - cam, 174, 980 - cam, 77, Black);
    for (int i : {118, 325, 542, 771, 955}) {
        int x = i - cam;
        c.rect(x - 43, 227, 85, 47, 0x101627);
        for (int k = 0; k < 9; k++) {
            c.rect(x - 39 + k * 9, 229, 8, 42, k % 2 ? 0x294354 : 0x284655);
            c.v(x - 38 + k * 9, 229, 41, 0x487284);
        }
        c.h(x - 43, 227, 85, Ice);
        for (int j : {0, 8, 16}) {
            c.line(x - 31 + j, 242, x - 36 + j, 248, Dim);
            c.line(x - 36 + j, 248, x - 31 + j, 254, Dim);
        }
        c.light(x + 34, 233, Ice, 111);
    }
    for (auto p : g.platforms()) {
        beam(c, p.x - cam, p.y, p.w, Gold);
        for (int u : {p.x + 4 - cam, p.x + p.w - 9 - cam}) {
            c.rect(u, p.y + 10, 5, Ground - p.y - 10, night);
            c.v(u, p.y + 12, Ground - p.y - 12, bronze);
        }
    }
    pump(c, 315 - cam, Ground, r.valves & 1, t);
    pump(c, 595 - cam, 172, r.valves & 2, t);
    int m = 690 - cam;
    c.rect(m - 8, 201, 16, 73, Black);
    c.v(m, 157, 52, Dim);
    for (int j = 0; j < 3; j++)
        c.h(m - 14 + j * 3, 160 + j * 8, 29 - j * 6, Dim);
    c.light(m, 157, r.linked ? Ice : Blood);
    int x = 851 - cam;
    c.poly({{x - 37, 265}, {x - 3, 211}, {x + 39, 265}}, 0x593540);
    c.poly({{x - 37, 265}, {x - 3, 211}, {x, 265}}, 0xa96342);
    c.rect(x - 8, 237, 19, 36, Black);
    if (!r.rescued) {
        c.light(x, 252, Gold);
        c.micro(x, 196, "SOS", cream, Align::Center, 2);
    }
    if (g.available(Guide)) {
        int a = g.page == Page::Recruit ? 532 : 768 - cam;
        actor(c, a, Ground, -1, 0, Guide, 0, t);
        c.micro(a, 220, "...", Gold, Align::Center, 1, 2);
    }
    if (!r.cleared && r.valves == 3)
        fixture(c, 956 - cam, Ground, 2, t);
}
void pavilion(Canvas &c, int x, int y, int w, int h, Ink ink) {
    c.rect(x - w, y, 2 * w, h, 0x171023);
    for (int i = -w + 5; i < w - 4; i += 13) {
        c.rect(x + i, y + 8, 9, h - 18, 0x402437);
        c.v(x + i + 4, y + 8, h - 17, 0x100e1f);
    }
    for (int j = -6; j < 6; j++) {
        int a = x + j * w / 6, b = x + (j + 1) * w / 6;
        c.poly({{x, y - h / 2}, {a, y}, {b, y}}, j % 2 ? ink : 0xd8a283);
        c.oval((a + b) / 2, y, (b - a) / 2, 4, j % 2 ? ink : 0xd8a283);
    }
    c.h(x - w, y, 2 * w, Gold);
    c.v(x, y - h / 2 - 16, 17, Black);
    c.poly({{x, y - h / 2 - 16}, {x + 20, y - h / 2 - 13}, {x, y - h / 2 - 8}}, ink);
}
void announcer(Canvas &c, int x, int y, const Game &g, float t) {
    int sway = ir(5 * sin(t * 2));
    y += sway;
    const auto &s = g.sand;
    c.glow(x, y, 97, s.lock ? Blood : 0x9b3157, 108);
    for (int k : {-1, 1}) {
        for (int i = 0; i < 3; i++) {
            int a = x + k * (37 + i * 12), b = y - 31 + i * 30 + ir(7 * sin(t * 4 + i));
            c.chain(x + k * 12, y + 14, a, b, 4, Black, 0xa85853);
            c.line(a, b, a + k * 16, b + 22, 0xf3a370);
            c.oval(a, b, 7, 6, 0x5c2435);
            c.ring(a, b, 6, 6, Gold);
            c.v(a, 0, b, 0x48233e);
            for (int l = 0; l < 3; l++)
                c.v(a + k * 16 + l * 2, b + 19, 7 + l, cream);
        }
    }
    c.poly({{x - 18, y + 27}, {x - 35, y + 95}, {x - 3, y + 73}, {x + 31, y + 101}, {x + 17, y + 20}},
           0x1c1121);
    for (int j = 0; j < 4; j++)
        c.h(x - 14, y + 40 + j * 8, 28 - j * 3, 0x99504b);
    for (int i = 0; i < 18; i++) {
        float a = i * Tau / 18 + .18f;
        int u = x + ir(57 * cos(a)), v = y + ir(53 * sin(a));
        c.poly({{x, y}, {u, v}, {x + ir(33 * cos(a + .39f)), y + ir(34 * sin(a + .39f))}},
               i % 2 ? 0xffae58 : 0xa03940);
        c.oval(u, v, 3, 3, Gold);
    }
    c.oval(x, y, 37, 37, Black);
    c.ring(x, y, 34, 34, Gold);
    c.oval(x, y, 31, 32, 0xe1b276);
    c.oval(x - 6, y, 24, 30, 0xffdda0);
    for (int j : {-1, 1}) {
        c.oval(x + j * 13, y - 5, 9, 11, 0x211326);
        c.oval(x + j * 13 - 2, y - 5, 2, s.stagger ? 1 : 7, s.lock ? Blood : Gold);
        c.oval(x + j * 23, y + 6, 4, 5, 0xb74541);
    }
    c.poly({{x - 19, y + 10}, {x + 20, y + 10}, {x + 8, y + 24}, {x - 10, y + 24}}, 0x341932);
    for (int j = -3; j <= 3; j++)
        c.rect(x + 4 * j - 1, y + 11, 3, 7 - abs(j), Bone);
    c.line(x - 1, y - 31, x + 6, y - 22, bronze);
    c.line(x + 6, y - 22, x + 3, y - 11, bronze);
    if (s.lock || s.lash) {
        int u = ir(s.target) - (805 - x), v = ir(s.level);
        c.ring(u, v, 20 + s.lock / 2, 20 + s.lock / 2, Blood);
        c.line(x - 14, y + 11, u, v, Blood, s.lash ? 240 : 108);
        if (s.lash)
            c.glow(u, v, 60, Amber, 190);
    }
}
void carnival(Canvas &c, const Game &g, int cam, float t) {
    auto &r = g.r;
    for (int j = 0; j < 8; j++)
        pavilion(c, j * 136 - cam / 2, 191 + j % 2 * 12, 58, 81, 0x663348);
    for (int j = 0; j < 5; j++)
        bulbs(c, j * 278 - cam, 68, j * 278 + 278 - cam, 81, 71, t);
    int x = 548 - cam, y = 170;
    for (int side : {-1, 1}) {
        for (int j = 0; j < 10; j++)
            c.line(x + j - 5, y, x + side * 65 + j - 5, Ground, night);
        c.line(x, y, x + side * 66, Ground, 0xb45950);
    }
    for (int j : {92, 99, 109, 116})
        c.ring(x, y, j, j * 88 / 116, j % 2 ? 0xff9563 : 0x752f4d);
    for (int k = 0; k < 8; k++) {
        int a = g.cabinX(k) - cam, b = g.cabinY(k);
        c.line(x, y, a, b - 12, 0xb46868);
        c.line(x + 1, y, a + 1, b - 12, night);
        c.line(a, b - 12, g.cabinX((k + 1) % 8) - cam, g.cabinY((k + 1) % 8) - 12, 0x954461);
    }
    for (int j = 0; j < 48; j++) {
        float a = Tau * j / 48.f;
        int u = x + ir(116 * cos(a)), v = y + ir(88 * sin(a));
        Ink col = j % 2 ? 0xff736e : Gold;
        c.oval(u, v, 1, 1, col);
        if ((j + int(4 * t)) % 4 == 0)
            c.glow(u, v, 9, col, 129);
    }
    c.oval(x, y, 28, 28, night);
    c.ring(x, y, 24, 24, Amber);
    c.ring(x, y, 19, 19, 0xaa4557);
    c.micro(x, y - 5, "IX", cream, Align::Center, 2, 2);
    for (int j = 0; j < 8; j++) {
        int u = g.cabinX(j) - cam, v = g.cabinY(j);
        Ink body = j == g.sand.car ? 0xb25138 : j % 2 ? 0x573154 : 0x2c425c;
        c.rect(u - 18, v - 28, 37, 31, night);
        c.rect(u - 16, v - 26, 33, 21, body);
        c.h(u - 19, v - 29, 39, Gold);
        c.rect(u - 19, v - 6, 39, 9, body);
        c.h(u - 18, v + 1, 37, 0xd37a57);
        c.v(u, v - 26, 21, Black);
        c.h(u - 14, v - 19, 29, 0x171125);
        c.v(u - 9, v - 24, 15, 0x926581);
        c.v(u + 9, v - 24, 15, 0x926581);
        c.line(u - 16, v - 29, u, v - 35, 0xd59c75);
        c.line(u + 16, v - 29, u, v - 35, 0xd59c75);
        c.oval(u, v - 35, 2, 2, Gold);
        for (int n : {-14, 13})
            c.h(u + n, v - 3, 2, 0xebb074);
        if (j == 0 && g.r.bands < 3) {
            c.oval(u + 3, v - 17, 4, 5, Black);
            c.rect(u - 2, v - 13, 10, 7, Black);
            c.light(u + 4, v - 17, Ice, 110);
        }

        c.light(u - 14, v - 22, j == g.sand.car ? Gold : 0x963a66, 115);
    }
    if (r.bands < 3) {
        int a = x + (r.bands - 1) * 116, b = r.bands == 1 ? 82 : y;
        Ink lock = r.bands == 1 && !g.sand.deflected ? Blood : Gold;
        c.ring(a, b, 18, 18, lock);
        c.ring(a, b, 16, 16, lock);
        c.glow(a, b, 39, lock, 165);
        c.line(a, b, 805 - cam, 142, Gold, 113);
        announcer(c, 805 - cam, 142, g, t);
    }
    pavilion(c, 766 - cam, 226, 41, 48, 0xa43544);
    c.rect(741 - cam, 234, 51, 24, 0x1a1122);
    c.box(741 - cam, 234, 51, 24, 0xb87041);
    c.micro(766 - cam, 240, "09", Gold, Align::Center, 1, 2);
    c.h(737 - cam, 258, 60, 0xad7555);
    if (!r.ticket)
        c.light(746 - cam, 231, Ice);
    if (r.bands == 3 && r.linked && !r.ticket) {
        int u = 765 - cam;
        c.v(u - 18, 65, 98, Dim);
        c.v(u + 18, 65, 98, Dim);
        c.box(u - 22, 162, 45, 34, Ice);
        c.wash(u - 21, 163, 43, 32, Teal, 92);
        c.micro(u, 173, "IX", Pearl, Align::Center, 1, 2);
        c.glow(u, 183, 52, Ice, 64);
    }
    for (auto b : g.platforms())
        if (b.w > 0)
            beam(c, b.x - cam, b.y, b.w, 0xec875e);
    if (r.bands == 3 && g.available(Rigger) && r.ticket) {
        int u = g.page == Page::Recruit ? 521 : 861 - cam;
        actor(c, u, Ground, -1, 0, Rigger, 0, t);
        c.micro(u, 223, "...", Gold, Align::Center, 1, 2);
    }
    if (r.bands == 3 && !r.cleared)
        fixture(c, 967 - cam, Ground, 2, t);
    c.rect(319 - cam, 232, 19, 42, night);
    c.v(328 - cam, 208, 33, Dim);
    c.light(328 - cam, 208, Ice);
}
} // namespace
void desertScene(Canvas &c, const Game &g, int cam, float t) {
    if (g.r.station == Salt)
        spire(c, g, cam, t);
    else
        carnival(c, g, cam, t);
    signal(c, 66 - cam, Ground, false);
    if (!g.r.looted)
        fixture(c, g.cacheX() - cam, Ground, 0, t);
    if (!g.r.read)
        fixture(c, g.noteX() - cam, g.height(g.noteX()), 1, t);
    track(c, cam, Ground);
    if (g.r.station == Salt) {
        c.grad(0, 310, W, 50, 0x2f1b2a, 0x0a0d1b);
        Dice gravel{2027};
        for (int x = 0; x < W; x++) {
            int u = x + cam * 2,
                level = ir(314 + 5 * sin(.044f * u) + 3 * cos(u * .011f)) + gravel.range(-1, 1);
            c.v(x, level, H - level, 0x180f20);
            if (x % 3)
                c.dot(x, level, 0x653039);
        }
        for (int i = 0; i < 260; i++)
            c.h(gravel.range(0, W), gravel.range(316, H - 1), gravel.range(1, 11), 0x2c1927);
    }
    if (g.r.station == Fair) {
        for (int y = 312; y < H; y++) {
            int u = ir(4 * sin(t * 2.5f + y * .3f));
            for (int x = 0; x < W; x++)
                c.dot(x, y, tint(0x120f23, c.at(x + u, 582 - y), 111 - y + 312));
        }
    }
}
void desertFront(Canvas &c, const Game &g, int cam, float t) {
    auto &d = g.sand;
    if (g.dusty()) {
        c.wash(0, 0, W, H, 0xc86d39, 67);
        Dice a{754};
        for (int j = 0; j < g.cfg.snow * 190; j++) {
            int u = 712 - (a.range(0, 805) + int(t * (170 + j % 293))) % 803;
            c.wash(u, a.range(32, 310), a.range(2, 44), 1, Gold, a.range(20, 81));
        }
    }
    if (d.car >= 0) {
        int u = g.cabinX(d.car) - cam, v = g.cabinY(d.car);
        c.rect(u - 18, v - 7, 37, 10, 0x9f4136);
        c.h(u - 18, v - 8, 37, Gold);
    }
    if (d.blink)
        c.glow(ir(g.r.p.x) - cam, ir(g.r.p.y) - 15, 66, Gold, d.blink * 3);
}
void desertEnding(Canvas &c, const Game &g, float t) {
    landscape(c, t, 0, Salt, true);
    dunes(c, 0, t);
    for (int k = 0; k < 4; k++) {
        int x = k * 154 + 80;
        tower(c, x, 167, t, true);
        c.light(x, 112, Gold, 370);
        c.glow(x, 112, 77, Gold, 111);
    }
    bulbs(c, 292, 127, 620, 87, 64, t);
    track(c, 0, 274);
    if (g.page == Page::Epilogue)
        actor(c, 480, 274, -1, 0, g.reportId, 0, t);
    else
        for (int i = 0; i < 3; i++)
            actor(c, 424 + i * 56, 274, -1, 0, i == 1 ? 0 : i == 0 ? Guide : Rigger, 0, t);
}
} // namespace rail
