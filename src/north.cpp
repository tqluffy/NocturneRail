#include "game.hpp"
#include "story.hpp"
namespace rail {
int Game::routes() const {
    if (r.charter && (r.station == Hub || r.station == r.charter))
        return 1;
    if (r.mode != Endless && r.station == 5)
        return 3;
    if (r.station == Hub)
        return r.mode == Endless ? 2 : 3;
    if (r.station == Ridge)
        return 2;
    if (r.mode != Endless && (r.station == 3 || r.station == 4))
        return 3;
    return r.station == 8 || r.station == Salt || r.mode == Endless || r.step < 2 || r.station == 3 ||
                   r.station == 4 || r.station == 7 || r.station == 5 || r.station == Fort
               ? 2
               : 1;
}
Spot Game::northSpot() const {
    auto near = [&](int x, int y = Ground) { return abs(r.p.x - x) < 31 && abs(r.p.y - y) < 26; };
    if (!r.read && near(noteX(), height(noteX())))
        return Spot::Archive;
    if (r.station == 7) {
        if (!r.dispatched && near(456, 174))
            return Spot::CraneDesk;
        if (r.dispatched) {
            if (near(688) && !r.contract)
                return Spot::Freight;
            if (!r.cleared && near(901))
                return Spot::Passage;
        }
    } else {
        if (r.wing < 3 && near(254))
            return Spot::Bait;
        if (r.wing == 3) {
            if (r.missing && near(802))
                return Spot::LostDoor;
            if (r.contract > 0 && near(905))
                return Spot::Freight;
            if (!r.cleared && near(985))
                return Spot::ClearTrack;
        }
    }
    return Spot::None;
}
Str Game::northGoal() const {
    if (r.cleared)
        return label(Map) + tr(L" 返车    ·    可继续搜寻", L" board   /   Explore further");
    if (r.station == 7) {
        if (!r.dispatched)
            return tr(L"跳上吊机平台，按车号调车", L"Climb to the crane and sort the cars");
        if (!r.contract && r.p.x < 735)
            return tr(L"右侧货台可接托运，再去东端放行", L"Freight at the dock. Clear the east signal");
        return tr(L"拉下东侧放行杆", L"Throw the eastern lever");
    }
    if (r.wing == 3) {
        if (r.missing)
            return tr(L"去东侧检修门寻找失踪乘客", L"Search the east hatch for the missing traveller");
        if (r.contract > 0)
            return tr(L"把灯丝送到东侧货台", L"Deliver the filaments at the dock");
        return tr(L"扳动最右侧道岔", L"Throw the points at the far right");
    }
    if (stunned)
        return tr(L"趁它坠地，攻击发亮的翼根！", L"Hit the glowing wing joint now!");
    if (lockTime > 0 && lure)
        return r.wing == 2 ? label(Lamp) + tr(L" 熄灯并闪开！", L" Lights off, move away!")
                           : tr(L"已锁定 · 离开红柱！", L"Locked! Get clear of the red column!");
    if (!r.lamp)
        return label(Lamp) + tr(L" 开灯站进金色诱捕圈", L" Light up inside the amber trap");
    return r.wing == 1 ? tr(L"在右侧黄灯下诱导俯冲 · 跳过声波", L"Lure it right. Jump the sonic wave")
                       : tr(L"站在左侧黄灯下，等它锁定", L"Stand at the left amber light until lock");
}
void Game::northUse() {
    switch (nearby()) {
    case Spot::CraneDesk:
        open(Page::Crane);
        break;
    case Spot::Freight:
        open(Page::Receipt);
        break;
    case Spot::Passage:
    case Spot::ClearTrack:
        complete();
        notify(label(Map) + tr(L" 返回列车 · 已取得通行权", L" board. Line clear."));
        break;
    case Spot::Bait:
        open(Page::TrackLog);
        break;
    case Spot::LostDoor:
        open(Page::Returnee, 2);
        break;
    default:
        break;
    }
}
void Game::northTick(Input in) {
    if (r.station == 7) {
        if (!r.dispatched && r.p.x > 544) {
            r.p.x = 544;
            r.p.vx = 0;
        }
        return;
    }
    if (r.wing == 3)
        return;
    auto &p = r.p;
    if (p.x > 785)
        p.x = 785;
    if (p.x < 208 && !stunned) {
        attackTime = lockTime = lure = sweep = 0;
        return;
    }
    if (stunned) {
        --stunned;
        bool melee = (in.down(Strike) || in.tap(Strike)) && !r.attack && !combat.guard;
        bool shot = shoot(in);
        if (melee) {
            r.attack = 43;
            sound(Cue::Swing);
        }
        float distance = (targetX - p.x) * p.face;
        if (p.y >= 206 &&
            ((melee && distance >= -24 && distance <= 72) || (shot && onRay(float(targetX), 235, 29)))) {
            ++r.wing;
            stunned = 0;
            hitDelay = 68;
            sound(Cue::Hit);
            if (r.wing == 3) {
                r.scrap += 6;
                r.fuel += 14;
                r.kits++;
                r.trust++;
                r.tunnelSeal = 1;
                open(Page::Note);
                r.read = 1;
                r.notes |= 1 << 8;
                hist.notes |= r.notes;
                dirty = true;
            }
        }
        return;
    }
    if (hitDelay > 0) {
        --hitDelay;
        return;
    }
    int rod = r.wing == 1 ? 695 : 372;
    if (lockTime) {
        if (--lockTime == 0) {
            bool caught = lure && (r.wing < 2 || !r.lamp);
            if (abs(p.x - targetX) < 49)
                injure(19);
            if (caught) {
                stunned = 370;
                sound(Cue::Brake);
                notify(tr(L"铜网导通！击打翼根", L"Grounded! Strike the wing joint."), 170);
            } else {
                sound(Cue::Hurt);
                notify(r.wing == 2 && lure
                           ? tr(L"它在追光 · 锁定后必须熄灯", L"It follows light. Go dark after lock.")
                           : tr(L"站进亮圈并打开手电，勾引它撞上铜网",
                                L"Stand in the lit circle with torch on to bait the dive."),
                       175);
            }
            attackTime = 0;
            lure = 0;
        }
        return;
    }
    ++attackTime;
    if (r.wing >= 1 && attackTime >= 123 && attackTime < 150 && p.y > Ground - 28)
        injure(12);
    if (attackTime >= (r.wing == 0 ? 245 : 210)) {
        targetX = ir(p.x);
        lure = r.lamp && abs(targetX - rod) <= 41;
        lockTime = r.wing == 2 ? 100 : 125;
        sound(Cue::Warning);
    }
}
} // namespace rail
