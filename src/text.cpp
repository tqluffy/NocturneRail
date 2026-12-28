#include "game.hpp"
#include "story.hpp"
#include <bit>
namespace rail {
Str Game::relicName(int i) const {
    const Text relics[] = {{L"无", L"None"},
                           {L"慢一拍的心", L"Late Heart"},
                           {L"返程票", L"Return Stub"},
                           {L"空膛", L"Hollow Chamber"}};
    return tr(relics[clampi(i, 0, 3)]);
}
Str Game::prompt() const {
    const wchar_t *text = L"";
    switch (nearby()) {
    case Spot::Family:
        return tr(L"让方禾认一认", L"Call Fang over");
    case Spot::SeedTrail:
        return tr(L"进入绯林旧苗圃", L"Enter nursery");
    case Spot::Treadle:
        return helper(Scout) ? tr(L"让同伴压住踏板", L"Post escort here") : tr(L"给踏板上弦", L"Wind pedal");
    case Spot::MistValve:
        return tr(L"开启喷淋", L"Start sprinklers");
    case Spot::Seeds:
        return tr(L"取灯果种子", L"Take lantern seeds");
    case Spot::IceTrail:
        return tr(L"前往白潮冰原", L"Whitewater Icefield");
    case Spot::BeaconPole:
        return tr(L"接通暖灯", L"Light heater");
    case Spot::IceLift:
        return tr(L"接上救援吊舱", L"Hook up gondola");
    case Spot::HomeLift:
        return tr(L"接应守线人", L"Receive keeper");
    case Spot::Parcel:
        return tr(L"查看封存救援箱", L"Inspect sealed crate");
    case Spot::BrakePost:
        return tr(L"升起落石闸", L"Raise gate");
    case Spot::Ramp:
        return tr(L"离开前车", L"Leave front");
    case Spot::RearHatch:
        return tr(L"进入后车", L"Board rear");

    case Spot::Tow:
        return tr(L"操作牵引绞车", L"Operate winch");
    case Spot::Evacuate:
        return tr(L"解救乘客", L"Free passenger");
    case Spot::Luggage:
        return tr(L"搬出储备", L"Recover stores");
    case Spot::Traverse:
        return tr(L"沿绳索攀升", L"Climb rope");
    case Spot::CableCar:
        return tr(L"搭乘检修车", L"Ride trolley");
    case Spot::Lift:
        return tr(L"乘升降机", L"Ride lift");
    case Spot::Routing:
        return tr(L"接通联锁盘", L"Route signals");
    case Spot::Reserve:
        return tr(L"领取整备包", L"Choose supplies");
    case Spot::Registry:
        return tr(L"查询失联名单", L"Search roll");
    case Spot::LinkLine:
        return tr(L"开通联络线", L"Charter a shuttle");
    case Spot::HubExit:
        return tr(L"签发通行令", L"Clear the train");
    case Spot::CraneDesk:
        return tr(L"操作吊机", L"Run crane");
    case Spot::Freight:
        return r.station == 7 ? tr(L"承接灯丝托运", L"Take cargo") : tr(L"交付灯丝", L"Deliver cargo");
    case Spot::Passage:
    case Spot::ClearTrack:
        return tr(L"放行东行列车", L"Clear line");
    case Spot::Bait:
        return tr(L"翻看维修簿", L"Check log");
    case Spot::LostDoor:
        return tr(L"听门后的声音", L"Listen at hatch");
    case Spot::Link:
        return tr(L"修复中段电缆", L"Repair power bus");
    case Spot::Fill:
        return tr(L"打开水泵", L"Open pump");
    case Spot::Aerial:
        return tr(L"调度电台", L"Dispatch radio");
    case Spot::Refuge:
        return tr(L"接应失联车队", L"Help convoy");
    case Spot::SouthExit:
        return tr(L"放行列车", L"Clear line");
    case Spot::Ride:
        return tr(L"登上吊舱", L"Board gondola");
    case Spot::Unhook:
        return tr(L"解开金扣", L"Release lock");
    case Spot::Ticket:
        return r.linked ? tr(L"打开九号舱", L"Open cabin nine") : tr(L"搜索救援频道", L"Find the signal");
    case Spot::Radar:
        return tr(L"关闭哨塔", L"Disable tower");
    case Spot::GunBox:
        return tr(L"打开军械柜", L"Open armoury");
    case Spot::DelayPanel:
        return tr(L"查阅延时实验", L"Time experiment");
    case Spot::Console:
        return tr(L"选择广播内容", L"Select transmission");
    case Spot::EastGate:
        return tr(L"开放东行线路", L"Clear line");
    case Spot::Tunnel:
        return r.station == 5 ? tr(L"选择地下支线", L"Choose siding") : branchName(r.station <= 2 ? 1 : 2);
    case Spot::ExitTunnel:
        return tr(L"回到站台", L"Return to platform");
    case Spot::Winch:
        return tr(L"合上绞盘电闸", L"Power winch");
    case Spot::Breaker:
        return tr(L"取长管呼吸器", L"Take respirator");
    case Spot::Rescue:
        return tr(L"救出灯工", L"Free keeper");
    case Spot::Valve:
        return tr(L"开启排水阀", L"Drain pumps");
    case Spot::Locker:
        return branch == 1   ? tr(L"回收绞盘线轴", L"Recover winch spool")
               : branch == 2 ? tr(L"取潮汐发电芯", L"Take rotor")
                             : tr(L"翻转站名牌", L"Turn sign over");
    case Spot::Talk:
        return person(nearestGuest()) + tr(L"   交谈", L"   Talk");
    case Spot::Smoke:
        return tr(L"使用灭火器", L"Extinguish fire");
    case Spot::Service:
        return carName(carAt(r.p.x));
    case Spot::Cab:
        text = r.driving                 ? tr(L"切换自动驾驶", L"Toggle autopilot")
               : r.cleared || !r.station ? tr(L"选择东行线路", L"Set route")
                                         : tr(L"下车搜寻", L"Disembark");
        break;
    case Spot::NightEntrance:
        return tr(L"进入夜班候诊室", L"Enter night ward");
    case Spot::NurseBell:
        return tr(L"按铃接应", L"Ring for shelter");
    case Spot::ClaimChart:
        return tr(L"取回双份病历", L"Take paired chart");
    case Spot::MirrorDoor:
        return tr(L"进入倒悬车厢", L"Enter inverted car");
    case Spot::Seal:
        return tr(L"扳下铜闸", L"Pull copper switch");
    case Spot::Deck:
        return tr(L"听取程音的录音", L"Play Yin's tape");
    case Spot::Glass:
        return tr(L"查看敲响的窗", L"Check the knocking");
    case Spot::Door:
        text = tr(L"下车搜寻", L"Disembark");
        break;
    case Spot::Seats:
        text = tr(L"清点乘客", L"Check tickets");
        break;
    case Spot::Workbench:
        text = tr(L"工坊与物资交换", L"Workshop & barter");
        break;
    case Spot::Switch:
        text = tr(L"配电箱", L"Switchboard");
        break;
    case Spot::Cache:
        text = tr(L"搜寻物资", L"Search supplies");
        break;
    case Spot::Person:
        text = tr(L"询问幸存者", L"Talk to survivor");
        break;
    case Spot::Key:
        text = tr(L"扳动道岔", L"Throw points");
        break;
    case Spot::Return:
        text = tr(L"登车", L"Board");
        break;
    case Spot::Archive:
        text = tr(L"阅读记录", L"Read record");
        break;
    case Spot::West:
    case Spot::East:
        text = tr(L"接通信号", L"Power signal");
        break;
    case Spot::Core:
        text = tr(L"接入母钟", L"Access master clock");
        break;
    default:
        return {};
    }
    return text;
}
Str Game::objective() const {
    if (r.split)
        return ridgeGoal();
    if (branch)
        return branchGoal();
    if (r.step == 1 && r.relay && r.outside && !r.archivePart)
        return firstGoal();
    if (r.towChoice && r.step < 2 && (!r.step || !r.driving))
        return firstGoal();
    if (r.driving)
        return (r.autoDrive ? tr(L"自动驾驶", L"Auto") : tr(L"手动驾驶", L"Manual")) + Str(L"   ") + label(Up) +
               L"/" + label(Down) + tr(L" 换挡   ·   ", L" throttle    ") + name(r.dest) + L"   " +
               to_wstring(ir(r.meters)) + L" m";
    if (!r.outside)
        return r.station && !r.cleared
                   ? label(Map) + tr(L" 下车搜寻   ·   日志可管理车厢", L" disembark  /  Manage cars via log")
                   : label(Map) + tr(L" 选线  ·  ", L" routes   ") + label(Left) + L"/" + label(Right) +
                         tr(L" 移动   ·   日志可管理车厢", L" move  /  Manage cars via log");
    if (r.station == Ridge)
        return ridgeGoal();
    if (r.station == Hub)
        return hubGoal();
    if (southern())
        return desertGoal();
    if (east())
        return eastGoal();
    if (northern())
        return northGoal();
    if (waitingRoom() && r.p.x < 330 && !r.relay)
        return tr(L"地面蓝十字可进候诊室   ·   主线向右", L"Blue cross: optional ward / Main line east");
    if (r.station == 3 && r.relay && !r.seedBank)
        return label(Map) + tr(L" 返车 · 高台苗圃，下层泵房", L" board / Nursery above, pumps below");
    if (r.station == 4 && r.relay && !r.insulated)
        return label(Map) + tr(L" 返车 · 上层冰原，下层泵房", L" board / Icefield above, pumps below");
    if (r.relay)
        return label(Map) + tr(L" 返回列车    ·    向右探索支路", L" board   /   Optional siding to the right");
    if (activeBoss())
        return r.expose     ? tr(L"攻击中央红心！", L"Hit the red heart!")
               : r.boss > 3 ? tr(L"接通左侧黄灯", L"Light the left signal")
                            : tr(L"接通右侧黄灯", L"Light the right signal");
    if (finalStop())
        return tr(L"向右走，接入母钟", L"Access the clock to the right");
    return label(Jump) +
           tr(L" 跳跃   ·   登上右侧高台扳动道岔", L" jump   /   Throw the points on the right platform");
}
Str Game::title() const {
    if (wardPage())
        return wardTitle();
    if (page >= Page::Career)
        return page >= Page::Garden ? gardenTitle() : careerTitle();
    if (page >= Page::WinchDesk)
        return rescueTitle();
    if (page >= Page::Points)
        return hubTitle();
    if (page >= Page::Dispatch)
        return serviceTitle();
    if (page >= Page::Records)
        return eastTitle();
    if (page >= Page::Crane)
        return chapterTitle();
    if (page >= Page::Hold && page <= Page::Coupler)
        return transportTitle();
    switch (page) {
    case Page::Recorder:
        return tr(L"零三点十七分   /   程音", L"03:17   /   Yin");
    case Page::Family:
        return tr(L"方禾   /   迟到的班次", L"Fang   /   The late service");
    case Page::Salvage:
        return branchName(branch);
    case Page::Sidings:
        return tr(L"零号台   /   封闭支线", L"Dispatch sidings");
    case Page::Fleet:
        return tr(L"列车编组", L"Train formation");
    case Page::Depot:
        return tr(L"加挂车厢", L"Attach a car");
    case Page::CarControl:
        return carName(selected);
    case Page::Profile:
        return person(guest) + L"    /    " + tr(stops[home(guest)].work);
    case Page::Team:
    case Page::TeamReport:
        return teamTitle();
    case Page::Relations:
        return person(guest) + tr(L"  /  同桌", L"  /  Tablemates");
    case Page::Testimony:
        return tr(L"夜班谈话", L"Night shift");
    case Page::Slots:
        return tr(L"行车档案", L"Journey files");
    case Page::Confirm:
        return tr(L"已有行程", L"Existing journey");
    case Page::Setup:
        return tr(L"签发车票", L"Issue ticket");
    case Page::Intro:
        return tr(L"零号调度台来电", L"Wire from Dispatch Zero");
    case Page::Route:
        return tr(L"东行线路图", L"Eastbound lines");
    case Page::Arrival:
        return name(r.station) + (r.parcel < 0 ? tr(L"  ·  交箱  粮+4 药+1", L"  /  Delivered +4 food +1 kit")
                                               : tr(L"   ·   到站", L"   /   Arrived"));
    case Page::Power:
        return tr(L"动力车   /   配电", L"Power car");
    case Page::Retrofit:
        return tr(L"车厢改造", L"Retrofit cars");
    case Page::Evidence:
        return tr(L"读票机   /   热印记录", L"Thermal ticket reader");
    case Page::Shop:
        return tr(L"工务车   /   修造", L"Workshop");
    case Page::Trade:
        return tr(L"站台交换", L"Platform barter");
    case Page::Manifest:
        return tr(L"乘客名册", L"Passenger roll");
    case Page::Inquiry:
        return tr(L"重号车票   /   07", L"Duplicate ticket 07");
    case Page::Recruit:
        return person(recruitId()) + L"   /   " + tr(stops[r.station].work);
    case Page::Note:
        return name(r.station) + tr(L"   /   记录", L"   /   Record");
    case Page::Relay:
        return tr(L"零号台   /   联锁机", L"Zero   /   Interlock");
    case Page::Relic:
        return tr(L"封存的失物", L"Lost property");
    case Page::Medals:
        return tr(L"成就", L"Achievements");
    case Page::Bag:
        return tr(L"行囊和装备", L"Inventory");
    case Page::Journal:
        return tr(L"行车日志", L"Rail log");
    case Page::Pause:
        return tr(L"行程暂停", L"Paused");
    case Page::Keys:
        return tr(L"按键   /   左右切换主键和备用键", L"Keys   /   Left or right for alternate");
    case Page::Options:
        return tr(L"设置", L"Settings");
    case Page::About:
        return tr(L"关于作者", L"About the author");
    case Page::Loss:
        return r.integrity <= 0 ? tr(L"列车脱轨", L"Derailment") : tr(L"灯灭了", L"Lights out");
    case Page::Terminal:
        return tr(L"正午旁路", L"Noon bypass");
    case Page::Ending:
        return tr(endings[r.ending]);
    case Page::Archive:
        return tr(L"终点档案", L"Terminal archive");
    case Page::Review:
        return tr(endings[review]);
    case Page::Incident:
        if (r.event == 8)
            return tr(L"重复的求救", L"A repeated distress call");
        if (r.event == 6)
            return tr(L"夜班争执", L"Night shift dispute");
        return tr(L"车内异响", L"A sound aboard");
    default:
        return {};
    }
}
Str Game::body() const {
    if (wardPage())
        return wardBody();
    if (page >= Page::Career)
        return page >= Page::Garden ? gardenBody() : careerBody();
    if (page >= Page::WinchDesk)
        return rescueBody();
    if (page >= Page::Points)
        return hubBody();
    if (page >= Page::Dispatch)
        return serviceBody();
    if (page >= Page::Records)
        return eastBody();
    if (page >= Page::Crane)
        return chapterBody();
    if (page >= Page::Hold && page <= Page::Coupler)
        return transportBody();
    if (page == Page::Recorder) {
        Str line = r.towChoice == 1 ? tr(L"「哥，你拉过来的是我的声音。」", L"‘You pulled my voice across.’")
                   : r.towChoice == 2 ? tr(L"「你切断了钢索。我只好把声音藏进车里。」",
                                           L"‘You cut the cable. I hid my voice on the train.’")
                                      : tr(L"「哥，别相信一模一样的回音。」", L"‘Never trust a perfect echo.’");
        return line + tr(L"「人听见敲门会问是谁。它只会一模一样地敲回来。」",
                         L" ‘A person asks who is there. It knocks back exactly as you did.’");
    }
    if (page == Page::Family)
        return tr(L"女孩掰开灯果，露出两粒种子。「姐，我就知道你认得那行字。」她想在这里重建苗圃。方禾看向你，"
                  L"手里握着那张还没到站的票。",
                  L"The girl splits the fruit. Two seeds. 'Sis, I knew you would recognise my writing.' She "
                  L"wants to rebuild the nursery here. Fang looks at you, her ticket still in hand.");
    if (page == Page::Salvage)
        return discovery();
    if (page == Page::Sidings)
        return tr(L"维修隧道通往旧站。可以补取遗物，也能进入被抹去的无名站。",
                  L"Maintenance tunnels lead back to both sites and the station erased from the map.");
    if (page >= Page::Fleet && page <= Page::Depot)
        return fleetBody();
    if (page == Page::Team || page == Page::TeamReport)
        return teamBody();
    if (page == Page::Profile || page == Page::Testimony || page == Page::Relations || page == Page::Manifest)
        return crewBody();
    auto num = [](int n) { return to_wstring(n); };
    switch (page) {
    case Page::Slots:
        return tr(L"停车后自动记录。请选择一条独立行程。",
                  L"Automatic checkpoints at stops. Select a journey.");
    case Page::Confirm:
        return tr(L"签发新车票后，原行程将被覆盖。", L"Starting a new journey replaces this file.");
    case Page::Setup:
        return mode == Endless     ? tr(L"无限接续各地支线，直到列车熄火。",
                                        L"Keep travelling between branches for as long as you can.")
               : mode == Challenge ? tr(L"种子决定起始物资、怪物、补给点和突发事件。",
                                        L"The seed sets supplies, enemies, caches and incidents.")
               : mode == Hard
                   ? tr(L"较少的储备，更多敌人和伤害。", L"Lower reserves. More enemies. Higher damage.")
                   : tr(L"太阳已经消失了。只要列车还在前进，人类就还有希望。停车之后，重新清点乘客。",
                        L"The sun is gone. As long as the train moves, there is hope. Count the passengers "
                        L"after every stop.");
    case Page::Intro:
        return Str(tr(stops[0].record)) + L"  " +
               tr(L"「东行线路已恢复。终点站仍有日光。请尽可能携带乘客。不要在没有名字的车站停车。」",
                  L"Eastbound line restored. Daylight at the terminus. Bring as many as you can. Never stop at "
                  L"a nameless station.");
    case Page::Route:
        if (r.step == 1 && r.crew && carIndex(Ward) >= 0)
            return tr(L"留观需要持续供电。可在动力车用 1 零件补 45 电。",
                      L"Isolation needs power. At the engine, trade 1 part for 45 charge.");
        if (firstRun())
            return tr(L"去雨庭接医生，或去钢厂找钳工。选好后自动发车。",
                      L"Pick a medic or a fitter. The train starts automatically.");
        if (r.charter)
            return r.station == Hub ? tr(L"联络专车。可到枢纽联络台取消委托。",
                                         L"Rescue shuttle. Cancel at the hub desk if needed.")
                                    : tr(L"原线返回枢纽，带回委托对象领取报酬。",
                                         L"Return to the hub with the missing passenger for pay.");
        if (r.station == 5)
            return tr(L"驻地有电缆故障。中央枢纽可回访错过的支站。",
                      L"Expect a fault on the fort line. Central offers rescue shuttles.");
        if (r.station == Hub)
            return tr(L"断脊隧道有塌方风险。先检查车尾的客人与货物。",
                      L"Rockslide warning at Spine Tunnel. Check the rear cars.");
        if (r.station == Salt || r.station == 8 || r.station == 3 || r.station == 4)
            return tr(L"盐海热风会使引擎过热，建议开启自动喷淋。",
                      L"Hot desert winds. Arm auto flush for the salt line.");
        if (r.station == 7 && r.contract > 0)
            return tr(L"托运目的地是回声隧道。改走零号台将违约，信任 -2。",
                      L"Deliver at Echo Tunnel. Diverting to Dispatch forfeits cargo and 2 trust.");
        if (r.station == 8 && (r.missing || r.contract > 0))
            return tr(L"离开将放弃未完成的搜救或托运。可返回车门下车。",
                      L"Leaving ends unfinished rescue and delivery. Disembark at the door to finish.");
        return name(r.station) + L"   /   " + num(r.km) +
               tr(L" km    选线后自动发车。手动调速可改变油耗与磨损。",
                  L" km   Choose a line to depart. Manual speed affects fuel and wear.");
    case Page::Arrival:
        if (r.towChoice && r.step == 1)
            return tr(L"下车向右找物资和乘客，再登上右侧高台扳动道岔。",
                      L"Go right for supplies and a survivor. Throw the switch on the high platform.");
        if (waitingRoom() && r.observing)
            return tr(
                L"隔离车里两人报出相同的名字。站台蓝十字后有旧病历。可先调查，也可继续向右开通线路。",
                L"Both gave the same name. Look behind the blue cross for their chart, or continue east.");
        if (r.station == Ridge)
            return rescueBody();
        if (r.station == Hub)
            return hubBody();
        if (r.station == Salt)
            return tr(L"先开地面水泵，攀上西侧高台读值守簿。靠近蓝色挡板能挡风。",
                      L"Start the ground pump. Read the log on the upper deck. Blue panels break the wind.");
        if (r.station == Fair)
            return tr(
                L"摩天轮在无人时还会转。西侧检修单写着松开钢索的次序。注意报幕人的红色标记。",
                L"The empty wheel turns. The west deck holds the lock order. Watch the Announcer's red marks.");
        if (r.station == Fort)
            return tr(L"探照灯追踪移动和亮光。向右投出诱光弹，或熄灯慢行。高处的总闸能关闭警戒。",
                      L"The tower tracks movement and light. Throw a flare or walk slowly in darkness. Cut "
                      L"power above the fence.");
        if (r.station == Institute)
            return tr(
                L"醒来的影子会跟随你的脚步。它比你慢两秒半。把两块门垫同时压下去。",
                L"A shadow follows your steps, two and a half seconds late. Press both door plates at once.");
        if (r.station == 8)
            return tr(L"检修簿在入口右侧。逐光蛾不怕刀枪，用亮光引它撞上铜网。",
                      L"Read the log near the entrance. Lure the moth into live copper before attacking.");
        if (r.station == 7)
            return tr(L"跳上吊机平台理顺车号。去东侧货台接单，空仓储车可运灯丝。",
                      L"Jump to the crane to sort the cars. Bring an empty freight van to the east dock.");
        return Str(tr(stops[r.station].brief)) + tr(L"。请清点乘客。", L". Count the passengers. ") +
               shiftReport();
    case Page::Retrofit:
    case Page::Shop:
    case Page::Trade:
        return Str(tr(L"零件 ", L"Parts ")) + num(r.scrap) + tr(L"    车况 ", L"   Hull ") +
               num(ir(r.integrity)) + tr(L"    粮 ", L"   Food ") + num(r.food) + tr(L"    油 ", L"   Fuel ") +
               num(ir(r.fuel));
    case Page::Power:
        return Str(tr(L"电池 ", L"Cell ")) + num(ir(r.power)) +
               tr(L"%   熄灯会放任重影破坏设施。停暖会在冻湖受伤。",
                  L"%   Echoes damage unlit cars. No heat means frostbite at Frost Relay.");
    case Page::Inquiry:
        if (r.voicePlayed)
            return r.echo == 1 ? tr(L"录音里传来三声敲击。A 原样敲了三声。B 小声问：「谁在外面？」",
                                    L"Three knocks on tape. A copies all three. B asks who is outside.")
                               : tr(L"录音里传来三声敲击。A 小声问：「谁在外面？」B 原样敲了三声。",
                                    L"Three knocks on tape. A asks who is outside. B copies all three.");
        return person((r.crew & 2) ? 1 : 2) +
               tr(L" 的票用了两次。监控里 A 彻夜未眠，B 睡了七小时。领餐本上只有一个签名。谁是重影？",
                  L" used one ticket twice. A never slept. B slept seven hours. Only one signed for food. "
                  L"Which is the echo?") +
               (r.evidence ? (r.echo == 1 ? tr(L"  A 无孔，B 有孔。", L"  A blank, B punched.")
                                          : tr(L"  A 有孔，B 无孔。", L"  A punched, B blank."))
                           : L"");
    case Page::Evidence:
        return Str(tr(L"路务署验票规程：热敏票只认活人体温。值夜班、发烧和失眠不会影响验票结果。读票机记录  ",
                      L"Only living warmth punches a ticket. A night shift, a fever or sleeplessness will not "
                      L"affect the result. Reader log  ")) +
               (r.echo == 1 ? tr(L"A 无孔，B 有热孔。", L"A blank, B warm punch.")
                            : tr(L"A 有热孔，B 无孔。", L"A warm punch, B blank.")) +
               tr(L"隔离哪位？", L" Who is the echo?");
    case Page::Recruit:
        return Str(tr(stops[r.station].line)) + tr(L"   每站消耗 1 口粮。", L"   Costs one ration per stop.");
    case Page::Note:
        if (r.station == Salt)
            return Str(tr(stops[Salt].record)) + tr(L"    个位  ", L"    Units  ") + to_wstring(channel() % 10);
        return tr(stops[r.station].record);
    case Page::Relay:
        return tr(L"程音的铅笔字：让三盏灯同时亮起。每扳一次，与之相连的灯都会改变状态。",
                  L"Yin's pencil note / Light all three at once. Each lever reverses its connected lamps.");
    case Page::Relic:
        return tr(L"一只抽屉，三件失物。取出一件后，其余两件会从记忆里消失。",
                  L"One drawer. Three objects. Take one and the other two will vanish from memory.");
    case Page::Medals:
        return tr(L"跨行程保存", L"Collected across journeys");
    case Page::Bag:
        return Str(tr(L"扳手与枪械 Lv.", L"Wrench and pistol Lv.")) + num(r.weapon) +
               tr(L"    护甲 Lv.", L"   Armour Lv.") + num(r.armor) + tr(L"    遗物 ", L"    Relic  ") +
               relicName(r.relic) + tr(L"    口粮 ", L"    Rations ") + num(r.food) +
               tr(L"    子弹 ", L"    Rounds ") + num(r.ammo) + tr(L"    药箱 ", L"    Kits ") + num(r.kits) +
               tr(L"    零件 ", L"    Parts ") + num(r.scrap) + tr(L"    已安装模块 ", L"    Modules ") +
               num(std::popcount(unsigned(r.gear))) + tr(L"    种子 ", L"    Seed ") + num(r.seed);
    case Page::Journal:
        return name(tab) + L"    " +
               (!tab || r.notes & (1 << tab) ? tr(stops[tab].record)
                                             : tr(L"记录尚未找到。", L"Record missing."));
    case Page::Pause:
        return tr(L"到站或返车时自动保存。离开将丢失未保存进度。",
                  L"Autosave on arrival and boarding. Unsaved changes will be lost.");
    case Page::About:
        return tr(L"风风风风风子    /    独立制作    ·    选中地址即可复制",
                  L"风风风风风子    /    Independent creator. Select a link to copy.");
    case Page::Loss:
        return tr(L"可以从最近一次停车记录重新出发。", L"Return to your last checkpoint.");
    case Page::Terminal:
        if (tidefall())
            return tr(L"你带回了站牌、日志和失联的乘客。祁远在签名处等你，石辛已经取出了最后一颗道钉。",
                      L"The sign, the logs and a missing passenger are back. Qi waits at the signature line. "
                      L"Shi holds the last spike.");
        if (r.broadcast == 1)
            return trueSignal() ? tr(L"哨兵接起话筒，计时员按住秒针。那两声回答还在等你发出。",
                                     L"The sentry lifts the microphone. The timekeeper holds the second hand. "
                                     L"Both wait for your signal.")
                                : tr(L"原带已经公开。还需要温鹭和苏芒两人的证词与心愿，以及两站的文件。",
                                     L"The tape is public. Check both station records and complete Wen and "
                                     L"Su’s favours.");
        return tr(L"每一束失踪的光都汇向这里。两张活票可以证明时间在流动。程音的手停在秒针上。",
                  L"All the missing sunlight ends here. Two warm tickets can prove time moves. Yin holds the "
                  L"second hand still.");
    case Page::Ending:
        return tr(epilogues[r.ending]);
    case Page::Review:
        return tr(epilogues[review]);
    case Page::Archive:
        return Str(tr(L"最远 ", L"Best ")) + num(hist.km) + L" km    " + num(hist.best) +
               tr(L" 站    记录 ", L" stops    Records ") + num(std::popcount(hist.notes)) +
               tr(L"    击退 ", L"    Kills ") + num(hist.kills);
    case Page::Incident:
        if (r.event == 8)
            return Str(tr(L"「水塔下有六个人，请开门。」电台里有风声。",
                          L"“Six of us at the water tower. Open up.” Wind fills the radio. ")) +
                   (r.rescued ? tr(L"值班簿上记着六人已经进了避险所。",
                                   L"The log says six people already reached shelter.")
                              : tr(L"值班簿的避险所签收栏依旧空白。", L"The shelter has signed for no one."));
        if (r.event == 6) {
            int a = member(0), b = member(1);
            return person(a) + tr(L" 听见尾车有人讨水。", L" hears a voice begging for water in the rear. ") +
                   person(b) +
                   tr(L" 说门外只有他们自己的回声。谁来守那扇门？",
                      L" swears it is their own echo. Who will guard the door?");
        }
        if (r.event == 2)
            return tr(L"车尾多出一节没有窗的车。它的灯接在你的线路上。",
                      L"A windowless carriage joined the tail. Its lights draw from your circuit.");
        if (r.event == 3)
            return tr(L"餐车的空座位上放着一只药箱，旁边留着两只空碗。",
                      L"An empty seat holds a medical kit and two empty bowls.");
        if (r.event == 4)
            return tr(L"窗外并行的另一列车，司机用你的手势示意接货。",
                      L"Another train is keeping pace. Its driver uses your hand signal to offer cargo.");
        return tr(L"每一扇车门都在响。广播里有人念出你明天的死亡时间。",
                  L"Every door is knocking. The radio announces the time of your death tomorrow.");
    default:
        return {};
    }
}
} // namespace rail
