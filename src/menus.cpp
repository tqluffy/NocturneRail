#include "game.hpp"
#include "story.hpp"
namespace rail {
std::vector<Str> Game::rows() const {
    if (wardPage())
        return wardRows();
    if (page >= Page::Garden)
        return gardenRows();
    if (page >= Page::Career)
        return careerRows();
    if (page >= Page::WinchDesk)
        return rescueRows();
    if (page >= Page::Points)
        return hubRows();
    if (page >= Page::Dispatch)
        return serviceRows();
    if (page >= Page::Records)
        return eastRows();
    if (page >= Page::Crane)
        return chapterRows();
    if (page >= Page::Hold && page <= Page::Coupler)
        return transportRows();
    if (page >= Page::Fleet && page <= Page::Depot)
        return fleetRows();
    if (page == Page::Team || page == Page::TeamReport)
        return teamRows();
    if (page == Page::Profile || page == Page::Testimony || page == Page::Relations || page == Page::Manifest)
        return crewRows();
    auto back = tr(L"返回", L"Back");
    auto on = [this](int v) { return Str(v ? tr(L"开", L"On") : tr(L"关", L"Off")); };
    std::vector<Str> rows;
    switch (page) {
    case Page::Recorder:
        return {tr(L"保留录音机   /   辨认重影", L"Keep recorder   /   Identify echoes"),
                tr(L"拆出撞针   /   武器 +1，满级换 4 零件", L"Strip pin   /   +1 weapon, 4 parts at max"),
                back};
    case Page::Family:
        return {tr(L"留下种子，方禾同行   /   谷物和灯果 +1", L"Leave seeds, Fang stays aboard / +1 food crop"),
                tr(L"让方禾下车团聚   /   粮 +12，水 +4", L"Fang leaves to rebuild / +12 food, +4 water"),
                back};
    case Page::Salvage:
        return {tr(L"继续探索", L"Continue exploring")};
    case Page::Sidings:
        return {branchName(1), branchName(2), branchName(3), back};
    case Page::Title: {
        int id = launchSlot();
        Str direct = id < 0          ? tr(L"打开档案", L"Open files")
                     : files[id] > 0 ? tr(L"继续行程  0", L"Continue  0") + to_wstring(id + 1)
                                     : Str(tr(L"开始行程", L"Play"));
        return {direct,
                tr(L"选档与模式", L"Slots & mode"),
                tr(L"终点档案", L"Archives"),
                tr(L"设置", L"Settings"),
                tr(L"关于作者", L"About"),
                tr(L"退出", L"Quit")};
    }
    case Page::Slots:
        for (int i = 0; i < 3; i++)
            rows.push_back(L"0" + to_wstring(i + 1) + L"     " +
                           (files[i] <= 0 ? Str(files[i] < 0 ? tr(L"旧版或损坏 · 新建", L"Old or damaged / New")
                                                             : tr(L"新行程", L"New journey"))
                                          : tr(L"继续   ", L"Continue   ") + to_wstring(progress[i]) + L" km" +
                                                (files[i] == 2 ? tr(L"   恢复备份", L"   Backup") : L"")));
        rows.push_back(back);
        return rows;
    case Page::Confirm:
        return {tr(L"继续游戏", L"Continue"), tr(L"新游戏", L"New game"), back};
    case Page::Setup:
        return {Str(tr(L"模式     ", L"Mode     ")) + (mode == Story     ? tr(L"故事", L"Story")
                                                       : mode == Hard    ? tr(L"寒夜", L"Hard")
                                                       : mode == Endless ? tr(L"无尽", L"Endless")
                                                                         : tr(L"随机挑战", L"Seed challenge")),
                tr(L"种子     ", L"Seed     ") + to_wstring(editSeed), tr(L"签发车票", L"Issue ticket"), back};
    case Page::Intro:
        return {tr(L"收起电报，进入驾驶室", L"Pocket the wire and enter the cab")};
    case Page::Route:
        for (int i = 0; i < routes(); i++) {
            int a = next(i);
            rows.push_back(name(a) + L"    " + to_wstring(stops[a].km) + L" km   /   " + tr(stops[a].brief));
        }
        rows.push_back(back);
        return rows;
    case Page::Arrival:
        rows = {tr(L"下车探索", L"Explore station"), tr(L"留在车内", L"Stay aboard")};
        if (r.gathered)
            rows[0] += tr(L"  ·  已收获 ", L" / Harvest ") + to_wstring(r.gathered) +
                       (r.gathered == 2 ? tr(L" 药", L" kits") : tr(L" 粮", L" food"));
        if (r.careReport)
            rows[0] += Str(r.careReport > 0 ? tr(L"   护理完成", L"   Treated")
                                            : tr(L"   护理中断", L"   Interrupted"));
        if (r.revived)
            rows[1] += tr(L"   ·   急救成功  ", L"   /   Stabilised  ") + person(r.revived);
        if (r.station != Ridge && r.station != Hub && !finalStop() && !northern() && !east() && !southern())
            rows.push_back(tr(L"强行通过   /   车况 -5，信任 -1", L"Force passage   /   Hull -5, trust -1"));
        if (r.projectReport)
            rows.push_back(r.projectReport > 0 ? tr(L"查看合班成果", L"View joint work")
                                               : tr(L"查看停工记录", L"View failed job"));
        return rows;
    case Page::Shop:
        return {tr(L"修复车体 +30     /   2 零件", L"Repair hull +30   /   2 parts"),
                tr(L"制作药箱     /   2 零件", L"Medical kit   /   2 parts"),
                tr(L"压制子弹 ×5     /   2 零件", L"Press five rounds   /   2 parts"),
                tr(L"武器改装   /   4 零件      Lv.", L"Weapon mod   /   4 parts     Lv.") +
                    to_wstring(r.weapon),
                tr(L"加装护甲   /   3 零件      Lv.", L"Armour   /   3 parts     Lv.") + to_wstring(r.armor),
                tr(L"物资交换", L"Barter"),
                tr(L"改造车厢", L"Retrofit cars"),
                r.tools & 1 ? tr(L"攀爬绳   /   已装备", L"Climbing rope equipped")
                            : tr(L"编制攀爬绳   /   3 零件", L"Make rope   /   3 parts"),
                tr(L"军械与诱光弹", L"Guns and flares"),
                back};
    case Page::Retrofit: {
        const Text items[] = {{L"动力车   辅助发电机   /   4", L"Power   Auxiliary generator   /   4"},
                              {L"客车   菌床每站 +2 粮   /   4", L"Coach   Fungi +2 food per stop   /   4"},
                              {L"动力车   节油阀 -22%   /   4", L"Power   Fuel valve -22%   /   4"},
                              {L"驾驶室   防撞板   /   4", L"Cab   Impact plate   /   4"},
                              {L"驾驶室   自动识别信号   /   6", L"Cab   Automatic signals   /   6"}};
        for (int j = 0; j < 5; j++)
            rows.push_back((fitted(j) ? L"[+]  " : L"[  ]  ") + Str(tr(items[j])));
        rows.push_back(back);
        return rows;
    }
    case Page::Trade:
        return {tr(L"4 粮   /   零件 × ", L"4 rations   /   parts x ") + to_wstring(r.station == 3 ? 1 : 2),
                tr(L"12 油   /   零件 × ", L"12 fuel   /   parts x ") + to_wstring(r.station == 2 ? 1 : 2),
                tr(L"交出 4 粮   /   得零件 × ", L"Give 4 rations   /   parts x ") +
                    to_wstring(r.station == 4 ? 2 : 1),
                back};
    case Page::Power:
        return {tr(L"照明    ", L"Lights    ") + on(r.lights),
                tr(L"暖气    ", L"Heat    ") + on(r.heater) +
                    (r.insulated ? tr(L"   防冻毡 · 耗电减半", L"   Insulated / half draw") : L""),
                tr(L"更换电池 +45   /   1 零件", L"Replace cell +45   /   1 part"),
                tr(L"列车编组", L"Formation"), back};
    case Page::Note:
    case Page::Review:
        return {back};
    case Page::Inquiry:
        rows = {tr(L"隔离 A", L"Isolate A"), tr(L"隔离 B", L"Isolate B"), tr(L"暂时信任两人", L"Let both stay"),
                tr(L"调取热敏验票记录", L"Inspect thermal ticket log"),
                tr(L"询问乘客", L"Interview passengers")};
        if (r.archivePart == 1)
            rows.push_back(tr(L"播放车顶录音", L"Play roof recording"));
        if (carIndex(Ward) >= 0 && !r.observing)
            rows.push_back(tr(L"分室留观   /   暂不裁决", L"Separate both   /   Decide later"));
        return rows;
    case Page::Evidence:
        return {tr(L"返回查票", L"Compare tickets")};
    case Page::Recruit:
        return {tr(L"接纳", L"Welcome aboard"), tr(L"谢绝", L"Decline")};
    case Page::Relay:
        return {tr(L"扳杆 A     /    反转左灯和中灯", L"Lever A   /   Toggle left and middle"),
                tr(L"扳杆 B     /    反转中灯和右灯", L"Lever B   /   Toggle middle and right"),
                tr(L"扳杆 C     /    反转中灯", L"Lever C   /   Toggle middle"), back};
    case Page::Relic:
        return {relicName(1) + tr(L"   /   首领减速，电池耗尽", L"   /   Slower boss, drain cell"),
                relicName(2) + tr(L"   /   复活一次，丢弃药箱", L"   /   Revive once, lose kits"),
                relicName(3) + tr(L"   /   无限子弹，信任 -1", L"   /   Infinite shots, trust -1"),
                tr(L"封存抽屉", L"Seal the drawer")};
    case Page::Medals:
    case Page::Bag:
        return {back};
    case Page::Journal:
        return {tr(L"翻阅站点记录    <  > ", L"Browse records    <  >"),
                tr(L"核对乘客", L"Check manifest"),
                tr(L"行囊和装备", L"Inventory"),
                tr(L"列车编组与供电", L"Train & circuits"),
                tr(L"战斗手册", L"Field handbook"),
                tr(L"调度电台", L"Dispatch radio"),
                tr(L"冷却水与供水", L"Water & cooling"),
                tr(L"司机履历    ·    可用 ", L"Driver training    /    Free ") + to_wstring(credit()),
                back};
    case Page::Pause:
        return {tr(L"继续", L"Resume"), tr(L"保存行程", L"Save journey"), tr(L"设置", L"Settings"),
                tr(L"返回标题", L"Return to title")};
    case Page::Keys:
        return bindings();
    case Page::Options:
        return {tr(L"语言      简体中文   /   English", L"Language    English / 简体中文"),
                tr(L"主音量     ", L"Master    ") + to_wstring(cfg.volume),
                tr(L"环境声     ", L"Ambience    ") + to_wstring(cfg.ambient),
                tr(L"音效     ", L"Effects    ") + to_wstring(cfg.effects),
                tr(L"全屏     ", L"Fullscreen    ") + on(cfg.full),
                tr(L"垂直同步     ", L"VSync    ") + on(cfg.sync),
                tr(L"帧率上限     ", L"Frame limit    ") + to_wstring(cfg.fps),
                tr(L"天气粒子     ", L"Weather    ") + to_wstring(cfg.snow),
                Str(tr(L"辅助     ", L"Assist    ")) + (cfg.assist == 2 ? tr(L"战斗免伤", L"No combat damage")
                                                        : cfg.assist    ? tr(L"伤害减半", L"Half damage")
                                                                        : tr(L"关", L"Off")),
                tr(L"按键设置", L"Key bindings"),
                tr(L"音乐     ", L"Music    ") + to_wstring(cfg.music),
                back};
    case Page::About:
        return {L"support@zhtianqi.cn", L"https://zhtianqi.cn", L"https://github.com/tqluffy/NocturneRail",
                back};
    case Page::Loss:
        return {tr(L"读取停车记录", L"Load checkpoint"), tr(L"返回标题", L"Title")};
    case Page::Terminal:
        rows = {tr(L"打开站门", L"Open the gate"), tr(L"调转车头", L"Keep running"),
                tr(L"接通母钟", L"Restart the clock"),
                tr(L"剪断旁路   /   需要双重见证", L"Cut bypass   /   Two witnesses required")};
        if (r.broadcast == 1)
            rows.push_back(tr(L"发送第十三秒    /    双人见证", L"Transmit second thirteen   /   Witnesses"));
        if (r.ticket)
            rows.push_back(
                tr(L"把光送往沿线电台   /   车队与九号舱", L"Power the beacons   /   Convoy and cabin nine"));
        if (r.gridLive)
            rows.push_back(tr(L"把归潮站写回路网", L"Restore Tidefall to the network"));
        return rows;
    case Page::Ending:
        if (r.crew | r.left | r.dead | r.lost)
            return {tr(L"查看乘客去向", L"Passenger fates"), tr(L"封存车票", L"File the ticket")};
        return {tr(L"封存车票", L"File the ticket")};
    case Page::Archive:
        for (int i = 0; i < EndingCount; i++)
            rows.push_back(L"0" + to_wstring(i + 1) + L"    " +
                           ((hist.endings & (1 << i)) ? tr(endings[i]) : L"— — —"));
        rows.push_back(tr(L"成就", L"Achievements"));
        rows.push_back(back);
        return rows;
    case Page::Incident:
        if (r.event == 8)
            return {tr(L"打开尾门", L"Open the rear door"),
                    tr(L"封住尾门继续行驶", L"Bar the door and continue"),
                    tr(L"请向导或电台核实求救", L"Ask a guide or radio operator to check")};
        if (r.event == 6)
            return {tr(L"共享热饭，结伴巡查   /   2 粮", L"Share supper and patrol together   /   2 food"),
                    person(member(0)) +
                        tr(L" 独自守门   /   疲劳 +24", L" stands watch alone   /   Fatigue +24"),
                    tr(L"广播回放录音   /   12 电，需驾驶室供电",
                       L"Replay the call   /   12 charge and a live cab")};
        if (r.event == 2)
            return {tr(L"更换保险丝   /   零件 -1", L"Replace fuse   /   1 part"),
                    tr(L"切断照明   /   电量 -18", L"Kill lights   /   Cell -18")};
        if (r.event == 3)
            return {tr(L"盛满碗   /   2 粮换药与信任", L"Fill both bowls   /   2 food for kit and trust"),
                    tr(L"走开   /   信任 -1", L"Walk away   /   Trust -1")};
        if (r.event == 4)
            return {tr(L"追上去   /   油 -6，零件 +3", L"Match speed   /   Fuel -6, parts +3"),
                    tr(L"让它撞上来   /   车况 -9", L"Brace for impact   /   Hull -9")};
        return {tr(L"接通广播   /   电量 -25，信任 +1", L"Talk back   /   Cell -25, trust +1"),
                tr(L"撞开门   /   车况 -7", L"Break down door   /   Hull -7")};
    default:
        return {};
    }
}
} // namespace rail
