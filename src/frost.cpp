#include "art.hpp"
namespace rail {
int Game::pole() const {
    for (int i = 0; i < 3; i++)
        if (abs(r.p.x - Lake::poles[i]) <= 40 && r.p.y > Ground - 28)
            return i;
    return -1;
}
bool Game::warm() const {
    int i = pole();
    return r.p.x < 112 || (i >= 0 && (r.poles & (1 << i)));
}
Spot Game::lakeSpot() const {
    if (r.p.x < 100 && r.p.y >= Ground - 22) {
        if (lake.towing)
            return lake.car <= 112 ? Spot::HomeLift : Spot::None;
        return Spot::ExitTunnel;
    }
    int i = pole();
    if (i < 0)
        return Spot::None;
    if (!(r.poles & (1 << i)))
        return Spot::BeaconPole;
    if (i == 2 && r.poles == 7 && !lake.towing && !r.insulated)
        return Spot::IceLift;
    return Spot::None;
}
Str Game::lakeGoal() const {
    if (r.insulated)
        return label(Map) + tr(L" 返回冻湖 · 防冻毡已铺好", L" return / Heating insulated");
    if (lake.towing) {
        if (r.p.x < 100)
            return lake.car > 112 ? tr(L"等吊舱滑入左站", L"Wait for the gondola")
                                  : tr(L"接应守线人", L"Help the keeper out");
        return tr(L"向左带回吊舱 · 风暴中吊舱会停", L"Lead it west. Storms stop the gondola.");
    }
    if (r.poles == 7)
        return tr(L"在最右侧暖灯下接上吊舱", L"Hook up at the eastern heater");
    if (lake.storm() && !warm())
        return tr(L"白风来袭 · 回到已点亮的暖灯下", L"Storm! Shelter under a lit heater");
    return label(Jump) + tr(L" 跳过冰缝 · 沿途点亮三座暖灯", L" jump cracks / Light all three heaters");
}
void Game::lakeUse() {
    switch (lakeSpot()) {
    case Spot::ExitTunnel:
        leaveBranch();
        return;
    case Spot::BeaconPole:
        r.poles |= 1 << pole();
        sound(Cue::Wire);
        notify(r.poles == 7
                   ? tr(L"索道通电 · 在东端再按交互接人", L"Power restored. Interact again at the east end.")
                   : tr(L"暖灯已亮 · 停留可恢复体温", L"Heater lit. Stay nearby to warm up."));
        return;
    case Spot::IceLift:
        lake.towing = true;
        sound(Cue::Latch);
        notify(label(Map) + tr(L" 中途撤退会把吊舱送回东端", L" retreat sends the gondola back east."));
        return;
    case Spot::HomeLift:
        lake.towing = false;
        r.insulated = 1;
        r.food += 4;
        if (aboard(4))
            r.staff[4].trust = std::min(100, r.staff[4].trust + 15);
        sound(Cue::Bell);
        storyBeat = 5;
        open(Page::Salvage);
        return;
    default:
        return;
    }
}
void Game::lakeStep(Input in) {
    lake.clock = (lake.clock + 1) % 840;
    walk(in);
    auto &p = r.p;
    if (warm()) {
        int i = pole();
        lake.checkpoint = i < 0 ? 68 : Lake::poles[i];
        lake.cold = std::max(0, lake.cold - 10);
    } else {
        lake.cold += lake.storm() ? (working(4) ? 2 : 4) : 1;
    }
    bool fell = false;
    for (int gap : Lake::gaps)
        if (abs(p.x - gap) < 32 && p.y >= Ground)
            fell = true;
    if (fell || lake.cold >= 1000) {
        p = Body{float(lake.checkpoint), Ground};
        r.dodge = r.jump = 0;
        lake.cold = 350;
        injure(fell ? 10 : 14);
        notify(fell ? tr(L"冰面断裂 · 安全索拉回上一盏灯", L"Broken ice! Tether pulled you back.")
                    : tr(L"失温 · 已撤回暖灯", L"Freezing. Returned to heat."));
    }
    if (lake.towing && !lake.storm())
        lake.car = std::max(clampf(p.x, 68.f, lake.car), lake.car - Step * (working(4) ? 152 : 116));
}
void icefield(Canvas &c, const Game &g, int cam, float t) {
    auto &l = g.lake;
    landscape(c, t, float(cam), 4, false);
    for (int i = 0; i < 13; i++) {
        int x = i * 95 - cam / 2;
        tree(c, x, 269, 33 + int(mix(i) % 75), 0x193249, i);
    }
    c.rect(0, Ground, W, H - Ground, 0x284459);
    Dice d{342};
    for (int i = 0; i < 510; i++) {
        int x = d.range(0, 1070) - cam, y = d.range(Ground, 359);
        c.wash(x, y, d.range(5, 75), 1, i % 2 ? Ice : Black, 32);
    }
    c.h(0, Ground, W, Ice);
    for (int gap : Lake::gaps) {
        int x = gap - cam;
        for (int y = 0; y < 75; y++) {
            int w = 32 - y / 3;
            c.wash(x - w, Ground + y, 2 * w, 1, 0x071726, 255 - y * 3);
            c.dot(x - w, Ground + y, Ice, 220 - y * 3);
            c.dot(x + w, Ground + y, Ice, 220 - y * 3);
            if (y % 5 == 0)
                c.wash(x - w + ir(4 * sin(t * 3 + y)), Ground + y, w, 1, Teal, 90);
        }
        for (int k : {-1, 1}) {
            c.line(x + 32 * k, 274, x + 57 * k, 283, Black);
            c.line(x + 57 * k, 283, x + 49 * k, 294, Black);
            c.light(x + 37 * k, 271, Blood, 136);
        }
    }
    for (int x = -1; x < 3; x++) {
        int u = (x < 0 ? 68 : Lake::poles[x]) - cam;
        bool on = x < 0 || (g.r.poles & (1 << x));
        if (x < 2)
            c.chain(u, 114, Lake::poles[x + 1] - cam, 114, 3, Black, 0x67818c);
        c.rect(u - 4, 108, 9, 166, Black);
        c.v(u + 3, 118, 151, 0x46657a);
        c.rect(u - 16, 112, 32, 7, Black);
        for (int k : {-1, 1}) {
            c.ring(u + k * 11, 112, 5, 5, Ice);
            c.line(u, 206, u + k * 19, 274, Black);
        }
        c.rect(u - 24, 186, 48, 5, Black);
        c.h(u - 24, 185, 48, Ice);
        c.rect(u - 9, 192, 18, 13, Black);
        c.rect(u - 6, 194, 12, 9, on ? Gold : 0x833939);
        c.glow(u, 198, on ? 91 : 29, on ? Gold : Blood, on ? 162 : 96);
        if (on) {
            c.glow(u, 261, 62, Amber, 102);
            for (int y = 205; y < 274; y++) {
                int w = (y - 205) / 2 + 6;
                c.wash(u - w, y, w * 2, 1, Gold, 30);
            }
        }
        c.micro(u, 220, x < 0 ? "W" : x == 0 ? "01" : x == 1 ? "02" : "03", on ? Gold : Ice, Align::Center);
    }
    if (!g.r.insulated) {
        int x = ir(l.car) - cam;
        c.rect(x - 2, 114, 5, 18, Black);
        c.rect(x - 23, 128, 46, 33, Black);
        c.rect(x - 21, 131, 42, 28, 0x9a4935);
        c.rect(x - 18, 134, 36, 15, Gold);
        c.oval(x, 142, 4, 5, Black);
        c.rect(x - 6, 146, 12, 4, Black);
        c.v(x - 12, 134, 15, Black);
        c.v(x + 12, 134, 15, Black);
        c.glow(x, 139, 47, Amber, 85);
        c.h(x - 23, 128, 46, Ice);
    }
    if (l.storm())
        c.wash(0, 0, W, H, 0xc2e2ef, 66);
    int n = l.storm() ? 210 : l.clock > 410 ? 100 : 24;
    for (int j = 0; j < n; j++) {
        int x = (d.range(0, 779) + int(t * (l.storm() ? 987 : 264))) % 780 - 95;
        int y = d.range(0, 345);
        c.line(x, y, x + (l.storm() ? 49 : 9), y + 3, Ice, 100);
    }
}
} // namespace rail
