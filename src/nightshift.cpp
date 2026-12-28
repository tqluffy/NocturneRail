#include "game.hpp"
#include "story.hpp"
namespace rail {
namespace {
constexpr Text crates[] = {{L"空位", L"Empty"},
                           {L"1 · 医疗", L"1 · Medical"},
                           {L"2 · 邮政", L"2 · Mail"},
                           {L"3 · 油罐", L"3 · Tanker"}};
constexpr int place[] = {100, 10, 1};
constexpr Text lives[] = {
    {L"林葵在月台支起诊床。这一次她给自己留出了夜班后的早晨。",
     L"Lin opened a platform clinic. This time she kept the morning after her shift for herself."},
    {L"孟秋带着灯工的线轴回到炉口，把升降井重新接上了电。",
     L"Meng carried the keeper's spool back to Kiln Works and restarted the lift."},
    {L"方禾在退水的树根上找到了妹妹留下的路标。她沿着那条路向北走去。",
     L"Fang found her sister's trail marks in the exposed roots. She followed them north."},
    {L"秦砾用潮汐发电芯给湖边的学校点亮了第一排灯。",
     L"Qin wired the rotor to a lakeside school. A first row of lamps came alive."},
    {L"祝眠抄完了最后一格电报。那张纸背面，终于没有新的求救。",
     L"Zhu filled the final space on the telegram. No new distress call appeared on the back."},
    {L"温鹭把点名册翻到空白的一页，在第一行写下自己的名字。",
     L"Wen opened a blank page in the roll and wrote her own name first."},
    {L"苏芒教孩子们做日晷。每一根影子都只属于一个人。",
     L"Su taught the children to build sundials. Each shadow belonged to just one person."},
    {L"沙霁把避险所登记在册。以后每一列车都在那里停上三分钟。",
     L"Sha put the shelter on the map. Every train now stops there for three minutes."},
    {L"罗絮把最后一截钢索架过盐沟。人们终于能走出乐园。",
     L"Luo stretched the last cable over the salt ravine. The stranded visitors could finally leave."},
    {L"祁远把失联站名亲手写回地图。新的时刻表从此留出等人的三分钟。",
     L"Qi put the missing name back on the map. Every timetable now allows three minutes to wait for "
     L"someone."},
    {L"石辛在山口铺下第三根钢轨。此后每一列车，都有一条可以退回去的路。",
     L"Shi laid a third rail at the pass. Every train now has a way back."}};
static_assert(std::size(lives) == CrewLimit);
int original(const Run &r) {
    return int(mix(r.seed + 93 * r.missing) % 2);
}
} // namespace
void Game::removePerson(int id, bool deceased) {
    if (!id || !aboard(id))
        return;
    for (int i = 1; i <= CrewLimit; i++)
        if (i != id && aboard(i)) {
            auto &other = r.staff[i];
            int grief = r.bonds[id][i] >= 2 ? 20 : 5;
            other.trust = std::max(0, other.trust - grief);
            other.fatigue = std::min(100, other.fatigue + grief);
        }
    leaveWard(id);
    r.crew &= ~(1 << id);
    r.trapped &= ~(1 << id);
    r.staff[id].bed = -1;
    if (deceased)
        r.dead |= 1 << id;
    else
        r.left |= 1 << id;
    if (id <= 2) {
        r.job = 0;
        if (r.caseState == 1)
            r.caseState = 3;
    }
    if (r.intruder == id)
        r.intruder = 0;
    r.trust--;
}
Str Game::outcome(int i) const {
    if (i == 3 && r.reunion == 2)
        return tr(L"姐妹把枢纽废弃的候车室改成苗圃。第一批收成都送上了夜班车。",
                  L"The sisters planted the old waiting room at Central. Their first harvest went to the night "
                  L"train.");
    if (r.abandoned & (1 << i))
        return tr(L"最后一次听到这个名字，是在隧道深处的断车里。此后的客票上，那一格一直空着。",
                  L"That name was last heard in a carriage stranded in the tunnel. The seat has been empty "
                  L"ever since.");
    if (r.dead & (1 << i))
        return tr(L"名册上只剩一行铅笔字。相邻的座位一直没人坐。",
                  L"A pencil entry in the roll. Nobody ever took the seat beside it.");
    if ((r.left & (1 << i)) && !(r.lost & (1 << i)))
        return tr(L"在中途离开了列车。再没有人听见那串熟悉的脚步。",
                  L"Left the train before the last stop. Those familiar footsteps never returned.");
    if ((r.lost & (1 << i)) || r.intruder == i || r.missing == i)
        return tr(L"声音仍从隧道里传来。你带走的只有一张冷票。",
                  L"A voice still carries from the tunnel. All you brought out was a cold ticket.");
    if (r.ending == 4)
        return tr(L"在灰港重新排队。售票员伸手之前，已经知道票价。",
                  L"Back in the queue at Ash Quay, knowing the fare before the clerk asks.");
    if (r.ending == 2)
        return tr(L"接下下一班夜岗，把空铺留给下一位陌生人。",
                  L"Took the next watch and saved a berth for a stranger.");
    if (r.ending == 3)
        return tr(L"进城后再也没能在冬夜的车窗上呵出雾气。",
                  L"After entering the city, no winter window ever fogged under their breath.");
    if (i == 3 && r.reunion == 1)
        return tr(L"方禾每过一站就寄回一包种子。后来她收到一张车票，背面画满了发芽的日期。",
                  L"Fang mailed seeds from every stop. A ticket came back with a list of sprouting dates.");
    if (r.returnedVoice == i)
        return i == 1 ? tr(L"林葵把两张病历收在一起。她第一次在夜班结束前睡着了。",
                           L"Lin kept the two charts together. For once, she slept before the shift ended.")
                      : tr(L"孟秋在车间留了第二把扳手。没有人碰它，螺栓也没有再松过。",
                           L"Meng kept a second wrench in the shop. Nobody touched it. The bolts held.");
    if (auto story = teamEnding(i); !story.empty())
        return story;
    if (r.staff[i].helped)
        return tr(lives[i - 1]);
    if (i == r.rescuedId)
        return tr(L"常在半夜醒来敲两次墙。隔壁也回敲两声，于是又能睡下。",
                  L"At night, two knocks on the wall. Two in reply from the next berth. Then sleep.");
    return r.staff[i].trust >= 60
               ? tr(L"收下你的车钥匙，答应护送下一批人回家。",
                    L"Accepted your keys and promised to bring the next group home.")
               : tr(L"下车时只拿走了自己的行李。月台上的脚印一直通向远方。",
                    L"Stepped down with one bag. Footprints crossed the platform and carried on.");
}
Str Game::chapterTitle() const {
    switch (page) {
    case Page::Audit:
        return person(guest) + tr(L"   /   归车复核", L"   /   Recheck");
    case Page::Expel:
        return tr(L"封闭站门", L"Seal the door");
    case Page::Crane:
        return tr(L"北场吊机", L"North crane");
    case Page::Receipt:
        return r.station == 7 ? tr(L"封车托运", L"Sealed freight") : tr(L"东口签收", L"East dock");
    case Page::Knock:
        return tr(L"第十一声", L"Eleven knocks");
    case Page::Returnee:
        return tr(L"两扇门", L"Two doors");
    case Page::Survivors:
        return tr(L"下车以后", L"After the journey");
    case Page::Epilogue:
        return person(reportId);
    default:
        return tr(L"隧道维修簿", L"Tunnel log");
    }
}
Str Game::chapterBody() const {
    switch (page) {
    case Page::Expel:
        return person(guest) + tr(L" 将被永久留在这里。若判断错误，其他乘客也会失去信任。",
                                  L" will be left here forever. A mistake will cost you the trust of others.");
    case Page::Audit: {
        Str s = tr(L"重影能模仿外貌，无法留下热印。", L"An echo can copy a face but leaves no thermal mark.");
        if (r.interviewed & (1 << guest))
            s += r.intruder == guest
                     ? tr(L"  你连敲三下。对方连力道也原样重复。",
                          L"  They repeat your three taps, exactly as loud.")
                     : tr(L"  你连敲三下。对方回敲两次。", L"  You knock three times. Two taps come back.");
        if (r.scanned & (1 << guest))
            s += r.intruder == guest ? tr(L"  热印纸仍是白的。", L"  The thermal paper stays blank.")
                                     : tr(L"  票上有清晰的热印。", L"  A warm print blooms on the ticket.");
        return s;
    }
    case Page::Crane:
        return Str(tr(L"从左至右排成 1、2、3。选中一轨与吊钩交换，吊钩必须清空。当前吊钩   ",
                      L"Sort left to right as 1, 2, 3. Swap a track with the hook. Finish with an empty hook. "
                      L"Held   ")) +
               tr(crates[r.magnet]);
    case Page::Receipt:
        if (r.station == 7)
            return tr(L"运一批灯丝到回声隧道，报酬 7 零件、8 口粮。需一节空仓储车，增重 9 吨。断钩弃货将失信。",
                      L"Bring filaments to Echo Tunnel for 7 parts and 8 rations. One empty van. Adds 9 t. "
                      L"Abandoning the load costs trust.");
        return tr(
            L"灯丝接通了旧报务室。回执上落款是程音，时间比现在晚七分钟。",
            L"The filaments light the old telegraph room. Yin signed the receipt seven minutes from now.");
    case Page::Knock:
        return person(r.missing) +
               tr(L" 的座位空了。广播说东口有两人都拿着同一张票。列车与隧道之间，只有敲击声还在往返。",
                  L" has disappeared. Two people at the east hatch carry the same ticket. Only their knocks "
                  L"pass between the train and the tunnel.");
    case Page::TrackLog:
        return tr(L"逐光蛾会冲向最后的亮点。开灯站进铜圈，红柱出现后闪开，再击打翼根。第二次跳过横波，第三次锁"
                  L"定后关灯。",
                  L"The moth dives at light. Stand in the lit ring, dodge the red column, then strike its "
                  L"wing. Jump the low wave from round two. Go dark after the last lock.");
    case Page::Returnee: {
        Str s =
            person(r.missing) + tr(L" 的声音同时出现在两道门后。重影只能重复刚才的声音。开门后另一侧会被封死。",
                                   L" calls from both doors. An echo can only repeat what it hears. Opening "
                                   L"one door seals the other.");
        if (r.receipt & 1)
            s += original(r) ? tr(L"   左门照敲三下，右门只答两下。",
                                  L"   Left repeats all three. Right answers twice.")
                             : tr(L"   左门只答两下，右门照敲三下。",
                                  L"   Left answers twice. Right repeats all three.");
        if (r.receipt & 4)
            s += original(r) ? tr(L"   右门有人呼吸。", L"   Breathing on the right.")
                             : tr(L"   左门有人呼吸。", L"   Breathing on the left.");
        if (r.receipt & 2)
            s += original(r) ? tr(L"   热印在右侧。", L"   Warm print on right.")
                             : tr(L"   热印在左侧。", L"   Warm print on left.");
        return s;
    }
    case Page::Epilogue:
        return outcome(reportId);
    case Page::Survivors:
        return tr(L"你在最后一页补齐了名字。", L"You fill in the names on the last page.");
    default:
        return {};
    }
}
std::vector<Str> Game::chapterRows() const {
    std::vector<Str> out;
    switch (page) {
    case Page::Audit:
        return {tr(L"敲击暗号", L"Knock code"), tr(L"测热印    /   消耗 6 电", L"Thermal print   /   6 charge"),
                tr(L"将其留在车站", L"Leave at station"), tr(L"继续同行", L"Keep aboard")};
    case Page::Expel:
        return {tr(L"取消", L"Cancel"), tr(L"确认关门", L"Confirm departure")};
    case Page::Crane:
        for (int i = 0; i < 3; i++)
            out.push_back(Str(tr(L"轨道 ", L"Track ")) + to_wstring(i + 1) + L"     " +
                          tr(crates[r.crane / place[i] % 10]));
        break;
    case Page::Receipt:
        out.push_back(r.station == 7 ? tr(L"装入空仓储车", L"Load empty van")
                                     : tr(L"卸货并领取报酬", L"Deliver and collect payment"));
        break;
    case Page::Knock:
        return {tr(L"记住名字，前往东口", L"Remember the name. Reach the east hatch.")};
    case Page::Returnee:
        out = {tr(L"开左门", L"Open left"), tr(L"开右门", L"Open right"),
               tr(L"敲三下，听回音", L"Knock three times and listen"),
               tr(L"验热印    /    需完成托运", L"Read thermal log   /   Delivery required")};
        if (r.archivePart == 1)
            out[3] = tr(L"比对录音   /   检查呼吸", L"Compare tape   /   Check breathing");
        break;
    case Page::Survivors:
        for (int i = 1; i <= CrewLimit; i++)
            if ((r.crew | r.lost | r.dead | r.left) & (1 << i))
                out.push_back(person(i) + L"   /   " + tr(stops[home(i)].work));
        out.push_back(tr(L"封存车票", L"File the ticket"));
        return out;
    default:
        break;
    }
    out.push_back(tr(L"返回", L"Back"));
    return out;
}
void Game::chapterAction() {
    if (page == Page::Audit) {
        if (!choice) {
            r.interviewed |= 1 << guest;
            sound(Cue::Wire);
        }
        if (choice == 1) {
            if (!(r.scanned & (1 << guest))) {
                if (r.power < 6) {
                    notify(tr(L"电量不足", L"Not enough charge."));
                    return;
                }
                r.power -= 6;
                r.scanned |= 1 << guest;
                sound(Cue::Bell);
            }
        }
        if (choice == 2) {
            if (r.driving || r.outside) {
                notify(tr(L"请在停稳的列车上执行", L"Board a stopped train first."));
                return;
            }
            open(Page::Expel);
        }
        if (choice == 3)
            open(Page::Profile);
        return;
    }
    if (page == Page::Expel) {
        if (!choice) {
            open(Page::Audit);
            return;
        }
        bool echo = guest == r.intruder;
        if (echo) {
            leaveWard(guest);
            r.crew &= ~(1 << guest);
            r.staff[guest].bed = -1;
            r.intruder = 0;
            ++r.trust;
            if (guest <= 2)
                r.job = 0;
        } else
            removePerson(guest, false);
        open(Page::Play);
        notify(echo ? tr(L"门外只剩一件空外套。", L"Only an empty coat is left outside.")
                    : tr(L"热气在玻璃上凝成一层雾。你留下了活人。",
                         L"Breath fogs the window. You left a living soul behind."),
               480);
        return;
    }
    if (page == Page::Survivors) {
        int row = 0;
        for (int i = 1; i <= CrewLimit; i++)
            if ((r.crew | r.lost | r.dead | r.left) & (1 << i)) {
                if (choice == row++) {
                    reportId = i;
                    open(Page::Epilogue);
                    return;
                }
            }
        open(Page::Title);
        return;
    }
    if (page == Page::Epilogue) {
        open(Page::Survivors);
        return;
    }
    if (page == Page::Knock || page == Page::TrackLog || choice == int(chapterRows().size()) - 1) {
        open(Page::Play);
        return;
    }
    if (page == Page::Crane) {
        int k = place[choice];
        int previousCar = r.crane / k % 10;
        r.crane += (r.magnet - previousCar) * k;
        r.magnet = previousCar;
        sound(Cue::Start);
        if (r.crane == 123 && r.magnet == 0) {
            r.dispatched = 1;
            r.scrap += 4;
            r.food += 4;
            open(Page::Play);
            notify(tr(L"道闸升起 · 零件 +4  粮 +4", L"Barrier lifted. +4 parts, +4 food."));
        }
        return;
    }
    if (page == Page::Receipt) {
        if (r.station == 7) {
            int id = freeWagon();
            if (id < 0) {
                notify(tr(L"请在列车上加挂或腾空一节仓储车", L"Board and attach or empty a freight van."));
                return;
            }
            r.contract = id;
        } else {
            r.contract = -2;
            r.scrap += 7;
            r.food += 8;
            r.trust++;
        }
        open(Page::Play);
        sound(Cue::Item);
        return;
    }
    if (page == Page::Returnee) {
        if (choice == 2) {
            r.receipt |= 1;
            replyTicks = 255;
            sound(Cue::DoorAnswer, original(r) ? .82f : -.82f);
            return;
        }
        if (choice == 3) {
            if (r.archivePart == 1) {
                r.receipt |= 4;
                sound(Cue::Whisper, original(r) ? .8f : -.8f);
            } else if (r.contract == -2)
                r.receipt |= 2;
            else
                notify(tr(L"先到右边货台交付灯丝", L"Deliver filaments at the dock on the right."));
            return;
        }
        int who = r.missing;
        r.crew |= 1 << who;
        r.staff[who].x = float(doorX());
        if (choice == original(r)) {
            r.rescuedId = who;
            r.lost &= ~(1 << who);
            r.trust += 2;
            r.staff[who].trust = std::min(100, r.staff[who].trust + 20);
            sound(Cue::Bell);
        } else {
            r.intruder = who;
            --r.trust;
            sound(Cue::Whisper);
        }
        r.missing = 0;
        open(Page::Play);
        notify(
            tr(L"一个人回到了车上。请重新清点乘客。", L"One traveller returned. Count the passengers again."),
            360);
    }
}
} // namespace rail
