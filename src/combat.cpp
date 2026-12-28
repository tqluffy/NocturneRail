#include "game.hpp"
namespace rail {
Str Game::gunName() const {
    constexpr Text guns[] = {
        {L"信号铳", L"Signal gun"}, {L"散弹铳", L"Scattergun"}, {L"脉冲枪", L"Pulse rifle"}};
    return tr(guns[r.ranged]);
}
int Game::fireRange() const {
    return r.ranged == 1 ? 142 : r.ranged == 2 ? 423 : 320;
}
int Game::shotPower() const {
    return (r.ranged == 1 ? 5 : r.ranged == 2 ? 3 : 2) + r.weapon;
}
void Game::combatStep(Input in) {
    auto &c = combat;
    if (c.window)
        --c.window;
    if (c.spark)
        --c.spark;
    if (c.recovery)
        --c.recovery;
    if (c.fireFlash)
        --c.fireFlash;
    if (c.reload && !--c.reload) {
        r.magazine = std::min(6, r.ammo);
        sound(Cue::Rack);
    }
    if (in.tap(Cycle)) {
        for (int i = 0; i < 3; ++i) {
            r.ranged = (r.ranged + 1) % 3;
            if (r.guns & (1 << r.ranged))
                break;
        }
        notify(gunName() + L"   /   " +
                   (r.ranged == 1   ? tr(L"近距 · 每发两弹", L"Close / 2 rounds")
                    : r.ranged == 2 ? tr(L"穿透 · 充能较慢", L"Piercing / slow charge")
                                    : tr(L"中距 · 快速连射", L"Medium / rapid")),
               180);
        sound(Cue::Rack);
    }
    if (in.tap(Reload) && r.relic != 3 && r.magazine < 6 && r.ammo > r.magazine && !c.reload) {
        c.reload = reloadTime();
        sound(Cue::Click);
    }
    if (in.tap(Guard) && c.focus >= 15 && !c.recovery && !r.dodge) {
        c.window = working(Sentry) ? 33 : 22;
        c.focus -= 10;
        c.recovery = 43;
    }
    c.guard = in.down(Guard) && !r.dodge && c.focus > 0;
    if (!c.guard && !c.recovery)
        c.focus = std::min(100, c.focus + 1);
    if (in.tap(Flare)) {
        if (r.flares && c.flareTime <= 0) {
            --r.flares;
            c.fx = r.p.x;
            c.fy = r.p.y - 26;
            c.vx = 275.f * r.p.face;
            c.vy = -208;
            c.flareTime = 505;
            sound(Cue::Throw);
        } else
            notify(r.flares ? tr(L"上一枚还在燃烧", L"Flare still burning.")
                            : tr(L"诱光弹不足 · 在工务车制作", L"Make flares in the workshop."));
    }
    if (c.flareTime > 0) {
        --c.flareTime;
        c.fx = clampf(c.fx + c.vx * Step, 33, 1016);
        c.vy += 650 * Step;
        c.fy += c.vy * Step;
        if (c.fy > Ground - 4) {
            c.fy = Ground - 4;
            c.vx = 0;
            c.vy = 0;
        }
    }
}
bool Game::guardHit(int facing, int damage) {
    auto &c = combat;
    if (r.inv || r.dodge)
        return false;
    if (!c.guard || facing != r.p.face) {
        injure(damage);
        return false;
    }
    if (c.window) {
        ++r.parries;
        if (r.rank[Fighter] == 2 && r.relic != 3) {
            r.magazine = std::min(6, r.ammo);
            c.reload = 0;
            r.gun = 0;
        }
        c.spark = 24;
        c.window = 0;
        c.focus = std::min(100, c.focus + 25);
        sound(Cue::Parry);
        r.inv = 36;
        return true;
    }
    c.spark = 10;
    c.focus = std::max(0, c.focus - 34);
    c.recovery = 88;
    injure(std::max(2, damage / 4));
    sound(Cue::Hit);
    return false;
}
bool Game::shoot(Input in) {
    if (!in.tap(Shot) || combat.guard || r.gun || combat.reload)
        return false;
    int need = r.ranged == 1 ? 2 : 1;
    if (r.relic != 3) {
        if (r.ammo < need) {
            notify(tr(L"弹药不足", L"Not enough rounds."), 115);
            return false;
        }
        if (r.magazine < need) {
            combat.reload = reloadTime();
            sound(Cue::Rack);
            return false;
        }
        r.ammo -= need;
        r.magazine -= need;
    }
    float dx = float(r.p.face), dy = 0;
    if (in.aimX >= 0 && in.aimX < W && in.aimY >= 0 && in.aimY < H) {
        dx = in.aimX + viewX() - r.p.x;
        dy = in.aimY - (r.p.y - 21);
    } else if (in.down(Up)) {
        if (r.kite > 0) {
            dx = combat.kx - r.p.x;
            dy = combat.ky - r.p.y + 21;
        } else
            dy = -.77f;
    } else if (in.down(Down))
        dy = .61f;
    float dist = sqrtf(dx * dx + dy * dy);
    if (dist < .01f) {
        dx = float(r.p.face);
        dy = 0;
        dist = 1;
    }
    if (abs(dx) > .01f)
        r.p.face = dx > 0 ? 1 : -1;
    combat.aimX = dx / dist;
    combat.aimY = dy / dist;
    combat.reach = float(fireRange());
    r.gun = r.ranged == 1 ? 66 : r.ranged == 2 ? 85 : 23;
    combat.fireFlash = 10;
    sound(Cue::Shot);
    return true;
}
} // namespace rail
namespace rail {
bool Game::onRay(float x, float y, float radius) const {
    float dx = x - r.p.x, dy = y - r.p.y + 21;
    float along = dx * combat.aimX + dy * combat.aimY;
    float offset = abs(dy * combat.aimX - dx * combat.aimY);
    if (r.ranged == 1)
        radius += std::max(0.f, along) * .16f;
    return along >= -6 && along <= fireRange() && offset <= radius;
}
bool Game::kiteStep(bool bullet, bool sword) {
    if (r.kite <= 0)
        return false;
    auto &c = combat;
    auto &p = r.p;
    float dx = c.kx - p.x;
    bool struck = bullet && onRay(c.kx, c.ky, 21);
    if (struck || (sword && dx * p.face > -14 && dx * p.face < 62 && abs(p.y - 23 - c.ky) < 38)) {
        r.kite -= struck ? shotPower() : 1 + r.weapon;
        c.kiteLock = c.kiteClock = 0;
        sound(Cue::Hit);
    }
    if (c.bolt > 0)
        --c.bolt;
    if (c.kiteLock > 0) {
        if (!--c.kiteLock) {
            c.bolt = 12;
            if (abs(p.x - c.tx) < 27 && abs(p.y - 20 - c.ty) < 36) {
                if (guardHit(dx > 0 ? 1 : -1, 14))
                    r.kite = 0;
            }
        }
    } else {
        c.kiteClock = (c.kiteClock + 1) % 2400;
        if (c.flareTime) {
            c.kx += clampf(c.fx - c.kx, -.86f, .86f);
            c.ky += clampf(220 - c.ky, -.8f, .8f);
        } else {
            c.kx += clampf(602 + 119 * sin(c.kiteClock * .013f) - c.kx, -1.2f, 1.2f);
            c.ky += clampf(133 + 25 * cos(c.kiteClock * .025f) - c.ky, -1.1f, 1.1f);
            if (c.kiteClock % 295 == 224 && abs(dx) < 241 && (r.lamp || abs(p.vx) > 100)) {
                c.tx = p.x;
                c.ty = p.y - 20;
                c.kiteLock = 94;
                sound(Cue::Warning, dx / 240);
                notify(label(Up) + L" + " + label(Shot) +
                           tr(L" 对空射击，或避开纸鸢标记", L" target kite or evade its mark"),
                       180);
            }
        }
    }
    if (r.kite <= 0) {
        r.kite = 0;
        r.scrap += 2;
        r.flares++;
        ++hist.kills;
        dirty = true;
        notify(tr(L"纸鸢坠毁 · 零件 +2，诱光弹 +1", L"Kite down. +2 parts and a flare."));
    }
    return struck;
}
} // namespace rail
