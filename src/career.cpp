#include "game.hpp"
#include <bit>
namespace rail {
namespace {
constexpr Text courses[] = {{L"工程 · 余热回收", L"Engineer / Heat recovery"},
                            {L"急救 · 随车卫生员", L"First aid / Field medic"},
                            {L"战斗 · 回击", L"Combat / Riposte"},
                            {L"调查 · 寻迹", L"Survey / Trail marks"}};
constexpr Text lessons[][2] = {
    {{L"动力车在线、时速至少 30 且热量达到 25 时，每秒额外回充 2 电力。",
      L"With the engine online, recover 2 power/s at 25 heat or more at 30 km/h or faster."},
     {L"每段路首次在动力车在线时紧急制动，回充 12 电力并保护车轮。车钩仍会受力。",
      L"Once per leg, brake with the engine online to regain 12 power and spare the wheels. Couplers still "
      L"take strain."}},
    {{L"药箱额外恢复 20 生命。司机自用恢复 62，乘客面板治疗恢复 75。",
      L"Kits heal 20 more. Restore 62 HP to yourself or 75 to a passenger on the manifest."},
     {L"每次到站可救回一名濒死乘客，保留 35 生命，无需药品。无法挽回主动离队者。",
      L"At each stop, save the first dying passenger with 35 HP for free. This cannot prevent desertion."}},
    {{L"手动和空仓装填时间缩短约四成。切换武器仍共用弹仓。",
      L"Manual and dry reloads take about 40% less time. Weapons still share a magazine."},
     {L"完美格挡后立刻从备弹装满弹仓，重置射击冷却。无法凭空补弹。",
      L"Perfect guards instantly reload from reserves and clear firing cooldown. No free ammunition."}},
    {{L"站外的高台上藏有救援箱。无需近距离打灯就能看见箱上的青色反光条。",
      L"Spot teal rescue crates on platforms from afar, even with your lamp off."},
     {L"承运时取走外袋里的零件和子弹，不破坏封条。到站仍可领全额补给。",
      L"Take parts and ammo from the outer pocket when hauling. The seal stays intact for the full reward."}}};
} // namespace
int Game::earned() const {
    int points = 1 + std::popcount(unsigned(r.notes)) / 2 + std::popcount(unsigned(r.stamps)) +
                 int(r.rescued != 0) + int(r.rescuedId != 0) + std::popcount(unsigned(r.evacuated)) +
                 int(r.survivor != 0) + r.insulated + r.deliveries / 2;
    for (int i = 1; i <= CrewLimit; i++)
        points += r.staff[i].helped;
    return std::min(6, points);
}
int Game::credit() const {
    int points = earned();
    for (int rank : r.rank)
        points -= rank == 2 ? 3 : rank;
    return points;
}
bool Game::revive(int i) {
    if (r.rank[Medic] != 2 || r.revived)
        return false;
    r.revived = i;
    r.staff[i].health = 35;
    return true;
}
Platform Game::boxPos() const {
    // Each parcel is on a traversable ledge, away from the station controls.
    constexpr int ledge[StationCount] = {-1, 2, 0, 0, 2, 0, -1, 0, -1, 3, 0, 3, 0, 1, 2};
    int index = ledge[r.station];
    if (index < 0)
        return {};
    auto p = platforms()[index];
    return {p.x + p.w / 2, p.y, 16};
}
bool Game::boxVisible() const {
    if (!r.outside || branch || r.parcel || (r.boxes & (1 << r.station)) || sand.car >= 0)
        return false;
    auto p = boxPos();
    return p.w && (r.rank[Survey] || (r.lamp && abs(r.p.x - p.x) < 94 && abs(r.p.y - p.y) < 80));
}
Str Game::careerTitle() const {
    if (page == Page::Parcel)
        return name(r.station) + tr(L"   /   封存救援箱", L"   /   Relief crate");
    if (page == Page::Training)
        return tr(courses[course]);
    return tr(L"司机履历   /   本次旅程", L"Driver training   /   This journey");
}
Str Game::careerBody() const {
    if (page == Page::Parcel)
        return tr(L"封条上写着「交下一站值班员」。带上它会增加 9 吨载重，抵站发放口粮前换回 4 粮、1 "
                  L"药。拆封后不能再交付。",
                  L"'For the next station keeper.' Carry 9 extra tonnes for 4 food and 1 kit before the next "
                  L"meal. Breaking the seal voids delivery.");
    if (page == Page::Training) {
        int level = r.rank[course];
        return Str(tr(lessons[course][level == 0 ? 0 : 1])) + L"   " +
               (level == 2 ? tr(L"已专精", L"Mastered")
                           : tr(L"剩余点数 ", L"Points left ") + to_wstring(credit()));
    }
    return tr(L"可用 ", L"Free ") + to_wstring(credit()) + tr(L"    累计 ", L"    Earned ") +
           to_wstring(earned()) + L"/6   " +
           tr(L"每两份站志、每两次交箱、每个心愿或救援各得 1 点。停车后在车内学习，本趟不可重置。",
              L"Earn 1 per two logs, two deliveries, wish or rescue. Train on board at rest. No refunds.") +
           (r.parcel > 0 ? tr(L"   正在运箱", L"   In transit")
                         : tr(L"   已交箱 ", L"   Delivered ") + to_wstring(r.deliveries));
}
std::vector<Str> Game::careerRows() const {
    Str back = tr(L"返回", L"Back");
    if (page == Page::Parcel)
        return {tr(L"拆封   ·   零件 +2   弹药 +3", L"Break seal   /   +2 parts   +3 ammo"),
                r.rank[Survey] == 2 ? tr(L"承运并取外袋   ·   零件 +2   弹药 +3",
                                         L"Haul and take pocket   /   +2 parts   +3 ammo")
                                    : tr(L"封箱承运   ·   载重 +9 吨", L"Haul sealed   /   +9 t"),
                tr(L"暂时留下", L"Leave here")};
    if (page == Page::Training) {
        int cost = r.rank[course] + 1;
        if (cost > 2)
            return {back};
        if (!safeToSave())
            return {tr(L"停车后回车内学习   /   返回", L"Train on board at rest   /   Back")};
        if (credit() < cost)
            return {tr(L"点数不足   /   需要 ", L"Insufficient points   /   Need ") + to_wstring(cost)};
        return {tr(L"确认学习   ·   消耗 ", L"Learn   /   Spend ") + to_wstring(cost), back};
    }
    std::vector<Str> choices;
    for (int i = 0; i < 4; i++)
        choices.push_back(tr(courses[i]) + Str(L"      ") + to_wstring(r.rank[i]) + L"/2");
    choices.push_back(back);
    return choices;
}
void Game::careerAction() {
    if (page == Page::Parcel) {
        if (choice < 2 && boxVisible()) {
            r.boxes |= 1 << r.station;
            if (choice == 0 || r.rank[Survey] == 2) {
                r.ammo += 3;
                r.scrap += 2;
            }
            if (choice == 1)
                r.parcel = 1;
            sound(Cue::Item);
        }
        open(Page::Play);
    } else if (page == Page::Career) {
        if (choice == 4)
            open(Page::Journal, 7);
        else {
            course = choice;
            open(Page::Training);
        }
    } else {
        if (!choice && safeToSave() && r.rank[course] < 2 && credit() > r.rank[course]) {
            ++r.rank[course];
            sound(Cue::Bell);
            saveRequest = true;
        }
        open(Page::Career, course);
    }
}
} // namespace rail
