#pragma once
#include "base.hpp"
#include <string_view>
#include <array>
#include <algorithm>
#include <initializer_list>

namespace rail {
using Ink = uint32_t; // little-endian BGRX when sent to a Win32 DIB
inline Ink rgb(int r, int g, int b) {
    return Ink((clampi(r, 0, 255) << 16) | (clampi(g, 0, 255) << 8) | clampi(b, 0, 255));
}
inline int red(Ink c) {
    return (c >> 16) & 255;
}
inline int green(Ink c) {
    return (c >> 8) & 255;
}
inline int blue(Ink c) {
    return c & 255;
}
inline Ink tint(Ink src, Ink dst, int alpha) {
    if (alpha <= 0)
        return src;
    if (alpha >= 255)
        return dst;
    const uint32_t f = uint32_t(alpha), g = 256 - f;
    return ((((src & 0xff00ff) * g + (dst & 0xff00ff) * f) >> 8) & 0xff00ff) |
           ((((src & 0x00ff00) * g + (dst & 0x00ff00) * f) >> 8) & 0x00ff00);
}
inline Ink scale(Ink a, int lum) {
    return (lum >= 256) ? rgb(red(a) * lum / 256, green(a) * lum / 256, blue(a) * lum / 256) : tint(0, a, lum);
}
inline Ink plus(Ink a, Ink b) {
    return rgb(red(a) + red(b), green(a) + green(b), blue(a) + blue(b));
}
inline Ink shift(Ink a, int delta) {
    return rgb(red(a) + delta, green(a) + delta, blue(a) + delta);
}
constexpr Ink Black = 0x03070e, Pearl = 0xfff2cd, Bone = 0xdfe5d6, Dim = 0x84a7a5, Gold = 0xffbf66,
              Amber = 0xe77a39, Ice = 0x82f4df, Teal = 0x348f91, Blood = 0xff584c, Red = 0xb43137;
constexpr int dither(int x, int y) {
    constexpr int b[16] = {0, 8, 2, 10, 12, 4, 14, 6, 3, 11, 1, 9, 15, 7, 13, 5};
    return b[(x & 3) + 4 * (y & 3)];
}
enum class Align { Left, Center, Right };
struct Point {
    int x, y;
};
struct Canvas {
    std::array<Ink, W * H> pix;
    Ink *row(int y) { return pix.data() + W * y; }
    const Ink *row(int y) const { return pix.data() + W * y; }
    Ink at(int x, int y) const { return unsigned(x) < W && unsigned(y) < H ? pix[y * W + x] : 0; }
    void dot(int x, int y, Ink c) {
        if (unsigned(x) < W && unsigned(y) < H)
            pix[y * W + x] = c;
    }
    void dot(int x, int y, Ink c, int a) {
        if (unsigned(x) < W && unsigned(y) < H) {
            auto &p = pix[y * W + x];
            p = tint(p, c, a);
        }
    }
    void clear(Ink c) { pix.fill(c); }
    void rect(int x, int y, int w, int h, Ink c);
    void wash(int x, int y, int w, int h, Ink c, int alpha);
    void box(int x, int y, int w, int h, Ink c);
    void h(int x, int y, int n, Ink c) { rect(x, y, n, 1, c); }
    void v(int x, int y, int n, Ink c) { rect(x, y, 1, n, c); }
    void line(int x, int y, int u, int v, Ink c, int a = 255);
    void oval(int x, int y, int rx, int ry, Ink c, int a = 255);
    void ring(int x, int y, int rx, int ry, Ink c, int a = 255);
    void chain(int x, int y, int u, int v, int size, Ink c, Ink edge);
    void curve(int x, int y, int cx, int cy, int u, int v, Ink c, int a = 255, int width = 1);
    void poly(std::initializer_list<Point> vertices, Ink c);
    void glow(int x, int y, int radius, Ink c, int amount = 255, int yradius = 0);
    void speck(int x, int y, int w, int h, int amount, Dice &rng);
    void grad(int x, int y, int w, int h, Ink a, Ink b);
    void light(int x, int y, Ink col, int energy = 220);
    void text(int x, int y, std::wstring_view str, Ink color, int size = 12, Align side = Align::Left,
              int space = 0, int opacity = 255);
    void micro(int x, int y, const char *str, Ink color, Align side = Align::Left, int track = 1, int zoom = 1);
};
int measure(std::wstring_view str, int size = 12, int space = 0);
// One paragraph, wrapped to the measured advances of the active font.
struct WrappedText {
    wchar_t lines[8][128]{};
    int count = 0;
    bool overflow = false;
    void append(const wchar_t *text, int size, int width);
};
int microWidth(const char *str, int track = 1, int zoom = 1);
} // namespace rail
