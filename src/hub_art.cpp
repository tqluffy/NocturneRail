#include "lighting.hpp"
namespace rail {
namespace {
void clockFace(Canvas &c, int u, int v, int radius, float t) {
    c.oval(u, v, radius + 3, radius + 3, 0x100f21);
    c.ring(u, v, radius + 2, radius + 2, 0xcb9763);
    c.ring(u, v, radius - 3, radius - 3, 0x826555);
    for (int i = 0; i < 60; i++) {
        float a = Tau * i / 60;
        int n = radius - (i % 5 ? 4 : 9);
        c.line(u + ir(n * cos(a)), v + ir(n * sin(a)), u + ir(radius * cos(a)), v + ir(radius * sin(a)),
               i % 5 ? 0x5c4851 : Gold);
    }
    c.line(u, v, u - radius / 3, v - radius / 3, Gold);
    c.line(u, v, u + ir(sin(t) * radius * .8f), v - ir(cos(t) * radius * .8f), Pearl);
    c.light(u, v, Gold, 128);
}
void arch(Canvas &c, int x) {
    c.rect(x - 5, 0, 13, 274, 0x0a1221);
    c.v(x - 2, 0, 269, 0x714a49);
    for (int i = 0; i < 2; i++) {
        c.curve(x, 154 + i * 7, x, 31 + i * 7, x + 98, 30 + i * 7, 0x141425, 255, 5);
        c.curve(x + 98, 30 + i * 7, x + 196, 31 + i * 7, x + 196, 154 + i * 7, 0x141425, 255, 5);
    }
    for (int y = 127; y < 260; y += 31)
        c.rect(x - 7, y, 17, 5, 0x312c38);
    c.chain(x + 97, 0, x + 97, 72, 2, Black, 0x75634b);
    c.oval(x + 97, 75, 7, 9, 0x21182a);
    c.oval(x + 97, 75, 4, 6, Pearl);
    c.glow(x + 97, 76, 45, Gold, 146);
    for (int h = 0; h < 116; h++)
        c.wash(x + 92 - h / 3, 81 + h, 10 + h * 2 / 3, 1, Amber, 32 - h / 4);
}
} // namespace
void hubScene(Canvas &c, const Game &g, int cam, float t) {
    auto &r = g.r;
    Dice d{3617};
    for (int i = 0; i < 48; i++) {
        int u = i * 39 - cam / 2, v = d.range(125, 191);
        c.rect(u, v, 31, 248 - v, 0x172238);
        for (int j = 0; j < 4; j++)
            for (int k = 0; k < 3; k++)
                if (d.range(0, 2))
                    c.rect(u + 4 + k * 8, v + 5 + j * 8, 4, 4, 0x805448);
    }
    int shift = int(t * 42) % 114;
    for (int i = -1; i <= 7; i++) {
        int u = i * 114 - shift;
        c.rect(u, 187, 110, 59, 0x111826);
        c.h(u, 187, 109, 0xba8069);
        c.h(u, 224, 110, 0xb55332);
        for (int j = 0; j < 7; j++) {
            int a = u + 5 + 14 * j;
            c.rect(a, 197, 11, 19, 0xaa6947);
            c.v(a + 5, 197, 19, Black);
            c.glow(a, 207, 22, Amber, 32);
        }
    }
    for (int i = 0; i < 9; i++)
        arch(c, i * 196 - cam + 13);
    int cx = 796 - cam;
    clockFace(c, cx, 95, 51, t * .6f);
    c.rect(0, 0, W, 24, 0x10172a);
    c.h(0, 24, W, 0x6d4343);
    for (auto p : g.platforms()) {
        int x = p.x - cam;
        c.rect(x, p.y, p.w, 12, Black);
        c.h(x, p.y, p.w, Gold);
        c.h(x, p.y + 3, p.w, 0x786153);
        for (int j = 0; j < p.w; j += 14)
            c.h(x + j, p.y + 6, 4, 0x8f7659);
        for (int u : {x + 8, x + p.w - 13}) {
            c.rect(u, p.y + 12, 6, Ground - p.y - 12, 0x171625);
            c.line(u, p.y + 39, u + 23, p.y + 12, Black);
        }
    }
    int u = 292 - cam, v = g.elevator;
    for (int s : {-1, 1}) {
        c.rect(u + s * 45, 31, 6, 239, Black);
        c.v(u + s * 45, 39, 233, 0x987057);
        c.v(u + s * 25, 20, v - 20, Black);
        c.ring(u + s * 25, 40, 9, 9, Gold);
        c.rect(u + s * 39, v - 60, 3, 60, Gold);
    }
    c.rect(u - 40, v, 82, 8, 0x643928);
    c.h(u - 40, v, 82, Gold);
    c.h(u - 40, v - 60, 82, Gold);
    for (int a = -36; a < 37; a += 8)
        c.line(u + a, v + 6, u + a + 4, v + 2, Gold);
    c.light(u + 39, v - 59, Amber);
    int board = 480 - cam;
    c.rect(board - 50, 94, 101, 54, Black);
    c.box(board - 47, 97, 95, 47, 0x7d5743);
    for (int j = 0; j < 6; j++)
        c.light(board + j * 14 - 35, 111, (g.litGrid() & (1 << j)) ? Ice : Blood);
    c.micro(board, 128, "CENTRAL", Gold, Align::Center, 2);
    if (!r.gridLive)
        for (int j = 0; j < 7; j++)
            c.rect(741 - cam + 5 * j, 60, 3, 214, Black);
    c.light(747 - cam, 206, r.gridLive ? Ice : Blood);
    track(c, cam, Ground);
    if (!r.looted)
        fixture(c, g.cacheX() - cam, Ground, 0, t);
    if (!r.read)
        fixture(c, 632 - cam, 150, 1, t);
    if (!r.hubGrant)
        fixture(c, 420 - cam, Ground, 0, t);
    if (g.available(Dispatcher)) {
        int x = g.page == Page::Recruit ? 528 : 615 - cam;
        actor(c, x, Ground, -1, 0, Dispatcher, 0, t);
        c.micro(x, 222, "...", Gold, Align::Center);
    }
    fixture(c, 850 - cam, Ground, 2, t);
    fixture(c, 1015 - cam, 180, 1, t);
    if (g.sisterWaiting() || r.reunion) {
        int sister = 1167 - cam;
        if (g.page == Page::Family || r.reunion == 2)
            actor(c, sister - 34, 134, 1, 0, 3, 0, t);
        actor(c, sister, 134, -1, 0, 3, 0, t);
        c.rect(sister - 5, 113, 11, 9, 0x994e53);
        c.rect(sister - 6, 111, 13, 3, Gold);
        c.rect(sister + 5, 112, 3, 13, 0xc77147);
        c.glow(sister - 9, 116, 30, Gold, 149);
        c.light(sister - 9, 116, Gold);
    }
    signal(c, 1280 - cam, 134, !r.relay);
    if (!r.relay)
        fixture(c, 1217 - cam, 134, 2, t);
    for (int y = 312; y < H; y++)
        for (int x = 0; x < W; x++)
            c.dot(x, y, tint(0x0b1221, c.at(x + ir(3 * sin(y + t)), 582 - y), 95 - (y - 312)));
}
void pointsDiagram(Canvas &c, const Game &g, float t) {
    int lit = g.litGrid();
    ui::haze(c, 487, 176, 125, 62, 183, 223);
    for (int i = 0; i < 6; i++) {
        int x = 400 + 81 * (i % 3), y = 133 + 81 * (i / 3);
        Ink a = (lit & (1 << i)) ? Ice : 0x99a1ae;
        for (int j = 0; j < 4; j++)
            if (g.gridMask(i) & (1 << j)) {
                int u = x + (j == 1 ? 37 : j == 3 ? -37 : 0), v = y + (j == 2 ? 37 : j == 0 ? -37 : 0);
                for (int k = -1; k <= 1; k++)
                    c.line(x + k, y + k, u + k, v + k, a);
                c.oval(u, v, 3, 3, a);
            }
        c.oval(x, y, 12, 12, Black);
        c.ring(x, y, 12, 12, a);
        std::string id = i < 3 ? "A" : "B";
        id += char('1' + i % 3);
        c.micro(x, y - 2, id.c_str(), Pearl, Align::Center);
        if (g.choice == i) {
            c.ring(x, y, 19, 19, Gold);
            c.glow(x, y, 46, Amber, 79);
        }
    }
    ui::node(c, 352, 133, true, t);
    ui::node(c, 610, 214, (lit & 32) && (g.gridMask(5) & 2), t, Ice);
}
} // namespace rail
namespace rail {
void tideStation(Canvas &c, const Game &g, float t) {
    landscape(c, t, 0, StationCount, true);
    for (int i = 0; i < 6; i++) {
        int u = 118 * i;
        c.rect(u, 62, 7, 216, Black);
        for (int k = 0; k < 3; k++)
            c.curve(u, 111 + k * 4, u + 57, 14 + k * 5, u + 118, 111 + k * 4, 0x1a1a26, 255, 3);
    }
    c.rect(0, 0, W, 48, 0x0a1122);
    c.h(0, 47, W, Gold);
    for (int x = 0; x < W; x += 11)
        c.line(x, 46, x + 9, 37, 0x432533);
    c.chain(419, 32, 419, 81, 2, Black, Amber);
    c.chain(566, 32, 566, 81, 2, Black, Amber);
    c.rect(397, 76, 195, 49, Black);
    c.box(399, 78, 191, 45, Gold);
    c.text(495, 85, g.tr(L"归 潮", L"TIDEFALL"), Pearl, 25, Align::Center, 3);
    c.glow(497, 115, 192, Gold, 51, 90);
    track(c, 0, 266);
    clockFace(c, 312, 113, 43, .314f);
    if (g.page == Page::Epilogue)
        actor(c, 485, 266, -1, 0, g.reportId, 0, t);
    else {
        actor(c, 403, 266, 1, 0, Dispatcher, 0, t);
        actor(c, 590, 266, -1, 0, Linesman, 0, t);
        actor(c, 468, 266, 1, 0, 0, 0, t);
        actor(c, 518, 266, -1, 0, 5, 0, t);
        c.glow(513, 230, 70, Gold, 128);
    }
    for (int j = 0; j < 77; j++) {
        int x = int(j * 87 + t * 13) % 664, y = int(j * 31 + t * 8) % 310;
        c.dot(x, y, Pearl, 145);
    }
}
} // namespace rail
