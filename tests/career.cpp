#include "steps.hpp"
static void training() {
    tap();
    tap();
    choose(2);
    tap();
    auto &r = g.r;
    tap(Log);
    choose(7);
    check(g.page == Page::Career && g.credit() == 1, "opening allowance");
    choose(Survey);
    tap(Back);
    check(g.credit() == 1, "cancel");
    choose(Survey);
    tap();
    check(g.credit() == 0 && r.rank[Survey] == 1, "basic survey");
    choose(Survey);
    tap();
    check(g.credit() == 0 && r.rank[Survey] == 1, "cannot overdraw");
    tap(Back);
    tap(Back);
    tap(Map);
    choose(0);
    for (int n = 0; n < 16000 && g.page != Page::Arrival; n++)
        step();
    check(g.page == Page::Arrival && r.station == 1, "first stop");
    tap();
    tap(Lamp);
    check(g.boxVisible() && !r.lamp, "survey reveals distant crate");
    hold(0, 2);
    moveTo(538);
    jumpTo(568);
    check(g.nearby() == Spot::Parcel, "reach crate on foot");
    tap();
    choose(2);
    check(g.boxVisible(), "leave intact");
    int weight = g.tonnes();
    tap();
    choose(1);
    check(r.parcel == 1 && !g.boxVisible() && g.tonnes() == weight + 9, "haul");
    tap(Log);
    choose(7);
    choose(Medic);
    check(g.rows().size() == 1, "study locked off train");
    tap(Back);
    tap(Back);
    tap(Back);
    g.board();
    Store store;
    store.dir = "career-store";
    std::filesystem::create_directories(store.dir);
    check(store.save(g) && store.load(g) && r.parcel && r.rank[Survey] == 1, "persist training and load");
    int kits = r.kits, food = r.food;
    g.embark(3);
    g.arrive();
    check(g.tonnes() == weight && r.food == food + 3 && r.kits == kits + 1 && r.deliveries == 1,
          "deliver before meal");
    check(store.save(g) && store.load(g), "arriving reload");
    choose(1);
    check(r.parcel == 0 && r.kits == kits + 1 && r.deliveries == 1, "no repeat payment");
    r.notes = 6;
    r.staff[2].helped = 1;
    check(g.credit() == 2, "log and wish");
    tap(Log);
    choose(7);
    choose(Survey);
    tap();
    check(r.rank[Survey] == 2 && g.credit() == 0, "master survey");
    r.stamps = 4;
    r.rescued = 1;
    r.evacuated = 4;
    r.deliveries = 4;
    check(g.earned() == 6, "cap");
    choose(Fighter);
    tap();
    choose(Fighter);
    tap();
    check(!g.credit() && r.rank[Fighter] == 2, "second specialty");
    for (int i = 0; i < 4; i++) {
        choose(i);
        tap(Back);
    }
    tap(Back);
    tap(Back);
    tap(Map);
    int boxes = 0;
    for (int i = 1; i < StationCount; i++) {
        r.station = i;
        r.boxes = 0;
        auto pos = g.boxPos();
        if (!pos.w)
            continue;
        boxes++;
        r.p = Body{float(pos.x), float(pos.y)};
        check(g.nearby() == Spot::Parcel && g.height(pos.x) == pos.y, "crate position");
        int parts = r.scrap, ammo = r.ammo;
        g.interact();
        g.choice = i % 2;
        g.action();
        check(!g.boxVisible() && r.ammo == ammo + 3 && r.scrap == parts + 2 && r.parcel == i % 2,
              "master salvage");
        r.parcel = 0;
        check(!g.boxVisible(), "spent crate");
    }
    check(boxes == 12, "all crate platforms");
}
static void powers() {
    Game d;
    auto &r = d.r;
    d.embark(1);
    r.speed = 39;
    r.heat = 38;
    r.power = 40;
    float base = d.balance();
    r.rank[Engineer] = 2;
    check(abs(d.balance() - base - 2) < .01f, "thermal charge");
    d.travel({Jump, Jump});
    check(r.brakeUsed && r.condition[Cab] == 100 && r.hook[Engine] < 100 && r.power > 51, "regen brake");
    d.emergency = false;
    d.travel({Jump, Jump});
    check(r.condition[Cab] < 100 && r.power < 53, "no repeated regen");
    d.embark(2);
    check(!r.brakeUsed, "next leg");
    Game m;
    m.open(Page::Play);
    m.r.rank[Medic] = 2;
    m.r.hp = 1;
    m.tick({Heal, Heal});
    check(m.r.hp == 63, "strong kit");
    m.r.crew = 6;
    m.r.staff[1].health = m.r.staff[2].health = 0;
    m.settle();
    check(m.aboard(1) && !m.aboard(2) && m.r.revived == 1, "one resuscitation");
    m.embark(4);
    m.r.station = 4;
    m.r.heater = 0;
    m.r.staff[1].health = 1;
    m.r.staff[1].fatigue = 99;
    m.settle();
    check(m.r.staff[1].health == 35 && m.aboard(1), "cold casualty");
    Game f;
    f.r.rank[Fighter] = 2;
    f.r.magazine = 0;
    f.r.ammo = 4;
    f.combatStep({Reload, Reload});
    check(f.combat.reload == 50, "speed loader");
    f.combatStep({Guard, Guard});
    check(f.guardHit(1, 12) && f.r.ammo == 4 && f.r.magazine == 4 && !f.combat.reload, "parry reload");
}
static void meal() {
    g = Game{};
    auto &r = g.r;
    r.station = 3;
    r.crew = (1 << (CrewLimit + 1)) - 2;
    r.staff[1].hunger = r.staff[2].hunger = 60;
    g.open(Page::Play);
    tap(Log);
    choose(1);
    choose(0);
    choose(6);
    choose(1);
    check(g.page == Page::Relations, "relationship sheet");
    tap();
    tap();
    choose(1);
    check(r.food == 5 && r.staff[1].hunger == 40 && r.staff[2].hunger == 40 && r.bonds[1][2] == 2 &&
              !r.bonds[1][3],
          "one meal each");
    tap(Back);
    tap(Back);
    g.embark(5);
    check(!r.shared, "seats freed");
}
static void projects() {
    constexpr int pairs[][2] = {
        {1, 3}, {2, 4}, {5, Dispatcher}, {Sentry, Physicist}, {Guide, Rigger}, {Dispatcher, Linesman}};
    for (int id = 1; id <= TeamCount; ++id)
        for (int scenario : {0, 1, 2}) {
            g = Game{};
            auto &r = g.r;
            int a = pairs[id - 1][0], b = pairs[id - 1][1];
            r.crew = (1 << a) | (1 << b);
            r.station = 3;
            r.food = 12;
            r.kits = 0;
            r.power = 50;
            r.integrity = 50;
            r.hook[Engine] = 25;
            g.open(Page::Play);
            tap(Log);
            choose(1);
            choose(0);
            check(g.teamFor(a) == id && g.teamFor(b) == id, "pair ready");
            choose(7);
            check(g.page == Page::Team, "start job");
            if (scenario == 1) {
                choose(1);
                check(!r.project && !g.teamFor(a) && r.improvised == (1 << id), "quick jobs cannot repeat");
                check(id == 1   ? r.food == 15
                      : id == 2 ? r.scrap == 7
                      : id == 3 ? r.fuel == 65
                      : id == 4 ? r.ammo == 11
                      : id == 5 ? r.water == 4
                                : r.hook[Engine] == 100,
                      "quick rewards");
                continue;
            }
            r.offline = 1 << Works;
            tap();
            check(!r.project, "requires workshop");
            r.offline = 0;
            tap();
            check(r.project == id && !g.working(a) && !g.working(b) && g.post(a) == Works, "workers committed");
            choose(3);
            check(r.staff[a].duty != Rest, "cannot reassign");
            tap(Back);
            tap(Back);
            Store store;
            store.dir = "career-store";
            check(store.save(g) && store.load(g) && r.project == id, "job checkpoint");
            g.embark(5);
            if (scenario == 2)
                g.removePerson(a, true);
            g.arrive();
            check(!r.project && r.projectReport == (scenario ? -id : id), "arrival debrief");
            check(store.save(g) && store.load(g) && g.page == Page::Arrival, "debrief checkpoint");
            choose(3);
            check(g.page == Page::TeamReport && !g.body().empty(), "open report");
            tap();
            choose(1);
            check(!r.projectReport && !g.teamFor(b), "close report");
            if (scenario == 2) {
                check(!r.completed && g.teamEnding(b).empty(), "lost partner");
                continue;
            }
            check(r.completed == (1 << id) && g.working(a) && g.working(b) && r.bonds[a][b] >= 3 &&
                      !g.teamEnding(b).empty(),
                  "completed together");
            check(id == 1   ? r.kits == 3
                  : id == 2 ? r.integrity == 75
                  : id == 3 ? r.fuel == 81
                  : id == 4 ? r.tunnelSeal == 1
                  : id == 5 ? r.water >= 6
                            : r.hook[Engine] == 100,
                  "full rewards");
        }
    puts("six partnerships, early use, completion and interrupted shifts passed");
}
static void ice() {
    g = Game{};
    auto &r = g.r;
    r.station = 4;
    g.explore();
    r.p = Body{824, float(g.height(824))};
    tap();
    check(r.relay && g.nearby() == Spot::IceTrail, "upper turnoff");
    tap();
    check(g.branch == 4, "ice branch");
    hold(Right, 95);
    check(r.hp < 100 && r.p.x < 100, "fall and tether");
    hold(0, 42);
    auto cross = [&](int crack, int dest, int sign) {
        unsigned dir = sign > 0 ? Right : Left;
        for (int i = 0; i < 200 && (crack - r.p.x) * sign > 56; i++)
            step(dir);
        step(dir | Jump, Jump);
        for (int i = 0; i < 220 && (dest - r.p.x) * sign > 22; i++)
            step(dir);
        hold(0, 42);
        check(abs(r.p.x - dest) < 10, "cross ice");
    };
    for (int i = 0; i < 3; i++) {
        cross(Lake::gaps[i], Lake::poles[i], 1);
        tap();
        check(g.warm(), "active heat");
        hold(0, 50);
    }
    tap();
    check(g.lake.towing, "hook gondola");
    auto c = std::make_unique<Canvas>();
    render(*c, g, 1.4f);
    auto frost = g;
    frost.lake.clock = 560;
    frost.r.p = Body{848, Ground};
    frost.r.inv = 0;
    int hp = frost.r.hp;
    for (int n = 0; n < 250; n++)
        frost.tick({});
    check(frost.lake.car == 920 && frost.r.hp < hp && frost.warm(), "storm locks cable and causes cold damage");
    frost.tick({Map, Map});
    frost.tick({Use, Use});
    check(frost.branch == 4 && !frost.lake.towing && frost.r.poles == 7, "retreat keeps poles only");
    for (int i = 2; i >= 0; i--) {
        cross(Lake::gaps[i], i ? Lake::poles[i - 1] : 68, -1);
        hold(0, 70);
    }
    hold(0, 940);
    check(g.nearby() == Spot::HomeLift, "cable return");
    auto old = g.balance();
    int food = r.food;
    tap();
    check(r.insulated && g.page == Page::Salvage && r.food == food + 4 && g.balance() > old, "insulation");
    tap();
    tap(Map);
    check(!g.branch && g.nearby() == Spot::IceTrail, "return to ledge");
    tap(Map);
    Store store;
    store.dir = "career-store";
    std::filesystem::create_directories(store.dir);
    check(store.save(g) && store.load(g) && r.insulated, "saved thermal felt");
    g.explore();
    r.p = Body{951, Ground};
    tap();
    check(g.branch == 2, "pump entrance intact");
    puts("icefield out and back, gondola and heating passed");
}
int main() {
    try {
        training();
        powers();
        projects();
        meal();
        ice();
        g = Game{};
        g.open(Page::About);
        choose(2);
        check(g.copy && g.rows().at(g.choice) == L"https://github.com/tqluffy/NocturneRail",
              "About copies the project URL");
        puts("driver careers, parcels and delivery checkpoints passed");
        return 0;
    } catch (...) {
        return 1;
    }
}
