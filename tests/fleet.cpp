#include "game.hpp"
#include <cstdio>
#include <stdexcept>
#include <algorithm>
#include <set>
#include "art.hpp"
using namespace rail;
static void require(bool test, const char *msg) {
    if (!test)
        throw std::runtime_error(msg);
}
static void choose(Game &g, int row) {
    for (int j = 0; g.choice != row && j < 11; j++)
        g.tick({Down, Down});
    require(g.choice == row, "bad cursor");
    g.tick({Use, Use});
}
int main() {
    try {
        Game g;
        auto &r = g.r;
        g.start();
        choose(g, 0);
        g.tick({Log, Log});
        choose(g, 3);
        require(g.page == Page::Fleet, "journal");
        choose(g, 4);
        choose(g, 2);
        require(r.count == 5 && g.carAt(r.p.x) == Cab && g.tonnes() == 118, "add sleeper");
        choose(g, 0);
        choose(g, 3);
        require(r.order[1] == Bunk && g.adjacent(Engine, Bunk), "shunt");
        choose(g, 1);
        choose(g, 4);
        require(r.count == 4 && r.scrap == 2, "salvage");
        puts("initial stock coupling, shunt and salvage via input passed");
        r.scrap = 80;
        for (int j = 0; j < 3; j++) {
            choose(g, r.count);
            choose(g, j);
        }
        require(g.tonnes() == 148, "weight");
        for (int j = 0; j < 6; j++)
            r.order[j] = j >= 3 ? j + 1 : j;
        int arrangements = 0;
        do {
            for (int id = 0; id < r.count; id++)
                require(g.carAt(float(g.carX(id) + 100)) == id, "car indexing");
            require(g.carAt(float(g.doorX())) == Coach && g.carAt(float(g.limit())) == Cab, "boarding");
            arrangements++;
        } while (std::next_permutation(r.order, r.order + 6));
        require(arrangements == 720, "all permutations");
        printf("%d formations checked\n", arrangements);
        for (int en : {0, 1}) {
            g.cfg.en = en;
            for (Page p :
                 {Page::Fleet, Page::CarControl, Page::Profile, Page::Manifest, Page::Testimony, Page::Depot}) {
                for (int i = 1; i <= 5; i++) {
                    g.open(p);
                    g.guest = i;
                    g.selected = i;
                    r.crew = 62;
                    WrappedText w;
                    w.append(g.body().c_str(), 14, 340);
                    require(!w.overflow && 75 + w.count * 20 <= layout(g).y + 4, "text layout");
                }
            }
        }
        g = Game{};
        g.start();
        g.embark(2);
        g.tick({Up, Up});
        for (int i = 0; i < 1700 && r.fire < 0; i++)
            g.tick({});
        require(r.fire == Engine, "ignition");
        auto unattended = g;
        for (int i = 0; i < 843; i++)
            unattended.fireStep();
        require(unattended.r.fire == Works && (unattended.r.offline & 1), "propagation");
        g.tick({Log, Log});
        choose(g, 3);
        choose(g, 0);
        choose(g, 0);
        require(r.fire == -1 && !g.online(Engine), "isolate");
        g = Game{};
        g.start();
        r.crew = 2;
        r.staff[1].duty = Watch;
        g.embark(2);
        g.tick({Up, Up});
        for (int i = 0; i < 1800; i++)
            g.tick({});
        require(r.tripped && r.fire == -1 && r.staff[1].fatigue >= 18, "watch");
        puts("overheat, propagation, remote breaker and active fire watch passed");
        g = Game{};
        g.start();
        r.food = 10;
        r.crew = 6;
        r.hp = 40;
        r.staff[1].duty = Rest;
        r.staff[1].fatigue = 90;
        g.settle();
        require(r.hp == 40 && r.staff[1].fatigue == 42, "rest");
        r.staff[1].duty = Profession;
        g.settle();
        require(r.hp == 54, "doctor on duty");
        r.count = 5;
        r.order[3] = Clinic;
        r.order[4] = Cab;
        g.settle();
        require(r.hp == 82 && r.food == 1, "clinic by coach");
        require(r.staff[1].duty == Rest, "exhausted medic rests");
        r.offline = 1 << Clinic;
        g.settle();
        require(r.hp == 68 && r.staff[1].hunger == 39, "outage and hunger");
        puts("post conditions, meals, fatigue and adjacency passed");
        g = Game{};
        g.start();
        g.embark(1);
        for (int i = 0; i < 400; ++i)
            g.tick({});
        int stopping = g.brakingMeters();
        float remaining = r.meters;
        g.tick({Jump, Jump});
        require(g.emergency && r.condition[Cab] < 100 && g.brakingMeters() < stopping, "emergency");
        for (int i = 0; i < 300; i++)
            g.tick({});
        require(!g.emergency && r.speed == 0 && remaining - r.meters < stopping, "stop short");
        g.tick({Up, Up});
        require(r.speed > 0, "restart");
        for (int seed = 1; seed <= 128; seed++) {
            g = Game{};
            r.count = 7;
            r.order[3] = Bunk;
            r.order[4] = Kitchen;
            r.order[5] = Clinic;
            r.order[6] = Cab;
            r.crew = 62;
            r.condition[Cab] = seed % 101;
            r.gear = seed % 32;
            r.power = float(seed % 43);
            g.embark(1 + seed % 6);
            for (int j = 0; j < 14000 && r.driving; j++)
                g.travel({});
            require(!r.driving && r.integrity > 0, "heavy consist");
        }
        puts("emergency, restart and 128 heavy trains passed");
        g = Game{};
        r.crew = 10;
        r.food = 2;
        r.event = 6;
        g.open(Page::Incident);
        choose(g, 0);
        require(r.food == 0 && r.bonds[1][3] == 2, "share watch");
        g.enterBranch(2);
        r.outside = 1;
        for (int i = 0; i < 120; i++)
            g.tick({Right, 0});
        for (int i = 0; i < 650; i++)
            g.tick({});
        require(r.hp < 100 && r.p.x < 145 && g.air == 1200, "oxygen rescue");
        g.tick({Map, Map});
        require(!g.branch, "escape");
        puts("shift dispute and underwater escape passed");
    } catch (const std::exception &e) {
        printf("FAIL %s\n", e.what());
        return 1;
    }
}
