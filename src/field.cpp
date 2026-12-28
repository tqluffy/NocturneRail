#include "game.hpp"
namespace rail {
std::array<Platform, 4> Game::platforms() const {
    switch (r.station) {
    case 1:
        return {{{236, 231, 96}, {361, 186, 119}, {524, 228, 89}, {770, 221, 125}}};
    case 2:
        return {{{226, 223, 134}, {325, 171, 108}, {484, 221, 114}, {750, 232, 152}}};
    case 3:
        return {{{206, 231, 98}, {336, 192, 106}, {473, 149, 106}, {752, 217, 123}}};
    case 4:
        return {{{194, 225, 95}, {317, 181, 115}, {485, 220, 170}, {763, 229, 117}}};
    case 5:
        return {{{226, 231, 82}, {317, 181, 117}, {462, 132, 127}, {740, 226, 164}}};
    default:
        return {{{288, 213, 106}, {416, 174, 89}, {779, 174, 91}, {885, 214, 102}}};
    }
}
int Game::noteX() const {
    auto p = platforms()[r.station == 3 || r.station == 5 ? 2 : 1];
    return p.x + p.w / 2;
}
int Game::height(int x) const {
    for (auto p : platforms())
        if (x >= p.x && x < p.x + p.w)
            return p.y;
    return Ground;
}
Spot Game::nearby() const {
    if (branch)
        return branchSpot();
    auto near = [&](int x, int y = Ground) { return abs(r.p.x - x) < 33 && abs(r.p.y - y) < 29; };
    if (!r.outside) {
        if (r.fire >= 0 && carAt(r.p.x) == r.fire)
            return Spot::Smoke;
        if (near(carX(Cab) + 100))
            return Spot::Cab;
        if (near(doorX()) && !r.driving && r.station)
            return Spot::Door;
        if (near(carX(Works) + 196))
            return Spot::Workbench;
        if (near(carX(Engine) + 178))
            return Spot::Switch;
        if (near(carX(Coach) + 77))
            return Spot::Seats;
        for (int id = Clinic; id < Cars; id++)
            if (carIndex(id) >= 0 && near(carX(id) + 125))
                return Spot::Service;
        if (nearestGuest())
            return Spot::Talk;
    } else {
        if (near(68))
            return Spot::Return;
        if (!r.looted && near(cacheX()))
            return Spot::Cache;
        if (activeBoss()) {
            if (!r.expose && near(bossLamp()))
                return bossLamp() == 470 ? Spot::West : Spot::East;
        } else if (r.station == 6) {
            if (near(930))
                return Spot::Core;
        } else {
            if (r.relay && near(951))
                return Spot::Tunnel;
            if (!r.read && near(noteX(), height(noteX())))
                return Spot::Archive;
            if (!(r.crew & (1 << r.station)) && !r.refused && near(623))
                return Spot::Person;
            if (!r.relay && near(824, height(824)))
                return Spot::Key;
        }
    }
    return Spot::None;
}
void Game::explore() {
    r.p = Body{72, Ground};
    r.outside = 1;
    r.inv = 72;
    r.dodge = r.attack = 0;
    open(Page::Play);
    sound(Cue::StepOn);
    if (!r.signal) {
        r.signal = 1;
        for (auto &m : r.mobs)
            m = Enemy{};
        if (!finalStop()) {
            Dice d{mix(r.seed + r.step)};
            for (int i = 0; i < (r.mode == Hard || r.station == 5 ? 3 : 2); i++) {
                auto &m = r.mobs[i];
                m.x = m.home = float(340 + i * 205 + d.range(-38, 20));
                m.hp = r.station == 2 ? 5 : 3;
                m.kind = (i + r.station + int(d.get() % 2)) % 3;
            }
        }
    }
    Str hints = label(Jump) + tr(L" 跳跃   ", L" jump   ") + label(Strike) + tr(L" 挥击   ", L" strike   ") +
                label(Shot) + tr(L" 射击   ", L" shoot   ") + label(Dash) + tr(L" 闪避   ", L" dash   ") +
                label(Heal) + tr(L" 治疗", L" heal");
    notify(finalStop() ? Str(tr(L"黄灯破盾 · 红线跳起，竖线闪避",
                                L"Light amber to break shields. Jump low beams, dash past pillars."))
                       : hints,
           450);
}
void Game::interact() {
    if (branch) {
        branchUse();
        return;
    }
    switch (nearby()) {
    case Spot::Tunnel:
        if (r.station == 5)
            open(Page::Sidings);
        else
            enterBranch(r.station <= 2 ? 1 : 2);
        break;
    case Spot::Talk:
        guest = nearestGuest();
        open(Page::Profile);
        break;
    case Spot::Smoke:
        extinguish(0);
        break;
    case Spot::Service:
        selected = carAt(r.p.x);
        open(Page::CarControl);
        break;
    case Spot::Cab:
        if (!r.station || r.cleared)
            open(Page::Route);
        else
            explore();
        break;
    case Spot::Door:
        explore();
        break;
    case Spot::Workbench:
        open(Page::Shop);
        break;
    case Spot::Switch:
        open(Page::Power);
        break;
    case Spot::Seats:
        open(r.caseState == 1 ? Page::Inquiry : Page::Manifest);
        break;
    case Spot::Return:
        board();
        break;
    case Spot::Cache:
        r.looted = 1;
        r.scrap += r.station == 2 ? 5 : 2;
        r.kits += r.station == 1 ? 2 : 1;
        r.food += r.station == 3 ? 3 : 1;
        r.fuel += 4;
        r.ammo += 2;
        if (r.station == 4)
            r.power = 100;
        sound(Cue::Item);
        notify(tr(L"已搜到零件、燃料、口粮、药与子弹", L"Salvaged parts, fuel, rations, medicine and rounds."));
        break;
    case Spot::Archive:
        r.read = 1;
        r.notes |= 1 << r.station;
        hist.notes |= r.notes;
        dirty = true;
        open(Page::Note);
        sound(Cue::Wire);
        break;
    case Spot::Person:
        open(Page::Recruit);
        break;
    case Spot::Key:
        if (r.station == 5)
            open(Page::Relay);
        else
            complete();
        break;
    case Spot::West:
    case Spot::East:
        r.expose = 760;
        r.cycle = 0;
        sound(Cue::Wire);
        notify(tr(L"票孔已张开 · 瞄准中间的红心攻击", L"Shield open. Strike the red heart in the middle."));
        break;
    case Spot::Core:
        open(Page::Terminal);
        sound(Cue::Wire);
        break;
    default:
        break;
    }
}
void Game::walk(Input in) {
    auto &p = r.p;
    auto decay = [](int &i) {
        if (i > 0)
            --i;
    };
    for (int *n : {&r.inv, &r.dodge, &r.attack, &r.recover, &r.coyote, &r.jump, &r.gun, &r.bossHit})
        decay(*n);
    int move = int(in.down(Right)) - int(in.down(Left));
    if (move && !r.dodge)
        p.face = move;
    if (in.tap(Dash) && !r.recover) {
        r.dodge = 22;
        r.recover = 76;
        sound(Cue::Swing);
    }
    if (in.tap(Jump))
        r.jump = 14;
    if (r.jump && r.coyote) {
        p.vy = -342;
        r.jump = 0;
        r.coyote = 0;
        sound(Cue::Leap);
    }
    float target = move * (in.down(Down) && r.outside ? 68.f : 162.f);
    p.vx += clampf(target - p.vx, -(r.station == 4 && r.outside ? 5.f : 23.f),
                   r.station == 4 && r.outside ? 5.f : 23.f);
    if (r.dodge)
        p.vx = p.face * 372.f;
    p.x = clampf(p.x + p.vx * Step, 36, float(limit()));
    float prev = p.y;
    p.vy += 875 * Step;
    p.y += p.vy * Step;
    if (!branch && r.outside && !in.down(Down) && p.vy >= 0)
        for (auto b : platforms())
            if (p.x >= b.x - 5 && p.x <= b.x + b.w + 5 && prev <= b.y && p.y >= b.y) {
                p.y = float(b.y);
                p.vy = 0;
                r.coyote = 11;
            }
    if (p.y >= Ground) {
        p.y = Ground;
        p.vy = 0;
        r.coyote = 11;
    }
    if (!branch && r.outside && r.station == 2 && p.x > 445 && p.x < 495 && p.y == Ground)
        injure(10);
}
void Game::fight(Input in) {
    auto &p = r.p;
    bool sword = (in.down(Strike) || in.tap(Strike)) && !r.attack;
    bool bullet = in.tap(Shot) && (r.ammo || r.relic == 3) && !r.gun;
    if (sword) {
        r.attack = 43;
        sound(Cue::Swing);
    }
    if (bullet) {
        if (r.relic != 3)
            --r.ammo;
        r.gun = 23;
        sound(Cue::Shot);
    }
    auto hits = [&](float x) {
        float dx = (x - p.x) * p.face;
        return (sword && dx >= -22 && dx < 67) || (bullet && dx >= -7 && dx < 320);
    };
    for (auto &m : r.mobs) {
        if (m.hp <= 0)
            continue;
        float dx = p.x - m.x;
        int dir = dx > 0 ? 1 : -1;
        if (hits(m.x) && p.y > 219) {
            if (m.kind == 2 && m.wind == 0 && !bullet && m.stun == 0) {
                m.wind = 29;
                sound(Cue::Warning);
                continue;
            }
            m.hp -= 1 + r.weapon + int(bullet);
            m.stun = 38;
            m.wind = 0;
            m.x = clampf(m.x - dir * 14.f, 165, 985);
            sound(Cue::Hit, -dx / 260);
            if (m.hp <= 0) {
                if (m.kind != 1)
                    r.scrap++;
                hist.kills++;
                dirty = true;
            }
            continue;
        }
        if (m.stun) {
            --m.stun;
            continue;
        }
        if (m.wind) {
            if (--m.wind == 0) {
                if (abs(dx) < 49 && p.y > 232)
                    injure(13);
                m.stun = 75;
            }
            continue;
        }
        bool sense = m.kind == 0   ? (abs(p.vx) > 90 || sword || bullet)
                     : m.kind == 1 ? r.lamp != 0
                                   : p.y == Ground;
        if (abs(dx) < 34 && p.y > 230) {
            m.wind = 45;
            sound(Cue::Warning, -dx / 160);
        } else if ((sense && abs(dx) < 208) || abs(dx) < 70)
            m.x += dir * Step * (m.kind == 2 ? 84 : 61);
        else if (abs(m.x - m.home) > 2)
            m.x += m.x < m.home ? .25f : -.25f;
    }
    int ally = helper(Scout);
    if (ally && r.inv == 0) {
        for (auto &m : r.mobs)
            if (m.hp > 0 && m.wind == 1 && abs(m.x - p.x) < 50) {
                m.stun = 110;
                m.wind = 0;
                r.staff[ally].fatigue = std::min(100, r.staff[ally].fatigue + 15);
                sound(Cue::Hit);
                notify(person(ally) + tr(L" 掩护了你 · 疲劳 +15", L" covered you. Fatigue +15."));
                break;
            }
    }
    if (r.station == 3 && r.lamp && p.x > 438 && p.x < 561 && p.y > 220) {
        injure(8);
        if (r.inv == 98)
            notify(label(Lamp) +
                   tr(L" 关闭手电躲避孢子，或从高处越过", L" torch off to evade spores, or cross above."));
    }
    if (!activeBoss() || p.x < 328)
        return;
    if (r.expose > 0) {
        --r.expose;
        if (!r.bossHit && hits(643) && p.y > 199) {
            --r.boss;
            r.bossHit = 32;
            sound(Cue::Hit);
            if (r.boss == 3) {
                r.expose = 0;
                r.cycle = 0;
                r.pattern = 1;
                sound(Cue::Whisper);
            }
            if (!r.boss) {
                medal(4);
                r.notes |= 1 << 6;
                hist.notes |= r.notes;
                dirty = true;
                r.scrap += 8;
                open(Page::Note);
                sound(Cue::Bell);
                return;
            }
        }
    }
    if (r.relic == 1 && ((++r.pulse) & 1))
        return;
    int period = bossPeriod();
    if (++r.cycle == period - 120)
        sound(Cue::Warning);
    if (r.cycle >= period - 32) {
        if ((r.pattern == 0 && p.y > Ground - 27) || (r.pattern == 1 && abs(p.x - 643) < 49))
            injure(18);
    }
    if (r.cycle >= period) {
        r.cycle = 0;
        r.pattern = r.boss <= 3 ? 1 - r.pattern : 0;
    }
}
} // namespace rail
