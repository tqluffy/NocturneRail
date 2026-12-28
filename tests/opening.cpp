#include "steps.hpp"
static void renderRoom() {
    auto c = std::make_unique<Canvas>();
    render(*c, g, 2.2f);
    check(c->at(85, 230) != Black, "roof rendered");
}
static void chase(int option) {
    g = Game{};
    tap();
    check(g.r.roof == 1 && g.page == Page::Play, "one key start");
    renderRoom();
    hold(Right, 175);
    check(g.r.p.x == 219, "coil");
    jumpTo(331);
    moveTo(456, false);
    check(g.r.roof == 2, "clear coil");
    tap(Strike);
    Store s;
    s.dir = "opening-store";
    std::filesystem::create_directories(s.dir);
    check(s.save(g) && s.load(g) && g.r.wireHits == 1, "reload on roof");
    hold(Strike, 50);
    check(g.r.roof == 3, "wrench");
    moveTo(option == 1 ? 738 : 935, false);

    tap();
    hold(0, 141);
    check(!g.r.roof && g.r.towChoice == option && g.r.scrap == (option == 1 ? 4 : 7), "choice");
    tap();
    check(g.page == Page::Route, "cab interaction");
    choose(option - 1);
    for (int n = 0; n < 2000 && !g.danger(); n++)
        step();
    check(g.danger(), "speed sign");
    tap(g.ice() ? Down : Up);
    for (int n = 0; n < 2600 && !g.calling(); n++)
        step();
    check(g.calling() && g.r.autoDrive && g.r.trust == 1, "first safe crossing");
    moveTo(g.doorX(), false);
    tap();
    check(g.r.answer == 2 && (option == 1 ? g.r.kits == 3 : g.r.ammo == 10), "window payoff");
    for (int n = 0; n < 3000 && g.page != Page::Arrival; n++)
        step();
    check(g.page == Page::Arrival, "arrive");
    tap();
    moveTo(g.cacheX());
    tap();
    check(g.r.looted, "first cache");
    moveTo(623);
    tap();
    choose(0);
    check(g.aboard(option), "first passenger");
    moveTo(824);
    jumpTo(824);
    tap();
    check(g.r.relay, "switch");
    tap();
    check(g.branch == 6, "find inverted car");
    hold(Right, 95);
    check(g.r.p.x < 125, "red beam reset");
    for (int x : {318, 588, 858}) {
        tap(Jump);
        moveTo(x, false);
        check(g.nearby() == Spot::Seal, "switch gravity");
        if (x == 318) {
            auto c = std::make_unique<Canvas>();
            render(*c, g, 1.2f);
            check(g.inverted && g.r.p.y < Ground, "ceiling reached");
        }
        tap();
        if (x == 318) {
            tap(Map);
            tap();
            check(g.branch == 6 && g.r.seals == 1, "resume mirror");
            tap(Jump);
            hold(0, 75);
        }
    }
    tap(Jump);
    moveTo(965, false);
    tap();
    check(g.page == Page::Recorder, "Yin's voice");
    choose(option - 1);
    check(g.r.archivePart == option && g.r.weapon == option - 1, "tape consequence");
    tap(Map);
    tap(Map);
    check(s.save(g) && s.load(g) && g.r.archivePart == option, "saved recorder");
    tap(Map);
    choose(0);
    for (int i = 0; i < 4500 && g.page != Page::Inquiry; i++)
        step();
    check(g.page == Page::Inquiry && g.rows().size() == (option == 1 ? 6 : 5), "duplicate");
    if (option == 1) {
        choose(5);
        check(g.r.voicePlayed, "recording playback");
    }
    choose(g.r.echo - 1);
    check(g.r.caseState == 2, "save the real passenger");
    if (option == 1) {
        g.r.missing = 1;
        g.r.crew = 0;
        g.r.lost = 2;
        g.r.station = 8;
        g.open(Page::Returnee);
        choose(3);
        check((g.r.receipt & 4) && g.page == Page::Returnee, "compare breath without freight");
        choose(int(mix(g.r.seed + 93) % 2));
        check(g.r.rescuedId == 1, "recover missing passenger");
    }
}
int main() {
    try {
        g.files[0] = -1;
        g.files[1] = 1;
        tap();
        check(g.loadRequest && g.slot == 1 && !g.saveRequest, "continue without overwriting");
        g = Game{};
        g.files[0] = -1;
        tap();
        check(g.slot == 1 && g.r.roof, "protect old slot");
        tap(Back);
        choose(3);
        choose(1);
        choose(2);
        choose(2);
        check(g.r.roof && g.slot == 2, "custom story");
        tap(Map);
        check(!g.r.roof && !g.r.towChoice, "skip");
        chase(1);
        chase(2);
        puts("roof opening passed");
        return 0;
    } catch (...) {
        return 1;
    }
}
