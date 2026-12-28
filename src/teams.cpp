#include "game.hpp"
namespace rail {
namespace {
struct Team {
    int a, b;
    Text title, story, full, quick, after;
    bool has(int id) const { return id == a || id == b; }
};
constexpr Team jobs[] = {
    {1,
     3,
     {L"最后一盆薄荷", L"The last mint plant"},
     {L"方禾捧来一盆从轨枕间挖出的薄荷。林葵说根上有药，叶子也够熬一锅汤。两人都在等你拿主意。",
      L"Fang brings mint dug from the sleepers. Lin can make medicine from the roots, or soup from the "
      L"leaves."},
     {L"培根制药   /   药箱 +3", L"Grow roots   /   +3 kits"},
     {L"分汤   /   口粮 +3", L"Serve soup   /   +3 food"},
     {L"林葵的诊所开张那天，方禾送来一盆薄荷。泥土里还埋着一枚道钉。",
      L"Fang brought mint when Lin opened the clinic. A little rail spike was buried in the pot."}},
    {2,
     4,
     {L"会呼吸的轮轴", L"Breathing axle"},
     {L"孟秋发现每转一圈，车轴就会叹一次气。秦砾在轴承里探到微弱的电流。留下发电，还是把它取出来？",
      L"The axle sighs once every turn. Qin finds a current in the bearing. Meng can tap it or take the "
      L"bearing apart."},
     {L"改接轮轴   /   电力 +45，车况 +25", L"Rewire axle   /   +45 power, +25 hull"},
     {L"拆下轴套   /   零件 +3", L"Strip sleeve   /   +3 parts"},
     {L"秦砾和孟秋给冻湖铺了一条手推轨道。孩子推车经过，路灯便一盏一盏亮起来。",
      L"Qin and Meng laid handcar rails at the lake. Lamps lit in sequence as children pushed the cart."}},
    {5,
     Dispatcher,
     {L"空白的一分钟", L"The missing minute"},
     {L"祝眠从旧电报里找到被刮去的一分钟。祁远认得手迹。给他们一段路，或许能从这片空白里听出一个地名。",
      L"Zhu finds a minute scratched out of the wire. Qi knows the hand. Given time they might hear a place "
      L"name in the silence."},
     {L"复原电报   /   燃料 +26，信任 +2", L"Restore wire   /   +26 fuel, +2 trust"},
     {L"烧掉纸卷   /   燃料 +10", L"Burn the reel   /   +10 fuel"},
     {L"祝眠替祁远抄下那一分钟。每到整点，归潮站的旧钟就多走一格。",
      L"Zhu copied the minute for Qi. Each hour the old clock at Tidefall gained a tick."}},
    {Sentry,
     Physicist,
     {L"哨塔暗号", L"Tower code"},
     {L"温鹭听见背包里的弹壳一齐响了。苏芒说它们记得哨塔的脉冲，可以用来做一面只响一次的盾。",
      L"Shells rattle in Wen's bag. Su says the tower pulse is still in them. She can turn it into a "
      L"single-use shield."},
     {L"脉冲盾   /   挡一次检票机，弹药 +6", L"Shield   /   Block one Inspector hit, +6 ammo"},
     {L"回压弹壳   /   弹药 +5", L"Press shells   /   +5 ammo"},
     {L"温鹭每晚发一次平安信号。隔着荒野，苏芒窗前的灯也闪一次。",
      L"Each night Wen sent the all-clear. Across the wastes a light blinked in Su's window."}},
    {Guide,
     Rigger,
     {L"井底的星星", L"Stars in the well"},
     {L"沙霁把水塔里捞出的玻璃珠铺满桌子。罗絮拿来九号舱的旧钢丝。珠子串起来，能从车窗上收集露水。",
      L"Sha spreads glass beads from the tower on the table. Luo has wire from cabin nine. Strung together "
      L"they could harvest dew."},
     {L"串露网   /   水 +4，口粮 +6", L"Make dew nets   /   +4 water, +6 food"},
     {L"换水   /   水 +2", L"Trade beads   /   +2 water"},
     {L"沙霁和罗絮在摩天轮上挂满露网。每天清晨，盐海会下一场很小的雨。",
      L"Sha and Luo hung nets on the wheel. Each morning a little rain fell on the salt."}},
    {Dispatcher,
     Linesman,
     {L"回声道岔", L"Echo points"},
     {L"石辛说身后的列车还在追。祁远给他画了一条支线，只差一副能在最后一刻扳过去的道岔。",
      L"Shi still hears the train behind us. Qi draws a siding. All they need is a switch fast enough to "
      L"divert the other train."},
     {L"赶制道岔   /   车况 +40，全车钩修复", L"Build points   /   +40 hull, restore all hooks"},
     {L"加固尾钩   /   尾钩修满", L"Brace rear   /   Restore tail hook"},
     {L"祁远时常收到一张空白车票。石辛说，另一列车终于也有了自己的终点。",
      L"Blank tickets still reach Qi. Shi says the other train has finally found a terminus."}}};
static_assert(std::size(jobs) == TeamCount);
} // namespace
int Game::teamFor(int id) const {
    if (!safeToSave() || r.split || r.project || r.station == 6)
        return 0;
    for (int j = 1; j <= TeamCount; j++) {
        auto &job = jobs[j - 1];
        if (job.has(id) && !((r.completed | r.improvised) & (1 << j)) && aboard(job.a) && aboard(job.b))
            return j;
    }
    return 0;
}
bool Game::onProject(int id) const {
    return r.project && jobs[r.project - 1].has(id);
}
Str Game::teamTitle() const {
    int id = page == Page::TeamReport ? abs(r.projectReport) : teamFor(guest);
    if (!id)
        return {};
    const auto &job = jobs[id - 1];
    return Str(tr(L"合班  /  ", L"Team  /  ")) + tr(job.title);
}
Str Game::teamBody() const {
    if (page == Page::TeamReport) {
        auto &job = jobs[abs(r.projectReport) - 1];
        return person(job.a) + L"  ·  " + person(job.b) + L"   " +
               (r.projectReport < 0 ? tr(L"没能一起抵站，工台上只剩半成品。两人重聚后可重试。",
                                         L"The pair did not arrive together. Reunite them to try again.")
                                    : tr(job.full));
    }
    int id = teamFor(guest);
    if (!id)
        return {};
    auto &job = jobs[id - 1];
    return Str(tr(job.story)) + tr(L"   合班会暂停两人的岗位，须一起抵达下站。应急方案立即生效。二选一。",
                                   L"   Joint work suspends both duties until both arrive at the next stop. "
                                   L"Quick work pays now. Choose once.");
}
std::vector<Str> Game::teamRows() const {
    Str back = tr(L"返回", L"Back");
    int id = teamFor(guest);
    if (page == Page::TeamReport || !id)
        return {back};
    auto &job = jobs[id - 1];
    return {Str(tr(L"合班   ", L"Joint   ")) + tr(job.full), Str(tr(L"应急   ", L"Quick   ")) + tr(job.quick),
            back};
}
void Game::teamAction() {
    if (page == Page::TeamReport) {
        open(Page::Arrival);
        return;
    }
    int id = teamFor(guest);
    if (!id || choice == 2) {
        open(Page::Profile);
        return;
    }
    auto &job = jobs[id - 1];
    if (!choice) {
        if (r.staff[job.a].duty == Gardener || r.staff[job.b].duty == Gardener || !online(Works) ||
            !fit(job.a) || !fit(job.b) || r.staff[job.a].duty == Rest || r.staff[job.b].duty == Rest) {
            notify(tr(L"工务车需通电，两人需出勤且未派去种植。",
                      L"Power the workshop. Both must be fit, on duty and free of garden work."));
            return;
        }
        r.project = id;
    } else {
        r.improvised |= 1 << id;
        switch (id) {
        case 1:
            r.food += 3;
            break;
        case 2:
            r.scrap += 3;
            break;
        case 3:
            r.fuel += 10;
            break;
        case 4:
            r.ammo += 5;
            break;
        case 5:
            r.water = std::min(9, r.water + 2);
            break;
        case 6:
            r.hook[r.order[0]] = 100;
            break;
        }
    }
    open(Page::Profile);
    notify(id == r.project
               ? tr(L"两人已去工务车，抵站查看成果。", L"Both reporting to the workshop. Check on arrival.")
               : tr(job.quick));
    sound(Cue::Item);
    saveRequest = true;
}
void Game::finishProject() {
    int id = r.project;
    if (!id)
        return;
    r.project = 0;
    auto &job = jobs[id - 1];
    if (!aboard(job.a) || !aboard(job.b) || r.intruder == job.a || r.intruder == job.b) {
        r.projectReport = -id;
        return;
    }
    r.projectReport = id;
    r.completed |= 1 << id;
    bond(job.a, job.b, 3);
    switch (id) {
    case 1:
        r.kits += 3;
        break;
    case 2:
        r.power = std::min(100.f, r.power + 45);
        r.integrity = std::min(100.f, r.integrity + 25);
        break;
    case 3:
        r.fuel += 26;
        r.trust += 2;
        break;
    case 4:
        r.tunnelSeal = 1;
        r.ammo += 6;
        break;
    case 5:
        r.water = std::min(9, r.water + 4);
        r.food += 6;
        break;
    case 6:
        r.integrity = std::min(100.f, r.integrity + 40);
        for (int i = 0; i < r.count; i++)
            r.hook[r.order[i]] = 100;
        break;
    }
}
Str Game::teamEnding(int i) const {
    for (int j = TeamCount; j >= 1; j--) {
        auto &job = jobs[j - 1];
        if ((r.completed & (1 << j)) && job.has(i) && aboard(job.a) && aboard(job.b) && !job.has(r.intruder))
            return tr(job.after);
    }
    return {};
}
} // namespace rail
