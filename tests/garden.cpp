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
int main() {
    try {
        farm();
        yields();
        puts("greenhouse route passed");
        return 0;
    } catch (...) {
        return 1;
    }
}
