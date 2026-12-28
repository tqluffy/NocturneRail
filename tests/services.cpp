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
static void sandChecks() {
    Game g;
    auto &r = g.r;
    r.station = Salt;
    g.explore();
    r.inv = 0;
    g.sand.clock = 419;
    r.p.x = 412;
    g.tick({});
    require(r.hp == 92, "unprotected gust");
    r.p.x = 325;
    r.inv = 0;
    g.sand.clock = 419;
    g.tick({});
    require(r.hp == 92, "windbreak");
    r.p.x = 411;
    g.sand.clock = 419;
    g.tick({Down, 0});
    require(r.hp == 92, "brace against wind");
    g.open(Page::Caravan);
    r.water = 0;
    r.food = 0;
    selectRow(g, 0);
    require(!r.rescued && g.page == Page::Caravan, "no water");
    selectRow(g, 2);
    require(!r.rescued && g.page == Page::Play, "decline convoy");
    g.convoyCall(0);
    require(r.rescued && !g.shadeX, "second chance");
    r.crew = 1 << Guide;
    g.convoyCall(2);
    require(!g.shadeX, "guide checks call");
    g.convoyCall(0);
    require(g.shadeX > 0, "echo boarded");
    r.p.x = 360;
    r.p.face = 1;
    r.lamp = 1;
    g.shadeX = 433;
    for (int j = 0; j < 180; j++)
        g.stowaway();
    require(!g.shadeX && g.glare == 180, "torch seal");
    puts("shelter, refusal, second chance, call verification and shadow defence passed");
    g = Game{};
    r.station = Fair;
    g.explore();
    r.p.x = 548;
    g.tick({Use, Use});
    require(g.sand.car >= 0, "boarding");
    g.tick({Jump, Jump});
    require(g.sand.car < 0, "jump off");
    for (int i = 0; i < 170; i++)
        g.tick({});
    g.tick({Use, Use});
    require(g.sand.car >= 0, "board again");
    r.hp = 100;
    g.cfg.assist = 2;
    for (int i = 0; i < 1280; ++i)
        g.tick({});
    require(!r.bands, "missed locks cannot open automatically");
    for (int phase = 0; phase < 3; phase++) {
        int n = 0;
        while (!g.atLatch() && ++n < 2400)
            g.tick({Guard, 0});
        require(g.atLatch(), "lock returns next turn");
        g.tick({Use, Use});
    }
    require(g.sand.car < 0 && r.bands == 3, "ammunition-free ride");
    r.p = Body{967, Ground};
    g.tick({Use, Use});
    require(r.relay && !r.ticket && !g.beacon(), "depart without ticket");
    r.hook[r.order[0]] = 1;
    g.linkDamage(20);
    require(r.hook[r.order[0]] == 45 && !r.paradeReward, "safety cable");
    puts("jump, reboard, missed latch, held guard, optional rescue skip and safety cable passed");
    for (int from : {3, 4, 8, Salt, Fair}) {
        r.mode = Story;
        r.step = 2;
        r.station = from;
        require(g.next(0) != from, "no route loop");
        if (from == 3 || from == 4)
            require(g.routes() == 3 && g.next(2) == Salt, "third route");
        if (from == 8)
            require(g.next(1) == Salt, "northern connection");
        if (from == Salt)
            require(g.next(1) == 5 && g.next(0) == Fair, "park bypass");
        if (from == Fair)
            require(g.next(0) == 5, "return to dispatch");
    }
    for (int lang : {0, 1}) {
        g.cfg.en = lang;
        for (Page p :
             {Page::Dispatch, Page::Reservoir, Page::Message, Page::Caravan, Page::Medals, Page::Route}) {
            g.open(p);
            WrappedText content;
            content.append(g.body().c_str(), 14, 340);
            require(!content.overflow && 75 + 20 * content.count <= layout(g).y + 4, "overlay layout");
        }
    }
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
        sandChecks();
    } catch (const std::exception &e) {
        printf("FAIL %s\n", e.what());
        return 1;
    }
}
