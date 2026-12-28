#include "game.hpp"
#include "story.hpp"
#include <bit>
namespace rail {
void Game::dock() {
    r.firstDock = !(r.visited & (1 << Hub));
    if (r.firstDock) {
        Dice d{mix(r.seed + 745)};
        for (int &cell : r.grid)
            cell = d.range(0, 3);
        if (litGrid() == 63)
            r.grid[0] = 0;
    } else if (r.charter) {
        if (aboard(r.charter)) {
            ++r.reunions;
            r.stamps |= 1 << r.charter;
            r.fuel += 22;
            r.food += 9;
            r.scrap += 6;
            r.trust += 2;
            r.integrity = std::min(100.f, r.integrity + 16);
            for (int i = 1; i <= CrewLimit; i++)
                if (aboard(i))
                    bond(i, r.charter, 1);
        }
        r.charter = 0;
    }
    elevator = liftTo = Ground;
}
// N E S W. A section is live only if both sockets of each joint meet.
int Game::gridMask(int n) const {
    constexpr int elbow[] = {3, 6, 12, 9};
    return elbow[r.grid[n] & 3];
}
int Game::litGrid() const {
    if (!(gridMask(0) & 8))
        return 0;
    int reached = 1;
    for (int pass = 0; pass < 6; ++pass) {
        int old = reached;
        for (int j = 0; j < 6; ++j)
            if (reached & (1 << j)) {
                int p = gridMask(j);
                if (j > 2 && (p & 1) && (gridMask(j - 3) & 4))
                    reached |= 1 << (j - 3);
                if (j < 3 && (p & 4) && (gridMask(j + 3) & 1))
                    reached |= 1 << (j + 3);
                if (j % 3 != 2 && (p & 2) && (gridMask(j + 1) & 8))
                    reached |= 1 << (j + 1);
                if (j % 3 && (p & 8) && (gridMask(j - 1) & 2))
                    reached |= 1 << (j - 1);
            }
        if (old == reached)
            break;
    }
    return reached;
}
int Game::siding(int row) const {
    for (int i = 1; i <= 4; i++)
        if (!(r.visited & (1 << i)) && row-- == 0)
            return i;
    return 0;
}
Spot Game::hubSpot() const {
    auto near = [&](int x, int y = Ground) { return abs(r.p.x - x) < 35 && abs(r.p.y - y) < 24; };
    if (near(292) || near(292, 150))
        return Spot::Lift;
    if (near(480, 150))
        return r.gridLive ? Spot::Registry : Spot::Routing;
    if (near(632, 150) && !r.read)
        return Spot::Archive;
    if (near(420) && !r.hubGrant)
        return Spot::Reserve;
    if (near(615) && available(Dispatcher))
        return Spot::Person;
    if (r.gridLive) {
        if (near(850))
            return Spot::LinkLine;
        if (near(1015, 180))
            return Spot::Registry;
        if (sisterWaiting() && near(1140, 134))
            return Spot::Family;
        if (near(1217, 134) && !r.relay)
            return Spot::HubExit;
    }
    return Spot::None;
}
void Game::hubStep(Input in) {
    if (liftTo != elevator) {
        elevator += liftTo > elevator ? 1 : -1;
        r.p = Body{292, float(elevator)};
        r.coyote = 12;
        if (liftTo == elevator)
            sound(Cue::Bell);
        return;
    }
    walk(in);
    if (!r.gridLive && r.p.x > 735)
        r.p.x = 735;
}
Str Game::hubGoal() const {
    if (liftTo != elevator)
        return tr(L"升降机运行中", L"Lift in motion");
    if (!r.gridLive)
        return r.p.y < 194 ? tr(L"接通上层联锁盘", L"Power the switchboard upstairs")
                           : tr(L"乘黄色升降机上楼 · 地面可取整备包",
                                L"Take the yellow lift. Supplies on the ground floor");
    if (sisterWaiting())
        return tr(L"东侧最高站台，有人在等方禾", L"Someone awaits Fang on the highest east platform");
    if (!r.relay)
        return tr(L"穿过闸门，登上右侧高台取通行令",
                  L"Cross the gate and climb the eastern steps for clearance");
    if (r.charter)
        return label(Map) + tr(L" 返车 · 接回 ", L" board / Collect ") + person(r.charter);
    return label(Map) + tr(L" 返车 · 联络台可开往未访站", L" board / Shuttle desk for unvisited stops");
}
void Game::hubUse() {
    switch (nearby()) {
    case Spot::Lift:
        if (elevator == liftTo) {
            elevator = r.p.y < 200 ? 150 : Ground;
            liftTo = elevator == Ground ? 150 : Ground;
            r.p = Body{292, float(elevator)};
            sound(Cue::Start);
        }
        break;
    case Spot::Routing:
        open(Page::Points);
        break;
    case Spot::Reserve:
        open(Page::HubStock);
        break;
    case Spot::Registry:
        open(Page::Ledger);
        break;
    case Spot::LinkLine:
        open(Page::Excursions);
        break;
    case Spot::HubExit:
        complete();
        r.power = 100;
        r.food += 8;
        r.fuel += 14;
        notify(label(Map) + tr(L" 返车 · 已补充燃料、口粮与电力", L" board. Refuelled, fed and recharged."));
        break;
    default:
        break;
    }
}
Str Game::hubTitle() const {
    switch (page) {
    case Page::Points:
        return tr(L"中央联锁盘", L"Central interlock");
    case Page::Excursions:
        return tr(L"联络专车", L"Rescue shuttle");
    case Page::HubStock:
        return tr(L"一次整备", L"Depot allowance");
    default:
        return tr(L"接回名册", L"Recovery roll");
    }
}
Str Game::hubBody() const {
    if (page == Page::Arrival) {
        if (r.firstDock)
            return tr(L"升降机通往上层调度室。重新接通联锁盘，找回失联的站点。",
                      L"The lift leads to Dispatch. Restore the signal grid and reconnect the missing stops.");
        return tr(L"回到枢纽。已接回 ", L"Back at Central. Recovered ") + to_wstring(r.reunions) +
               tr(L" 人。可在车内直接选线。", L". Choose a route aboard.");
    }
    if (page == Page::Points) {
        Str s =
            tr(L"上下选区，左右旋转。让左上电源依次点亮六盏灯，从右下接出。",
               L"Up/down select. Left/right rotate. Light all six from the upper left and exit bottom right.");
        if (r.gridTurns >= 7)
            s += tr(L"  提示：从左上先向下走。", L" Hint: start down.");
        return s;
    }
    if (page == Page::HubStock)
        return tr(L"仓库的手摇卷帘只能拉起一次。带走哪批物资？",
                  L"The shutter will only rise once. Which supplies will you take?");
    if (page == Page::Excursions) {
        if (r.mode == Endless)
            return tr(L"无尽调度按周期开行，不签发回程委托。",
                      L"Endless service follows the rotating schedule.");
        if (r.charter)
            return tr(L"委托已签发。下一站接回 ", L"Charter signed. Collect ") + person(r.charter) +
                   tr(L"，再返回枢纽。", L" and return here.");
        if (!siding(0))
            return tr(L"所有联络站均已到访。", L"All shuttle stops have been visited.");
        return tr(L"只能前往未访站。签发后回车选线。带人返回可得 22 油、9 粮、6 零件及车体维修。",
                  L"Unvisited stops only. Board to depart. Return with a passenger for 22 fuel, 9 food, 6 "
                  L"parts and hull repairs.");
    }
    Str s = tr(
        L"归潮复线：取回无名站牌，保存两站日志，接回失联乘客，整列通过隧道。",
        L"Restore Tidefall. Find the lost sign and both logs, recover a passenger and save the whole train. ");
    for (int i = 1; i <= 4; i++) {
        s += person(i) + L"  ";
        s += aboard(i)                ? tr(L"在车", L"aboard")
             : (r.visited & (1 << i)) ? tr(L"错过", L"absent")
                                      : tr(L"待接", L"waiting");
        s += L"     ";
    }
    return s;
}
std::vector<Str> Game::hubRows() const {
    std::vector<Str> a;
    if (page == Page::Points) {
        int lit = litGrid();
        for (int j = 0; j < 6; j++) {
            Str s = j < 3 ? L"A" : L"B";
            a.push_back(s + to_wstring(j % 3 + 1) +
                        ((lit & (1 << j)) ? tr(L"    已通电", L"    Live") : tr(L"    待接", L"    Dark")));
        }
    } else if (page == Page::HubStock) {
        a = {tr(L"路工箱    /    车况 +45，零件 +6", L"Repair crew   /   +45 hull, +6 parts"),
             tr(L"给养箱    /    15 粮，3 药箱，补满水", L"Stores   /   15 food, 3 kits, full water"),
             tr(L"牵引箱    /    燃料 +36，修复全车车钩", L"Traction   /   36 fuel, all hooks repaired")};
    } else if (page == Page::Excursions && r.mode != Endless) {
        if (r.charter)
            a.push_back(tr(L"取消专车", L"Cancel charter"));
        else
            for (int i = 0; siding(i); i++) {
                int id = siding(i);
                a.push_back(name(id) + L"    /    " + person(id) + L"   " + to_wstring(stops[id].km + 8) +
                            L" km");
            }
    }
    a.push_back(tr(L"返回", L"Back"));
    return a;
}
void Game::hubAction(int delta) {
    if (choice == int(hubRows().size()) - 1) {
        if (!delta)
            open(Page::Play);
        return;
    }
    if (page == Page::Points) {
        int &a = r.grid[choice];
        a = (a + 4 + (delta ? delta : 1)) % 4;
        ++r.gridTurns;
        sound(Cue::Click);
        if (litGrid() == 63 && (gridMask(5) & 2)) {
            r.gridLive = 1;
            open(Page::Play);
            sound(Cue::Chime);
            notify(tr(L"联锁恢复 · 东闸已开", L"Interlock restored. East gate unlocked."));
        }
        return;
    }
    if (page == Page::HubStock && !r.hubGrant) {
        r.hubGrant = choice + 1;
        if (!choice) {
            r.integrity = std::min(100.f, r.integrity + 45);
            r.scrap += 6;
        }
        if (choice == 1) {
            r.food += 15;
            r.kits += 3;
            r.water = 9;
        }
        if (choice == 2) {
            r.fuel += 36;
            for (int &h : r.hook)
                h = 100;
        }
        sound(Cue::Item);
    } else if (page == Page::Excursions) {
        r.charter = r.charter ? 0 : siding(choice);
        sound(Cue::Wire);
    }
    open(Page::Play);
}
} // namespace rail
