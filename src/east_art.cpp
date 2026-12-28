#include "art.hpp"
#include "lighting.hpp"
namespace rail {
namespace {
void girder(Canvas &c, int x, int y, int width, Ink rim) {
    c.rect(x, y, width, 11, 0x091120);
    c.h(x, y, width, rim);
    c.h(x, y + 2, width, 0x544453);
    for (int j = 2; j < width - 11; j += 13) {
        c.line(x + j, y + 3, x + j + 7, y + 9, 0x394157);
        c.h(x + j + 7, y + 8, 4, 0x838084);
    }
}
void pylons(Canvas &c, const Game &g, int cam, Ink edge) {
    for (auto b : g.platforms()) {
        int x = b.x - cam;
        for (int u : {x + 5, x + b.w - 9}) {
            c.rect(u, b.y + 8, 6, Ground - b.y - 8, 0x121b2b);
            c.v(u + 1, b.y + 9, Ground - b.y - 9, 0x544452);
            c.line(u + 2, b.y + 32, u + 2 + (u == x + 5 ? 22 : -22), b.y + 10, Black);
        }
        girder(c, x, b.y, b.w, edge);
    }
}
void dish(Canvas &c, int x, int y, float t, int size) {
    int u = x + ir(size * .35f * sin(t * .54f));
    c.rect(x - 5, y, 11, 46, Black);
    c.line(x - 22, y + 40, x, y, Black);
    c.line(x + 22, y + 40, x, y, Black);
    c.curve(x - size, y - size / 2, x, y + size, x + size, y - size, 0x111627, 255, 3);
    c.line(x - size, y - size / 2, x + size, y - size, 0x9c805c);
    for (int j = 0; j < 10; j++) {
        int a = x - size + j * size / 5, v = y - size / 2 - j * size / 20;
        c.line(a, v, x, y + size / 4, 0x1b2431);
    }
    c.line(x - size, y - size / 2, u, y - size * 4 / 3, Black);
    c.line(x + size, y - size, u, y - size * 4 / 3, Black);
    c.light(u, y - size * 4 / 3, Blood, 163);
}
void fort(Canvas &c, const Game &g, int cam, float t) {
    auto &r = g.r;
    Dice d{801};
    for (int i = 0; i < 3; ++i) {
        int x = i * 328 + 117 - cam / 2;
        c.rect(x - 60, 178, 116, 71, 0x17202a);
        c.poly({{x - 77, 177}, {x - 27, 147}, {x + 44, 147}, {x + 68, 177}}, 0x232931);
        for (int j = -4; j <= 4; j++) {
            c.rect(x + j * 11, 186, 8, 11, 0x343539);
            c.v(x + j * 11, 186, 10, 0x6f5846);
        }
        dish(c, x, 117, t, 47);
        c.h(x - 68, 176, 132, 0xb6a67e);
    }
    for (int i = 0; i < 29; i++) {
        int x = i * 45 - cam;
        c.rect(x, 208, 4, 66, 0x141b24);
        for (int k = 0; k < 3; k++) {
            int y = 214 + k * 9;
            c.h(x, y, 45, 0x1b1923);
            for (int j = 3; j < 42; j += 9)
                c.line(x + j, y - 3, x + j + 4, y + 3, Black);
        }
        for (int j = 0; j < 8; j++) {
            int u = x + d.range(-2, 41);
            c.line(u, 274, u + 6, 274 - d.range(4, 20), 0x252834);
        }
    }
    int tx = 645 - cam;
    for (int f : {-1, 1}) {
        for (int j = 0; j < 9; j++)
            c.line(tx + f * 18 + j, 79, tx + f * 53 + j, Ground, 0x101929);
        for (int j = 0; j < 5; j++)
            c.line(tx + f * (20 + j * 5), 107 + j * 33, tx - f * (25 + j * 5), 140 + j * 33, 0x151523);
    }
    c.rect(tx - 36, 57, 78, 45, Black);
    c.rect(tx - 31, 63, 69, 24, 0x7a5237);
    for (int u = -30; u <= 32; u += 12)
        c.rect(tx + u, 63, 9, 21, r.sentryOff ? 0x263139 : 0xf1a154);
    c.rect(tx - 44, 52, 93, 8, 0x24212d);
    c.h(tx - 44, 52, 92, Gold);
    c.v(tx + 12, 18, 36, Black);
    c.light(tx + 12, 18, Blood, 150);
    c.curve(tx + 10, 37, tx - 107, 140, tx - 300, 57, 0x212333);
    pylons(c, g, cam, 0xe1bd84);
    if (!r.armory)
        fixture(c, 307 - cam, Ground, 0, t);
    if (!r.sentryOff)
        fixture(c, 622 - cam, 124, 2, t);
    if (!r.sentryOff) {
        int aim = g.beamX() - cam;
        Ink color = g.combat.flareTime ? Amber : 0xffefb2;
        for (int j = 0; j < 187; j++) {
            int u = tx - 36 + (aim - tx + 36) * j / 187;
            c.wash(u - j / 3, 88 + j, 8 + j * 2 / 3, 1, color, 80 - j / 4);
        }
        c.oval(aim, 270, 66, 5, color, 132);
        c.light(tx - 36, 88, color, 330);
        int gate = 690 - cam;
        for (int i = 0; i < 6; i++)
            c.rect(gate + i * 4, 109, 2, 165, Black);
        for (int j = 0; j < 5; j++)
            girder(c, gate - 4, 120 + 33 * j, 32, Blood);
        c.light(gate + 9, 113, Blood);
        if (g.lab.lock || g.lab.flash) {
            int u = g.lab.target - cam;
            c.line(tx - 31, 87, u, 247, Blood);
            c.wash(u - 55, 262, 110, 12, Blood, 80);
            c.ring(u, 249, 9 + g.lab.lock / 2, 9 + g.lab.lock / 2, Blood);
            if (g.lab.flash)
                c.glow(u, 247, 78, Amber, 208);
        }
    }
    signal(c, 977 - cam, Ground, !r.cleared);
    if (r.sentryOff && !r.cleared)
        fixture(c, 939 - cam, Ground, 2, t);
    if (g.available(Sentry)) {
        int x = g.page == Page::Recruit ? 521 : 778 - cam;
        actor(c, x, Ground, -1, 0, Sentry, 0, t);
        c.micro(x, 221, "...", Gold, Align::Center, 1, 2);
    }
}
void keeper(Canvas &c, const Game &g, int cam, float t) {
    auto &d = g.lab;
    int x = 600 - cam, y = d.exposed ? 232 : 133 + ir(6 * sin(t * 2));
    Ink light = d.exposed ? 0xff6941 : 0x8df5ef;
    for (int side : {-1, 1}) {
        c.curve(x + side * 168, 0, x + side * 165, y - 23, x + side * 30, y, Black, 255, 6);
        c.curve(x + side * 167, 0, x + side * 165, y - 23, x + side * 30, y, 0x53435d, 255, 2);
        for (int k = 0; k < 4; k++) {
            int u = x + side * (51 + k * 16), v = y - 38 + ir(8 * sin(t * 2 + k)) + k * 12;
            c.chain(x + side * 29, y, u, v, 3, 0x0a1023, 0x79637d);
            c.line(u, v, u + side * 13, v + 30, 0x675472);
            c.line(u + side * 13, v + 30, u + side * 18, v + 44, 0x9a8184);
            c.oval(u, v, 5, 6, Black);
            c.light(u, v, light, 99);
        }
    }
    c.glow(x, y, 105, 0x914a8d, 96);
    c.oval(x, y, 44, 44, 0x0b1022);
    c.ring(x, y, 44, 44, 0xc77a5e);
    c.ring(x, y, 39, 39, 0x655073);
    c.ring(x, y, 32, 32, 0x815d66);
    for (int j = 0; j < 48; j++) {
        float a = j * Tau / 48 - t * .3f;
        int u = x + ir(cos(a) * 39), v = y + ir(sin(a) * 39);
        c.line(u, v, x + ir(cos(a) * (j % 4 ? 36 : 29)), y + ir(sin(a) * (j % 4 ? 36 : 29)),
               j % 4 ? 0x745569 : Gold);
        if (!(j % 4))
            c.rect(u - 1, v - 1, 3, 3, Pearl);
    }
    c.line(x, y, x + ir(30 * sin(t * 2)), y - ir(30 * cos(t * 2)), Gold);
    c.line(x, y, x - 19, y - 4, Bone);
    c.oval(x, y, 19, 17, 0x362039);
    c.ring(x, y, 17, 17, light);
    c.oval(x, y, 12, 4 + ir(sin(t * 5) * 3), light);
    c.oval(x, y, 3, 6, Black);
    c.glow(x, y, 48, light, 113);
    if (!d.exposed) {
        int bob = x + ir(40 * sin(t * 2.4f));
        c.line(x, y + 40, bob, 232, Gold);
        c.poly({{bob, 211}, {bob - 10, 233}, {bob, 248}, {bob + 10, 233}}, 0xc28668);
        c.light(bob, 232, Gold);
    }
}
void vault(Canvas &c, const Game &g, int cam, float t) {
    auto &r = g.r;
    auto &d = g.lab;
    c.grad(0, 0, W, H, 0x081024, 0x422346);
    Dice bubbles{1988};
    for (int i = 0; i < 9; i++) {
        int u = 46 + i * 111 - cam * 2 / 3;
        c.rect(u - 44, 42, 88, 236, Black);
        c.grad(u - 39, 54, 78, 210, 0x142544, 0x256371);
        c.oval(u, 72, 36, 12, 0x315d79);
        c.glow(u, 151, 54, Teal, 110, 135);
        for (int j = 0; j < 22; j++) {
            int y = 247 - (bubbles.range(0, 169) + int(t * (11 + i))) % 169;
            c.dot(u + bubbles.range(-29, 29), y, Ice, 143);
        }
        int h = 181 + ir(7 * sin(i * 2.1f + t));
        if (i % 3 == 0) {
            c.wash(u - 38, 73, 76, 161, Black, 113);
            for (int k = -1; k <= 1; k++)
                c.curve(u + 14 * k, 72, u - 41 * k, 158, u + 8 * k, 206, 0x090f23, 246, 3);
            c.line(u - 31, 111, u - 4, 151, 0x7fa5aa);
            c.line(u - 4, 151, u - 19, 191, 0x7899a6);
            c.line(u - 4, 151, u + 14, 143, 0x618787);
            c.line(u + 14, 143, u + 35, 115, 0x7092a4);
            c.line(u + 14, 143, u + 29, 162, 0x618787);
        } else {
            int f = i % 2 ? 1 : -1;
            c.curve(u, h - 39, u + 47 * f, 127, u + 11 * f, 74, 0x0a1e33, 210, 2);
            c.oval(u + f, h - 34, 7, 9, 0x0b1d34);
            c.rect(u - 8, h - 42, 17, 3, 0x132839);
            c.rect(u - 6, h - 30, 12, 9, 0x0d2234);
            c.poly({{u - 9, h - 26}, {u + 9, h - 26}, {u + 6, h - 8}, {u + 11, h + 2}, {u - 10, h + 2}},
                   0x0e1f39);
            for (int k : {-1, 1}) {
                int bend = f * k < 0 ? 10 : 0;
                for (int a = -2; a <= 2; a++) {
                    c.line(u + 4 * k + a, h, u + 4 * k + a + bend * f, h + 15, 0x0c2136);
                    c.line(u + 4 * k + a + bend * f, h + 15, u + 6 * k + a, h + 32 - bend / 2, 0x0c2136);
                    c.line(u + k * 7 + a, h - 23, u + 12 * k + a, h - 9, 0x112135);
                    c.line(u + 12 * k + a, h - 9, u + 16 * k + a, h - 1 - bend, 0x112135);
                }
                c.h(u + 6 * k - 3, h + 32 - bend / 2, 8, Black);
            }
            c.h(u - 4, h - 35, 8, 0x568895);
            if (i % 4 == 1)
                c.glow(u, h - 35, 11, Ice, 64);
        }
        c.v(u - 26, 86, 130, 0x89d4dc);
        c.v(u - 23, 86, 71, 0x56a2ae);
        c.wash(u + 19, 80, 5, 152, 0x031628, 101);
        for (int j = 0; j < 9; j++)
            c.line(u - 29, 115 + j * 2, u + 9, 90 + j * 2, Ice, 21);
        c.micro(u - 3, 221, std::to_string(701 + i).c_str(), 0x89aabf, Align::Center);
        if (i % 4 == 0)
            c.light(u - 2, 227, Blood, 118);
        for (int k : {-1, 1}) {
            c.v(u + 31 * k, 77, 161, 0x669aad);
            c.v(u + 33 * k, 80, 162, 0x497589);
            c.rect(u + 45 * k, 30, 7, 234, 0x0a1229);
        }
        girder(c, u - 42, 60, 83, 0x8dd6d9);
        girder(c, u - 42, 241, 83, 0x7f5078);
        c.light(u, 66, Ice, 167);
    }
    for (int j = 0; j < 3; j++) {
        c.rect(0, 22 + j * 10, W, 7, 0x0c1023);
        c.h(0, 22 + j * 10, W, 0x392f4e);
    }
    c.glow(400, 210, 380, 0x9a236b, 64, 89);
    for (int k = 0; k < 10; k++) {
        int u = k * 119 - cam;
        c.curve(u, 44, u + 47, 116, u + 163, 44, Black, 225, 3);
    }
    pylons(c, g, cam, 0x88c7bc);
    fixture(c, 123 - cam, Ground, 1, t);
    if (!r.gate) {
        int u = 552 - cam;
        c.rect(u - 8, 54, 17, 220, 0x181932);
        c.v(u, 56, 214, Blood);
        for (int j = 0; j < 14; j++)
            c.h(u - 8, 61 + 15 * j, 17, 0xb45162);
    } else if (r.pendulum < 3) {
        keeper(c, g, cam, t);
        if (r.pendulum && d.cycle >= 100 && d.cycle < 208) {
            c.wash(0, Ground - 25, W, 25, Blood, d.cycle >= 182 ? 159 : 47);
            c.h(0, Ground - 25, W, Gold);
        }
        if (d.lock) {
            int x = d.target - cam;
            c.wash(x - 44, 56, 88, 218, Blood, 41);
            c.v(x - 44, 56, 218, Blood);
            c.v(x + 44, 56, 218, Blood);
            c.h(x - 44, Ground - d.lock * 2, 88, Gold);
        }
        if (d.flash)
            c.glow(600 - cam, 228, 99, Gold, 3 * d.flash);
    }
    if (r.pendulum < 3) {
        for (int i : {0, 1}) {
            int u = g.plateX(i) - cam;
            Ink col = i ? Gold : Ice;
            bool match = i ? g.occupied(r.p, 1) : d.age >= Delay::Lag && g.occupied(d.echo, 0);
            c.oval(u, 271, 33, 5, col, match ? 255 : 133);
            c.ring(u, 270, 33, 6, col);
            c.glow(u, 266, 59, col, match ? 188 : 67, 40);
            c.line(u - 4, 258, u, 262, col);
            c.line(u, 262, u + 4, 258, col);
        }
        if (d.age >= Delay::Lag) {
            int u = ir(d.echo.x) - cam, y = ir(d.echo.y);
            for (int j = -39; j < 0; j += 2) {
                int w = j < -28 ? 6 : j < -10 ? 9 : 5;
                c.wash(u - w + ir(sin(t * 11 + j) * 2), y + j, w * 2, 2, Ice, 150);
            }
            c.glow(u, y - 17, 30, Ice, 71);
        }
    }
    if (r.pendulum == 3) {
        if (g.available(Physicist)) {
            int x = g.page == Page::Recruit ? 521 : 846 - cam;
            actor(c, x, Ground, -1, 0, Physicist, 0, t);
            c.micro(x, 220, "...", Gold, Align::Center, 1, 2);
        }
        if (!r.broadcast) {
            int tx = 946 - cam;
            c.rect(tx - 22, 236, 44, 38, Black);
            c.rect(tx - 19, 239, 38, 26, 0x384451);
            c.rect(tx - 15, 242, 30, 12, 0x091023);
            for (int j = 0; j < 24; j++)
                c.v(tx - 12 + j, 247 + ir(2 * sin(j * 2.f + t * 9)), 2, Ice);
            for (int j : {-12, 0, 12})
                c.oval(tx + j, 259, 3, 3, 0xc88e58);
            c.line(tx - 14, 236, tx - 25, 218, Bone);
            c.light(tx - 25, 218, Gold, 144);
        } else if (!r.cleared)
            fixture(c, 946 - cam, Ground, 2, t);
    }
    signal(c, 989 - cam, Ground, !r.cleared);
}
} // namespace
void eastScene(Canvas &c, const Game &g, int cam, float t) {
    if (g.r.station == Fort)
        fort(c, g, cam, t);
    else
        vault(c, g, cam, t);
    if (!g.r.looted)
        fixture(c, g.cacheX() - cam, Ground, 0, t);
    if (!g.r.read)
        fixture(c, g.noteX() - cam, g.height(g.noteX()), 1, t);
    track(c, cam, Ground);
    for (int y = 312; y < H; y++) {
        int offset = ir(3 * sin(t * 2 + y * .35f));
        for (int x = 0; x < W; x++)
            c.dot(x, y, tint(0x070b14, c.at(x + offset, 582 - y), 104 - (y - 312)));
    }
}
void eastOverlay(Canvas &c, const Game &g, int cam, float t) {
    auto &v = g.combat;
    const auto &p = g.r.p;
    int x = ir(p.x) - cam, y = ir(p.y), f = p.face;
    if (v.reload) {
        int a = ir(8 * sin(v.reload * .16f));
        c.line(x + f * 5, y - 22, x + f * 18, y - 17 + a, Black);
        c.rect(x + f * 10 - 2, y - 21 + a, 6, 8, 0x93705c);
        c.h(x + f * 10 - 2, y - 21 + a, 6, Gold);
    }
    if (v.guard) {
        c.line(x + 12 * f, y - 36, x + 19 * f, y - 7, 0x20304e);
        c.line(x + 13 * f, y - 36, x + 20 * f, y - 7, v.window ? Ice : Gold);
        c.curve(x + 11 * f, y - 40, x + 33 * f, y - 22, x + 18 * f, y - 4, v.window ? Ice : Gold, 199, 2);
    }
    if (v.spark) {
        for (int i = 0; i < 9; i++)
            c.line(x + 14 * f, y - 23, x + f * (27 + ir(18 * sin(i * 4.f))), y - 22 + ir(cos(i * 4.f) * 21),
                   Gold, v.spark * 10);
        c.glow(x + 12 * f, y - 21, 43, Ice, v.spark * 8);
    }
    if (v.flareTime) {
        int u = ir(v.fx) - cam, h = ir(v.fy);
        c.glow(u, h, 62, 0xff5322, 134);
        c.light(u, h, Amber, 327);
        for (int j = 0; j < 10; j++) {
            float dy = fmodf(t * 36 + j * 11.f, 41.f);
            c.dot(u + ir(sin(t * 5 + j) * 6), h - int(dy), Gold, 180 - int(4 * dy));
        }
    }
    if (v.fireFlash && g.r.ranged == 1) {
        for (int j : {-22, -10, 10, 22})
            c.line(x, y - 21, x + ir(v.reach * v.aimX - j * v.aimY), y - 21 + ir(v.reach * v.aimY + j * v.aimX),
                   Gold, 127);
    }
}
} // namespace rail

