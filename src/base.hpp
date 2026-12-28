#pragma once

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>

namespace rail {
constexpr int W = 640, H = 360, Ground = 274;
constexpr float Pi = 3.141592654f, Tau = Pi * 2.f;
constexpr float Step = 1.f / 120.f;
constexpr uint64_t bit(int i) {
    return uint64_t(1) << i;
}
inline uint32_t mix(uint32_t x) {
    x ^= x >> 16;
    x *= 0x7feb352du;
    x ^= x >> 15;
    x *= 0x846ca68bu;
    return x ^ (x >> 16);
}
struct Dice {
    uint32_t seed;
    uint32_t get() {
        seed = seed * 1664525u + 1013904223u;
        return mix(seed);
    }
    int range(int a, int b) { return a + int(get() % uint32_t(b - a + 1)); }
    float unit() { return (get() >> 8) * (1.f / 16777216.f); }
};
inline float sq(float v) {
    return v * v;
}
inline float d2(float x, float y, float a, float b) {
    return sq(x - a) + sq(y - b);
}
constexpr int clampi(int v, int a, int b) {
    return v < a ? a : v > b ? b : v;
}
inline float clampf(float v, float a, float b) {
    return v < a ? a : v > b ? b : v;
}
inline int ir(float x) {
    return int(std::floor(x + .5f));
}

} // namespace rail
