#include "steps.hpp"
static void farm() {
    g = Game{};
    auto &r = g.r;
    r.crew = 10;
    r.scrap = 10;
    r.water = 4;
    g.open(Page::Play);
    tap(Log);
    choose(3);
    choose(r.count);
    choose(Greenhouse - Clinic);
    check(g.carIndex(Greenhouse) == 0 && r.scrap == 6, "couple greenhouse");
    choose(0);
    choose(6);
    choose(3);
    choose(1);
    check(g.grower() == 3 && !g.working(3) && g.post(3) == Greenhouse, "ranger duty");
    choose(4);
    choose(0);
    check(r.crop == 1 && r.water == 3, "seed bed");
    tap(Back);
    choose(0);
    g.grow(12000);
    check(!r.growth, "outage");
    choose(0);
    choose(4);
    check(g.carIndex(Greenhouse) == 0, "no crop destruction");
    tap(Back);
    tap(Back);
    moveTo(125, false);
    tap();
    choose(6);
    check(g.page == Page::Garden, "on foot controls");
    tap(Back);
    tap(Back);
    tap(Back);
    Store db;
    db.dir = "farm-store";
    std::filesystem::create_directories(db.dir);
    check(db.save(g) && db.load(g) && g.grower() == 3 && r.crop, "save bed");
    r.food = 0;
    tap(Map);
    choose(0);
    for (int i = 0; i < 12000 && g.page != Page::Arrival; i++)
        step();
    check(r.gathered == 4 && r.food == 1 && r.crop == 1 && r.water == 2, "harvest before food and replant");
    choose(1);
    g.detach(Greenhouse, true);
    check(!r.crop && !g.grower() && g.working(3), "lost bed");
    hold(0, 2);
}
static void yields() {
    g = Game{};
    auto &r = g.r;
    r.scrap = 70;
    r.water = 5;
    for (int i = Clinic; i < Cars; i++) {
        g.openFleet();
        choose(r.count);
        choose(i - Clinic);
    }
    check(r.count == 13 && g.waterCost(2) == 1, "adjacent irrigation");
    choose(0);
    choose(6);
    choose(2);
    check(!r.crop, "wild seed lock");
    choose(1);
    choose(1);
    tap();
    check(r.crop == 2, "keep bed");
    g.grow(18000);
    int kits = r.kits;
    g.harvest(true);
    check(r.crop == 2 && r.kits == kits, "no automatic harvest");
    tap();
    check(!r.crop && r.kits == kits + 2, "mint");
    r.seedBank = 1;
    choose(2);
    g.grow(24000);
    r.crew = (1 << (CrewLimit + 1)) - 2;
    choose(2);
    tap(Back);
    auto c = std::make_unique<Canvas>();
    render(*c, g, 1);
    r.staff[1].fatigue = 72;
    tap();
    check(r.lanternFruit && r.staff[1].fatigue == 57, "lantern fruit");
}
static void runLeg(int dest) {
    for (int i = 0; i < 16000 && g.page != Page::Arrival; i++) {
        if (g.page == Page::Incident)
            choose(1);
        else if (g.page == Page::Coupler)
            choose(1);
        else
            step();
    }
    check(g.page == Page::Arrival && g.r.station == dest, "travel");
}
static void nursery(bool scout) {
    g = Game{};
    auto &r = g.r;
    tap();
    tap();
    choose(2);
    tap();
    tap(Map);
    choose(0);
    runLeg(1);
    choose(2);
    choose(0);
    runLeg(3);
    tap();
    moveTo(g.cacheX());
    tap();
    tap(Lamp);
    moveTo(623);
    tap();
    choose(0);
    tap(Lamp);
    check(g.aboard(3), "recruit ranger");
    moveTo(823);
    jumpTo(824);
    if (scout) {
        tap(Log);
        choose(1);
        choose(0);
        choose(2);
        tap(Back);
        tap(Back);
    }
    tap();
    tap();
    check(g.branch == 5, "upper nursery");
    moveTo(180, false);
    tap();
    hold(0, 76);
    check(g.seedPressure(), "pedal");
    if (!scout) {
        hold(0, 970);
        check(!g.seedPressure(), "spring expires");
        tap();
    } else {
        hold(0, 995);
        check(g.seedPressure(), "companion keeps pressure");
    }
    jumpTo(250);
    moveTo(297, false);
    jumpTo(370);
    moveTo(417, false);
    jumpTo(484);
    moveTo(510, false);
    check(g.nearby() == Spot::MistValve, "climb");
    auto c = std::make_unique<Canvas>();
    render(*c, g, 1.3f);
    tap();
    check(r.mist, "open");
    moveTo(678, false);
    int hp = r.hp;
    hold(0, 124);
    check(r.hp < hp, "spore attack");
    tap(Lamp);
    hp = r.hp;
    hold(0, 130);
    check(hp == r.hp, "dark safe");
    jumpTo(751);
    moveTo(798, false);
    jumpTo(872);
    moveTo(930, false);
    tap();
    check(r.seedBank && g.page == Page::Salvage, "retrieve seed");
    tap();
    tap(Map);
    check(!g.branch && g.nearby() == Spot::SeedTrail, "nursery exit");
    moveTo(951);
    hold(0, 48);
    tap();
    check(g.branch == 2, "lower pumps");
    moveTo(288, false);
    hold(Down, 103);
    moveTo(581, false);
    tap();
    check(r.pump, "find service");
    tap();
    tap(Map);
    tap(Map);
    check(!r.outside, "board with seeds");
    tap(Log);
    choose(3);
    choose(r.count);
    choose(Greenhouse - Clinic);
    choose(0);
    choose(6);
    choose(3);
    choose(0);
    choose(2);
    check(g.grower() == 3 && r.crop == 3, "plant with Fang");
    tap(Back);
    tap(Back);
    tap(Back);
    tap(Map);
    choose(0);
    runLeg(5);
    tap();
    moveTo(g.cacheX());
    tap();
    moveTo(822);
    jumpTo(824);
    tap();
    check(g.page == Page::Relay, "zero relay");
    if (!(r.lamps & 1))
        choose(0);
    if (!(r.lamps & 4))
        choose(1);
    if (!(r.lamps & 2))
        choose(2);
    tap(Map);
    Store db;
    db.dir = "farm-store";
    check(db.save(g) && db.load(g) && r.growth > 0 && !r.lanternFruit, "partial checkpoint");
    tap(Map);
    choose(2);
    runLeg(Hub);
    check(r.lanternFruit && g.sisterWaiting(), "seed to fruit");
    tap();
    moveTo(292, false);
    tap();
    hold(0, 130);
    moveTo(480, false);
    tap();
    constexpr int bends[] = {2, 1, 2, 0, 3, 0};
    for (int j = 0; j < 6 && !r.gridLive; j++) {
        for (int k = 0; k < 6 && g.choice != j; k++)
            tap(Down);
        for (int k = 0; k < 3 && r.grid[j] != bends[j] && !r.gridLive; k++)
            tap(Right);
    }
    check(r.gridLive, "hub relay");
    hold(Down, 90);
    moveTo(850, false);
    jumpTo(879);
    jumpTo(963);
    moveTo(1061, false);
    jumpTo(1140);
    check(g.nearby() == Spot::Family, "sister waits");
    tap();
    check(g.page == Page::Family, "reunion");
    choose(2);
    check(!r.reunion, "delay choice");
    tap();
    choose(scout ? 0 : 1);
    check(!g.sisterWaiting() && g.aboard(3) == scout && r.reunion == (scout ? 1 : 2), "choose ending");
    check(!g.outcome(3).empty(), "personal epilogue");
    check(r.staff[3].bed < 0 && g.grower() == (scout ? 3 : 0), "reunion releases job");
    int before = r.food;
    r.crop = 1;
    g.grow(12000);
    g.harvest(false);
    check(r.food == before + (scout ? 5 : 4), "reunion crop yield");
    g.board();
    check(db.save(g) && db.load(g) && r.reunion == (scout ? 1 : 2) && !g.sisterWaiting(), "one reunion");
    printf("Nursery to Central with %s passed\n", scout ? "escort" : "clockwork");
}
int main() {
    try {
        farm();
        yields();
        nursery(true);
        nursery(false);
        puts("greenhouse route passed");
        return 0;
    } catch (...) {
        return 1;
    }
}
