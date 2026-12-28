#include "game.hpp"
#include <bit>
namespace rail {
bool Game::tidefall() const {
    return (r.finds & 4) && r.recovered == 1 && (r.stamps & r.crew) && (r.notes & (1 << Hub)) &&
           (r.notes & (1 << Ridge)) && aboard(Dispatcher) && aboard(Linesman) && r.staff[Dispatcher].helped &&
           r.staff[Linesman].helped && r.caseState != 1 && !r.intruder;
}
void Game::divide() {
    rescue = {};
    r.split = std::max(2, r.count / 2);
    r.rear = r.trapped = r.evacuated = r.bridge = r.rock = r.shortcut = r.recovered = r.savedStock = 0;
    int broken = r.order[r.split - 1];
    r.hook[broken] = 0;
    r.condition[broken] = std::max(0, r.condition[broken] - 18);
    for (int i = 1; i <= CrewLimit; i++)
        if (aboard(i)) {
            auto &s = r.staff[i];
            if (s.x < junctionX()) {
                r.trapped |= 1 << i;
                s.x = clampf(s.x, 52, float(junctionX() - 106));
                s.health = std::max(1, s.health - 12);
            } else
                s.x = std::max(s.x, float(junctionX() + 32));
        }
    r.p = Body{float(junctionX() + 60), Ground};
    sound(Cue::Brake);
}
bool Game::canShed() const {
    if (!r.split)
        return false;
    for (int j = 0; j < r.split; j++)
        if (r.order[j] < Clinic)
            return false;
    return true;
}
int Game::winchCost() const {
    return std::max(1, 4 - int(working(2)) - int(working(Rigger)) - int((r.tools & 1) != 0));
}
int Game::ropeMeter() const {
    return 120 - abs(120 - rescue.wind);
}
void Game::rejoin(int method) {
    int count = r.split;
    if (!count)
        return;
    r.split = r.rear = 0;
    r.outside = 0;
    if (method == 2) {
        r.abandoned |= r.trapped;
        for (int id = 1; id <= CrewLimit; id++)
            if (stranded(id))
                removePerson(id, false);
        for (int j = 0; j < count; j++)
            detach(r.order[0], true);
        r.recovered = 2;
    } else {
        r.hook[r.order[count - 1]] = method ? 55 : 100;
        r.integrity = std::min(100.f, r.integrity + (method ? 6 : 16));
        r.recovered = 1;
    }
    r.trapped = 0;
    r.trust += method == 2 ? -1 : 2;
    r.power = std::min(100.f, r.power + 32);
    r.fuel += 18;
    r.food += 8;
    r.relay = r.cleared = 1;
    for (int id = 1; id <= CrewLimit; id++)
        if (aboard(id))
            r.staff[id].x = float(carX(Coach) + 22 + 17 * id);
    board();
    sound(Cue::Latch);
    notify(method == 2 ? tr(L"安全链已切断。前车获准离站。", L"Safety chain cut. Front section cleared.")
                       : tr(L"两段列车重新连接。请清点乘客。", L"Train reconnected. Count the passengers."),
           440);
}
Spot Game::ridgeSpot() const {
    auto near = [&](float x, int y = Ground) { return abs(r.p.x - x) < 34 && abs(r.p.y - y) < 28; };
    if (!r.outside) {
        if (!r.rear)
            return near(float(junctionX() + 60)) ? Spot::Ramp : Spot::None;
        for (int i = 1; i <= CrewLimit; i++)
            if (stranded(i) && near(r.staff[i].x))
                return Spot::Evacuate;
        if (near(float(junctionX() - 24)))
            return Spot::Tow;
        for (int j = 0; j < r.split; ++j) {
            int id = r.order[j];
            if (freight(id) && near(float(carX(id) + 123)) && (r.supply[id] || r.cargo[id]))
                return Spot::Luggage;
        }
        return Spot::None;
    }
    if (near(68))
        return Spot::Return;
    if (!r.looted && near(float(cacheX())))
        return Spot::Cache;
    if (!r.read && near(397, 170))
        return Spot::Archive;
    if (!r.bridge && near(470, 170))
        return Spot::BrakePost;
    if (near(435) && (r.tools & 1))
        return Spot::Traverse;
    if (r.shortcut && near(148))
        return Spot::CableCar;
    if (r.rock >= 2 && available(Linesman) && near(1258))
        return Spot::Person;
    if (near(1450) && r.split)
        return Spot::RearHatch;
    return Spot::None;
}
Str Game::ridgeGoal() const {
    if (!r.split)
        return label(Map) + tr(L" 返回列车", L" board train");
    if (!r.outside && !r.rear)
        return label(Map) + tr(L" 离车救援 · 后车失联", L" begin rescue / Rear section missing");
    if (r.rear) {
        if (r.trapped)
            return tr(L"向左搜救 · 受困人数 ", L"Search left. Trapped ") +
                   to_wstring(std::popcount(unsigned(r.trapped)));
        return tr(L"可搬出货物，再到后车最右端接钩", L"Recover cargo, then use the winch on the right");
    }
    if (!r.bridge)
        return tr(L"跳上栈桥，拉动黄色升闸杆", L"Climb the gantry. Pull the amber lever");
    if (r.rock < 2) {
        if (rescue.lock)
            return tr(L"红圈已锁定！撤开或闪避", L"Strike locked! Move clear or dash");
        return tr(L"跑向裂墙引它撞击，或投诱光弹   ", L"Bait a charge against the cracked wall   ") +
               to_wstring(r.rock) + L"/2";
    }
    return tr(L"前往右侧后车舱门 · 闪灯标记被困者", L"Board the rear section. Look for flashing lamps");
}
void Game::ridgeUse() {
    switch (nearby()) {
    case Spot::Ramp:
        explore();
        return;
    case Spot::BrakePost:
        r.bridge = 1;
        sound(Cue::Start);
        return;
    case Spot::Traverse:
        r.p = Body{435, 170};
        r.coyote = 12;
        sound(Cue::Latch);
        return;
    case Spot::CableCar:
        r.p = Body{1388, Ground};
        sound(Cue::Start);
        return;
    case Spot::RearHatch:
        r.shortcut = 1;
        r.outside = 0;
        r.rear = 1;
        combat = {};
        r.p = Body{float(junctionX() - 45), Ground};
        r.attack = r.dodge = 0;
        open(Page::Play);
        sound(Cue::Wire);
        saveRequest = true;
        notify(tr(L"已记录 · 向左检查每节车，右端可操作绞车", L"Checkpoint. Search left. Winch on your right."),
               350);
        return;
    case Spot::Tow:
        rescue.wind = rescue.teeth = 0;
        open(Page::WinchDesk);
        return;
    case Spot::Evacuate:
        for (int i = 1; i <= CrewLimit; ++i)
            if (stranded(i) && abs(r.staff[i].x - r.p.x) < 34) {
                rescue.selected = i;
                open(Page::Extraction);
                return;
            }
        break;
    case Spot::Luggage:
        rescue.selected = carAt(r.p.x);
        open(Page::CargoLift);
        return;
    default:
        break;
    }
}
void Game::ridgeWalk(Input in) {
    auto &a = rescue;
    auto &p = r.p;
    a.clock = (a.clock + 1) % 840;
    walk(in);
    if (!r.bridge && p.x > 542)
        p.x = 542;
    if (r.rock >= 2)
        return;
    p.x = std::min(987.f, p.x);
    if (a.attack > 0)
        --a.attack;
    if (a.stun > 0) {
        --a.stun;
        return;
    }
    if (a.lock) {
        --a.lock;
        if (!a.lock) {
            a.beast = float(a.point);
            a.stun = 132;
            a.attack = 28;
            if (abs(p.x - a.point) < 63 && p.y > 217)
                injure(21);
            if (a.point >= 946) {
                ++r.rock;
                sound(Cue::Latch);
                if (r.rock == 2) {
                    r.shortcut = 1;
                    r.scrap += 3;
                    r.food += 4;
                    notify(tr(L"裂墙崩塌 · 检修车捷径已通", L"Wall down. Trolley shortcut opened."));
                } else
                    notify(tr(L"裂缝扩大，再引它撞一次", L"One more hit will break the wall."));
            } else
                sound(Cue::Hit);
        }
        return;
    }
    bool flare = combat.flareTime > 0 && combat.fx > 570 && combat.fy >= 264;
    bool shot = shoot(in);
    if ((in.down(Strike) || in.tap(Strike)) && !r.attack) {
        r.attack = 43;
        sound(Cue::Swing);
    }
    bool noise = p.x > 543 && (shot || (p.y >= 263 && (abs(p.vx) > 93 || r.attack > 0)));
    if (flare || noise)
        a.alarm = std::min(100, a.alarm + (flare ? 3 : 2));
    else
        a.alarm = std::max(0, a.alarm - 1);
    float target = flare ? combat.fx : noise ? p.x : 733 + ir(119 * sin(a.clock * .016f));
    a.beast += clampf(target - a.beast, -1.4f, 1.4f);
    if (a.alarm >= 100) {
        a.point = clampi(ir(flare ? combat.fx : p.x), 572, 985);
        if (flare)
            combat.flareTime = 0;
        a.lock = 112;
        a.alarm = 0;
        sound(Cue::Warning, (a.beast - p.x) / 450);
    }
}
Str Game::rescueTitle() const {
    if (page == Page::Extraction)
        return person(rescue.selected) + tr(L"   /   受困", L"   /   Trapped");
    if (page == Page::CargoLift)
        return carName(rescue.selected);
    if (page == Page::Sacrifice)
        return tr(L"放弃后车", L"Abandon rear cars");
    if (page == Page::Capstan)
        return tr(L"手摇绞盘", L"Hand winch");
    return tr(L"重新接车", L"Recover train");
}
Str Game::rescueBody() const {
    Str report = tr(L"后车 ", L"Rear cars ") + to_wstring(r.split) + tr(L"    受困 ", L"   Trapped ") +
                 to_wstring(std::popcount(unsigned(r.trapped)));
    if (page == Page::Arrival)
        return tr(L"塌方扯断车钩。下车穿过废弃隧道，寻找后车。",
                  L"A slide split the train. Cross the tunnel to reach the rear. ") +
               report;
    if (page == Page::Sacrifice)
        return report + tr(L"。未撤离乘客会失踪，未搬运物资和后车会永久丢失。",
                           L". Remaining passengers, freight and rear cars will be lost.");
    if (page == Page::Extraction)
        return tr(L"被座椅卡住。可以原地包扎，或直接护送回前车。",
                  L"Pinned under a seat. Treat them here or escort them back now.");
    if (page == Page::CargoLift)
        return tr(L"可转移到前车的口粮 ", L"Food available ") + to_wstring(r.supply[rescue.selected]) +
               tr(L"   零件 ", L"   Parts ") + to_wstring(r.cargo[rescue.selected]);
    if (page == Page::Capstan)
        return tr(L"指针进入金色区域时按确认。连续拉紧三齿即可。错过可以重试。",
                  L"Press confirm in the amber zone. Seat three teeth to close the link. Retry freely.");
    return report + tr(L"    零件 ", L"   Parts ") + to_wstring(r.scrap) +
           (canShed() ? tr(L"。可弃车。", L". Detachment possible.")
                      : tr(L"。后车含基础车辆，必须拖回。", L". Essential cars must be recovered."));
}
std::vector<Str> Game::rescueRows() const {
    auto back = tr(L"返回", L"Back");
    if (page == Page::Extraction)
        return {tr(L"包扎并护送   /   1 药箱", L"Treat and escort   /   1 kit"), tr(L"直接护送", L"Escort now"),
                back};
    if (page == Page::Sacrifice)
        return {back, tr(L"切断余索，永久放弃后车", L"Cut cable and abandon for good")};
    if (page == Page::CargoLift)
        return {tr(L"搬走全部物资", L"Transfer everything"), back};
    if (page == Page::Capstan)
        return {tr(L"锁紧一齿", L"Engage tooth"), back};
    std::vector<Str> out = {tr(L"使用备用车钩   /   零件 ", L"Fit coupling   /   parts ") +
                                to_wstring(winchCost()),
                            tr(L"手摇牵引   /   不耗物资", L"Hand winch   /   no cost")};
    if (canShed())
        out.push_back(tr(L"考虑放弃后车", L"Consider abandoning cars"));
    out.push_back(back);
    return out;
}
void Game::rescueAction() {
    if (page == Page::Sacrifice) {
        if (!choice)
            open(Page::WinchDesk);
        else if (canShed())
            rejoin(2);
        return;
    }
    if (choice == int(rescueRows().size()) - 1) {
        open(page == Page::Capstan ? Page::WinchDesk : Page::Play);
        return;
    }
    if (page == Page::Extraction) {
        int id = rescue.selected;
        auto &s = r.staff[id];
        if (!choice && !r.kits) {
            notify(tr(L"药箱不足", L"No kits left."));
            return;
        }
        if (!choice) {
            --r.kits;
            s.health = std::min(100, s.health + 48);
        }
        s.x = float(junctionX() + 69);
        s.trust = std::min(100, s.trust + 12);
        r.trapped &= ~(1 << id);
        r.evacuated |= 1 << id;
        r.trust++;
    } else if (page == Page::CargoLift) {
        int id = rescue.selected;
        r.savedStock += r.cargo[id] + r.supply[id];
        r.scrap += r.cargo[id];
        r.food += r.supply[id];
        r.cargo[id] = r.supply[id] = 0;
    } else if (page == Page::Capstan) {
        int tolerance = (r.tools & 1 || working(Rigger) || cfg.assist) ? 30 : 17;
        if (abs(ropeMeter() - 60) > tolerance) {
            notify(tr(L"棘爪滑开，等待下一次", L"Pawl slipped. Wait for the next pass."), 86);
            return;
        }
        rescue.wind = 0;
        sound(Cue::Latch);
        if (++rescue.teeth >= 3)
            rejoin(1);
        return;
    } else {
        if (choice == 2) {
            open(Page::Sacrifice);
            return;
        }
        if (r.trapped) {
            notify(tr(L"先向左逐一撤出受困乘客", L"Search left and evacuate the passengers first."));
            return;
        }
        if (!choice) {
            int n = winchCost();
            if (r.scrap < n) {
                notify(tr(L"零件不足，可手摇牵引", L"Use the hand winch if short on parts."));
                return;
            }
            r.scrap -= n;
            rejoin(0);
        } else
            open(Page::Capstan);
        return;
    }
    open(Page::Play);
    sound(Cue::Bell);
    saveRequest = true;
}
} // namespace rail
