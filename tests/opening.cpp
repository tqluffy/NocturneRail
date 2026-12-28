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
