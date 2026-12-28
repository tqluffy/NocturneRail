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
static void care() {
    g = Game{};
    auto &r = g.r;
    r.crew = 10;
    r.scrap = 15;
    r.food = 20;
    r.staff[3].health = 18;
    g.openFleet();
    choose(4);
    choose(Ward - Clinic);
    check(g.carIndex(Ward) == 0 && r.scrap == 11, "couple ward");
    choose(0);
    choose(6);
    choose(0);
    choose(1);
    check(r.patient == 3 && !g.working(3), "patient");
    choose(0);
    choose(0);
    check(r.companion == 1 && !g.working(1), "companion");
    tap(Back);
    choose(4);
    check(g.carIndex(Ward) == 0, "occupied car lock");
    tap(Back);
    tap(Back);
    hold(0, 960);
    check(g.carAt(r.staff[1].x) == Ward && abs(r.staff[1].x - r.staff[3].x) > 80, "walk to different beds");
    Store s;
    s.dir = "ward-store";
    std::filesystem::create_directories(s.dir);
    check(s.save(g) && s.load(g) && r.companion == 1 && r.patient == 3, "persist team");
    auto broken = g;
    broken.detach(Ward, true);
    check(!broken.r.patient && !broken.r.companion && broken.working(1), "emergency uncoupling");
    auto dark = g;
    dark.r.offline |= 1 << Ward;
    dark.embark(1);
    dark.arrive();
    check(dark.r.careReport == -3 && !dark.r.companion && dark.r.staff[3].health == 26, "power loss");
    tap(Map);
    choose(0);
    for (int i = 0; i < 6000 && g.page == Page::Play; i++)
        step(Map);
    check(r.careReport == 3 && r.staff[3].health == 71 && r.bonds[1][3] >= 2 && g.working(3),
          "rest and companionship");
    puts("ward duty, power and stop treatment passed");
}
int main() {
    try {
        cruise();
        care();
        puts("clear track cruise passed");
        return 0;
    } catch (...) {
        return 1;
    }
}
