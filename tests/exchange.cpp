#include "steps.hpp"
#include <cstdlib>
// Optional local inspection of just the new rooms. No capture in normal runs.
static void inspectRoom(const char *key) {
    char *value = nullptr;
    size_t len = 0;
    _dupenv_s(&value, &len, "RAIL_INSPECT");
    free(value);
    if (!len)
        return;
    auto c = std::make_unique<Canvas>();
    render(*c, g, ticks * Step);
    std::ofstream out(std::string(key) + ".raw", std::ios::binary);
    out.write(reinterpret_cast<const char *>(c->pix.data()), W * H * 4);
}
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
    inspectRoom("board");
    const int route[] = {2, 1, 2, 0, 3, 0};
    for (int j = 0; j < 6 && !g.r.gridLive; j++) {
        while (g.choice != j)
            tap(Down);
        for (int k = 0; k < 3 && g.r.grid[j] != route[j]; k++)
            tap(Right);
    }
    check(g.r.gridLive && g.litGrid() == 63, "through route");
    inspectRoom("central");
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
static void recovery() {
    // A real warehouse load and a fire watch put supplies and the fitter in the rear.
    tap(Log);
    choose(3);
    choose(g.r.count);
    choose(3);
    check(g.r.order[0] == FreightA, "attach freight");
    choose(0);
    choose(6);
    choose(1);
    check(g.r.cargo[FreightA] == 2, "reserve parts");
    tap(Back);
    tap(Back);
    tap(Back);
    tap(Log);
    choose(1);
    choose(0);
    choose(Watch);
    tap(Back);
    tap(Back);
    travelTo(2, Ridge);
    check(g.r.split == 2 && g.stranded(2) && !g.online(Engine), "separate real consist");
    choose(1);
    hold(Left, 90);
    check(g.r.p.x >= g.junctionX(), "gap blocks passenger movement");
    tap(Map);
    moveTo(g.cacheX(), false);
    tap();
    moveTo(259, false);
    jumpTo(295);
    jumpTo(391);
    moveTo(397, false);
    tap();
    tap();
    moveTo(470, false);
    tap();
    check(g.r.bridge, "gate raised");
    moveTo(748, false);
    inspectRoom("ridge");
    hold(0, 208);
    for (int pass = 0; pass < 2; pass++) {
        tap(Flare);
        for (int i = 0; i < 600 && g.r.rock <= pass; i++)
            step();
        check(g.r.rock > pass, "flare lures wall strike");
        hold(0, 16);
    }
    moveTo(1258, false);
    tap();
    choose(0);
    check(g.aboard(Linesman), "track walker");
    moveTo(1450, false);
    tap();
    check(g.r.rear, "enter rear");
    Store store;
    store.dir = "rear-store";
    std::filesystem::create_directories(store.dir);
    check(store.save(g), "rear checkpoint");
    Game copy;
    check(store.load(copy) && copy.r.rear && copy.r.split && copy.stranded(2), "load rear");
    g = copy;
    moveTo(ir(g.r.staff[2].x), false);
    tap();
    check(g.page == Page::Extraction, "trapped worker");
    choose(0);
    check(!g.r.trapped && g.aboard(2), "evacuate");
    moveTo(123, false);
    tap();
    choose(0);
    check(g.r.savedStock == 2 && !g.r.cargo[FreightA], "cargo transfer");
    moveTo(g.junctionX() - 29, false);
    tap();
    check(g.page == Page::WinchDesk, "tow controls");
    choose(1);
    check(g.page == Page::Capstan, "manual winch");
    for (int i = 0; i < 3; i++) {
        hold(0, 59);
        tap();
    }
    check(g.r.recovered == 1 && !g.r.split && g.r.cleared, "manual tow");
    printf("rear-section checkpoint, passenger evacuation, supplies and hand winch passed\n");
}
static void getSign() {
    tap();
    moveTo(g.cacheX());
    tap();
    moveTo(822);
    jumpTo(824);
    tap();
    check(g.page == Page::Relay, "relay");
    if (!(g.r.lamps & 1))
        choose(0);
    if (!(g.r.lamps & 4))
        choose(1);
    if (!(g.r.lamps & 2))
        choose(2);
    moveTo(951, false);
    tap();
    choose(2);
    tap(Lamp);
    moveTo(345, false);
    tap(Lamp);
    jumpTo(362);
    jumpTo(465);
    jumpTo(572);
    jumpTo(666);
    tap(Lamp);
    moveTo(918, false);
    tap();
    tap();
    tap(Map);
    tap(Map);
    tap(Lamp);
    check(!g.r.outside && (g.r.finds & 4), "nameplate");
}
static void restore() {
    tap(Log);
    choose(1);
    choose(2);
    check(g.guest == Linesman, "linesman profile");
    choose(6);
    choose(0);
    tap(Back);
    tap(Back);
    check(g.tidefall(), "witnesses ready");
    if (g.r.hp < 80)
        tap(Heal);
    travelTo(1, 6);
    tap();
    moveTo(g.cacheX());
    tap();
    for (int phase = 0; phase < 2; phase++) {
        moveTo(g.bossLamp(), false);
        tap();
        moveTo(phase ? 682 : 604, false);
        for (int i = 0; i < 270 && g.r.boss > 3 * (1 - phase); i++)
            step(Strike);
    }
    check(g.page == Page::Note, "inspector");
    tap();
    moveTo(930, false);
    tap();
    check(g.page == Page::Terminal, "terminal");
    choose(g.tideIndex());
    check(g.page == Page::Ending && g.r.ending == 8, "Tidefall ending");
}
static void splitChecks() {
    Game t;
    t.r.station = Ridge;
    t.r.crew = 6;
    t.r.staff[1].x = 120;
    t.r.staff[2].x = 887;
    t.divide();
    check(!t.canShed() && t.stranded(1) && !t.stranded(2), "core cars protected");
    t.open(Page::WinchDesk);
    t.rescueAction();
    check(t.r.split == 2, "occupied car blocks tow");
    t.r.trapped = 0;
    t.r.scrap = 0;
    t.rescueAction();
    check(t.r.split == 2, "no free parts tow");
    t.r.scrap = 10;
    t.rescueAction();
    check(!t.r.split && t.r.scrap < 10 && t.r.recovered == 1, "fitted coupling");
    Game abandoned;
    auto &s = abandoned.r;
    s.station = Ridge;
    s.count = 8;
    int order[] = {FreightA, Bunk, Kitchen, Clinic, Engine, Coach, Works, Cab};
    std::copy_n(order, 8, s.order);
    s.crew = 6;
    s.staff[1].x = 180;
    s.staff[2].x = 1430;
    s.supply[FreightA] = 6;
    abandoned.divide();
    check(abandoned.canShed(), "optional segment");
    abandoned.open(Page::WinchDesk, 2);
    abandoned.action();
    check(abandoned.page == Page::Sacrifice && s.count == 8, "confirm abandonment");
    abandoned.action();
    check(s.count == 8, "cancel without loss");
    abandoned.choice = 2;
    abandoned.action();
    abandoned.choice = 1;
    abandoned.action();
    check(s.count == 4 && !s.supply[FreightA] && s.crew == 4 && (s.abandoned & 2) && !s.split,
          "lost seats, crew, cargo");
    Game dry;
    dry.r.station = Ridge;
    dry.divide();
    dry.explore();
    dry.r.bridge = 1;
    dry.r.ammo = dry.r.flares = 0;
    for (int n = 0; n < 2400 && dry.r.rock < 2; n++)
        dry.tick({Right, 0});
    check(dry.r.rock == 2 && dry.r.hp > 0, "noise-only breach");
    puts("essential car, occupancy, tow, abandonment, cancellation and empty inventory checks passed");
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
        getSign();
        travelTo(2, Hub);
        central();
        roundTrip();
        recovery();
        restore();
        splitChecks();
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
