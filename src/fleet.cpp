#include "game.hpp"
#include <bit>
namespace rail {
namespace {
constexpr Text names[] = {{L"动力车", L"Power car"}, {L"工务车", L"Workshop"},  {L"客车", L"Coach"},
                          {L"驾驶室", L"Cab"},       {L"医疗车", L"Infirmary"}, {L"厨房车", L"Galley"},
                          {L"卧铺车", L"Sleeper"}};
constexpr Text purpose[] = {
    {L"与工务车相邻时三挡散热更快。", L"Beside the workshop, high gear runs cooler."},
    {L"供电时能修造。靠近动力车可帮助散热。", L"Needs power for crafting. Helps cool the power car next door."},
    {L"停电影响休息，重影会趁黑损伤车体。", L"Power cuts disrupt rest. Echoes damage a dark coach."},
    {L"车况影响制动，自动信号识别需要供电。", L"Wear impairs braking. Signal automation needs power."},
    {L"每站恢复司机与乘客生命。紧邻客车效果加倍。",
     L"Heals everyone at stops. Double effect beside the coach."},
    {L"每站供应两份热餐。与动力车相邻可多供一份。", L"Two meals per stop, plus one beside the power car."},
    {L"每站为全员减疲劳。紧邻动力车会被噪声干扰。",
     L"Reduces fatigue each stop. Engine noise next door halves recovery."}};
constexpr int mass[] = {33, 22, 19, 26, 16, 14, 18};
constexpr int cost[] = {0, 0, 0, 0, 6, 5, 4};
} // namespace
Str Game::carName(int id) const {
    return tr(names[id]);
}
int Game::carIndex(int id) const {
    for (int i = 0; i < r.count; i++)
        if (r.order[i] == id)
            return i;
    return -1;
}
int Game::carX(int id) const {
    int x = 0;
    for (int i = 0; i < r.count; i++) {
        if (r.order[i] == id)
            return x;
        x += r.order[i] == Engine ? 320 : 255;
    }
    return -2048;
}
int Game::carAt(float x) const {
    int end = 0;
    for (int i = 0; i < r.count; i++) {
        end += r.order[i] == Engine ? 320 : 255;
        if (x < end)
            return r.order[i];
    }
    return Cab;
}
bool Game::adjacent(int a, int b) const {
    int i = carIndex(a), j = carIndex(b);
    return i >= 0 && j >= 0 && abs(i - j) == 1;
}
bool Game::online(int id) const {
    return carIndex(id) >= 0 && !(r.offline & (1 << id)) && r.fire != id && r.condition[id] > 0 && r.power > 0;
}
int Game::tonnes() const {
    int n = 5 * crewCount() + 2 * std::popcount(unsigned(r.gear));
    for (int i = 0; i < r.count; i++)
        n += mass[r.order[i]];
    return n;
}
float Game::balance() const {
    float rate = (r.speed > 45 ? 1.5f : 0) + (working(4) ? 1.f : 0);
    if (!(r.offline & 1) && r.condition[Engine] > 0 && r.fire != Engine) {
        if (fitted(0))
            rate += .95f;
        if (r.tools & 4)
            rate += .65f;
    } else
        rate *= .38f;
    for (int i = 0; i < r.count; i++) {
        int id = r.order[i];
        if (!online(id))
            continue;
        if (r.lights)
            rate -= .335f;
        if (id >= Clinic)
            rate -= .22f;
        if (r.heater && (id == Coach || id == Bunk))
            rate -= id == Coach ? .9f : .25f;
    }
    return rate;
}
void Game::openFleet() {
    selected = r.outside ? Coach : carAt(r.p.x);
    open(Page::Fleet, carIndex(selected));
}
Str Game::fleetBody() const {
    if (page == Page::Depot)
        return tr(L"尾部加挂，驾驶室固定在车头。零件 ", L"Couple at the rear. Cab stays in front. Parts ") +
               to_wstring(r.scrap);
    if (page == Page::Fleet) {
        int d = r.driving ? ir(balance() * 10) : 0;
        return to_wstring(tonnes()) + L" t     " + tr(L"电池 ", L"Cell ") + to_wstring(ir(r.power)) + L"%   " +
               (d < 0 ? L"−" : L"+") + to_wstring(abs(d) / 10) + L"." + to_wstring(abs(d) % 10) + L"/s    " +
               tr(L"零件 ", L"Parts ") + to_wstring(r.scrap);
    }
    return to_wstring(mass[selected]) + L" t   " + tr(L"车况 ", L"Condition ") +
           to_wstring(r.condition[selected]) + L"%    " + tr(purpose[selected]);
}
std::vector<Str> Game::fleetRows() const {
    std::vector<Str> out;
    if (page == Page::Fleet) {
        for (int i = 0; i < r.count; i++) {
            int id = r.order[i];
            Str state = r.fire == id ? tr(L"起火", L"FIRE")
                        : online(id) ? tr(L"运转", L"Live")
                                     : tr(L"停机", L"Offline");
            out.push_back(to_wstring(r.count - i) + L"    " + carName(id) + L"      " +
                          to_wstring(r.condition[id]) + L"%     " + state);
        }
        out.push_back(tr(L"加挂车厢", L"Attach a car"));
    } else if (page == Page::Depot) {
        for (int id = Clinic; id < Cars; id++)
            out.push_back(carName(id) + L"    " +
                          (carIndex(id) >= 0 ? Str(tr(L"已连接", L"Coupled"))
                                             : to_wstring(cost[id]) + tr(L" 零件", L" parts")));
    } else {
        out = {r.offline & (1 << selected) ? tr(L"接通电路", L"Reconnect circuit")
                                           : tr(L"切断电路", L"Cut circuit"),
               tr(L"修理 +50    /    1 零件", L"Repair +50    /    1 part"),
               tr(L"向车尾移动一节", L"Shift towards rear"), tr(L"向车头移动一节", L"Shift towards cab")};
        if (selected >= Clinic)
            out.push_back(tr(L"拆卸    /    回收 2 零件", L"Salvage car   /   2 parts"));
    }
    out.push_back(tr(L"返回", L"Back"));
    return out;
}
void Game::fleetAction() {
    if (choice == int(fleetRows().size()) - 1) {
        if (page == Page::Fleet)
            open(Page::Play);
        else
            openFleet();
        return;
    }
    if (r.outside) {
        notify(tr(L"请先登车", L"Board first."));
        return;
    }
    if (page == Page::Fleet) {
        if (choice == r.count)
            open(Page::Depot);
        else {
            selected = r.order[choice];
            open(Page::CarControl);
        }
        return;
    }
    if (page == Page::CarControl && choice == 0) {
        r.offline ^= 1 << selected;
        if (r.fire == selected && (r.offline & (1 << selected)))
            extinguish(-1);
        sound(Cue::Click);
        return;
    }
    if (page == Page::CarControl && choice == 1) {
        if (!r.scrap || r.condition[selected] >= 100 || r.fire == selected) {
            notify(tr(L"需要零件、损坏且无火的车厢", L"Needs a part and a damaged car free of fire."));
            return;
        }
        r.condition[selected] = std::min(100, r.condition[selected] + 50);
        --r.scrap;
        sound(Cue::Item);
        return;
    }
    if (r.driving || r.fire >= 0) {
        notify(tr(L"停稳并灭火后才能编组", L"Stop and clear fires before shunting."));
        return;
    }
    int current = carAt(r.p.x);
    float offset = r.p.x - carX(current);
    if (page == Page::Depot) {
        int id = choice + Clinic;
        if (carIndex(id) >= 0 || r.scrap < cost[id]) {
            notify(tr(L"已连接或零件不足", L"Already coupled or short on parts."));
            return;
        }
        r.scrap -= cost[id];
        for (int i = r.count; i > 0; i--)
            r.order[i] = r.order[i - 1];
        r.order[0] = id;
        r.count++;
        r.condition[id] = 100;
        r.offline &= ~(1 << id);
        selected = id;
    } else {
        int pos = carIndex(selected);
        if (choice == 4 && selected >= Clinic) {
            if (current == selected) {
                current = Coach;
                offset = 101;
            }
            for (int i = pos; i + 1 < r.count; i++)
                r.order[i] = r.order[i + 1];
            r.order[--r.count] = -1;
            r.scrap += 2;
            selected = current;
        } else {
            int dst = pos + (choice == 2 ? -1 : 1);
            if (selected == Cab || dst < 0 || dst >= r.count - 1) {
                notify(tr(L"已到端点，驾驶室不可移动", L"End of consist. Cab is fixed."));
                return;
            }
            std::swap(r.order[pos], r.order[dst]);
        }
    }
    r.p.x = clampf(carX(current) + offset, 36, float(limit()));
    r.p.vx = 0;
    for (int i = 1; i <= 5; i++)
        if (aboard(i))
            r.staff[i].x = float(carX(Coach) + 24 + i * 27);
    open(Page::Fleet, carIndex(selected));
    sound(Cue::Brake);
}
void Game::extinguish(int by) {
    if (r.fire < 0)
        return;
    r.heat = 38;
    r.fire = -1;
    r.blaze = 0;
    sound(Cue::Brake);
    if (by > 0) {
        r.staff[by].fatigue = std::min(100, r.staff[by].fatigue + 18);
        ++r.trust;
        notify(person(by) + tr(L" 扑灭了火情 · 信任 +1", L" put out the fire. Trust +1."));
    } else
        notify(by == 0 ? tr(L"火已扑灭", L"Fire extinguished.")
                       : tr(L"断电止火 · 修好后记得合闸", L"Fire isolated. Restore power after repairs."));
}
void Game::fireStep() {
    if (!r.tripped && r.heat > 74 && online(Engine)) {
        r.fire = Engine;
        r.tripped = 1;
        r.blaze = 0;
        notify(tr(L"动力车起火！赶往火场或在日志的列车编组内断电",
                  L"Power car fire! Reach it or cut its circuit in the log."),
               480);
        sound(Cue::Warning);
    }
    if (r.fire < 0)
        return;
    int id = r.fire;
    ++r.blaze;
    if (r.blaze % 120 == 0) {
        r.condition[id] = std::max(0, r.condition[id] - 6);
        r.integrity -= 1.25f;
        for (int i = 1; i <= 5; i++)
            if (aboard(i) && carAt(r.staff[i].x) == id)
                r.staff[i].health = std::max(0, r.staff[i].health - 4);
    }
    if (r.blaze >= 840) {
        int pos = carIndex(id);
        r.offline |= 1 << id;
        for (int k : {1, -1})
            if (pos + k >= 0 && pos + k < r.count) {
                int other = r.order[pos + k];
                if (online(other)) {
                    r.fire = other;
                    r.blaze = 0;
                    sound(Cue::Warning);
                    notify(carName(other) + tr(L" 被引燃", L" caught fire."));
                    return;
                }
            }
        extinguish(-1);
    }
}
} // namespace rail
