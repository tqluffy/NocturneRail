#include "game.hpp"
#include "story.hpp"
namespace rail {
namespace {
struct Bio {
    int age;
    Text job, request, memory;
};
constexpr Bio profiles[] = {
    {34,
     {L"每站治疗司机和伤员", L"Heals the driver and crew"},
     {L"在矿井救出被困的灯工", L"Rescue the lamp keeper in the mine"},
     {L"那天我在抢救室值夜。病人没了脉搏，床边的影子却一直在替他呼吸。",
      L"I worked triage that night. My patient lost his pulse, but his shadow kept breathing."}},
    {48,
     {L"每站修车并维护损坏最重的车厢", L"Repairs the hull and weakest car"},
     {L"从矿井带回绞盘线轴", L"Retrieve the winch spool from the mine"},
     {L"我把灯工留在闸门后面了。现在每次拧螺丝，总有只手在另一头帮我扶住。",
      L"I left the keeper behind that gate. Now a hand steadies every bolt I tighten."}},
    {27,
     {L"每站补充一份口粮", L"Forages one ration per stop"},
     {L"抽干沉城的旧泵房", L"Drain the drowned pumping station"},
     {L"水退了，树根才会露出来。我在根上刻过妹妹的名字，现在上面只剩一串班次。",
      L"The roots show at low water. I carved my sister's name there. Now it's a train number."}},
    {39,
     {L"行驶中为电池充电", L"Charges the cells in motion"},
     {L"取回沉城的潮汐发电芯", L"Recover the tidal rotor from the flooded city"},
     {L"沉城断电时，我们把抽水泵接在了轨道上。第二天，整条街收到了十年前的账单。",
      L"We wired the pumps to the rails. The next day a bill arrived for a decade of use."}},
    {61,
     {L"每站回收 18 电量", L"Recovers 18 charge at stops"},
     {L"在零号台解开三灯联锁", L"Light all three lamps at Dispatch Zero"},
     {L"程音每次发报都漏掉最后一个字。我年轻时是替她抄报的人。你看，我还留着那一格。",
      L"Yin always missed her last word. I copied her wires. See how I still leave a space?"}},
    {31,
     {L"每站补充诱光弹，延长格挡时机", L"Supplies flares and widens parries"},
     {L"找回哨塔名册，带苏芒上车", L"Find the fort roll. Bring Su aboard"},
     {L"我最后一次点名，有两个人答了声到。一个在门里，一个在我喉咙里。",
      L"At last roll call two voices answered. One behind the door. One inside my throat."}},
    {44,
     {L"稳定残影并降低供电消耗", L"Stabilises echoes and saves charge"},
     {L"读地下原始记录并公开广播", L"Read and broadcast the vault log"},
     {L"他们删了程音说的最后一句话：把时间还给每个人。",
      L"They cut Yin's last words. Give each person their time back."}},
    {36,
     {L"每站供水，缓解沙漠过热", L"Adds water and cools the engine"},
     {L"帮助水塔右侧的六人车队", L"Help the six at the salt shelter"},
     {L"沙下埋的是一条河。以前我拿脚步量它的宽度，后来改用收音机里的回声。",
      L"There's a river under the salt. I used to pace its width. Now I measure it in radio echoes."}},
    {29,
     {L"每站维护尾钩", L"Repairs the rear coupling"},
     {L"取得九号舱票根并读检修单", L"Keep the stub and read the rigging note"},
     {L"谁都以为摩天轮最顶上离太阳最近。只有我知道，是最下面那一格每天最先看见天光。",
      L"Everyone thinks the top car is closest to the sun. Only I know the lowest cabin sees the light "
      L"first."}},
    {53,
     {L"回枢纽时节省油耗，靠站回收零件", L"Saves fuel to Central. Salvages parts."},
     {L"从联络线接回一名乘客", L"Bring one passenger back by shuttle"},
     {L"十年前我从地图上刮掉了一个名字。那个站每晚仍报到两次，像在等我纠正。",
      L"I scraped a name off the map. The station still checks in twice a night, waiting for me to correct "
      L"it."}},
    {42,
     {L"每站修复驾驶室轮组", L"Repairs cab wheels at each stop"},
     {L"找回断钩日志，整列拖回", L"Recover the log and tow every car"},
     {L"我一生听着车轮数人。塌方前，明明有两列车在一条轨道上。",
      L"I count people by wheelbeats. Before the slide, two trains were on the same track."}}};
static_assert(std::size(profiles) == CrewLimit);
} // namespace
Str Game::dutyName(int d) const {
    const Text names[] = {{L"本职", L"Specialist"},
                          {L"消防值守", L"Fire watch"},
                          {L"随行搜救", L"Field escort"},
                          {L"轮休", L"Rest"},
                          {L"园艺", L"Grower"}};
    return tr(names[d]);
}
int Game::nearestGuest() const {
    float best = 23;
    int who = 0;
    if (r.p.y < Ground - 20)
        return 0;
    for (int i = 1; i <= CrewLimit; i++)
        if (aboard(i)) {
            float d = abs(r.p.x - r.staff[i].x);
            if (d < best) {
                best = d;
                who = i;
            }
        }
    return who;
}
int Game::member(int row) const {
    for (int i = 1; i <= CrewLimit; i++)
        if (aboard(i) && row-- == 0)
            return i;
    return 0;
}
bool Game::working(int i, int duty) const {
    return fit(i) && !onProject(i) && r.staff[i].duty == duty;
}
bool Game::fit(int i) const {
    auto &p = r.staff[i];
    return !inWard(i) && !stranded(i) && aboard(i) && i != r.intruder && p.health >= 30 && p.hunger < 80 &&
           p.fatigue < 85 && p.trust >= 20;
}
int Game::helper(int d) const {
    for (int i = 1; i <= CrewLimit; i++)
        if (working(i, d))
            return i;
    return 0;
}
int Game::post(int i) const {
    if (inWard(i))
        return Ward;
    if (onProject(i))
        return Works;
    if (r.staff[i].duty == Gardener && carIndex(Greenhouse) >= 0)
        return Greenhouse;
    switch (r.staff[i].duty) {
    case Watch:
        return r.fire >= 0 ? r.fire : Engine;
    case Rest:
        return r.staff[i].bed >= 0 && online(r.staff[i].bed / 2) ? r.staff[i].bed / 2 : Coach;
    case Scout:
        return Coach;
    default:
        break;
    }
    switch (i) {
    case 1:
        return online(Clinic) ? Clinic : Coach;
    case 2:
        return Works;
    case 3:
        return online(Kitchen) ? Kitchen : Coach;
    case 4:
        return Engine;
    case Guide:
        return online(Still) ? Still : Coach;
    case Rigger:
        return r.order[0];
    case Linesman:
    case Sentry:
        return Works;
    case Physicist:
        return Engine;
    default:
        return Cab;
    }
}
void Game::duties() {
    if (r.split)
        return;
    for (int i = 1; i <= CrewLimit; i++)
        if (aboard(i)) {
            auto &p = r.staff[i];
            int id = post(i);
            if (r.fire >= 0 && !working(i, Watch) && id == r.fire)
                id = r.fire == Coach ? Cab : Coach;
            float goal = float(carX(id) + (id == Ward ? (i == r.companion ? 180 : 60) : 21 + 17 * i));
            if (i == 4 && working(4) && r.cut)
                goal = float(faultX());
            float dx = goal - p.x;
            p.x += clampf(dx, -Step * 108, Step * 108);
            if (working(i, Watch) && r.fire >= 0 && abs(dx) < 10 && r.blaze > 168)
                extinguish(i);
        }
}
void Game::bond(int a, int b, int delta) {
    if (a == b || !aboard(a) || !aboard(b))
        return;
    r.bonds[a][b] = r.bonds[b][a] = clampi(r.bonds[a][b] + delta, -5, 5);
}
void Game::settle() {
    for (int i = 1; i <= CrewLimit; i++)
        if (aboard(i) && r.staff[i].health <= 0 && !revive(i))
            removePerson(i, true);
    if (online(Kitchen))
        r.food += adjacent(Kitchen, Engine) ? 3 : 2;
    int care = online(Clinic) ? (adjacent(Clinic, Coach) ? 14 : 7) : 0;

    if (working(1))
        care += 14;
    r.hp = std::min(100, r.hp + care);
    if (working(2)) {
        r.integrity = std::min(100.f, r.integrity + 8);
        int id = r.order[0];
        for (int j = 1; j < r.count; j++)
            if (r.condition[r.order[j]] < r.condition[id])
                id = r.order[j];
        r.condition[id] = std::min(100, r.condition[id] + 20);
    }
    if (working(Rigger))
        r.hook[r.order[0]] = std::min(100, r.hook[r.order[0]] + 24);
    if (working(Linesman))
        r.condition[Cab] = std::min(100, r.condition[Cab] + 18);
    if (working(Dispatcher))
        r.scrap++;
    if (working(Sentry))
        r.flares += 2;
    if (working(3))
        r.food++;
    if (working(5))
        r.power = std::min(100.f, r.power + 18);
    bool cold = r.station == 4 && (!r.heater || !online(Coach));
    if (cold)
        injure(20);
    int needed = 1 + crewCount() + int(r.caseState == 1 && !sealed());
    for (int id : {FreightA, FreightB})
        if (r.food < needed && carIndex(id) >= 0) {
            int n = std::min(needed - r.food, r.supply[id]);
            r.supply[id] -= n;
            r.food += n;
        }
    int missing = std::max(0, 1 + crewCount() + int(r.caseState == 1 && !sealed()) - r.food);
    r.food = std::max(0, r.food - 1 - crewCount() - int(r.caseState == 1 && !sealed()));
    if (missing) {
        r.hp = std::max(1, r.hp - 7 * missing);
        --r.trust;
    }
    for (int i = 1; i <= CrewLimit; i++)
        if (aboard(i)) {
            auto &p = r.staff[i];
            bool rest = p.duty == Rest || r.patient == i;
            int sleep = p.bed >= 0 && online(p.bed / 2) ? (adjacent(p.bed / 2, Engine) ? 11 : 22) : 0;
            int friendCount = 0;
            for (int j = 1; j <= CrewLimit; j++)
                if (i != j && aboard(j)) {
                    if (i < j)
                        bond(i, j, missing ? -1 : post(i) == post(j) ? 1 : 0);
                    if (r.bonds[i][j] >= 2)
                        ++friendCount;
                }
            p.hunger = clampi(p.hunger + (missing ? 39 : -24), 0, 100);
            p.health =
                clampi(p.health + care + (rest ? 8 : 0) - (cold ? 16 : 0) - (p.hunger >= 60 ? 12 : 0), 0, 100);
            p.trust = clampi(p.trust + (missing ? -12 : 3) + friendCount * 2, 0, 100);
            int strain = 0;
            for (int j = 1; j <= CrewLimit; j++)
                if (aboard(j) && r.bonds[i][j] <= -2)
                    strain += 5;
            int effort = rest ? (online(Coach) ? -48 : -22) : p.duty == Scout ? 36 : 26;
            p.fatigue = clampi(p.fatigue + effort - sleep - friendCount * 4 + strain, 0, 100);
            if (!p.health && !revive(i)) {
                removePerson(i, true);
                continue;
            }
            if (p.trust <= 5 && r.station != 6) {
                removePerson(i, false);
                continue;
            }
            if (inWard(i))
                continue;
            if (!fit(i))
                p.duty = Rest;
            else if (rest && p.fatigue < 50)
                p.duty = Profession;
        }
}
Str Game::shiftReport() const {
    Str brief;
    for (int j = 1; j <= CrewLimit; j++) {
        if (r.dead & (1 << j))
            brief += person(j) + tr(L" 遇难。", L" perished. ");
        else if (r.left & (1 << j))
            brief += person(j) + tr(L" 离队。", L" left. ");
    }
    for (int i = 1; i <= CrewLimit; i++)
        if (aboard(i) && r.staff[i].duty == Rest)
            brief += person(i) + tr(L" 轮休。", L" resting. ");
    if (!r.food)
        brief += tr(L"口粮耗尽。", L"No food left. ");
    if (!r.lights)
        brief += tr(L"照明关闭。", L"Lights out. ");
    if (r.offline)
        brief += tr(L"有断电车厢。", L"Check isolated cars. ");
    if (brief.empty())
        brief = tr(L"高处有记录，右端可通往支线。", L"Records above. Siding on the right.");
    return brief;
}
void Game::argument(int option) {
    int a = member(0), b = member(1);
    auto &p = r.staff[a];
    auto &q = r.staff[b];
    if (option == 0) {
        if (r.food < 2) {
            notify(tr(L"还需要两份口粮", L"Two rations required."));
            return;
        }
        r.food -= 2;
        bond(a, b, 2);
        ++r.trust;
        p.hunger = std::max(0, p.hunger - 36);
        q.hunger = std::max(0, q.hunger - 36);
    } else if (option == 1) {
        p.fatigue = std::min(100, p.fatigue + 24);
        p.trust = std::max(0, p.trust - 10);
        bond(a, b, -2);
    } else {
        if (!online(Cab) || r.power < 12) {
            notify(tr(L"检查驾驶室电路与电量", L"Check cab circuit and charge."));
            return;
        }
        r.power -= 12;
        bond(a, b, 1);
        p.trust = std::min(100, p.trust + 10);
        q.trust = std::min(100, q.trust + 10);
    }
    open(Page::Play);
    sound(Cue::Whisper);
    notify(option == 1
               ? tr(L"他们不再说话。门外也安静了。", L"They stop talking. So does the voice outside.")
               : tr(L"原来是明晚的交班录音。两人关系改善。", L"Tomorrow's handover tape. Their bond improves."),
           412);
}
Str Game::crewBody() const {
    if (page == Page::Manifest) {
        Str s = to_wstring(crewCount()) + tr(L" 名乘客    信任 ", L" aboard    Trust ") + to_wstring(r.trust);
        if (r.job)
            s += tr(L"    护送到零号台可获 5 零件与药箱。", L"    Escort to Zero for five parts and a kit.");
        if (r.missing)
            s += L"   " + person(r.missing) + tr(L" 失踪", L" missing");
        if (r.dead | r.left)
            s += tr(L"   当前有人离队或遇难。", L"   Check losses.");
        if (!r.crew)
            s += tr(L"    在站台寻找幸存者。", L"    Look for survivors on the platform.");
        return s;
    }
    if (page == Page::Relations)
        return tr(
            L"停站时每人可共餐一次。消耗 1 粮，两人饥饿 -20，关系 +2。关系好可缓解疲劳。",
            L"Once per stop each. Share 1 food for -20 hunger each and +2 bond. Close friends ease fatigue.");
    auto &bio = profiles[guest - 1];
    auto &p = r.staff[guest];
    if (page == Page::Testimony) {
        if (r.intruder == guest)
            return tr(L"你敲了三下桌面。对方也敲三下，连停顿都一模一样。",
                      L"You tap three times. They tap three times back, even matching the pause.");
        if (r.missing && p.trust >= 55)
            return person(r.missing) + tr(L" 和我约定过：听到三下，只回答两下。",
                                          L" and I agreed on it. Answer three knocks with two.");
        if (guest == 3 && r.seedBank && (p.helped || !r.pump)) {
            if (r.reunion)
                return tr(L"她认得我。她连我忘在苗圃的那把剪子都留着。",
                          L"She knew me. Even kept the shears I left in the nursery.");
            if (!r.pump)
                return tr(L"我妹妹写的字。替我抽干沉城泵房，再把种子种在种植车里。",
                          L"My sister wrote this. Drain Floodworks and grow these seeds in the greenhouse.");
            return r.lanternFruit
                       ? tr(L"班次印在果皮上。陪我去中央枢纽的东侧高台，好吗？",
                            L"The service number is on the rind. Take me to the east platform at Central?")
                       : tr(L"在种植车里收一茬灯果吧，我可以照料它们。",
                            L"Harvest lantern fruit in the greenhouse. I can tend it.");
        }
        Str s = tr(bio.memory);
        s += L"   " + Str(p.helped ? tr(L"心愿已了。", L"Favour fulfilled.") : tr(bio.request));
        if (r.caseState == 1 && p.trust >= 60)
            s += r.echo == 1 ? tr(L"  B 的手是热的。", L" B had warm hands.")
                             : tr(L"  A 的手是热的。", L" A had warm hands.");
        return s;
    }
    if (inWard(guest))
        return tr(L"正在隔离车，请在隔离与陪护中调整。",
                  L"In isolation. Manage this assignment in the isolation car.");
    if (onProject(guest))
        return tr(L"正在工务车合班。到下一站前不能调岗，仍可分餐和治疗。",
                  L"Working together until the next stop. You can still serve meals and treat injuries.");
    return to_wstring(bio.age) + tr(L" 岁   ", L" yrs   ") + dutyName(p.duty) + L"   " + tr(bio.job) +
           tr(L"    生命 ", L"    HP ") + to_wstring(p.health) + tr(L"   疲劳 ", L"   Fatigue ") +
           to_wstring(p.fatigue) + tr(L"   饥饿 ", L"   Hunger ") + to_wstring(p.hunger) +
           tr(L"   信任 ", L"   Trust ") + to_wstring(p.trust);
}
std::vector<Str> Game::crewRows() const {
    std::vector<Str> items;
    if (page == Page::Relations) {
        for (int i = 1; i <= CrewLimit; i++)
            if (i != guest && aboard(i)) {
                int rel = r.bonds[guest][i];
                items.push_back(
                    person(i) + L"    " +
                    (rel >= 2    ? tr(L"信赖", L"Close")
                     : rel <= -2 ? tr(L"不和", L"Strained")
                                 : tr(L"相识", L"Known")) +
                    L"   " + to_wstring(rel) +
                    ((r.shared & ((1 << guest) | (1 << i))) ? tr(L"   已用餐", L"   Served") : L""));
            }
    } else if (page == Page::Manifest) {
        for (int i = 1; i <= CrewLimit; i++)
            if (aboard(i))
                items.push_back(person(i) + L"    " + tr(stops[home(i)].work) + L"    " +
                                (inWard(i)      ? Str(tr(L"隔离车", L"Isolation"))
                                 : stranded(i)  ? Str(tr(L"受困", L"Trapped"))
                                 : onProject(i) ? Str(tr(L"合班中", L"Joint shift"))
                                                : dutyName(r.staff[i].duty) +
                                                      (teamFor(i) ? tr(L" · 合班", L" + team") : L"")));
        if (r.caseState == 1)
            items.push_back(tr(L"复查重号票", L"Review duplicate"));
    } else if (page == Page::Profile) {
        items = {tr(L"安排本职工作", L"Assign specialist"),
                 tr(L"消防值守   /   自动扑救", L"Fire watch   /   Fight onboard fires"),
                 tr(L"随行搜救   /   站外支援", L"Field escort   /   Help outside"),
                 tr(L"轮休一程", L"Rest for the next leg"),
                 tr(L"分餐   /   1 口粮", L"Serve a meal   /   1 food"),
                 tr(L"治疗   /   1 药箱", L"Treat   /   1 kit"),
                 tr(L"交谈与心愿", L"Talk and favours")};
        if (canAudit())
            items.push_back(tr(L"隧道归来   /   核实身份", L"After the tunnel   /   Verify identity"));
        if (teamFor(guest))
            items.push_back(teamTitle());
    } else if (!r.staff[guest].helped && guest != r.intruder)
        items.push_back(tr(L"交付心愿", L"Complete favour"));
    if (page == Page::Testimony && crewCount() > 1)
        items.push_back(tr(L"同伴关系与共餐", L"Bonds and shared meals"));
    items.push_back(tr(L"返回", L"Back"));
    return items;
}
void Game::cardAction() {
    if (page == Page::Manifest) {
        int who = member(choice);
        if (who) {
            if (stranded(who)) {
                notify(tr(L"此人在后车等候救援", L"Awaiting rescue in the rear."));
                return;
            }
            guest = who;
            open(Page::Profile);
        } else if (choice == crewCount() && r.caseState == 1)
            open(Page::Inquiry, 3);
        else
            open(Page::Play);
        return;
    }
    auto &p = r.staff[guest];
    if (page == Page::Relations) {
        int row = choice;
        for (int i = 1; i <= CrewLimit; i++)
            if (i != guest && aboard(i) && row-- == 0) {
                int pair = (1 << guest) | (1 << i);
                if (!safeToSave() || r.split || (r.shared & pair) || !r.food) {
                    notify(tr(L"需停稳、接回列车、有余粮且双方未用餐。",
                              L"Park and rejoin the train. Both need a free seat and one ration to share."));
                    return;
                }
                r.shared |= pair;
                --r.food;
                bond(guest, i, 2);
                for (int id : {i, guest})
                    r.staff[id].hunger = std::max(0, r.staff[id].hunger - 20);
                sound(Cue::Item);
                saveRequest = true;
                return;
            }
        open(Page::Testimony);
        return;
    }
    if (page == Page::Testimony) {
        if (crewCount() > 1 && choice == int(!p.helped && guest != r.intruder)) {
            open(Page::Relations);
            return;
        }
        if (choice || p.helped || guest == r.intruder) {
            open(Page::Profile);
            return;
        }
        bool ok = guest == 1            ? r.survivor
                  : guest == 2          ? (r.finds & 1)
                  : guest == 3          ? r.pump
                  : guest == 4          ? (r.tools & 4)
                  : guest == Guide      ? r.rescued
                  : guest == Rigger     ? (r.ticket && (r.notes & (1 << Fair)))
                  : guest == Linesman   ? (r.recovered == 1 && (r.notes & (1 << Ridge)))
                  : guest == Dispatcher ? r.reunions > 0
                  : guest == Sentry     ? ((r.notes & (1 << Fort)) && aboard(Physicist))
                  : guest == Physicist  ? (r.broadcast == 1 && (r.notes & (1 << Institute)))
                                        : (r.finds & 8);
        if (!ok) {
            notify(tr(L"尚未完成心愿", L"Favour still open."));
            return;
        }
        p.helped = 1;
        p.trust = std::min(100, p.trust + 20);
        r.trust += 2;
        r.scrap += 2;
        for (int j = 1; j <= CrewLimit; j++)
            bond(guest, j, 2);
        open(Page::Profile);
        notify(tr(L"心愿完成 · 全员关系改善，零件 +2", L"Favour fulfilled. Bonds improved. Parts +2."));
        return;
    }
    if (choice == 7 + int(canAudit()) && teamFor(guest)) {
        open(Page::Team);
        return;
    }
    if (choice < 4) {
        if (inWard(guest)) {
            notify(tr(L"请先解除隔离车任务", L"Discharge first."));
            return;
        }
        if (onProject(guest)) {
            notify(tr(L"合班中，抵站后再调岗", L"Reassign after arrival."));
            return;
        }
        if (choice != Rest && (!working(guest, p.duty))) {
            notify(tr(L"需要休息、治疗或进食", L"Needs rest, treatment or food."));
            return;
        }
        if (choice == Scout)
            for (int i = 1; i <= CrewLimit; i++)
                if (aboard(i) && r.staff[i].duty == Scout)
                    r.staff[i].duty = Profession;
        p.duty = choice;
        sound(Cue::Bell);
        return;
    }
    if (choice == 6) {
        open(Page::Testimony);
        return;
    }
    if (choice == 7 && canAudit()) {
        open(Page::Audit);
        return;
    }
    if (choice >= 7) {
        open(Page::Manifest);
        return;
    }
    if (choice == 4 && r.food > 0 && (p.hunger || p.trust < 100)) {
        --r.food;
        p.hunger = std::max(0, p.hunger - 50);
        p.trust = std::min(100, p.trust + 10);
        for (int j = 1; j <= CrewLimit; j++)
            if (r.staff[j].hunger >= 50)
                bond(guest, j, -1);
    } else if (choice == 5 && r.kits > 0 && p.health < 100) {
        --r.kits;
        p.health = std::min(100, p.health + (r.rank[Medic] ? 75 : 55));
    } else
        notify(tr(L"资源不足或目前无需照料", L"Not needed or insufficient supplies."));
}
} // namespace rail
