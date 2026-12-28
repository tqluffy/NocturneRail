#include "art.hpp"
namespace rail {
namespace {
struct Plant {
    Text name;
    int km, water;
    Text yield;
};
constexpr Plant plants[] = {
    {{L"空床", L"Empty"}, 0, 0, {}},
    {{L"麦穗", L"Wheat"}, 12, 1, {L"4 粮", L"4 food"}},
    {{L"药薄荷", L"Mint"}, 18, 2, {L"2 药", L"2 kits"}},
    {{L"灯果", L"Lantern fruit"}, 24, 2, {L"7 粮，全员疲劳 −15", L"7 food, fatigue -15"}}};
Str yieldLabel(const Game &g, int crop) {
    if (g.r.reunion == 1 && g.aboard(3)) {
        if (crop == 1)
            return g.tr(L"5 粮", L"5 food");
        if (crop == 3)
            return g.tr(L"8 粮，全员疲劳 −15", L"8 food, fatigue -15");
    }
    return g.tr(plants[crop].yield);
}
} // namespace
int Game::grower() const {
    for (int i = 1; i <= CrewLimit; i++)
        if (aboard(i) && r.staff[i].duty == Gardener)
            return i;
    return 0;
}
int Game::waterCost(int crop) const {
    return std::max(1, plants[crop].water - int(online(Still) && adjacent(Still, Greenhouse)));
}
int Game::growthPercent() const {
    if (!r.crop)
        return 0;
    return std::min(100, int(r.growth / (10 * plants[r.crop].km)));
}
void Game::grow(float metres) {
    if (!r.crop || !online(Greenhouse) || metres <= 0 || growthPercent() == 100)
        return;
    int worker = helper(Gardener);
    float rate = worker == 3 ? 1.6f : worker ? 1.3f : 1.f;
    r.growth = std::min(plants[r.crop].km * 1000.f, r.growth + metres * rate);
}
void Game::clearGarden() {
    r.crop = r.repeatCrop = 0;
    r.growth = 0;
    for (auto &p : r.staff)
        if (p.duty == Gardener)
            p.duty = Profession;
}
void Game::harvest(bool automatic) {
    if (growthPercent() < 100)
        return;
    int who = helper(Gardener);
    if (automatic && (!who || !online(Greenhouse)))
        return;
    int crop = r.crop;
    int amount = crop == 2 ? 2 : crop == 3 ? 7 : 4;
    if (crop != 2 && r.reunion == 1 && aboard(3))
        ++amount;
    if (crop == 2)
        r.kits += amount;
    else
        r.food += amount;
    if (crop == 3) {
        r.lanternFruit = 1;
        for (int i = 1; i <= CrewLimit; i++)
            if (aboard(i))
                r.staff[i].fatigue = std::max(0, r.staff[i].fatigue - 15);
    }
    if (automatic)
        r.gathered = amount;
    else
        notify(yieldLabel(*this, crop));
    r.crop = 0;
    r.growth = 0;
    if (r.repeatCrop && who && online(Greenhouse) && r.water >= waterCost(crop)) {
        r.water -= waterCost(crop);
        r.crop = crop;
    }
    sound(Cue::Item);
}
Str Game::gardenTitle() const {
    return page == Page::Growers ? tr(L"种植车   /   轮值", L"Greenhouse   /   Duty")
                                 : tr(L"种植车   /   水培床", L"Greenhouse   /   Hydroponics");
}
Str Game::gardenBody() const {
    if (page == Page::ClearBed)
        return tr(L"将失去本茬作物和用水，是否清空？", L"Discard this crop and all water used?");
    if (page == Page::Growers)
        return tr(L"园艺暂停原岗位，生长提速 30%，方禾提速 60%。通电抵站时先收获再分餐。",
                  L"Replaces duty. Growth +30%, Fang +60%. Harvest before meals on powered arrival.");
    int worker = grower();
    Str info = tr(L"水 ", L"Water ") + to_wstring(r.water) + L"   " +
               (worker ? person(worker) : tr(L"无人照料", L"Unstaffed")) + L"   ";
    if (!online(Greenhouse))
        info += tr(L"停电，生长暂停。", L"Offline. Growth paused.");
    else if (r.crop)
        info += Str(tr(plants[r.crop].name)) + L" " + to_wstring(growthPercent()) + L"%   " +
                yieldLabel(*this, r.crop);
    else
        info += tr(L"通电行驶时生长，额外耗电 0.85/s。净水车紧邻可少用 1 水，最低 1。",
                   L"Grow on powered runs at 0.85 charge/s extra. Adjacent still saves 1 water, minimum 1.");
    return info;
}
std::vector<Str> Game::gardenRows() const {
    if (page == Page::ClearBed)
        return {tr(L"保留", L"Keep"), tr(L"确认清空", L"Discard crop")};
    std::vector<Str> out;
    if (page == Page::Growers) {
        for (int i = 1; i <= CrewLimit; i++)
            if (aboard(i))
                out.push_back(person(i) + L"   " + dutyName(r.staff[i].duty) + tr(L"   疲劳 ", L"   Fatigue ") +
                              to_wstring(r.staff[i].fatigue));
        out.push_back(tr(L"解除园艺值班", L"Release grower"));
    } else {
        if (!r.crop) {
            for (int i = 1; i <= 3; i++) {
                auto &p = plants[i];
                if (i == 3 && !r.seedBank)
                    out.push_back(
                        tr(L"灯果   /   前往绯林旧苗圃取种", L"Lantern fruit   /   Find Bloodwood seeds"));
                else
                    out.push_back(Str(tr(p.name)) + L"   " + to_wstring(waterCost(i)) +
                                  tr(L" 水   ", L" water   ") + to_wstring(p.km) + L" km   " +
                                  yieldLabel(*this, i));
            }
        } else {
            out.push_back(tr(L"手动收获", L"Harvest by hand"));
            out.push_back(tr(L"清除作物   /   不退水", L"Clear bed   /   No refund"));
        }
        out.push_back(tr(L"安排园艺值班", L"Assign grower"));
        out.push_back(Str(tr(L"值班员自动续种   ", L"Grower replants   ")) +
                      (r.repeatCrop ? tr(L"开", L"On") : tr(L"关", L"Off")));
    }
    out.push_back(tr(L"返回", L"Back"));
    return out;
}
void Game::gardenAction() {
    if (page == Page::ClearBed) {
        if (choice) {
            r.crop = 0;
            r.growth = 0;
        }
        open(Page::Garden);
        return;
    }
    if (choice == int(gardenRows().size()) - 1) {
        open(page == Page::Growers ? Page::Garden : Page::CarControl);
        return;
    }
    if (!safeToSave() || r.split || carIndex(Greenhouse) < 0) {
        notify(tr(L"须在车内停稳后操作", L"Operate aboard a stopped, connected train."));
        return;
    }
    if (page == Page::Growers) {
        int id = member(choice);
        if (id && (!fit(id) || onProject(id) || r.staff[id].duty == Rest)) {
            notify(tr(L"需要能出勤且未合班的乘客", L"Must be fit, on duty and free of team work."));
            return;
        }
        for (auto &s : r.staff)
            if (s.duty == Gardener)
                s.duty = Profession;
        if (id)
            r.staff[id].duty = Gardener;
        open(Page::Garden);
        return;
    }
    int count = r.crop ? 2 : 3;
    if (choice == count) {
        open(Page::Growers);
        return;
    }
    if (choice == count + 1) {
        r.repeatCrop = !r.repeatCrop;
        return;
    }
    if (r.crop) {
        if (choice) {
            open(Page::ClearBed);
        } else if (growthPercent() < 100)
            notify(tr(L"作物尚未成熟", L"Not ripe yet."));
        else
            harvest(false);
        return;
    }
    int crop = choice + 1;
    if (crop == 3 && !r.seedBank) {
        notify(tr(L"绯林哨所通车后，在高台再次交互", L"Use the upper switch again at Bloodwood."));
        return;
    }
    if (!online(Greenhouse) || r.water < waterCost(crop)) {
        notify(tr(L"需要供电和足够的水", L"Needs power and water."));
        return;
    }
    r.water -= waterCost(crop);
    r.crop = crop;
    r.growth = 0;
    choice = 0;
    sound(Cue::Hiss);
}
void gardenCar(Canvas &c, const Game &g, int x, float t) {
    bool on = g.online(Greenhouse);
    int stage = g.growthPercent();
    for (int off : {14, 137}) {
        int u = x + off;
        c.rect(u, 240, 95, 33, 0x17272b);
        c.rect(u + 3, 244, 89, 23, 0x384849);
        c.h(u, 241, 95, 0xa8ad8c);
        for (int j = 0; j < 5; j++) {
            int v = u + 10 + j * 18;
            c.rect(v - 6, 247, 13, 13, 0x14252b);
            c.rect(v - 5, 255, 11, 4, on ? Teal : Dim);
            c.oval(v, 238, 8, 3, Black);
            if (!g.r.crop)
                continue;
            int h = 7 + stage * (26 + (j * 17) % 14) / 100;
            c.line(v, 238, v, 238 - h, 0x91b573);
            for (int k = 3; k < h; k += 6) {
                int a = k % 12 < 6 ? 1 : -1;
                c.oval(v + 4 * a, 237 - k, 5, 2, k % 12 < 6 ? 0x659568 : 0x4b7551);
            }
            if (stage > 65) {
                Ink tint = g.r.crop == 1 ? Gold : g.r.crop == 2 ? 0xb79fef : Amber;
                c.oval(v, 237 - h, g.r.crop == 1 ? 2 : 4, 5, tint);
                if (stage == 100)
                    c.glow(v, 237 - h, 14, tint, 100);
            }
        }
        c.rect(u, 181, 94, 6, Black);
        c.h(u + 2, 187, 90, on ? Ice : Dim);
        if (on)
            c.glow(u + 46, 194, 69, 0xa4ffc8, 83 + ir(5 * sin(t * 3)));
    }
    c.rect(x + 112, 224, 21, 50, Black);
    c.v(x + 122, 227, 40, Dim);
    c.v(x + 122, 267 - stage * 2 / 5, stage * 2 / 5, Gold);
}
} // namespace rail
