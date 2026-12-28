#include "game.hpp"
#include "art.hpp"
#include "audio.hpp"
#include <cstdio>
#include <stdexcept>
using namespace rail;
static void pass(bool ok, const char *message) {
    if (!ok)
        throw std::runtime_error(message);
}
static void pick(Game &g, int i) {
    for (int k = 0; k < 18 && g.choice != i; k++)
        g.tick({Down, Down});
    pass(g.choice == i, "menu selection");
    g.tick({Use, Use});
}
static void loadout() {
    Game g;
    auto &r = g.r;
    r.scrap = 90;
    r.crew = 62;
    for (int n = 0; n < Cars - 4; n++) {
        g.openFleet();
        pick(g, r.count);
        pick(g, n);
        pass(r.count == 5 + n && g.carAt(r.p.x) == Cab, "add wagon and keep player on cab");
    }
    pass(r.count == Cars && g.limit() == 3562, "formation length");
    for (int i = 0; i < Cars; i++)
        pass(g.carAt(float(g.carX(i) + 125)) == i, "deck position");
    for (int id : {Bunk, BunkB}) {
        g.openFleet();
        pick(g, g.carIndex(id));
        pick(g, 6);
        int start = id == Bunk ? 0 : 2;
        pick(g, start);
        pick(g, start + 1);
        pick(g, 4);
        pass(g.bedOwner(id, 0) == start + 1 && g.bedOwner(id, 1) == start + 2 && r.staff[5].bed < 0,
             "berth capacity");
    }
    g.detach(Bunk, true);
    pass(r.staff[1].bed == -1 && g.bedOwner(BunkB, 0) == 3, "detach releases only lost beds");
    r.food = 10;
    for (int id : {FreightA, FreightB}) {
        g.openFleet();
        pick(g, g.carIndex(id));
        pick(g, 6);
        pick(g, 0);
        pick(g, 0);
        pick(g, 1);
        pick(g, 1);
        pick(g, 1);
        pass(r.supply[id] == 4 && r.cargo[id] == 4, "reserve capacity");
    }
    int before = r.scrap;
    g.detach(FreightB, true);
    pass(!r.cargo[FreightB] && r.cargo[FreightA] == 4 && r.scrap == before, "cargo stays in own car");
    r.food = 0;
    r.offline |= 1 << Kitchen;
    r.staff[3].duty = Rest;
    r.crew = 6;
    g.settle();
    pass(r.supply[FreightA] == 1 && r.food == 0, "only draw missing rations");
    puts("fourteen-car deck, berth capacity and independent storage passed");
}
static void faults() {
    for (int option = 0; option <= 2; option++) {
        Game g;
        auto &r = g.r;
        r.scrap = 15;
        g.openFleet();
        pick(g, r.count);
        pick(g, 3);
        r.contract = FreightA;
        g.embark(8);
        g.linkDamage(90);
        pass(g.page == Page::Coupler, "weak tail");
        g.tick({Back, Back});
        pass(g.page == Page::Coupler, "resolve before travel");
        pick(g, option);
        pass(g.page == Page::Play && r.driving, "restart after failure");
        if (option == 0)
            pass(r.hook[FreightA] == 100 && r.scrap == 10, "replace");
        if (option == 1)
            pass(r.hook[FreightA] == 48 && r.integrity == 84, "lash");
        if (option == 2)
            pass(r.count == 4 && r.contract == -1 && g.carIndex(FreightA) == -1, "abandon van");
    }
    puts("all three coupling decisions passed");
}
static void fates() {
    for (int seed = 1; seed <= 24; seed++)
        for (int error = 0; error < 2; error++) {
            Game g;
            auto &r = g.r;
            r.seed = seed;
            r.station = 8;
            r.crew = 2;
            r.missing = 3;
            r.lost = 8;
            r.contract = -2;
            g.open(Page::Returnee);
            pick(g, 2);
            auto s = g.body();
            int answer = s.find(L"左门只答") != Str::npos ? 0 : 1;
            pick(g, 3);
            pass((g.body().find(L"热印在左侧") != Str::npos) == (answer == 0), "independent clues");
            pick(g, answer ^ error);
            pass(!r.missing && g.aboard(3), "return");
            Game recheck = g;
            recheck.guest = 3;
            recheck.open(Page::Audit);
            pick(recheck, 0);
            pick(recheck, 1);
            pass(recheck.r.power == 78 && recheck.r.interviewed == 8 && recheck.r.scanned == 8,
                 "audit evidence");
            pick(recheck, 2);
            pick(recheck, 1);
            pass(!recheck.aboard(3) && !recheck.r.intruder, "recheck outcomes");
            g.finish(0);
            pass(r.ending == (error ? 3 : 0), "homecoming override");
            pick(g, 0);
            pick(g, 1);
            pass(g.page == Page::Epilogue && !g.body().empty(), "individual ending");
        }
    Game g;
    auto &r = g.r;
    r.crew = 14;
    r.staff[1].health = 0;
    r.staff[3].trust = 0;
    r.staff[1].duty = Rest;
    r.staff[3].hunger = 98;
    r.food = 0;
    g.settle();
    pass(r.left & 8, "walkout");
    r.staff[1].health = 0;
    r.staff[1].duty = Profession;
    r.staff[1].hunger = 100;
    g.settle();
    pass(r.dead & 2, "death");
    puts("48 door outcomes, passenger epilogues, death and departure passed");
}
static void knocks() {
    Game g;
    g.cfg.ambient = 0;
    for (int sign : {-1, 1}) {
        Audio a;
        a.play(Cue::DoorAnswer, float(sign));
        std::vector<short> data(140000);
        a.synth(data.data(), g, true, 70000);
        for (int side : {-1, 1}) {
            int pulses = 0;
            for (int i = 0; i < 3; i++) {
                int peak = 0, base = (side < 0 ? 24000 : 50000) + 5400 * i;
                for (int j = base; j < base + 4000; j++)
                    peak = std::max(peak, abs(int(data[2 * j + (side > 0)])));
                if (peak > 1000)
                    pulses++;
            }
            pass(pulses == (side == sign ? 2 : 3), "wrong knock channel or count");
        }
    }
    puts("stereo reply counts passed");
}
int main() {
    try {
        loadout();
        faults();
        fates();
        knocks();
    } catch (const std::exception &ex) {
        printf("FAILED %s\n", ex.what());
        return 1;
    }
}
