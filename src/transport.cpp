#include "game.hpp"
namespace rail {
int Game::bedOwner(int id, int berth) const {
    for (int i = 1; i <= CrewLimit; i++)
        if (aboard(i) && r.staff[i].bed == id * 2 + berth)
            return i;
    return 0;
}
int Game::freeWagon() const {
    for (int id : {FreightA, FreightB})
        if (carIndex(id) >= 0 && !r.cargo[id] && !r.supply[id] && r.contract != id)
            return id;
    return -1;
}
void Game::detach(int id, bool broken) {
    int pos = carIndex(id);
    if (id < Clinic || pos < 0)
        return;
    if (id == Ward)
        leaveWard(0);
    if (id == Greenhouse)
        clearGarden();
    int current = carAt(r.p.x);
    float offset = r.p.x - carX(current);
    if (current == id) {
        current = Coach;
        offset = 110;
    }
    if (r.fire == id) {
        r.fire = -1;
        r.blaze = 0;
    }
    if (r.contract == id) {
        r.contract = -1;
        r.trust -= 2;
    }
    if (!broken) {
        r.scrap += r.cargo[id] + 2;
        r.food += r.supply[id];
    }
    r.cargo[id] = r.supply[id] = 0;
    for (int i = 1; i <= CrewLimit; i++) {
        auto &s = r.staff[i];
        if (s.bed >= 0 && s.bed / 2 == id) {
            s.bed = -1;
            if (aboard(i) && broken) {
                s.trust = std::max(0, s.trust - 18);
                if (s.duty == Rest)
                    s.health = std::max(0, s.health - 24);
            }
        }
    }
    for (int k = pos; k + 1 < r.count; k++)
        r.order[k] = r.order[k + 1];
    r.order[--r.count] = -1;
    r.p.x = clampf(carX(current) + offset, 36, float(limit()));
    r.p.vx = 0;
    for (int i = 1; i <= CrewLimit; i++)
        if (aboard(i))
            r.staff[i].x = float(carX(Coach) + 24 + i * 17);
    selected = current;
}
void Game::linkDamage(int amount) {
    int tail = r.order[0];
    int stress = amount + (r.contract > 0 && r.contract == tail ? 15 : 0) + (tonnes() > 162 ? 6 : 0);
    if (working(2))
        stress = stress * 3 / 4;
    r.hook[tail] = std::max(0, r.hook[tail] - stress);
    if (r.hook[tail] == 0) {
        if (r.paradeReward) {
            r.paradeReward = 0;
            r.hook[tail] = 45;
            notify(tr(L"游乐园的安全索接住了尾车", L"The park cable caught the rear car."));
            sound(Cue::Latch);
            return;
        }
        fault = tail;
        sound(Cue::Brake);
        open(Page::Coupler);
    } else if (r.hook[tail] <= 40) {
        sound(Cue::Warning);
        notify(tr(L"尾钩开裂 · 在编组中加固", L"Rear coupling cracked. Reinforce in Formation."), 450);
    }
}
Str Game::transportTitle() const {
    if (page == Page::Coupler)
        return tr(L"尾钩断裂", L"Broken coupling");
    if (page == Page::Berths)
        return carName(selected) + tr(L"   /   床位", L"   /   Berths");
    return carName(selected) + tr(L"   /   储物", L"   /   Reserves");
}
Str Game::transportBody() const {
    if (page == Page::Coupler) {
        Str s = carName(fault) + tr(L" 只剩安全链相连。", L" hangs by its safety chain. ");
        if (fault >= Clinic)
            s += tr(L"抛车会失去车内物资与委托，休息中的住客会受伤。",
                    L"Abandoning it loses cargo and contracts and injures resting occupants.");
        else
            s += tr(L"基础车必须保留。", L"Keep this essential car.");
        return s + tr(L"  可用零件 ", L"   Parts ") + to_wstring(r.scrap);
    }
    if (page == Page::Berths) {
        Str s;
        for (int j = 0; j < 2; j++) {
            int who = bedOwner(selected, j);
            s += to_wstring(j + 1) + L"   " + (who ? person(who) : Str(tr(L"空床", L"Vacant"))) + L"     ";
        }
        return s + tr(L"选姓名安置，再选可取消。", L"Select a name to assign or release.");
    }
    if (r.contract == selected)
        return tr(L"已封车 · 运往回声隧道的两箱灯丝。抵达东端后交付。",
                  L"Sealed. Deliver two crates of filaments at the far end of Echo Tunnel.");
    return Str(tr(L"车内口粮 ", L"Stored food ")) + to_wstring(r.supply[selected]) +
           tr(L"    零件 ", L"    Parts ") + to_wstring(r.cargo[selected]) +
           tr(L"    上限 8。储备粮只在缺粮时自动取用，储备零件需手动取出。",
              L"    Capacity 8. Stored food covers shortages. Withdraw parts by hand.");
}
std::vector<Str> Game::transportRows() const {
    if (page == Page::Coupler) {
        std::vector<Str> rows = {
            tr(L"更换车钩   /   2 零件", L"Replace coupling   /   2 parts"),
            tr(L"停车绑扎   /   车体 -10，油 -4", L"Emergency lashing   /   Hull -10, fuel -4")};
        if (fault >= Clinic)
            rows.push_back(tr(L"撤回人员并抛弃尾车", L"Evacuate and abandon rear car"));
        return rows;
    }
    std::vector<Str> out;
    if (page == Page::Berths) {
        for (int i = 1; i <= CrewLimit; i++)
            if (aboard(i)) {
                auto &p = r.staff[i];
                out.push_back(person(i) + L"    " +
                              (p.bed < 0 ? Str(tr(L"无固定床位", L"Unassigned"))
                                         : carName(p.bed / 2) + L"  " + to_wstring(1 + p.bed % 2)));
            }
    } else if (r.contract != selected) {
        out = {tr(L"存入 2 口粮", L"Store 2 food"), tr(L"存入 2 零件", L"Store 2 parts"),
               tr(L"取出全部口粮", L"Withdraw food"), tr(L"取出全部零件", L"Withdraw parts")};
    }
    out.push_back(tr(L"返回", L"Back"));
    return out;
}
void Game::transportAction() {
    if (page == Page::Coupler) {
        if (!choice) {
            if (r.scrap < 2) {
                notify(tr(L"零件不足", L"Not enough parts."));
                return;
            }
            r.scrap -= 2;
            r.hook[fault] = 100;
        } else if (choice == 1) {
            r.integrity -= 10;
            r.fuel = std::max(0.f, r.fuel - 4);
            r.hook[fault] = 48;
        } else
            detach(fault, true);
        r.speed = 0;
        emergency = false;
        r.autoDrive = 1;
        r.throttle = 2;
        fault = -1;
        open(r.integrity <= 0 ? Page::Loss : Page::Play);
        sound(Cue::Start);
        return;
    }
    if (choice == int(transportRows().size()) - 1) {
        open(Page::CarControl);
        return;
    }
    if (page == Page::Berths) {
        int who = member(choice);
        auto &p = r.staff[who];
        if (p.bed >= 0 && p.bed / 2 == selected)
            p.bed = -1;
        else {
            int vacant = !bedOwner(selected, 0) ? 0 : !bedOwner(selected, 1) ? 1 : -1;
            if (vacant < 0) {
                notify(tr(L"请先腾出床位", L"Release a berth first."));
                return;
            }
            p.bed = selected * 2 + vacant;
        }
    } else {
        int &stock = choice % 2 ? r.cargo[selected] : r.supply[selected];
        int &bag = choice % 2 ? r.scrap : r.food;
        if (choice < 2) {
            if (bag < 2 || r.cargo[selected] + r.supply[selected] > 6) {
                notify(tr(L"物资不足或车厢已满", L"Insufficient stock or no space."));
                return;
            }
            bag -= 2;
            stock += 2;
        } else {
            bag += stock;
            stock = 0;
        }
    }
    sound(Cue::Item);
}
} // namespace rail
