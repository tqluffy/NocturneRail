#include "game.hpp"
#include "story.hpp"
#include <bit>
namespace rail {
int Game::crewCount() const {
    return std::popcount(unsigned(r.crew));
}
Str Game::name(int i) const {
    return tr(stops[i].name);
}
Str Game::person(int i) const {
    return tr(stops[home(i)].passenger);
}
int Game::next(int row) const {
    if (r.station == Hub && r.charter)
        return r.charter;
    if (r.station == r.charter && r.charter)
        return Hub;
    if (r.mode == Endless) {
        if (r.station == Hub && row)
            return Ridge;
        if (!row && r.step % 6 == 5 && r.station != Hub && r.station != Salt && r.station != Fort)
            return Hub;
        if (r.station == Salt && !row)
            return Fair;
        if (r.step % 4 == 2 && row && r.station != Salt)
            return Salt;
        if (r.station == Fort && !row)
            return Institute;
        if (r.step % 4 == 3 && row && r.station != Fort)
            return Fort;
        int a = 1 + int(mix(r.seed + r.step) % 5);
        if (a == r.station)
            a = a % 5 + 1;
        int b = a % 5 + 1;
        if (b == r.station)
            b = b % 5 + 1;
        return row ? b : a;
    }
    if (!r.step)
        return 1 + row;
    if (r.step == 1)
        return 3 + row;
    if (r.station == 3 || r.station == 4)
        return row == 2 ? Salt : row ? 7 : 5;
    if (r.station == 7)
        return row ? 5 : 8;
    if (r.station == 8)
        return row ? Salt : 5;
    if (r.station == Salt)
        return row ? 5 : Fair;
    if (r.station == Fair)
        return 5;
    if (r.station == 5 && row == 2)
        return Hub;
    if (r.station == Hub)
        return row == 2 ? Ridge : row ? 6 : Fort;
    if (r.station == Ridge)
        return row ? 6 : Fort;
    if (r.station == 5 && row)
        return Fort;
    if (r.station == Fort && !row)
        return Institute;
    return 6;
}
void Game::start() {
    r = Run{};
    shadeX = 0;
    glare = claws = 0;
    sand = {};
    lab = {};
    combat = {};
    guide = 1080;
    clean = false;
    branch = 0;
    fault = -1;
    replyTicks = 0;
    stunned = lure = hitDelay = attackTime = lockTime = targetX = 0;
    swim = climb = 0;
    r.mode = mode;
    r.seed = editSeed;
    if (mode == Hard) {
        r.scrap = 2;
        r.food = 4;
        r.fuel = 36;
        r.kits = 1;
    }
    if (mode == Challenge) {
        Dice d{r.seed};
        r.scrap = d.range(0, 7);
        r.fuel = float(d.range(27, 58));
        r.food = d.range(2, 7);
        r.kits = d.range(0, 2);
        r.ammo = d.range(2, 9);
    }
    if (hist.endings)
        r.ammo += 3;
    r.magazine = std::min(6, r.ammo);
    open(Page::Intro);
    sound(Cue::Wire);
    tipFrames = 0;
}
void Game::embark(int id) {
    emergency = false;
    r.brakeUsed = r.revived = r.shared = 0;
    r.surge = r.cut = r.jumper = r.dispatchDelay = 0;
    if (r.forecast == 1)
        r.forecast = 2;
    r.coolant = 0;
    r.dest = id;
    r.track = stops[id].km * 1000.f;
    r.meters = r.track;
    r.driving = 1;
    r.speed = 0;
    r.throttle = 2;
    r.handled = 0;
    r.event = (r.step == 1 && r.crew && r.caseState == 0)
                  ? 1
                  : (r.step == 0 ? 0 : 2 + int(mix(r.seed + 31 * r.step) % 4));
    // The fort's power surge is this leg's incident. Keep the aisle playable during repairs.
    if (id == Ridge)
        r.event = 0;
    if (id == Fort || id == Salt || id == Fair)
        r.event = 0;
    if (id == Fair)
        r.event = 8;
    if (id == 8)
        r.event = crewCount() ? 7 : 0;
    if (id != Salt && r.step == 2 && crewCount() >= 2)
        r.event = 6;
    if (r.station == 7 && id != 8 && r.contract > 0) {
        r.contract = -1;
        r.trust -= 2;
    }
    if (r.station == 8 && r.missing) {
        r.staff[r.missing].bed = -1;
        r.missing = 0;
        r.trust--;
    }
    if (r.station == 8 && r.contract > 0) {
        r.contract = -1;
        r.trust -= 2;
    }
    r.relay = 0;
    r.cleared = 0;
    r.lamps = int(mix(r.seed + r.step) % 7);
    r.hazard = 0;
    open(Page::Play);
    sound(Cue::Start);
}
void Game::injure(int n) {
    if (r.inv > 0 || r.dodge > 0 || cfg.assist == 2)
        return;
    if (activeBoss() && r.tunnelSeal) {
        r.tunnelSeal = 0;
        r.inv = 98;
        sound(Cue::Bell);
        notify(tr(L"翼膜替你挡住了检票机的攻击", L"The wing membrane absorbed the Inspector's blow."));
        return;
    }
    r.hp = std::max(0, r.hp - std::max(1, (n + (r.mode == Hard ? 6 : 0) - r.armor * 3) / (cfg.assist ? 2 : 1)));
    if (!r.hp && r.relic == 2) {
        r.hp = 50;
        r.kits = 0;
        r.relic = -2;
        notify(tr(L"返程票已撕毁 · 生命恢复 50，药箱清空", L"Return stub spent. 50 HP restored, kits lost."));
    }
    r.inv = 98;
    sound(Cue::Hurt);
}
void Game::medal(int i) {
    hist.medals |= 1u << i;
    dirty = true;
}
void Game::checkpoint() {
    r.hazard = 1;
    if (firstRun() && !emergency && r.throttle)
        r.autoDrive = 1;
    bool safe = ice() ? r.speed <= 50 : r.speed >= 88;
    if (safe) {
        medal(0);
        r.scrap += 2;
        r.trust++;
        sound(Cue::Bell);
        notify(tr(L"平稳通过 · 回收零件 +2，信任 +1", L"Clear passage. Salvage +2, trust +1."));
    } else if (ice()) {
        r.integrity -= fitted(3) ? 2 : 8;
        int tail = r.order[0];
        r.condition[tail] = std::max(0, r.condition[tail] - 15);
        linkDamage(r.dest == 8 ? 90 : 30);
        if (page == Page::Coupler)
            return;
        sound(Cue::Hurt);
        notify(tr(L"压坏道岔 · 车体受损", L"Points buckled. Hull damaged."));
    } else {
        r.power = std::max(0.f, r.power - 14);
        r.food = std::max(0, r.food - 1);
        sound(Cue::Whisper);
        notify(tr(L"影子追上了车尾 · 电 -14，粮 -1", L"Shadows reached the tail. Cell -14, food -1."));
    }
}
float Game::grade() const {
    if (!r.driving || r.track <= 0)
        return 0;
    float n = r.meters / r.track;
    if (n < .21f || n > .91f)
        return 0;
    return (r.dest == 2 || r.dest == 4 ? 1.f : -1.f) * (n > .55f ? 1.f : -.7f);
}
float Game::braking() const {
    return (emergency ? 70.f : 36.f) * (100.f / tonnes()) * (.65f + .0035f * r.condition[Cab]) + grade() * 3.f;
}
int Game::brakingMeters() const {
    return ir(4.5f * r.speed * r.speed / braking());
}
void Game::travel(Input in) {
    if (in.tap(Jump) && r.speed > 5 && !emergency) {
        emergency = true;
        r.throttle = r.autoDrive = 0;
        bool regen = r.rank[Engineer] == 2 && !r.brakeUsed && online(Engine);
        if (regen) {
            r.brakeUsed = 1;
            r.power = std::min(100.f, r.power + 12);
        } else
            r.condition[Cab] = std::max(0, r.condition[Cab] - std::max(1, ir(r.speed * .085f)));
        linkDamage(44);
        if (page == Page::Coupler)
            return;
        sound(Cue::Brake);
        notify(regen ? tr(L"再生制动 · 电力 +12，停车后加挡重启",
                          L"Regenerative brake +12. Throttle up after stopping.")
                     : tr(L"紧急制动 · 车轮受损，停车后加挡重启",
                          L"Emergency brake. Wheels worn. Throttle up after stopping."));
    }
    if (emergency && r.speed <= 0)
        emergency = false;
    if (!emergency && in.tap(Up | Down)) {
        r.throttle = clampi(r.throttle + int(in.tap(Up)) - int(in.tap(Down)), 0, 3);
        r.autoDrive = 0;
        sound(Cue::Click);
    }
    if (!emergency && in.tap(Use) && nearby() == Spot::Cab) {
        r.autoDrive = !r.autoDrive;
        if (r.autoDrive)
            r.throttle = 2;
    }
    float load = tonnes() / 100.f;
    float accel = (25.f / load - grade() * 4.f) * (online(Engine) ? 1.f : .76f);
    float brake = braking();
    // Time compression applies to line distance. Braking uses the same conversion.
    float stopping = float(brakingMeters());
    if (r.autoDrive)
        r.throttle = (r.meters <= stopping + 42) ? 0 : 2;
    if (r.autoDrive && danger() && ((fitted(4) && online(Cab)) || (r.forecast == 2 && online(Radio))))
        r.throttle = ice() ? 1 : 3;
    if (r.meters < 60 && r.autoDrive && r.speed < 12)
        r.throttle = 1;
    float target = r.throttle * 38.f;
    if (r.fuel <= 0)
        target = std::min(target, 24.f);
    if (r.heat >= 96)
        target = std::min(target, 48.f);
    if (r.speed < target)
        r.speed = std::min(target, r.speed + accel * Step);
    else
        r.speed = std::max(target, r.speed - brake * Step);
    float dx = r.speed * 9.f * Step;
    if (r.patient && online(Ward))
        r.careMetres += std::min(dx, r.meters);
    grow(std::min(dx, r.meters));
    r.distance += dx;
    r.meters -= dx;
    if (r.meters < 0)
        r.meters = 0;
    if (!r.hazard && r.meters < r.track * .64f)
        checkpoint();
    if (page == Page::Coupler)
        return;
    r.heat = clampf(r.heat + (r.throttle == 3 ? (adjacent(Engine, Works) && online(Works) ? 6.f : 8.f) : -4.f) *
                                 Step,
                    0, 100);
    if ((r.dest == Salt || r.dest == Fair) && r.speed > 40)
        r.heat = std::min(100.f, r.heat + Step * (working(Guide) ? 4.f : 7.f));
    cool();
    fireStep();
    circuits();
    if (shadeX > 0)
        stowaway();
    r.power = clampf(r.power + balance() * Step, 0, 100);
    if (r.power == 0 && (r.lights || r.heater)) {
        r.lights = 0;
        r.heater = 0;
        notify(tr(L"保险丝跳闸 · 可在动力车重新供电", L"Breaker tripped. Restore circuits in the power car."));
    }
    if (r.fuel <= 0)
        r.integrity -= dx * .0014f;
    r.fuel = std::max(0.f, r.fuel - dx * .001f * load * ((working(Dispatcher) && r.dest == Hub) ? .73f : 1.f) *
                                        (r.jumper ? 1.25f : 1.f) * (fitted(2) && online(Engine) ? .78f : 1.f) *
                                        (.47f + r.speed * .004f + (r.throttle == 3 ? .23f : 0)));
    r.integrity -= dx * (r.speed > 85 ? .00085f : .00024f);
    if (r.event && !r.handled && r.meters < r.track * .47f) {
        r.handled = 1;
        if (r.event == 6 && crewCount() < 2)
            r.event = 5;
        if (r.event == 7 && crewCount()) {
            r.missing = member(crewCount() - 1);
            r.lost |= 1 << r.missing;
            leaveWard(r.missing);
            r.crew &= ~(1 << r.missing);
            if (r.missing <= 2 && r.caseState == 1)
                r.caseState = 3;
            open(Page::Knock);
            sound(Cue::Whisper);
        } else if (r.event == 1) {
            r.echo = 1 + int(mix(r.seed + 56) % 2);
            r.caseState = 1;
            open(Page::Inquiry, 3);
            sound(Cue::Whisper);
        } else {
            open(Page::Incident);
            sound(Cue::Warning);
        }
        return;
    }
    if (firstRun() && !r.answer && r.meters < .49f * r.track) {
        r.answer = 1;
        sound(Cue::DoorAnswer, -.75f);
        notify(r.towChoice == 1 ? tr(L"程音   「哥，来客车。我把票留给你了。」",
                                     L"Yin: Come to the coach. I left you a ticket.")
                                : tr(L"车内没有乘客。是谁在敲客车的窗？",
                                     L"The manifest is empty. Who is knocking in the coach?"),
               350);
    }
    if (r.meters <= 0)
        arrive();
}
void Game::arrive() {
    if (r.speed > 43) {
        r.integrity -= r.speed * .11f;
        r.condition[Cab] = std::max(0, r.condition[Cab] - ir(r.speed * .1f));
    }
    emergency = false;
    if (shadeX > 0) {
        r.integrity -= 9;
        r.power = std::max(0.f, r.power - 18);
        --r.trust;
        shadeX = 0;
    }
    r.km += stops[r.dest].km;
    r.station = r.dest;
    if (r.station == Hub)
        dock();
    if (r.station == Salt)
        r.valves = 0;
    if (r.station == Fair)
        r.bands = 0;
    if (r.station == Fort) {
        r.sentryOff = r.pass = r.alert = r.armory = 0;
    }
    if (r.station == Institute) {
        r.gate = r.pendulum = r.broadcast = 0;
    }
    if (east())
        lab = {};
    if (r.station == 7) {
        constexpr int starts[] = {213, 231, 312, 321};
        r.crane = starts[mix(r.seed) % 4];
    }
    if (r.station == 8)
        attackTime = lure = stunned = lockTime = hitDelay = targetX = 0;
    r.visited |= 1 << r.station;
    r.step++;
    r.speed = 0;
    r.driving = 0;
    r.looted = r.refused = r.read = r.signal = 0;
    if (r.station == Hub && !r.firstDock) {
        r.relay = r.cleared = r.looted = 1;
        r.read = (r.notes >> Hub) & 1;
    }
    r.heat = 0;
    if (r.fire >= 0) {
        r.condition[r.fire] = std::max(0, r.condition[r.fire] - 20);
        r.offline |= 1 << r.fire;
        r.fire = -1;
        r.blaze = 0;
    }
    r.tripped = 0;
    if (r.cut)
        r.integrity -= 6;
    r.cut = r.jumper = 0;
    if (fitted(1) && online(Coach))
        r.food += 2;
    if (r.parcel > 0) {
        r.food += 4;
        r.kits++;
        r.deliveries++;
        r.parcel = -1;
    }
    r.gathered = 0;
    harvest(true);
    replenish();
    settle();
    finishCare();
    finishProject();
    if ((!r.lights || !online(Coach)) && r.caseState == 1 && !sealed())
        r.integrity -= 12;
    if (r.job && (r.crew & 6) && r.station == 5) {
        medal(2);
        r.job = 0;
        r.scrap += 5;
        r.kits++;
    }
    hist.km = std::max(r.km, hist.km);
    hist.best = std::max(hist.best, r.step);
    dirty = true;
    r.p = Body{float(doorX()), Ground};
    if (r.station == Ridge)
        divide();
    guide = 950;
    r.arrival = 1;
    open(Page::Arrival);
    sound(Cue::Brake);
    saveRequest = true;
}
void Game::board() {
    combat = {};
    lab = {};
    r.outside = 0;
    r.rear = 0;
    r.p = Body{float(r.split ? junctionX() + 65 : doorX()), Ground};
    r.inv = 0;
    r.attack = r.dodge = 0;
    open(Page::Play);
    saveRequest = true;
    sound(Cue::Bell);
    if (r.wardCard == 1)
        notify(label(Log) + tr(L" 列车编组 → 隔离车 → 隔离与陪护，可使用病历",
                               L" Formation / Isolation car / Care to use the chart."),
               370);
    else if (r.step == 1 && r.crew && carIndex(Ward) < 0)
        notify(label(Log) + tr(L" 编组可花 4 零件加挂隔离车，应对下一程的重号票",
                               L" Formation: add isolation for 4 parts before the duplicate check."),
               420);
    else
        notify(label(Map) + tr(L" 选线   |   日志内可派工与编组", L" routes  /  Log for duties and cars."));
}
void Game::complete() {
    r.relay = 1;
    r.cleared = 1;
    if (r.station == 5)
        r.finds |= 8;
    r.fuel += 5;
    r.food += 1;
    r.scrap += 1;
    sound(Cue::Bell);
    if (r.step == 1 && !r.archivePart) {
        notify(label(Use) + tr(L" 再按探查倒悬车厢   ·   ", L" again for inverted car   /   ") + label(Map) +
                   tr(L" 返车", L" board"),
               350);
        return;
    }
    if (r.station == 3) {
        notify(label(Use) + tr(L" 再按进入苗圃，可派乘客随行 · 下层泵房",
                               L" again for nursery. Assign an escort. Pumps below."),
               400);
        return;
    }
    if (r.station == 4) {
        notify(label(Use) + tr(L" 在此进入冰原救援 · 下层通往泵房", L" here for ice rescue / Pumps below."),
               400);
        return;
    }
    notify(label(Map) + tr(L" 返车 · 油 +5  粮 +1  零件 +1 · 右侧有支路",
                           L" board. +5 fuel, +1 food, +1 part. Siding to the right."),
           480);
}
void Game::finish(int option) {
    int id = option == 1 ? 2 : option == 2 ? 4 : option == 3 ? 5 : r.caseState == 1 ? 3 : !r.crew ? 1 : 0;
    if (r.intruder && (option == 0 || option == 3))
        id = 3;
    if (option == 4 && trueSignal())
        id = 6;
    if (option == 5 && beacon())
        id = 7;
    if (option == 6 && tidefall())
        id = 8;
    if (id == 5 || id == 6)
        medal(5);
    r.ending = id;
    hist.endings |= 1u << id;
    dirty = true;
    open(Page::Ending);
    sound(Cue::Bell);
}
bool Game::canCruise() const {
    return page == Page::Play && r.driving && r.hazard && r.autoDrive && !emergency && !calling() &&
           r.fire < 0 && !r.cut && shadeX <= 0 && r.fuel > 0 && r.power > 0 && r.heat < 54 && r.integrity > 0 &&
           !tipFrames && r.meters > brakingMeters() + 150;
}
void Game::tick(Input in) {
    // Only idle time is compressed. Evaluate every normal simulation step.
    cruising = false;
    bool fast = in.held == Map && !(in.press & ~Map) && canCruise();
    stepOnce(in);
    if (fast) {
        for (int i = 0; i < 2 && canCruise(); ++i) {
            cruising = true;
            stepOnce({});
        }
        cruising = cruising && canCruise();
    }
}
void Game::stepOnce(Input in) {
    if (replyTicks > 0)
        --replyTicks;
    if (tipFrames > 0)
        --tipFrames;
    if (page == Page::Capstan)
        rescue.wind = (rescue.wind + 1) % 240;
    if (page != Page::Play) {
        if (!in.press && in.hover < 0)
            return;
        auto n = int(rows().size());
        int d = int(in.tap(Down)) - int(in.tap(Up));
        if (d && n) {
            choice = (choice + n + d) % n;
            sound(Cue::Move);
        }
        if (in.hover >= 0 && in.hover < n && choice != in.hover) {
            choice = in.hover;
            sound(Cue::Move);
        }
        if (in.tap(Back)) {
            switch (page) {
            case Page::About:
            case Page::Archive:
            case Page::Slots:
                open(Page::Title);
                break;
            case Page::Review:
                open(Page::Archive, review);
                break;
            case Page::Confirm:
            case Page::Setup:
                open(Page::Slots, slot);
                break;
            case Page::Sacrifice:
            case Page::Capstan:
                open(Page::WinchDesk);
                break;
            case Page::Knock:
            case Page::Coupler:
                break;
            case Page::Survivors:
                open(Page::Ending);
                break;
            case Page::Epilogue:
                open(Page::Survivors);
                break;
            case Page::Expel:
                open(Page::Audit);
                break;
            case Page::Audit:
                open(Page::Profile);
                break;
            case Page::Admit:
            case Page::Companion:
                open(Page::WardDesk);
                break;
            case Page::WardDesk:
                open(Page::CarControl, 6);
                break;
            case Page::ClearBed:
            case Page::Growers:
                open(Page::Garden);
                break;
            case Page::Garden:
            case Page::Berths:
            case Page::Hold:
                open(Page::CarControl);
                break;
            case Page::Arsenal:
                open(Page::Shop, 8);
                break;
            case Page::Depot:
            case Page::CarControl:
                openFleet();
                break;
            case Page::Profile:
                open(Page::Manifest);
                break;
            case Page::Relations:
                open(Page::Testimony);
                break;
            case Page::TeamReport:
                open(Page::Arrival);
                break;
            case Page::Team:
            case Page::Testimony:
                open(Page::Profile);
                break;
            case Page::Keys:
                open(Page::Options, 9);
                break;
            case Page::Training:
                open(Page::Career, course);
                break;
            case Page::Career:
                open(Page::Journal, 7);
                break;
            case Page::Bag:
                open(Page::Journal, 2);
                break;
            case Page::Medals:
                open(Page::Archive, EndingCount);
                break;
            case Page::Options:
                open(previous);
                break;
            case Page::Intro:
                open(Page::Setup, 2);
                break;
            case Page::Incident:
            case Page::Ending:
            case Page::Loss:
            case Page::Arrival:
                break;
            case Page::Retrofit:
            case Page::Trade:
                open(Page::Shop);
                break;
            case Page::Evidence:
                open(Page::Inquiry);
                break;
            case Page::Title:
                choice = n - 1;
                break;
            default:
                open(Page::Play);
                break;
            }
        } else if (in.tap(Left | Right) &&
                   (page == Page::Setup || page == Page::Keys || page == Page::Options ||
                    page == Page::Journal || page == Page::Dispatch || page == Page::Points))
            action(in.tap(Right) ? 1 : -1);
        else if (in.tap(Use | Jump) || (page == Page::Journal && in.tap(Log))) {
            sound(Cue::Click);
            action();
        }
        return;
    }
    if (guide > 0)
        --guide;
    if (r.hp <= 0 || r.integrity <= 0) {
        open(Page::Loss);
        return;
    }
    if (in.tap(Back)) {
        open(Page::Pause);
        return;
    }
    if (r.roof) {
        roofStep(in);
        return;
    }
    if (!r.outside)
        duties();
    if (in.tap(Log)) {
        tab = r.station;
        open(Page::Journal);
        return;
    }
    if (in.tap(Save)) {
        if (safeToSave()) {
            saveRequest = true;
            notify(tr(L"已保存行程", L"Journey saved."));
        } else
            notify(tr(L"请在停稳的列车上存档", L"Save aboard a stationary train."));
    }
    if (in.tap(Lamp))
        r.lamp = !r.lamp;
    if (in.tap(Heal) && r.kits && r.hp < 100) {
        r.hp = std::min(100, r.hp + (r.rank[Medic] ? 62 : 42));
        --r.kits;
        sound(Cue::Item);
    }
    if (in.tap(Map) && r.split) {
        if (r.rear) {
            r.rear = 0;
            r.outside = 1;
            r.p = Body{1445, Ground};
        } else if (r.outside)
            board();
        else
            explore();
        return;
    }
    if (in.tap(Map)) {
        if (branch) {
            leaveBranch();
            return;
        }
        if (r.outside && r.relay) {
            board();
            return;
        }
        if (!r.outside && !r.driving) {
            if (!r.station || r.cleared) {
                open(Page::Route);
                return;
            }
            explore();
            return;
        }
    }
    if (in.tap(Use) && !(r.driving && nearby() == Spot::Cab)) {
        interact();
        if (page != Page::Play)
            return;
    }
    if (branch) {
        sideStep(in);
        if (r.hp <= 0)
            open(Page::Loss);
        return;
    }
    if (r.outside)
        combatStep(in);
    if (r.outside && r.station == Ridge) {
        ridgeWalk(in);
        if (!r.hp)
            open(Page::Loss);
        return;
    }
    if (r.outside && r.station == Hub) {
        hubStep(in);
        return;
    }
    if (r.outside && southern()) {
        desertStep(in);
        if (!r.hp)
            open(Page::Loss);
        return;
    }
    Input walking = in;
    if (r.driving)
        walking.press &= ~Jump;
    walk(walking);
    if (r.driving)
        travel(in);
    if (r.outside) {
        if (east())
            eastStep(in);
        else if (northern())
            northTick(in);
        else
            fight(in);
    }
    if (r.hp <= 0 || r.integrity <= 0) {
        saveRequest = false;
        open(Page::Loss);
        sound(Cue::Whisper);
    }
}
} // namespace rail
