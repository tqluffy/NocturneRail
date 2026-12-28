#include "game.hpp"
namespace rail {
bool Game::beacon() const {
    return r.linked && r.ticket && r.rescued && aboard(Guide) && aboard(Rigger) && r.staff[Guide].helped &&
           r.staff[Rigger].helped && r.caseState != 1 && !r.intruder;
}
bool Game::sheltered() const {
    if (r.p.y < Ground - 4)
        return false;
    for (int x : {118, 325, 542, 771, 955})
        if (abs(r.p.x - x) < 47)
            return true;
    return false;
}
namespace {
constexpr int wheelPeriod = 1080;
float wheelAngle(int ticks, int seat) {
    return (ticks % wheelPeriod) * Tau / wheelPeriod + seat * Tau / 8;
}
} // namespace
int Game::cabinX(int seat) const {
    return 548 + ir(116 * cos(wheelAngle(sand.clock, seat)));
}
int Game::cabinY(int seat) const {
    return 170 + ir(88 * sin(wheelAngle(sand.clock, seat)));
}
bool Game::atLatch() const {
    if (sand.car < 0)
        return false;
    switch (r.bands) {
    case 0:
        return cabinX(sand.car) <= 450;
    case 1:
        return sand.deflected && cabinY(sand.car) <= 96;
    case 2:
        return cabinX(sand.car) >= 646;
    default:
        return false;
    }
}
Spot Game::desertSpot() const {
    auto near = [&](int x, int y = Ground) { return abs(r.p.x - x) < 31 && abs(r.p.y - y) < 26; };
    if (!r.read && near(noteX(), height(noteX())))
        return Spot::Archive;
    if (r.station == Salt) {
        if ((!(r.valves & 1) && near(315)) || (!(r.valves & 2) && near(595, 172)))
            return Spot::Fill;
        if (near(690))
            return Spot::Aerial;
        if (near(768) && available(Guide))
            return Spot::Person;
        if (near(850) && !r.rescued)
            return Spot::Refuge;
        if (r.valves == 3 && !r.cleared && near(956))
            return Spot::SouthExit;
    } else {
        if (sand.car >= 0)
            return atLatch() ? Spot::Unhook : Spot::None;
        if (near(328))
            return Spot::Aerial;
        if (r.bands < 3 && near(548))
            return Spot::Ride;
        if (r.bands == 3) {
            if (near(766) && !r.ticket)
                return Spot::Ticket;
            if (near(861) && r.ticket && available(Rigger))
                return Spot::Person;
            if (near(967) && !r.cleared)
                return Spot::SouthExit;
        }
    }
    return Spot::None;
}
Str Game::desertGoal() const {
    if (r.cleared)
        return label(Map) + tr(L" 返回列车 · 可继续搜救", L" board / Rescue is still possible");
    if (r.station == Salt) {
        if (dusty())
            return sheltered()
                       ? tr(L"已避风 · 等待风沙过去", L"In cover. Wait for the wind")
                       : label(Down) + tr(L" 低身抵风 · 躲到挡板后", L" brace or shelter behind a panel");
        if (!(r.valves & 1))
            return tr(L"向右启动地面水泵", L"Start the ground pump on the right");
        if (!(r.valves & 2))
            return tr(L"跳上高架寻找记录，打开上层水阀", L"Find the log above. Open the upper valve");
        if (!r.linked && r.p.x < 730)
            return tr(L"到天线旁调频，或从日志打开电台", L"Tune at the aerial or use the radio in the log");
        return tr(L"救助车队或继续向东放行", L"Help the convoy or clear the eastern line");
    }
    if (r.bands == 3) {
        if (!r.linked)
            return tr(L"用调度电台接收求救，或直接前往出口", L"Tune the rescue signal or head to the exit");
        if (!r.ticket)
            return tr(L"去旋转木马旁的售票亭救人", L"Rescue the caller at the ticket office");
        return tr(L"接应罗絮，再拉下放行杆", L"Meet Luo, then clear the line");
    }
    if (sand.car < 0)
        return tr(L"到摩天轮正下方乘舱 · 留意红色落点", L"Board under the wheel. Evade red marks");
    if (r.bands == 1 && !sand.deflected)
        return label(Guard) +
               tr(L" 挡下红线，或射击面具解封顶部金扣", L" block the red lash or shoot the mask");
    const Text goal[] = {{L"左侧", L"left"}, {L"顶部", L"top"}, {L"右侧", L"right"}};
    return label(Use) + tr(L" 解开", L" release ") + tr(goal[r.bands]) + tr(L"金扣   ·   ", L" lock   /   ") +
           label(Jump) + tr(L" 离舱", L" exit");
}
void Game::desertUse() {
    switch (nearby()) {
    case Spot::Fill:
        if (r.p.x < 400) {
            r.valves |= 1;
            r.clues |= 1;
        } else
            r.valves |= 2;
        r.water = std::min(9, r.water + 3);
        sound(Cue::Hiss);
        if (r.valves == 3) {
            r.power = std::min(100.f, r.power + 35);
            r.scrap += 3;
        }
        notify(r.p.x < 400
                   ? tr(L"下泵已开 · 求救频段十位是 ", L"Pump online. Tens digit ") + to_wstring(channel() / 10)
                   : Str(tr(L"上阀开启 · 获得清水", L"Upper valve open. Water collected.")));
        break;
    case Spot::Aerial:
        open(Page::Dispatch);
        break;
    case Spot::Refuge:
        open(Page::Caravan);
        break;
    case Spot::Ride: {
        int best = 0;
        for (int j = 1; j < 8; j++)
            if (cabinY(j) > cabinY(best))
                best = j;
        sand.car = best;
        r.p.vx = r.p.vy = 0;
        r.dodge = 0;
        r.coyote = r.jump = 0;
        sound(Cue::Latch);
        break;
    }
    case Spot::Unhook:
        ++r.bands;
        sand.blink = 52;
        sand.lock = 0;
        sand.stagger = 24;
        sand.attack = 0;
        if (r.bands == 1)
            sand.deflected = 0;
        sound(Cue::Latch);
        if (r.bands == 3) {
            sand.car = -1;
            r.p.vy = -70;
            r.scrap += 5;
            r.kits++;
            r.fuel += 12;
            r.paradeReward = 1;
            medal(9);
            notify(tr(L"获得安全索，可防一次断钩 · 右侧售票亭已开放",
                      L"Safety cable saved for one broken coupling. Ticket office open."),
                   420);
        } else
            notify(tr(L"钢索松开 · 继续乘舱找下一扣", L"Cable loose. Keep riding to the next lock."));
        break;
    case Spot::Ticket:
        if (!r.linked) {
            open(Page::Dispatch);
            return;
        }
        r.ticket = 1;
        r.trust += 2;
        sound(Cue::Bell);
        notify(tr(L"九号舱找到生还者 · 票根已保存", L"Survivor found. Stub recovered from car nine."), 360);
        break;
    case Spot::SouthExit:
        complete();
        r.fuel += 13;
        r.food += 6;
        r.integrity = std::min(100.f, r.integrity + 9);
        notify(label(Map) + tr(L" 登车 · 东行许可与补给已回收", L" board. Clearance and supplies recovered."));
        break;
    default:
        break;
    }
}
void Game::desertStep(Input in) {
    auto &d = sand;
    auto &p = r.p;
    if (r.station == Salt) {
        d.clock = (d.clock + 1) % 600;
        walk(in);
        if (d.clock == 322) {
            sound(Cue::Warning);
            notify(tr(L"风墙逼近！寻找蓝色挡风板", L"Sand wall approaching. Find blue windbreaks."), 98);
        }
        if (dusty() && !sheltered() && !r.dodge && !in.down(Down)) {
            p.x = std::max(36.f, p.x - .55f);
            if (d.clock % 105 == 0 && !working(Guide))
                injure(8);
        }
        if (r.valves != 3 && p.x > 910)
            p.x = 910;
        return;
    }
    if (r.bands < 3)
        d.clock = (d.clock + 1) % wheelPeriod;
    if (d.blink)
        --d.blink;
    if (d.lash)
        --d.lash;
    if (d.stagger)
        --d.stagger;
    if (d.car >= 0) {
        p.x = float(cabinX(d.car));
        p.y = float(cabinY(d.car));
        p.face = 1;
        if (r.inv)
            --r.inv;
        if (r.gun)
            --r.gun;
        if (in.tap(Jump)) {
            d.car = -1;
            p.vy = -120;
        }
    } else {
        walk(in);
        if (r.bands < 3 && p.x > 695)
            p.x = 695;
    }
    if (r.bands == 3 || p.x < 349)
        return;
    if (shoot(in) && onRay(805, 140, 58)) {
        d.stagger = 180;
        d.lock = 0;
        d.attack = 0;
        d.deflected = 1;
        sound(Cue::Hit);
    }
    if (d.stagger)
        return;
    if (d.lock) {
        if (!--d.lock) {
            d.lash = 18;
            d.attack = 0;
            if (abs(p.x - d.target) < 52 && abs(p.y - 20 - d.level) < 52) {
                if (combat.guard && p.face == 1)
                    d.deflected = 1;
                if (guardHit(1, 15))
                    d.stagger = 120;
                else if (!combat.guard && !r.dodge && d.car >= 0 && r.bands == 2) {
                    d.car = -1;
                    p.vy = -45;
                    notify(tr(L"被甩出吊舱 · 可从下方重新登舱", L"Thrown clear. Reboard at the bottom."));
                }
            }
        }
    } else if (++d.attack >= 175 - r.bands * 25) {
        d.target = combat.flareTime ? combat.fx : p.x;
        d.level = combat.flareTime ? combat.fy : p.y - 20;
        d.lock = 63;
        sound(Cue::Warning, .45f);
    }
}
} // namespace rail
