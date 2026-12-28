#pragma once
#include "game.hpp"
#include "art.hpp"
#include <cstdio>
#include <fstream>
#include <stdexcept>
#include <memory>
#include <set>
using namespace rail;
static int ticks = 0;
static std::ofstream tape;
static Game g;
static void check(bool b, const char *what) {
    if (!b) {
        auto &r = g.r;
        printf("FAIL %s frame=%d page=%d row=%d station=%d xy=%.1f %.1f boss=%d hp=%d\n", what, ticks,
               int(g.page), g.choice, r.station, r.p.x, r.p.y, r.boss, r.hp);
        throw std::runtime_error(what);
    }
}
static std::set<int> pages;
static void step(unsigned held = 0, unsigned press = 0) {
    if (tape.is_open())
        tape << held << " " << press << "\n";
    g.tick({held, press});
    ticks++;
    if (pages.insert(int(g.page)).second || press) {
        int savedLanguage = g.cfg.en;
        for (int en : {0, 1}) {
            g.cfg.en = en;
            auto layoutInfo = layout(g);
            WrappedText text;
            text.append(g.body().c_str(), 14, 340);
            if (g.page != Page::Play && g.page != Page::Title) {
                check(!text.overflow && 75 + 20 * text.count <= layoutInfo.y + 5, "body layout");
                for (auto &row : g.rows())
                    check(measure(row, 11) <= layoutInfo.w - 34, "row width");
            }
        }
        g.cfg.en = savedLanguage;
    }
    check(g.page != Page::Loss, "death");
}
static void tap(unsigned key = Use) {
    step(key, key);
}
static void choose(int row) {
    for (int n = 0; g.choice != row && n < 16; n++)
        tap(Down);
    check(g.choice == row, "selection");
    tap();
}
static void moveTo(int x, bool strike = true) {
    for (int n = 0; n < 1800; n++) {
        float dx = x - g.r.p.x;
        if (abs(dx) < 2) {
            for (int h = 0; h < 11; h++)
                step(strike ? Strike : 0);
            return;
        }
        step((dx > 0 ? Right : Left) | (strike ? Strike : 0));
    }
    printf("walk target %d area %d\n", x, g.branch);
    check(false, "walk");
}
static void jumpTo(int x) {
    tap(Jump);
    moveTo(x);
    for (int j = 0; j < 110 && !g.r.coyote; j++)
        step(Strike);
}
static void hold(unsigned key, int n) {
    for (int i = 0; i < n; ++i)
        step(key);
}
