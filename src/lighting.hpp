#pragma once
#include "art.hpp"
namespace rail::ui {
constexpr Ink moon = 0xe6e7dc, mist = 0x99b2bd, warm = 0xffcc81, dusk = 0x080f20;
// Local extinction with a flat inner span. No rectangular backing under labels.
inline void haze(Canvas &c, int x, int y, int span, int radius, int height, int strength) {
    for (int j = std::max(0, y - height); j < std::min(H, y + height); ++j) {
        float v = 1 - sq((j - y) / float(height));
        int a = ir(strength * v * v);
        if (a < 1)
            continue;
        for (int i = std::max(0, x - span - radius); i < std::min(W, x + span + radius); ++i) {
            float fall = std::max(0, abs(i - x) - span) / float(radius);
            int k = ir(a * sq(1 - fall * fall));
            c.dot(i, j, dusk, k);
        }
    }
}
inline void type(Canvas &c, int x, int y, const Str &s, Ink ink, int size = 13, Align align = Align::Left,
                 int alpha = 255, int track = 0) {
    const auto *p = s.c_str();
    if (align != Align::Left)
        x -= measure(p, size, track) / (align == Align::Center ? 2 : 1);
    c.text(x + 1, y + 1, p, Black, size, Align::Left, track, alpha * 4 / 5);
    c.text(x, y, p, ink, size, Align::Left, track, alpha);
}
inline void node(Canvas &c, int x, int y, bool on, float t, Ink color = warm) {
    if (on) {
        int light = 145 + ir(25 * sin(t * 3));
        c.glow(x, y, 22, Amber, light / 2);
        c.glow(x, y, 9, color, light);
        c.oval(x, y, 3, 3, color);
        c.oval(x, y, 1, 1, Pearl);
        c.glow(x, y, 23, Amber, 70, 3);
    } else {
        c.oval(x, y, 2, 2, 0x63747e);
        c.oval(x, y, 1, 1, dusk);
    }
}
void hud(Canvas &c, const Game &g, float t);
void message(Canvas &c, const Game &g);
} // namespace rail::ui
