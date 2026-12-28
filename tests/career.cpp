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
int main() {
    try {
        training();
        powers();
        puts("driver careers, parcels and delivery checkpoints passed");
        return 0;
    } catch (...) {
        return 1;
    }
}
