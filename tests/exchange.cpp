#include "steps.hpp"
static void travelTo(int route, int destination) {
    if (g.page == Page::Play)
        tap(Map);
    check(g.page == Page::Route, "route menu");
    choose(route);
    check(g.r.dest == destination, "destination");
    for (int j = 0; j < 16000 && g.page != Page::Arrival; j++) {
        if (g.page == Page::Incident)
            choose(1);
        else if (g.page == Page::Coupler)
            choose(g.r.scrap >= 2 ? 0 : 1);
        else if (g.page == Page::Inquiry)
            choose(g.r.echo - 1);
        else
            step();
    }
    check(g.page == Page::Arrival && g.r.station == destination, "arrival");
}
static void central() {
    tap();
    moveTo(292, false);
    tap();
    hold(0, 130);
    check(g.r.p.y == 150, "lift");
    moveTo(480, false);
    tap();
    check(g.page == Page::Points, "switchboard");
    const int route[] = {2, 1, 2, 0, 3, 0};
    for (int j = 0; j < 6 && !g.r.gridLive; j++) {
        while (g.choice != j)
            tap(Down);
        for (int k = 0; k < 3 && g.r.grid[j] != route[j]; k++)
            tap(Right);
    }
    check(g.r.gridLive && g.litGrid() == 63, "through route");
    moveTo(632, false);
    tap();
    check(g.page == Page::Note, "station record");
    tap();
    hold(Down, 90);
    moveTo(615, false);
    tap();
    choose(0);
    check(g.aboard(Dispatcher), "chief dispatcher");
    moveTo(420, false);
    tap();
    choose(0);
    check(g.r.hubGrant == 1, "one depot choice");
    moveTo(850, false);
    tap();
    check(g.page == Page::Excursions, "rescue board");
    choose(0);
    check(g.r.charter == 2, "missing branch");
    jumpTo(879);
    jumpTo(963);
    moveTo(1061, false);
    jumpTo(1131);
    moveTo(1217, false);
    tap();
    check(g.r.relay, "hub clearance");
    tap(Map);
}
static void roundTrip() {
    travelTo(0, 2);
    tap();
    moveTo(g.cacheX());
    tap();
    moveTo(623);
    tap();
    choose(0);
    check(g.aboard(2), "recovered fitter");
    moveTo(822);
    jumpTo(824);
    tap();
    tap(Map);
    check(!g.r.outside && g.routes() == 1, "shuttle return only");
    travelTo(0, Hub);
    check(g.r.reunions == 1 && g.r.charter == 0 && g.r.relay, "reward on return");
    choose(1);
    tap(Log);
    choose(1);
    choose(1);
    choose(6);
    choose(0);
    check(g.r.staff[Dispatcher].helped, "dispatcher favour");
    tap(Back);
    tap(Back);
}
int main() {
    try {
        tap();
        tap();
        choose(2);
        tap();
        travelTo(0, 1);
        choose(2);
        travelTo(0, 3);
        choose(2);
        travelTo(0, 5);
        choose(2);
        travelTo(2, Hub);
        central();
        roundTrip();
        check(g.siding(0) == 4 && g.siding(1) == 0, "unvisited shuttles");
        for (int seed = 1; seed <= 256; seed++) {
            Game sim;
            sim.r.seed = seed;
            sim.dock();
            sim.open(Page::Points);
            for (int j = 0; j < 6 && sim.page == Page::Points; j++) {
                while (sim.choice != j)
                    sim.tick({Down, Down});
                constexpr int goal[] = {2, 1, 2, 0, 3, 0};
                for (int k = 0; k < 3 && sim.r.grid[j] != goal[j]; k++)
                    sim.tick({Right, Right});
            }
            check(sim.r.gridLive && sim.litGrid() == 63, "seed grid");
        }
        printf("hub and charter through gameplay inputs passed (%d ticks)\n", ticks);
        return 0;
    } catch (...) {
        return 1;
    }
}
