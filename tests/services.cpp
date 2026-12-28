#include "art.hpp"
#include <stdexcept>
#include <cstdio>
using namespace rail;
static void require(bool ok, const char *why) {
    if (!ok)
        throw std::runtime_error(why);
}
static void selectRow(Game &g, int index) {
    for (int i = 0; i < 16 && g.choice != index; i++)
        g.tick({Down, Down});
    require(g.choice == index, "navigation");
    g.tick({Use, Use});
}
int main() {
    try {
        Game g;
        auto &r = g.r;
        r.scrap = 15;
        g.openFleet();
        selectRow(g, 4);
        selectRow(g, 6);
        require(r.count == 5 && r.order[0] == Radio, "radio coupling");
        selectRow(g, 5);
        selectRow(g, 7);
        require(r.count == 6 && r.order[0] == Still && r.scrap == 6, "still coupling");
        g.replenish();
        require(r.water == 4, "distillation");
        selectRow(g, 0);
        selectRow(g, 3);
        require(g.adjacent(Engine, Still), "thermal exchange");
        g.replenish();
        require(r.water == 7, "extra water");
        r.offline |= 1 << Still;
        g.replenish();
        require(r.water == 7, "offline still");
        r.offline = 0;
        g.open(Page::Reservoir);
        selectRow(g, 0);
        r.heat = 61;
        g.cool();
        require(r.water == 6 && r.heat == 13 && r.coolant == 1, "flush");
        r.water = 0;
        r.heat = 74;
        g.cool();
        require(r.heat == 74, "empty water tank");
        selectRow(g, 3);
        require(r.power == 76 && r.water == 1, "power cost");
        g.open(Page::Dispatch);
        selectRow(g, 2);
        require(!r.linked, "wrong channel");
        selectRow(g, 3);
        require(r.power == 70 && r.forecast == 1, "reserve autopilot");
        g.embark(1);
        for (int n = 0; r.driving && n < 9000; n++)
            g.tick({});
        require(!r.driving && r.forecast == 0 && r.trust > 0, "one-leg protection");
        for (unsigned seed = 1; seed <= 128; seed++) {
            r.seed = seed;
            r.dial = 0;
            r.linked = 0;
            g.open(Page::Dispatch);
            for (int i = 0; i < g.channel() / 10; i++)
                g.tick({Right, Right});
            g.tick({Down, Down});
            for (int i = 0; i < g.channel() % 10; i++)
                g.tick({Right, Right});
            selectRow(g, 2);
            require(r.linked && g.page == Page::Message, "tune");
        }
        puts("cooling, supply, outage, protection and 128 tuned frequencies passed");
    } catch (const std::exception &e) {
        printf("FAIL %s\n", e.what());
        return 1;
    }
}
