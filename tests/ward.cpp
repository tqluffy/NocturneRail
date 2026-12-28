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
    g.r.patient = 3;
    g.r.staff[3].health = 10;
    g.r.wardCard = 3;
    g.r.careMetres = 6000;
    g.finishCare();
    check(g.r.staff[3].health == 55, "upgraded monitor");
    puts("ward duty, power and stop treatment passed");
}
static void drawScene() {
    auto c = std::make_unique<Canvas>();
    render(*c, g, 2.4f);
}
static void toStop() {
    for (int i = 0; i < 10000 && g.page == Page::Play; i++)
        step(Map);
}
static void escort(int route) {
    g = Game{};
    auto &r = g.r;
    tap();
    tap(Map);
    tap(Map);
    choose(route);
    toStop();
    check(g.page == Page::Arrival, "first arrival");
    tap();
    moveTo(g.cacheX());
    tap();
    moveTo(623);
    tap();
    choose(0);
    moveTo(824);
    jumpTo(824);
    tap();
    tap(Map);
    tap(Log);
    choose(3);
    choose(r.count);
    choose(Ward - Clinic);
    tap(Back);
    moveTo(g.carX(Engine) + 178, false);
    tap();
    choose(2);
    tap(Back);
    tap(Map);
    choose(route);
    toStop();
    check(g.page == Page::Inquiry, "duplicate");
    choose(5);
    check(g.sealed() && !g.working(route + 1), "separate twins");
    auto outage = g;
    outage.r.offline |= 1 << Ward;
    int food = r.food;
    outage.settle();
    check(outage.r.food == food - 3, "unpowered echo takes food");
    toStop();
    check(g.page == Page::Arrival && r.food == food - 2 && r.station == route + 3, "sealed meal");
    drawScene();
    tap();
    moveTo(g.cacheX());
    tap();
    moveTo(301);
    check(g.nearby() == Spot::NightEntrance, "ward entrance");
    tap();
    check(g.branch == 7, "enter ward");
    moveTo(274, false);
    jumpTo(336);
    hold(0, 72);
    tap();
    check(r.bells == 1, "first bell");
    tap(Map);
    tap();
    check(g.branch == 7 && g.rounds.walker >= 336, "keep rung bell");
    moveTo(604, false);
    hold(0, 40);
    check(g.rounds.walker == 336, "failed inspection returns to bell");
    drawScene();
    for (int j = 2; j <= 3; j++) {
        if (j == 3) {
            moveTo(803, false);
            jumpTo(872);
        }
        for (int i = 0; i < 1800 && g.rounds.walker < Rounds::posts[j] - 38; i++) {
            bool light = !g.rounds.amber() && !g.rounds.scanning();
            if (bool(r.lamp) != light)
                tap(Lamp);
            else
                step();
        }
        check(g.nearby() == Spot::NurseBell, "desk");
        tap();
        check(r.bells == j, "ring bell");
    }
    moveTo(959, false);
    hold(0, 50);
    tap();
    check(r.wardCard == 1 && g.page == Page::Salvage, "take chart");
    tap();
    tap(Map);
    moveTo(68);
    tap();
    check(!r.outside, "return to train");
    Store s;
    s.dir = "ward-store";
    check(s.save(g) && s.load(g) && g.sealed() && r.wardCard == 1, "paired checkpoint");
    tap(Log);
    choose(3);
    choose(0);
    choose(6);
    drawScene();
    choose(route ? 3 : 2);
    if (!route)
        check(!r.observing && r.returnedVoice == 1 && r.caseState == 2 && g.working(1), "memory");
    else {
        check(r.wardCard == 3 && r.observing == 2, "upgrade");
        choose(0);
        choose(r.echo - 1);
        check(!r.observing && r.caseState == 2, "review after upgrade");
    }
    printf("patient route %d and paired chart passed\n", route);
}
int main() {
    try {
        cruise();
        care();
        escort(0);
        escort(1);
        puts("clear track cruise passed");
        return 0;
    } catch (...) {
        return 1;
    }
}
