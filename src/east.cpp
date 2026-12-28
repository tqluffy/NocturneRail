#include "game.hpp"
#include "story.hpp"
namespace rail {
int Game::beamX() const {
    if (combat.flareTime > 0)
        return ir(combat.fx);
    return 439 + ir(183 * sin(lab.clock * Tau / 558.f));
}
int Game::plateX(int i) const {
    // First teach the delay on a safe pair, then vary direction and separation.
    constexpr int pairs[][2] = {{265, 460}, {450, 678}, {757, 502}, {420, 766}};
    return pairs[r.gate ? 1 + std::min(2, r.pendulum) : 0][i];
}
bool Game::occupied(const Body &p, int i) const {
    return abs(p.x - plateX(i)) < 33 && p.y > Ground - 15;
}
bool Game::trueSignal() const {
    return r.broadcast == 1 && aboard(Sentry) && aboard(Physicist) && r.staff[Sentry].helped &&
           r.staff[Physicist].helped && r.caseState != 1 && !r.intruder && (r.notes & (1 << Fort)) &&
           (r.notes & (1 << Institute));
}
Spot Game::eastSpot() const {
    auto near = [&](int x, int y = Ground) { return abs(r.p.x - x) < 30 && abs(r.p.y - y) < 24; };
    if (r.station == Fort) {
        if (!r.sentryOff && near(622, 124))
            return Spot::Radar;
        if (!r.armory && near(307))
            return Spot::GunBox;
        if (!r.read && near(noteX(), height(noteX())))
            return Spot::Archive;
        if (!r.sentryOff)
            return Spot::None;
        if (available(Sentry) && near(778))
            return Spot::Person;
        if (!r.cleared && near(939))
            return Spot::EastGate;
    } else {
        if (near(123))
            return Spot::DelayPanel;
        if (r.pendulum < 3)
            return Spot::None;
        if (!r.read && near(noteX(), height(noteX())))
            return Spot::Archive;
        if (available(Physicist) && near(846))
            return Spot::Person;
        if (!r.broadcast && near(946))
            return Spot::Console;
        if (!r.cleared && r.broadcast && near(946))
            return Spot::EastGate;
    }
    return Spot::None;
}
Str Game::eastGoal() const {
    if (r.cleared)
        return label(Map) + tr(L" 返回列车 · 可继续搜寻", L" board   /   Explore further");
    if (r.station == Fort) {
        if (!r.sentryOff) {
            if (lab.lock > 0)
                return label(Guard) +
                       tr(L" 面向哨塔，在红光落下时格挡！", L" face tower and parry the red flash!");
            if (nearby() == Spot::GunBox)
                return tr(L"先取装备，再跳上高台断电", L"Take the gun. Cut power on the top ledge");
            return tr(L"熄灯慢行到高台总闸，或完美格挡两次", L"Reach the high switch unseen or parry twice");
        }
        if (!r.read)
            return tr(L"中层取名册 · 东侧找哨兵与放行杆", L"Roll on middle deck. Sentry and lever east");
        return tr(L"东侧接应哨兵，扳动放行杆", L"Meet the sentry and clear the line to the east");
    }
    if (!r.gate)
        return tr(L"在青垫等残影重合，再跑向金垫", L"Wait on cyan for your echo, then run to gold");
    if (r.pendulum >= 3) {
        if (!r.read)
            return tr(L"东侧高台取记录，地面救人并广播",
                      L"Log above the east console. Rescue and transmit below");
        if (!r.broadcast)
            return tr(L"接应苏芒并使用东侧广播台", L"Find Su and use the eastern transmitter");
        return tr(L"再次使用广播台放行", L"Use transmitter again to clear the line");
    }
    if (lab.exposed)
        return tr(L"核心暴露 · 攻击中央的摆心", L"Core open. Strike the heart at centre");
    if (lab.lock)
        return tr(L"避开红柱 · 防止残影被擦除", L"Avoid the column or lose your echo");
    return tr(L"让残影留在青垫，本人踩金垫", L"Echo on cyan. You on gold");
}
void Game::eastUse() {
    switch (nearby()) {
    case Spot::Link:
        open(Page::Junction);
        break;
    case Spot::Radar:
        r.sentryOff = 1;
        lab.lock = 0;
        sound(Cue::Rack);
        notify(tr(L"哨塔断电 · 东门开启", L"Power cut. East gate open."));
        break;
    case Spot::GunBox:
        r.armory = 1;
        r.guns |= 2;
        r.flares += 3;
        r.ammo += 8;
        sound(Cue::Item);
        notify(label(Cycle) + tr(L" 切换散弹铳 · 诱光弹 +3，弹药 +8", L" scattergun / +3 flares, +8 rounds"),
               370);
        break;
    case Spot::DelayPanel:
        open(Page::Manual);
        break;
    case Spot::Console:
        open(Page::Transmit);
        break;
    case Spot::EastGate:
        complete();
        r.food += 5;
        r.fuel += 8;
        notify(label(Map) + tr(L" 登车 · 补给已装车", L" board. Supplies loaded."));
        break;
    default:
        break;
    }
}
void Game::eastStep(Input in) {
    auto &d = lab;
    auto &p = r.p;
    d.clock = (d.clock + 1) % 6696;
    if (d.flash > 0)
        --d.flash;
    if (r.station == Fort) {
        if (!r.sentryOff) {
            p.x = std::min(p.x, 681.f);
            bool visible = r.lamp || abs(p.vx) > 82 || abs(p.vy) > 1 || r.gun > 0;
            if (d.lock) {
                if (!--d.lock) {
                    if (abs(p.x - d.target) < 55) {
                        bool reflected = guardHit(p.x < 645 ? 1 : -1, 21);
                        if (reflected) {
                            ++r.pass;
                            if (r.pass == 2) {
                                r.sentryOff = 2;
                                notify(tr(L"反射器崩裂 · 东门开启", L"Reflector broken. Gate open."));
                            } else
                                notify(tr(L"反射命中，再格挡一次", L"Reflected. Parry once more."));
                        } else if (!r.dodge)
                            r.flawless = 0;
                    }
                    d.flash = 15;
                    d.cycle = 0;
                }
            } else {
                ++d.cycle;
                if (d.cycle > 90 && combat.flareTime == 0 && visible && abs(p.x - beamX()) < 69 && p.x > 206) {
                    d.lock = 80;
                    d.target = ir(p.x);
                    r.alert++;
                    sound(Cue::Warning);
                }
            }
        }
        if (r.sentryOff && r.flawless && !r.visitor) {
            r.visitor = 1;
            r.scrap += 3;
            medal(6);
            notify(tr(L"毫发无伤越过哨塔 · 零件 +3", L"Clean crossing. +3 parts."));
        }
        if (in.tap(Shot))
            shoot(in);
        return;
    }
    if (r.pendulum >= 3)
        return;
    int at = d.age % Delay::Lag;
    d.echo = d.trace[at];
    d.trace[at] = p;
    d.age = d.age == Delay::Lag * 2 - 1 ? Delay::Lag : d.age + 1;
    bool paired = d.age >= Delay::Lag && occupied(d.echo, 0) && occupied(p, 1);
    if (!r.gate) {
        p.x = std::min(p.x, 533.f);
        if (paired) {
            r.gate = 1;
            d.cycle = 0;
            d.flash = 36;
            sound(Cue::Chime);
            notify(tr(L"延时门开启 · 守秒者苏醒", L"Door open. The Keeper wakes."));
        }
        return;
    }
    p.x = std::min(p.x, 807.f);
    if (p.x < 310) {
        d.cycle = 0;
        d.lock = 0;
        return;
    }
    if (d.exposed > 0) {
        --d.exposed;
        bool swing = (in.down(Strike) || in.tap(Strike)) && !r.attack && !combat.guard;
        bool bullet = shoot(in);
        if (swing) {
            r.attack = 43;
            sound(Cue::Swing);
        }
        float dx = (600 - p.x) * p.face;
        if (p.y >= 205 && dx >= -22 && ((swing && dx < 69) || (bullet && onRay(600, 232, 30)))) {
            ++r.pendulum;
            d.flash = 35;
            d.exposed = 0;
            d.cycle = 0;
            sound(Cue::Parry);
            if (r.pendulum == 3) {
                r.guns |= 4;
                r.scrap += 5;
                r.power = 100;
                r.ammo += 6;
                r.kits++;
                medal(7);
                notify(label(Cycle) + tr(L" 已解锁脉冲枪 · 电池充满，东门开启",
                                         L" pulse rifle unlocked. Cell full. Gate open."),
                       460);
            }
        }
        return;
    }
    if (paired) {
        d.exposed = working(Sentry) ? 435 : 352;
        d.lock = 0;
        d.cycle = 0;
        sound(Cue::Chime);
        return;
    }
    ++d.cycle;
    // Low wave and a delayed attack on the position occupied by the player.
    if (r.pendulum >= 1 && d.cycle >= 182 && d.cycle < 208 && p.y > Ground - 26)
        injure(12);
    int windup = r.pendulum == 2 ? 295 : 405;
    if (d.cycle == windup) {
        d.target = ir(p.x);
        d.lock = 100;
        sound(Cue::Warning);
    }
    if (d.lock && !--d.lock) {
        if (abs(p.x - d.target) < 44 && !r.dodge) {
            injure(17);
            if (working(Physicist)) {
                d.cycle = 0;
                return;
            }
            d.age = 0;
            d.echo = Body{};
            notify(tr(L"残影被擦除 · 再等两秒半", L"Echo erased. Wait 2.5 seconds."));
        }
        d.cycle = 0;
        d.flash = 13;
    }
}
Str Game::eastTitle() const {
    switch (page) {
    case Page::Junction:
        return tr(L"中段断电", L"Severed line");
    case Page::Transmit:
        return tr(L"广播实验原带", L"Master recording");
    case Page::Arsenal:
        return tr(L"军械工作台", L"Armoury bench");
    case Page::Manual:
        return tr(L"延时观察室", L"Delay chamber");
    default:
        return tr(L"乘务手册", L"Field handbook");
    }
}
Str Game::eastBody() const {
    if (page == Page::Junction)
        return carName(r.order[r.cut - 1]) + L"  /  " + carName(r.order[r.cut]) +
               tr(L"  之间的电缆熔断。到站仍未修复会损失 6 车况。现有零件 ",
                  L"   Cable blown. Lose 6 hull if not repaired before arrival. Parts ") +
               to_wstring(r.scrap);
    if (page == Page::Transmit)
        return tr(
            L"录音里有七号车每个人的心跳。公开原带会让所有电台听见最后一次点名。也可以烧毁原带，回收备用电池。",
            L"The tape holds every heartbeat aboard No. 7. Broadcast the last roll call to all stations, or "
            L"burn the tape and recover the spare cell.");
    if (page == Page::Arsenal)
        return tr(L"零件 ", L"Parts ") + to_wstring(r.scrap) + tr(L"   诱光弹 ", L"   Flares ") +
               to_wstring(r.flares) + L"    " + gunName() +
               tr(L"   两种特殊枪械也能在东线取得。", L"   Both specialist guns are also found east.");
    if (page == Page::Manual)
        return tr(L"青垫只认两秒半以前的你。先留在青垫，等残影重合，再跑向金垫。守秒者会移动触点。每次双垫亮起"
                  L"，攻击中央核心。跳过横波，躲开红柱。",
                  L"Cyan detects you 2.5 seconds ago. Wait there for your echo. Run to gold. The Keeper moves "
                  L"the plates. Strike the central core when both light up. Jump waves and avoid red columns.");
    return label(Guard) + tr(L" 正面格挡，命中前按下可反击。", L" guard facing danger. Time it to counter. ") +
           label(Flare) + tr(L" 投诱光弹，引开听觉和趋光生物。", L" flare to distract hunters. ") +
           label(Cycle) + tr(L" 换枪。", L" switch gun. ") + label(Reload) +
           tr(L" 装填。按住上键射击可锁定纸鸢，鼠标右键指向射击。",
              L" reload. Up + shoot targets kites. Right-click to aim.");
}
std::vector<Str> Game::eastRows() const {
    auto back = tr(L"返回", L"Back");
    if (page == Page::Junction)
        return {tr(L"更换电缆    /   2 零件", L"Replace cable   /   2 parts"),
                tr(L"应急旁路    /   本段余程油耗 +25%", L"Auxiliary bus   /   +25% fuel until next stop"),
                back};
    if (page == Page::Arsenal)
        return {tr(L"诱光弹 ×3    /   1 零件", L"Three flares   /   1 part"),
                r.guns & 2 ? tr(L"散弹铳   已获得", L"Scattergun acquired")
                           : tr(L"散弹铳    /   5 零件", L"Scattergun   /   5 parts"),
                r.guns & 4 ? tr(L"脉冲枪   已获得", L"Pulse rifle acquired")
                           : tr(L"脉冲枪    /   8 零件", L"Pulse rifle   /   8 parts"),
                back};
    if (page == Page::Transmit)
        return {tr(L"公开点名，向各站求证", L"Broadcast the roll call"),
                tr(L"销毁原带   /   8 粮，16 油，满电", L"Burn tape   /   8 food, 16 fuel, full cell"), back};
    return {back};
}
void Game::eastAction() {
    if (page == Page::Junction) {
        if (!choice && r.scrap < 2) {
            notify(tr(L"需要 2 零件", L"Two parts required."));
            return;
        }
        if (choice < 2) {
            if (!choice)
                r.scrap -= 2;
            else
                r.jumper = 1;
            r.cut = 0;
            sound(Cue::Chime);
        }
        open(Page::Play);
        return;
    }
    if (page == Page::Arsenal) {
        if (choice == 3) {
            open(Page::Shop, 8);
            return;
        }
        int cost = choice == 0 ? 1 : choice == 1 ? 5 : 8;
        if (!online(Works) || r.scrap < cost || (choice && r.guns & (1 << choice))) {
            notify(tr(L"检查供电、零件或已拥有装备", L"Check power, parts or owned gear."));
            return;
        }
        r.scrap -= cost;
        if (!choice)
            r.flares += 3;
        else
            r.guns |= 1 << choice;
        sound(Cue::Item);
        return;
    }
    if (page == Page::Transmit && choice != 2) {
        r.broadcast = choice + 1;
        if (choice) {
            r.food += 8;
            r.fuel += 16;
            r.power = 100;
        } else {
            r.trust += 2;
            r.food += 4;
        }
        sound(Cue::Wire);
        notify(tr(L"去东侧放行 · 在乘客档案交付心愿", L"Clear the east line. Check passenger favours."), 330);
    }
    open(Page::Play);
}
} // namespace rail
