#include "game.hpp"
#include "art.hpp"
#include <cstdio>
#include <fstream>
#include <stdexcept>
#include <memory>
#include <set>
using namespace rail;
static int ticks = 0;
static std::ofstream tape;
static Game g;
static void check(bool b, const char *what) {
    if (!b) {
        auto &r = g.r;
        printf("FAIL %s frame=%d page=%d row=%d station=%d xy=%.1f %.1f boss=%d hp=%d\n", what, ticks,
               int(g.page), g.choice, r.station, r.p.x, r.p.y, r.boss, r.hp);
        throw std::runtime_error(what);
    }
}
static std::set<int> pages;
static void step(unsigned held = 0, unsigned press = 0) {
    if (tape.is_open())
        tape << held << " " << press << "\n";
    g.tick({held, press});
    ticks++;
    if (pages.insert(int(g.page)).second || press) {
        int savedLanguage = g.cfg.en;
        for (int en : {0, 1}) {
            g.cfg.en = en;
            auto layoutInfo = layout(g);
            WrappedText text;
            text.append(g.body().c_str(), 14, 340);
            if (g.page != Page::Play && g.page != Page::Title) {
                check(!text.overflow && 75 + 20 * text.count <= layoutInfo.y + 5, "body layout");
                for (auto &row : g.rows())
                    check(measure(row, 11) <= layoutInfo.w - 34, "row width");
            }
        }
        g.cfg.en = savedLanguage;
    }
    check(g.page != Page::Loss, "death");
}
static void tap(unsigned key = Use) {
    step(key, key);
}
static void choose(int row) {
    for (int n = 0; g.choice != row && n < 12; n++)
        tap(Down);
    check(g.choice == row, "selection");
    tap();
}
static void moveTo(int x, bool strike = true) {
    for (int n = 0; n < 920; n++) {
        float dx = x - g.r.p.x;
        if (abs(dx) < 2) {
            for (int h = 0; h < 11; h++)
                step(strike ? Strike : 0);
            return;
        }
        step((dx > 0 ? Right : Left) | (strike ? Strike : 0));
    }
    printf("walk target %d area %d\n", x, g.branch);
    check(false, "walk");
}
static void jumpTo(int x) {
    tap(Jump);
    moveTo(x);
    for (int j = 0; j < 110 && !g.r.coyote; j++)
        step(Strike);
}
static void hold(unsigned key, int n) {
    for (int i = 0; i < n; ++i)
        step(key);
}
static void extraArea(int leg) {
    moveTo(951, false);
    check(g.nearby() == Spot::Tunnel, "siding access");
    tap();
    if (!leg) {
        check(g.branch == 1, "mine");
        moveTo(192, false);
        hold(Up, 147);
        moveTo(265, false);
        check(g.nearby() == Spot::Winch, "winch");
        tap();
        moveTo(565, false);
        hold(Strike, 136);
        check(g.r.wall >= 3, "wood");
        moveTo(712, false);
        tap();
        check(g.r.survivor, "keeper");
        tap();
        moveTo(925, false);
        tap();
        check(g.r.tools & 1, "rope");
        tap();
        moveTo(485, false);
        hold(Up, 168);
        moveTo(522, false);
        tap();
        check(g.r.tools & 2, "respirator");
        tap();
    } else if (leg == 1) {
        check(g.branch == 2, "flood");
        moveTo(288, false);
        hold(Up, 93);
        hold(Down, 103);
        moveTo(581, false);
        tap();
        check(g.r.pump, "pump drained");
        moveTo(683, false);
        hold(Up, 168);
        moveTo(913, false);
        tap();
        check(g.r.tools & 4, "rotor");
        tap();
    } else {
        check(g.page == Page::Sidings, "sidings");
        choose(2);
        check(g.branch == 3, "blank platform");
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
        check(g.r.finds & 4, "nameplate");
        tap();
    }
    tap(Map);
    check(g.branch == 0 && g.r.outside, "return to junction");
}
static void duty(int id) {
    tap(Log);
    choose(1);
    choose(0);
    check(g.page == Page::Profile, "crew file");
    if (id == Watch) {
        choose(6);
        choose(0);
        check(g.r.staff[1].helped, "personal goal");
    }
    choose(id);
    tap(Back);
    tap(Back);
    check(g.r.staff[1].duty == id && g.page == Page::Play, "assigned");
}
static void equipNorth() {
    tap(Log);
    choose(3);
    choose(g.r.count);
    choose(2);
    check(g.carIndex(Bunk) >= 0, "add sleeper");
    choose(0);
    choose(6);
    choose(0);
    check(g.r.staff[1].bed == Bunk * 2, "berth assignment");
    tap(Back);
    tap(Back);
    choose(g.r.count);
    choose(3);
    check(g.carIndex(FreightA) == 0, "freight van at rear");
    choose(0);
    choose(6);
    choose(0);
    check(g.r.supply[FreightA] == 2, "load provisions");
    choose(2);
    tap(Back);
    tap(Back);
    tap(Back);
    check(g.page == Page::Play, "leave wagon controls");
}
static void shunt() {
    moveTo(259, false);
    jumpTo(281);
    moveTo(323, false);
    jumpTo(394);
    moveTo(g.noteX(), false);
    // The record and crane must each have a reachable interaction point.
    if (g.nearby() == Spot::Archive) {
        tap();
        tap();
    }
    moveTo(456, false);
    tap();
    check(g.page == Page::Crane, "crane");
    choose(0);
    for (int n = 0; n < 4 && !g.r.dispatched; n++) {
        check(g.r.magnet >= 1 && g.r.magnet <= 3, "magnet holds car");
        choose(g.r.magnet - 1);
    }
    check(g.r.dispatched, "shunting order");
    moveTo(688, false);
    tap();
    choose(0);
    check(g.r.contract == FreightA, "signed contract");
    moveTo(901, false);
    tap();
    check(g.r.cleared, "yard departure");
    tap(Map);
}
static void lureMoth() {
    moveTo(254, false);
    tap();
    check(g.page == Page::TrackLog, "tunnel log");
    tap();
    for (int wing = 0; wing < 3; wing++) {
        int rod = wing == 1 ? 695 : 372;
        if (!g.r.lamp)
            tap(Lamp);
        moveTo(rod, false);
        for (int j = 0; j < 1300 && !(g.lure && g.lockTime); j++) {
            if (g.attackTime == 82 && wing)
                tap(Jump);
            else
                step();
        }
        check(g.lure && g.lockTime, "caught light");
        if (wing == 2)
            tap(Lamp);
        moveTo(rod - 94, false);
        for (int j = 0; j < 170 && !g.stunned; j++)
            step();
        check(g.stunned, "moth grounded");
        moveTo(rod - 44, false);
        tap(Strike);
        check(g.r.wing == wing + 1, "cut wing");
    }
    check(g.page == Page::Note, "moth trophy");
    tap();
    moveTo(905, false);
    tap();
    choose(0);
    check(g.r.contract == -2, "freight paid");
    moveTo(802, false);
    tap();
    check(g.page == Page::Returnee, "two doors");
    choose(2);
    hold(0, 270);
    choose(3);
    check((g.r.receipt & 3) == 3, "both sources");
    choose(g.body().find(L"热印在右侧") != Str::npos ? 1 : 0);
    check(g.r.rescuedId && g.crewCount() == 2 && !g.r.intruder, "rescued passenger");
    moveTo(985, false);
    tap();
    tap(Map);
    check(!g.r.outside, "bore exit");
    tap(Log);
    choose(1);
    choose(1);
    choose(7);
    check(g.page == Page::Audit, "recheck at stop");
    choose(0);
    choose(3);
    tap(Back);
    tap(Back);
    if (!g.r.lamp)
        tap(Lamp);
}
static void fortRoute() {
    moveTo(307, false);
    check(g.nearby() == Spot::GunBox, "armoury cabinet");
    tap();
    tap(Cycle);
    check(g.r.ranged == 1, "scattergun");
    tap(Shot);
    tap(Reload);
    hold(0, 90);
    check(g.r.magazine == 6, "reload");
    tap(Flare);
    check(g.combat.flareTime > 0, "decoy");
    jumpTo(321);
    moveTo(345, false);
    jumpTo(415);
    moveTo(427, false);
    check(g.nearby() == Spot::Archive, "roll above gate");
    tap();
    tap();
    moveTo(517, false);
    jumpTo(580);
    moveTo(622, false);
    check(g.nearby() == Spot::Radar, "power panel");
    tap();
    check(g.r.sentryOff, "gate release");
    moveTo(778, false);
    hold(Down, 60);
    check(g.nearby() == Spot::Person, "sentry");
    tap();
    tap();
    check(g.aboard(Sentry), "recruited sentry");
    moveTo(939, false);
    tap();
    tap(Map);
    check(!g.r.outside, "leave fort");
}
static void vaultRoute() {
    moveTo(265, false);
    hold(0, 330);
    moveTo(460, false);
    check(g.r.gate, "paired door");
    for (int round = 0; round < 3; round++) {
        int blue = g.plateX(0), gold = g.plateX(1);
        for (int n = 0; n < 4 && !g.lab.exposed; n++) {
            moveTo(blue, false);
            for (int tick = 0; tick < 540; tick++) {
                if (g.lab.age >= Delay::Lag && g.occupied(g.lab.echo, 0) && tick > 275)
                    break;
                if (round && g.lab.cycle == 143)
                    tap(Jump);
                else
                    step();
            }
            moveTo(gold, false);
        }
        check(g.lab.exposed > 0, "keeper exposed");
        moveTo(gold < 600 ? 553 : 647, false);
        tap(Strike);
        check(g.r.pendulum == round + 1, "pendulum strike");
        hold(0, 48);
        if (g.r.hp < 69)
            tap(Heal);
    }
    check(g.r.guns & 4, "pulse rifle");
    tap(Cycle);
    check(g.r.ranged == 2, "equip pulse");
    moveTo(846, false);
    tap();
    tap();
    check(g.aboard(Physicist), "recruited physicist");
    moveTo(946, false);
    jumpTo(947);
    check(g.nearby() == Spot::Archive, "unaltered log");
    tap();
    tap();
    hold(Down, 70);
    check(g.nearby() == Spot::Console, "transmitter");
    tap();
    choose(0);
    tap();
    check(g.r.relay, "open east rail");
    tap(Map);
    for (int i : {Sentry, Physicist}) {
        tap(Log);
        choose(1);
        int n = 0;
        while (n < g.crewCount() && g.member(n) != i)
            ++n;
        check(n < g.crewCount(), "witness present");
        choose(n);
        choose(6);
        choose(0);
        check(g.r.staff[i].helped, "witness signed");
        tap(Back);
        tap(Back);
    }
    check(g.trueSignal(), "second thirteen unlocked");
}
static void prepareSouth() {
    tap(Log);
    choose(3);
    for (int n : {6, 7}) {
        choose(g.r.count);
        choose(n);
        check(g.carIndex(Clinic + n) >= 0, "service car");
    }
    tap(Back);
    tap(Log);
    choose(6);
    choose(0);
    check(g.r.autoFlush, "auto spray");
    tap(Back);
    tap(Log);
    choose(5);
    if (g.online(Radio) && g.r.power >= 6) {
        choose(3);
        check(g.r.forecast, "radio protection");
    }
    tap(Back);
}
static void favour(int id) {
    tap(Log);
    choose(1);
    int n = 0;
    while (n < g.crewCount() && g.member(n) != id)
        n++;
    check(n < g.crewCount(), "southern passenger");
    choose(n);
    choose(6);
    choose(0);
    check(g.r.staff[id].helped, "southern favour");
    tap(Back);
    tap(Back);
}
static void saltRoute() {
    moveTo(315, false);
    tap();
    check(g.r.valves & 1, "start lower pump");
    while (g.sand.clock % 600 != 0)
        step();
    jumpTo(330);
    jumpTo(402);
    moveTo(439, false);
    check(g.nearby() == Spot::Archive, "salt archive");
    tap();
    tap();
    moveTo(488, false);
    jumpTo(561);
    moveTo(595, false);
    check(g.nearby() == Spot::Fill, "upper pump");
    tap();
    check(g.r.valves == 3 && g.r.clues == 3, "coolant supply");
    hold(Down, 80);
    moveTo(690, false);
    tap();
    check(g.page == Page::Dispatch, "aerial");
    for (int i = 0; i < g.channel() / 10; i++)
        tap(Right);
    tap(Down);
    for (int i = 0; i < g.channel() % 10; i++)
        tap(Right);
    choose(2);
    check(g.r.linked && g.page == Page::Message, "radio rescue");
    tap();
    moveTo(768, false);
    tap();
    tap();
    check(g.aboard(Guide), "guide");
    moveTo(850, false);
    tap();
    choose(0);
    check(g.r.rescued, "convoy supplied");
    moveTo(956, false);
    tap();
    tap(Map);
    check(!g.r.outside, "salt return");
    favour(Guide);
}
static void parkRoute() {
    moveTo(279, false);
    jumpTo(295);
    jumpTo(373);
    check(g.nearby() == Spot::Archive, "park log");
    tap();
    tap();
    hold(Down, 55);
    moveTo(548, false);
    check(g.nearby() == Spot::Ride, "board gondola");
    tap();
    check(g.sand.car >= 0, "wheel carries player");
    for (int b = 0; b < 3; b++) {
        for (int n = 0; n < 1200 && !g.atLatch(); n++) {
            if (g.sand.lock == 12)
                tap(Guard);
            else if (g.sand.lock)
                step(Guard);
            else
                step();
        }
        check(g.atLatch(), "gold lock reachable");
        tap();
        check(g.r.bands == b + 1, "release lock");
    }
    hold(Down, 100);
    moveTo(766, false);
    tap();
    check(g.r.ticket, "recover ticket");
    moveTo(861, false);
    tap();
    tap();
    check(g.aboard(Rigger), "rigger");
    moveTo(967, false);
    tap();
    tap(Map);
    check(!g.r.outside, "park return");
    favour(Rigger);
    check(g.beacon(), "beacon route");
}
static void journey(int branch, int end, int passengers = 1, bool extended = false) {
    g = Game{};
    ticks = 0;
    tap();
    tap();
    choose(2);
    tap();
    check(g.page == Page::Play, "start");
    bool south = extended && end == 7;
    for (int leg = 0; leg < (south ? 10 : extended ? 8 : 4); leg++) {
        tap(Map);
        check(g.page == Page::Route, "map");
        choose(leg < 2 ? branch
                       : (extended && (leg == 2 || g.r.station == 5 || (south && g.r.station == 8)) ? 1 : 0));
        if (extended && leg == 1)
            tap(Up);
        bool fire = false;
        bool cable = false;
        for (int i = 0; g.page != Page::Arrival && i < 15000; i++) {
            if (extended && g.r.cut && !cable && g.page == Page::Play) {
                moveTo(g.faultX(), false);
                tap();
                check(g.page == Page::Junction, "repair point");
                choose(0);
                check(!g.r.cut, "restored bus");
                cable = true;
            }
            if (g.r.fire >= 0)
                fire = true;
            if (extended && leg == 1 && g.page == Page::Play && fire && g.r.fire < 0 && g.r.throttle == 3)
                tap(Down);
            if (g.page == Page::Coupler || g.page == Page::Knock)
                choose(0);
            else if (g.page == Page::Inquiry) {
                choose(3);
                tap();
                choose(passengers == 2 ? 2 : g.r.echo - 1);
            } else if (g.page == Page::Incident) {
                if (g.r.event == 8) {
                    choose(0);
                    check(g.shadeX > 0, "shadow boarding");
                    if (!g.r.lamp)
                        tap(Lamp);
                    hold(Left, 10);
                    hold(0, 295);
                    check(g.shadeX == 0 && g.glare >= 180, "torch defence");
                } else
                    choose(1);
            }

            else
                step();
        }
        if (extended && g.r.station == Fort)
            check(cable, "bus repair on foot");
        if (extended && leg == 1)
            check(fire && g.r.staff[1].fatigue >= 18, "real fire response");
        check(g.page == Page::Arrival, "train arrival");
        tap();
        check(g.r.outside, "outside");
        moveTo(g.cacheX());
        tap();
        check(g.r.looted, "crate");
        if (g.r.station == Salt) {
            saltRoute();
            continue;
        }
        if (g.r.station == Fair) {
            parkRoute();
            continue;
        }
        if (g.r.station == Fort) {
            fortRoute();
            continue;
        }
        if (g.r.station == Institute) {
            vaultRoute();
            continue;
        }
        if (g.r.station == 7) {
            shunt();
            continue;
        }
        if (g.r.station == 8) {
            lureMoth();
            if (south)
                prepareSouth();
            continue;
        }
        if (g.r.station == 6)
            break;
        auto p = g.platforms();
        moveTo(p[0].x + 25);
        jumpTo(p[0].x + 39);
        for (int k = 1; k < 4; k++) {
            int x = p[k].x + p[k].w / 2;
            moveTo(p[k - 1].x + p[k - 1].w - 10);
            jumpTo(p[k].x + 17);
            moveTo(x);
            if (x == g.noteX())
                break;
        }
        check(g.nearby() == Spot::Archive, "climb to document");
        tap();
        tap();
        if (g.page == Page::Relic)
            choose(1);
        for (int j = 0; j < 90; j++)
            step(Down | Strike);
        moveTo(623);
        check(g.nearby() == Spot::Person, "survivor");
        tap();
        choose(passengers ? 0 : 1);
        moveTo(821);
        jumpTo(824);
        check(g.nearby() == Spot::Key, "switch");
        tap();
        if (g.page == Page::Relay) {
            if (!(g.r.lamps & 1))
                choose(0);
            if (!(g.r.lamps & 4))
                choose(1);
            if (!(g.r.lamps & 2))
                choose(2);
            check(g.page == Page::Play, "interlock");
        }
        if (extended) {
            if (!leg)
                duty(Scout);
            extraArea(leg > 1 ? 2 : leg);
        }
        tap(Map);
        check(!g.r.outside, "return");
        if (extended && leg == 1)
            equipNorth();
        if (!leg) {
            moveTo(516, false);
            tap();
            check(g.page == Page::Shop, "workshop");
            choose(3);
            choose(0);
            choose(9);
            check(g.r.weapon == 1, "mod");
            if (extended) {
                duty(Watch);
                tap(Log);
                choose(3);
                choose(4);
                choose(0);
                check(g.r.count == 5, "clinic");
                choose(0);
                choose(3);
                choose(1);
                choose(3);
                check(g.adjacent(Clinic, Coach), "clinic placement");
                tap(Back);
                moveTo(g.carX(Clinic) + 120, false);
                tap();
                check(g.page == Page::CarControl, "physical facility");
                tap(Back);
                tap(Back);
                moveTo(g.carX(Engine) + 121, false);
            }
        }
    }
    for (int phase = 0; phase < 2; phase++) {
        moveTo(g.bossLamp(), false);
        tap();
        check(g.r.expose > 0, "expose");
        moveTo(phase ? 682 : 604, false);
        for (int j = 0; j < 270 && g.r.boss > 3 * (1 - phase); j++)
            step(Strike);
        check(g.r.boss == 3 * (1 - phase), "boss phase");
    }
    check(g.page == Page::Note, "boss");
    tap();
    moveTo(930, false);
    tap();
    check(g.page == Page::Terminal, "clock");
    choose(south ? g.returnOption() : extended ? 4 : end);
    check(g.page == Page::Ending, "ending");
    printf("input run %d ending=%d ticks=%d hp=%d km=%d\n", branch, g.r.ending, ticks, g.r.hp, g.r.km);
}
// Replay the same action stream with real disk checkpoints and discard the in-memory run at every stop.
static void resumeTape() {
    std::ifstream input("journey.txt");
    Input keys;
    Game play;
    Store files;
    files.dir = "journey-store";
    std::filesystem::create_directories(files.dir);
    int saves = 0;
    while (input >> keys.held >> keys.press) {
        play.tick(keys);
        bool stopping = play.saveRequest;
        files.update(play);
        if (!stopping)
            continue;
        ++saves;
        Game recovered;
        files.init(recovered, files.dir);
        check(files.load(recovered), "resume read");
        auto &r = play.r;
        auto &b = recovered.r;
        check(b.station == r.station && b.tools == r.tools && b.finds == r.finds && b.crew == r.crew &&
                  b.count == r.count && b.gear == r.gear && b.missing == r.missing &&
                  b.contract == r.contract && b.wing == r.wing && b.km == r.km && b.clues == r.clues &&
                  b.dial == r.dial && b.water == r.water && b.bands == r.bands && r.linked == b.linked,
              "stop data");
        for (int i = 0; i < r.count; i++)
            check(r.order[i] == b.order[i] && r.condition[i] == b.condition[i], "car data");
        for (int i = 1; i <= CrewLimit; i++)
            check(r.staff[i].duty == b.staff[i].duty && r.staff[i].trust == b.staff[i].trust &&
                      r.staff[i].fatigue == b.staff[i].fatigue,
                  "crew data");
        check(play.page == recovered.page, "post-load page");
        play = recovered;
    }
    check(saves == 20 && play.page == Page::Ending && play.r.ending == 7 && play.r.rescued && play.r.ticket &&
              play.r.pendulum == 3 && play.r.tools == 7 && play.r.count == 9 && play.r.wing == 3 &&
              play.r.rescuedId != 0 && play.r.staff[1].helped,
          "resume finish");
    printf("twenty real disk reloads / ending %d / tools %d / cars %d passed\n", play.r.ending, play.r.tools,
           play.r.count);
}
int main() {
    try {
        tape.open("journey.txt");
        journey(0, 7, 1, true);
        tape.close();
        resumeTape();
        journey(0, 3, 1, true);
        check(g.r.ending == 6, "second thirteen");
        journey(0, 3);
        check(g.r.ending == 5, "true ending");
        journey(1, 0);
        check(g.r.ending == 0, "dawn");
        journey(0, 0, 0);
        check(g.r.ending == 1, "empty");
        journey(1, 0, 2);
        check(g.r.ending == 3, "echo");
        journey(1, 1);
        check(g.r.ending == 2, "motion");
        journey(0, 2);
        check(g.r.ending == 4, "last train");
        for (int i = 1; i <= 256; i++) {
            g = Game{};
            g.mode = Challenge;
            g.editSeed = i;
            g.start();
            g.embark(g.next(i % 2));
            for (int j = 0; g.r.driving && j < 11000; j++)
                g.travel({});
            check(!g.r.driving && g.r.integrity > 70, "braking");
            check(g.cacheX() > 100 && g.cacheX() < 245, "cache bounds");
        }
        puts("256 seed simulations passed");
        Store s;
        s.init(g, "test-store");
        g.r.food = 1;
        check(s.save(g), "save");
        g.r.food = 2;
        check(s.save(g), "rotate");
        std::ofstream("test-store/line1.sav") << "invalid";
        check(s.load(g) && g.r.food == 1, "backup");
        check(s.save(g), "repaired");
        check(s.load(g) && g.r.food == 1, "reload");
        puts("backup recovery passed");
        g.slot = 1;
        g.r.staff[1].trust = 84;
        g.r.bonds[1][4] = 11;
        g.r.condition[Works] = 51;
        check(s.save(g) && s.load(g) && g.r.staff[1].trust == 84 && g.r.bonds[1][4] == 11 &&
                  g.r.condition[Works] == 51,
              "current checkpoint");
        g = Game{};
        g.open(Page::Keys);
        tap();
        g.bind('D');
        check(g.waiting && g.cfg.keys[0][0] == 'A', "conflict");
        g.bind('Q');
        check(g.waiting, "switch gun conflict");
        g.bind('Z');
        check(!g.waiting && g.key('Z') == Left, "rebind");
        g.open(Page::Options, 0);
        tap();
        check(g.cfg.en, "instant language");
        g.open(Page::Retrofit);
        g.r.scrap = 10;
        tap();
        check(g.fitted(0) && g.r.scrap == 6, "module");
        tap();
        check(g.r.scrap == 6, "duplicate module");
        g.mode = Endless;
        g.start();
        for (int i = 0; i < 2000; i++) {
            int a = g.next(0), b = g.next(1);
            check(a != b && a != g.r.station && b != g.r.station && a > 0 && b < StationCount,
                  "endless branch");
            g.r.station = a;
            ++g.r.step;
        }
        puts("bindings, language, upgrades and endless graph passed");
        return 0;
    } catch (...) {
        return 1;
    }
}