namespace rail {
void sunrise(Canvas &c, const Game &g, float t) {
    landscape(c, t, 0, StationCount, true);
    for (int y = 216; y < H; y++) {
        int a = ir(5 * sin(t * 3 + y * .6f));
        int w = ir(21 + 17 * sin(y * 17.2f + t));
        c.wash(448 + a - w, y, 2 * w, 1, 0xffcf77, 97);
    }
    c.glow(453, 174, 178, 0xff9143, 126, 68);
    for (int i = 0; i < 9; i++) {
        int x = 642 - int(fmodf(t * 13 + i * 19, 360)), y = 119 - i * 5 + ir(10 * sin(t * .6f + i * .46f));
        int dy = ir(4 * sin(t * 4 + i));
        c.line(x - 6, y + dy, x, y, 0x572936);
        c.line(x, y, x + 5, y + dy, 0x572936);
    }
    for (int k = 0; k < 6; k++) {
        int x = 271 + k * 79;
        c.rect(x, 274, 8, 86, Black);
        c.line(x, 290, x + 78, 330, Black);
        c.line(x, 330, x + 78, 290, Black);
    }
    c.rect(0, 274, W, 13, Black);
    c.h(0, 274, W, Gold);
    c.h(0, 277, W, 0xab6655);
    int u = 358;
    for (int j = 0; j < 3; j++) {
        c.rect(u - j * 146 - 144, 207, 140, 62, 0x171c2d);
        for (int k = 0; k < 6; k++) {
            int a = u - j * 146 - 136 + k * 21;
            c.rect(a, 218, 15, 24, 0xc9784d);
            c.h(a, 224, 15, Black);
            c.v(a + 7, 218, 24, Black);
            c.glow(a + 8, 236, 23, Amber, 57);
        }
        c.h(u - j * 146 - 144, 207, 140, Gold);
        c.h(u - j * 146 - 144, 253, 140, Amber);
    }
    for (int dx : {-20, -126})
        c.oval(u + dx, 266, 9, 8, Black);
    c.light(u - 5, 255, Gold, 247);
    signal(c, 585, 274, false);
    if (g.page == Page::Epilogue)
        actor(c, 492, 274, 1, 0, g.reportId, 0, t);
    else {
        actor(c, 441, 274, 1, 0, Sentry, 0, t);
        actor(c, 479, 274, 1, 0, 0, 0, t);
        actor(c, 517, 274, -1, 0, Physicist, 0, t);
    }
    c.glow(476, 246, 111, 0xffb762, 49, 42);
}
} // namespace rail
namespace rail {
void kite(Canvas &c, const Game &g, int cam, float t) {
    auto &v = g.combat;
    int x = ir(v.kx) - cam, y = ir(v.ky);
    Ink hue = v.kiteLock ? Blood : 0xffcc71;
    for (int f : {-1, 1}) {
        int tip = y + ir(7 * sin(t * 11)) - 9;
        c.poly({{x, y}, {x + f * 26, tip - 8}, {x + f * 19, tip + 8}, {x + f * 8, y + 7}}, 0x160e20);
        c.poly({{x + f * 6, y}, {x + f * 24, tip - 5}, {x + f * 16, tip + 4}}, 0x90563c);
        c.line(x + f * 5, y, x + f * 26, tip - 8, Gold);
        c.curve(x + f * 7, y, x + f * 22, y + 17, x + f * (11 + ir(sin(t * 7) * 5)), y + 28, 0x171522, 254, 2);
        c.v(x + f * 9, y + 10, 14, 0xd4986d);
    }
    c.poly({{x, y - 15}, {x - 11, y - 2}, {x, y + 16}, {x + 11, y - 2}}, 0x131124);
    c.ring(x, y, 7, 6, 0xbd6953);
    c.oval(x, y, 4, 3, hue);
    c.light(x, y, hue);
    if (v.kiteLock || v.bolt) {
        int u = ir(v.tx) - cam, w = ir(v.ty);
        c.line(x, y, u, w, Blood, v.bolt ? 255 : 120);
        if (v.bolt)
            c.glow(u, w, 39, Blood, v.bolt * 15);
        else {
            c.ring(u, w, 11 + v.kiteLock / 5, 11 + v.kiteLock / 5, 0xf37665);
            c.v(u, w - 11, 22, Blood);
            c.h(u - 11, w, 22, Blood);
        }
    }
}
} // namespace rail
