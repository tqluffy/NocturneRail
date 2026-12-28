#include "art.hpp"
#include "lighting.hpp"
namespace rail {
namespace {
void truss(Canvas &c, int x, int y, int w, int h, Ink ink) {
    c.rect(x, y, w, 4, ink);
    c.rect(x, y + h, w, 5, ink);
    for (int i = 0; i < w; i += 24) {
        c.line(x + i, y + 2, x + i + 12, y + h, ink);
        c.line(x + i + 12, y + h, x + i + 24, y + 2, ink);
        c.v(x + i, y, h, ink);
        c.h(x + i, y + h, 3, 0x685455);
    }
}
void gantry(Canvas &c, const Game &g, int cam, float t) {
    Dice d{12340};
    for (int j = 0; j < 3; j++) {
        int a = 123 + 308 * j - cam / 2;
        c.rect(a, 90, 11, 185, 0x292537);
        c.line(a, 90, a - 112, 155, 0x212333);
        c.line(a, 90, a + 189, 155, 0x24283a);
        truss(c, a - 121, 144, 312, 13, 0x242537);
        c.v(a - 74, 158, 72, 0x282638);
        c.light(a + 4, 89, 0xf84c2c, 135);
    }
    for (int k = 0; k < 13; k++) {
        int x = k * 97 - cam * 2 / 3;
        c.rect(x - 3, 203, 91, 49, 0x1f1e32);
        c.h(x - 3, 203, 91, 0xb18a74);
        for (int j = 0; j < 6; j++)
            c.rect(x + 2 + j * 14, 213, 9, 16, d.range(0, 4) ? 0x393449 : 0xffb75b);
        c.h(x - 2, 234, 88, 0x743837);
    }
    for (int x : {312 - cam, 589 - cam, 972 - cam}) {
        for (int j = 0; j < 8; j++) {
            c.line(x + j, 74, x - 31 + j, 275, Black);
            c.line(x + j, 74, x + 33 + j, 275, Black);
        }
        for (int j = 0; j < 10; j++) {
            c.h(x - j * 3, 93 + j * 18, 8 + j * 6, 0x563948);
            c.line(x - j * 3, 93 + j * 18, x + 11 + j * 3, 111 + j * 18, 0x1e1726);
        }
        c.light(x + 3, 71, Blood, 166);
    }
    truss(c, 60 - cam, 67, 984, 19, 0x181928);
    c.h(60 - cam, 66, 984, 0xd88c56);
    for (int i = 0; i < 48; i++)
        c.h(64 + i * 20 - cam, 88, 9, i % 2 ? 0x8b4532 : Gold);
    int hook = g.page == Page::Crane ? 427 + std::min(g.choice, 2) * 77 : 388 - cam + ir(28 * sin(t * .63f));
    c.rect(hook - 22, 85, 44, 14, Black);
    c.h(hook - 20, 87, 41, Amber);
    c.v(hook - 5, 98, 34, 0x3c2630);
    c.v(hook + 6, 98, 34, Black);
    c.oval(hook, 128, 8, 7, Black);
    c.ring(hook, 128, 6, 6, Gold);
    c.curve(hook, 132, hook - 7, 148, hook + 6, 140, Gold, 255, 2);
    c.light(hook - 15, 94, Gold, 140);
    c.glow(hook, 146, 84, Gold, 53);
    for (auto b : g.platforms()) {
        int x = b.x - cam;
        truss(c, x, b.y, b.w, 9, Black);
        c.h(x, b.y, b.w, Gold);
        for (int u : {x + 6, x + b.w - 9}) {
            c.v(u, b.y + 12, Ground - b.y - 12, Black);
            c.v(u + 2, b.y + 12, Ground - b.y - 12, 0x3d3541);
        }
    }
    if (!g.r.read)
        fixture(c, g.noteX() - cam, g.height(g.noteX()), 1, t);
    if (!g.r.dispatched)
        fixture(c, 456 - cam, 174, 2, t);
    int h = g.r.dispatched ? 115 : 270;
    for (int j = 0; j < 5; j++)
        c.rect(549 + j * 5 - cam, 92, 3, h - 92, 0x141523);
    c.rect(545 - cam, h - 11, 31, 12, Black);
    c.light(560 - cam, h - 6, g.r.dispatched ? Ice : Blood);
    for (int k = 0; k < 2; k++) {
        int x = 714 + k * 39 - cam;
        c.rect(x, 244, 37, 28, Black);
        c.rect(x + 2, 246, 32, 23, 0x385569);
        c.line(x + 2, 246, x + 33, 268, 0x8a8672);
        c.line(x + 2, 268, x + 33, 246, Dim);
    }
    if (!g.r.contract)
        fixture(c, 688 - cam, Ground, 0, t);
    signal(c, 939 - cam, Ground, !g.r.cleared);
    if (!g.r.cleared)
        fixture(c, 901 - cam, Ground, 2, t);
    if (g.page == Page::Crane) {
        for (int j = 0; j < 3; j++) {
            int x = 397 + j * 77, v = g.r.crane / (j == 0 ? 100 : j == 1 ? 10 : 1) % 10;
            Ink tones[] = {0x171c2c, 0x408d91, 0xb27b4e, 0x954c53};
            c.h(x - 7, 252, 77, Bone);
            if (v) {
                c.rect(x - 1, 201, 61, 45, Black);
                c.rect(x + 2, 204, 55, 37, tones[v]);
                for (int n : {5, 51})
                    c.rect(x + n, 203, 4, 39, 0x302b39);
                for (int n : {12, 44})
                    c.oval(x + n, 246, 6, 5, 0x191723);
                c.text(x + 29, 211, to_wstring(v).c_str(), Pearl, 21, Align::Center);
            }
            if (g.choice == j) {
                c.h(x, 198, 58, Gold);
                c.glow(x + 29, 203, 57, Amber, 67);
                c.line(x + 24, 188, x + 29, 193, Gold);
                c.line(x + 29, 193, x + 34, 188, Gold);
            }
            if (v == 1) {
                c.h(x + 15, 217, 6, Pearl);
                c.v(x + 18, 214, 7, Pearl);
            }
            if (v == 2) {
                c.line(x + 10, 214, x + 17, 221, Pearl);
                c.line(x + 17, 221, x + 23, 214, Pearl);
            }
            if (v == 3) {
                for (int k = 0; k < 4; k++)
                    c.h(x + 34 + k * 4, 234, 2, Gold);
            }
            if (v) {
                c.h(x, 202, 60, 0x92908a);
                c.h(x, 240, 60, 0x2b1923);
                for (int k = 0; k < 8; k++)
                    c.dot(x + 3 + k * 7, 207, 0xada18d);
            }
        }
        if (g.r.magnet) {
            c.rect(hook - 15, 131, 31, 25, Black);
            c.h(hook - 13, 133, 26, Gold);
            c.text(hook, 135, to_wstring(g.r.magnet).c_str(), Gold, 16, Align::Center);
        }
    }
}
void moth(Canvas &c, int x, int y, float t, int phase, bool fallen) {
    int flutter = fallen ? 3 : ir(16 * sin(t * 8));
    Ink seam = phase == 2 ? 0xe95841 : 0xe4b36d;
    for (int dir : {-1, 1}) {
        auto X = [&](int u) { return x + u * dir; };
        int wing = fallen ? 42 : 92;
        int tip = y - (fallen ? 18 : 55) + flutter;
        // Enamel lamellae fan out around two glass eyes.
        if (phase < 2 || (phase == 2 && dir > 0)) {
            c.poly({{x, y},
                    {X(27), y - 37},
                    {X(wing), tip},
                    {X(wing - 4), tip + 22},
                    {X(wing - 18), y + 6},
                    {X(38), y + 23}},
                   0x090f20);
            for (int k = 0; k < 6; k++) {
                int u = wing - 5 - k * 6, v = tip + 6 + k * 9;
                c.poly({{X(15), y - 5}, {X(u), v - 4}, {X(u - 5), v + 3}, {X(27), y + 9}},
                       k % 2 ? 0x263649 : 0x435163);
                c.line(X(17), y - 6, X(u), v - 4, k % 2 ? 0x977253 : 0xc99a62);
            }
            int ex = X(fallen ? 29 : 54), ey = tip + 26;
            c.oval(ex, ey, 16, 13, Black);
            c.ring(ex, ey, 14, 11, 0xc18150);
            c.oval(ex, ey, 9, 8, 0x5f2930);
            c.oval(ex, ey, 3, 7, seam);
            c.light(ex, ey, seam, 187);
        }
        if (phase == 0 || dir < 0) {
            c.poly({{X(6), y + 1}, {X(52), y + 16}, {X(76), y + 48 + flutter / 2}, {X(17), y + 31}}, 0x0b1321);
            for (int k = 0; k < 6; k++)
                c.line(X(12), y + 6, X(28 + k * 8), y + 31 + k * 3 + flutter / 2, 0x926955);
        }
        c.curve(X(4), y - 12, X(16), y - 49, X(45), y - 45 + flutter / 4, 0x120f1c, 255, 3);
        c.light(X(45), y - 45 + flutter / 4, seam, 119);
        for (int k = 0; k < 3; k++) {
            int u = 20 + k * 10, v = 26 + k * 6 + ir(5 * sin(t * 6 + k));
            c.line(X(8), y + 6, X(u), y + 19, Black);
            c.line(X(u), y + 19, X(u - 6), y + v, Black);
        }
    }
    c.oval(x, y, 17, 39, Black);
    for (int j = 0; j < 7; j++) {
        int a = 14 - abs(3 - j) * 2;
        c.oval(x, y - 12 + j * 7, a, 4, 0x553a37);
        c.h(x - a, y - 12 + j * 7, a * 2, seam);
    }
    c.oval(x, y - 12, 17, 15, 0x141120);
    c.ring(x, y - 12, 12, 12, seam);
    c.oval(x, y - 12, 7, 7, fallen ? Blood : 0xffd694);
    c.glow(x, y - 12, 45, fallen ? Blood : Gold, 148);
}
void bore(Canvas &c, const Game &g, int cam, float t) {
    const auto &r = g.r;
    c.grad(0, 0, W, H, 0x061321, 0x1d3743);
    Dice d{945};
    for (int n = 0; n < 7; n++) {
        int x = 50 + 172 * n - cam * 2 / 3;
        c.oval(x, 226, 78, 149, 0x294455);
        c.oval(x, 230, 71, 144, 0x0c1c2c);
        for (int k = 0; k < 30; k++) {
            int u = x + d.range(-56, 56), v = d.range(148, 268);
            c.h(u, v, d.range(3, 17), 0x1d3547);
        }
        c.glow(x, 217, 76, Teal, 64, 143);
        for (int j = 0; j < 6; j++)
            c.v(x - 56 + 21 * j, 147, 126, 0x122234);
        c.light(x, 114, Ice, 140);
        for (int j = 0; j < 136; j++)
            c.wash(x - 7 - j / 3, 115 + j, 14 + 2 * j / 3, 1, Ice, 27 - j / 6);
    }
    for (int n = 0; n < 8; n++) {
        int x = 11 + n * 146 - cam;
        c.curve(x, 38, x + 51, 130, x + 146, 41, Black, 255, 3);
        c.curve(x, 45, x + 84, 144, x + 146, 36, Black);
        c.chain(x + 13, 0, x + 13, 88, 3, Black, 0x615049);
        for (int j = 0; j < 9; j++)
            c.h(x + 3, 134 + j * 14, 34, 0x0c182a);
    }
    for (int n = 0; n < 490; n++) {
        int x = (d.range(0, 639) + int(t * 8)) % 640, y = d.range(70, 277);
        c.dot(x, y, Ice, d.range(22, 81));
    }
    if (r.wing < 3) {
        fixture(c, 254 - cam, Ground, 1, t);
        for (int rod : {372, 695}) {
            int x = rod - cam;
            bool lit = rod == (r.wing == 1 ? 695 : 372);
            c.oval(x, 272, 42, 6, Black);
            c.ring(x, 272, 41, 5, lit ? Gold : 0x415365);
            for (int j : {-40, 40}) {
                c.rect(x + j - 2, 226, 5, 45, Black);
                c.v(x + j, 226, 45, 0x978374);
                if (lit)
                    c.light(x + j, 226, Gold, 223);
            }
            if (lit)
                c.glow(x, 252, 59, Amber, 125);
        }
        if (r.wing && g.attackTime >= 46 && g.attackTime < 150) {
            c.wash(0, Ground - 26, W, 26, Blood, g.attackTime >= 123 ? 158 : 38);
            c.h(0, Ground - 26, W, Gold);
        }
        int x = g.stunned || g.lockTime ? g.targetX : 534 + ir(123 * sin(t * 1.9f));
        int y = g.stunned ? 239 : 124 + ir(8 * cos(t * 3));
        if (g.lockTime > 0) {
            int v = g.targetX - cam;
            c.wash(v - 48, 49, 96, 224, Blood, 56);
            c.v(v - 48, 49, 224, Blood);
            c.v(v + 48, 49, 224, Blood);
            y += ir(96 * sq(1 - std::min(1.f, g.lockTime / 37.f)));
        }
        moth(c, x - cam, y, t, r.wing, g.stunned > 0);
    }
    for (int i : {-1, 1}) {
        int x = 802 - cam + i * 17;
        c.rect(x - 15, 206, 30, 68, Black);
        c.box(x - 13, 208, 26, 66, 0x806041);
        c.h(x - 10, 226, 20, 0x354359);
        c.light(x, 212, r.missing ? Amber : Teal, 100);
    }
    if (r.contract > 0)
        fixture(c, 905 - cam, Ground, 0, t);
    if (r.wing == 3 && !r.cleared)
        fixture(c, 985 - cam, Ground, 2, t);
}
} // namespace
void northScene(Canvas &c, const Game &g, int cam, float t) {
    if (g.r.station == 7)
        gantry(c, g, cam, t);
    else
        bore(c, g, cam, t);
    track(c, cam, Ground);
    signal(c, 62 - cam, Ground, false);
    if (!g.r.looted)
        fixture(c, g.cacheX() - cam, Ground, 0, t);
}
} // namespace rail
