#include "steps.hpp"
static void cruise() {
    Game a;
    a.r.step = 1;
    a.r.crew = 2;
    a.embark(3);
    for (int i = 0; i < 4000 && !a.r.hazard; i++) {
        a.tick({Map, 0});
        check(!a.cruising, "no skipping hazards");
    }
    for (int i = 0; i < 500 && !a.canCruise(); i++)
        a.tick({});
    check(a.canCruise(), "clear line");
    auto b = a;
    a.tick({Map, 0});
    for (int i = 0; i < 3; i++)
        b.tick({});
    check(a.cruising && a.r.meters == b.r.meters && a.r.power == b.r.power && a.r.fuel == b.r.fuel &&
              a.r.integrity == b.r.integrity,
          "identical simulation");
    a.tick({});
    check(!a.cruising, "release");
    a.r.cut = 1;
    check(!a.canCruise(), "fault");
    a.r.cut = 0;
    a.r.fire = Engine;
    check(!a.canCruise(), "fire");
    a.r.fire = -1;
    for (int i = 0; i < 2500 && a.page == Page::Play; i++)
        a.tick({Map, 0});
    check(a.page == Page::Inquiry && !a.cruising && a.r.meters / a.r.track < .47f, "stop at inquiry");
    a.choice = 2;
    a.action();
    for (int i = 0; i < 4000 && a.r.driving; i++)
        a.tick({Map, 0});
    check(a.page == Page::Arrival && !a.cruising, "arrival");
}
int main() {
    try {
        cruise();
        puts("clear track cruise passed");
        return 0;
    } catch (...) {
        return 1;
    }
}
