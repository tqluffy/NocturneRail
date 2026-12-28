#include "art.hpp"
namespace rail {
namespace {
int deskY(int id) {
    return id == 2 ? Ground : 224;
}
} // namespace
Spot Game::roundsSpot() const {
    auto &p = r.p;
    if (p.x < 90 && p.y == Ground)
        return Spot::ExitTunnel;
    if (r.bells == 3) {
        if (!r.wardCard && p.x >= 923 && p.y == Ground)
            return Spot::ClaimChart;
    } else {
        int n = r.bells + 1;
        if (abs(p.x - Rounds::posts[n]) < 39 && p.y == deskY(n))
            return Spot::NurseBell;
    }
    return Spot::None;
}
Str Game::roundsGoal() const {
    if (r.wardCard)
        return label(Map) + tr(L" 返回站台 · 病历已收好", L" return with the chart");
    if (r.bells == 3)
        return tr(L"去右侧病案柜取回病历", L"Collect the chart at the east cabinet");
    int n = r.bells + 1;
    if (rounds.walker >= Rounds::posts[n] - 43 && r.p.x > Rounds::posts[n] - 55)
        return n == 2 ? tr(L"在地面按铃", L"Ring the ground bell")
                      : label(Jump) + tr(L" 跳上诊台按铃", L" jump onto the desk and ring");
    if (rounds.scanning() || rounds.amber())
        return label(Lamp) + (r.lamp ? tr(L" 熄灯避开巡检", L" lights off for inspection")
                                     : tr(L" 等待青灯亮起", L" wait for teal"));
    if (!r.lamp)
        return label(Lamp) + tr(L" 开灯引路，带他到下一处铃前", L" light the way to the next bell");
    return tr(L"向右引路 · 红光前熄灯   ", L"Lead right / Go dark before red   ") + to_wstring(r.bells) + L"/3";
}
void Game::roundsUse() {
    switch (roundsSpot()) {
    case Spot::ExitTunnel:
        leaveBranch();
        return;
    case Spot::NurseBell:
        if (rounds.walker < Rounds::posts[r.bells + 1] - 43) {
            notify(tr(L"还差一个人。开灯等他过来，红光时熄灯。", L"Wait with the lamp on. Go dark for red."),
                   150);
            return;
        }
        ++r.bells;
        rounds.walker = float(Rounds::posts[r.bells]);
        rounds.clock = 0;
        sound(Cue::Bell);
        tipFrames = 0;
        return;
    case Spot::ClaimChart:
        r.wardCard = 1;
        ++r.kits;
        open(Page::Salvage);
        sound(Cue::Wire);
        return;
    default:
        return;
    }
}
void Game::roundsStep(Input in) {
    auto &p = r.p;
    float before = p.y;
    walk(in);
    for (int id : {1, 3})
        if (abs(p.x - Rounds::posts[id]) < 57 && !in.down(Down) && before <= 224 && p.y >= 224 && p.vy >= 0) {
            p.y = 224;
            p.vy = 0;
            r.coyote = 11;
        }
    if (r.bells >= 3)
        return;
    int home = Rounds::posts[r.bells], end = Rounds::posts[r.bells + 1];
    p.x = std::min(p.x, float(end + 42));
    // Later corridors shorten the green interval, keeping the full warning.
    int paceClock = rounds.amber() ? 1 : rounds.scanning() ? 2 : 1 + r.bells;
    rounds.clock = (rounds.clock + paceClock) % 480;
    if (rounds.clock == 228)
        sound(Cue::Warning);
    if (rounds.scanning() && r.lamp && rounds.walker > home + 40 && rounds.walker < end - 43) {
        rounds.walker = float(home);
        sound(Cue::Whisper);
        notify(tr(L"他退回上一盏灯了。巡检时关掉手电。", L"Back to the last lamp. Go dark during scans."), 164);
    }
    if (r.lamp && !rounds.scanning()) {
        float goal = std::min(float(end), p.x - 5);
        float pace = helper(Scout) ? 153.f : 121.f;
        rounds.walker += clampf(goal - rounds.walker, 0, Step * pace);
    }
}
void roundsScene(Canvas &c, const Game &g, int cam, float t) {
    auto &a = g.rounds;
    auto &r = g.r;
    c.grad(0, 0, W, H, 0x071322, 0x4b6264);
    for (int j = 0; j < 13; j++) {
        int x = 86 * j - cam;
        c.rect(x, 69, 82, 152, 0x122435);
        c.grad(x + 5, 75, 72, 138, 0x182d42, 0x76837a);
        for (int i = 0; i < 13; i++) {
            int b = x + 7 + i * 5, y = 181 + int(mix(j * 16 + i) % 29);
            c.rect(b, y, 5, 213 - y, 0x243849);
            c.dot(b + 1, y + 3, Gold, 120);
        }
        c.v(x + 40, 75, 139, Black);
        c.h(x, 121, 82, Black);
        c.line(x + 10, 175, x + 67, 83, Ice, 52);
        for (int i = 0; i < 6; i++) {
            int b = x + 2 + 5 * i;
            c.grad(b, 67, 5, 170 + ir(6 * sin(t + i)), i % 2 ? 0x44595c : 0x263f45, 0x1a282d);
        }
        c.rect(x, 256, 83, 18, 0x1c1820);
        c.h(x, 257, 80, 0x67524c);
        for (int k = 0; k < 4; k++)
            c.rect(x + k * 21, 237, 17, 17, 0x443039);
    }
    c.rect(0, 32, W, 29, Black);
    c.grad(0, Ground, W, 86, 0x304351, Black);
    c.h(0, Ground, W, Ice);
    for (int i = 0; i < 34; i++) {
        int x = i * 33 - cam;
        c.line(x, 275, x + (x - 320) / 3, 360, 0x1a2535);
    }
    for (int y : {282, 298, 325})
        c.h(0, y, W, 0x121f2a);
    for (int j = 0; j < 4; j++) {
        int x = Rounds::posts[j] - cam, y = deskY(j);
        bool clear = j <= r.bells;
        if (j && y != Ground) {
            c.rect(x - 55, y, 110, 50, 0x162832);
            c.h(x - 55, y, 110, Gold);
            for (int k = -1; k <= 1; k++) {
                c.rect(x + 34 * k - 15, y + 5, 31, 39, 0x3c5257);
                c.h(x + 34 * k - 6, y + 12, 13, Bone);
            }
        }
        c.rect(x - 26, 62, 52, 17, Black);
        c.micro(x, 67, j == 0 ? "IN" : j == 1 ? "01" : j == 2 ? "02" : "03", clear ? Ice : Gold, Align::Center);
        c.h(x - 23, 80, 46, clear ? Ice : Gold);
        c.glow(x, 85, 84, clear ? Ice : Gold, 100);
        if (j) {
            c.oval(x, y - 6, 9, 7, clear ? Teal : Gold);
            c.h(x - 12, y - 2, 24, Black);
            c.light(x, y - 12, clear ? Ice : Gold);
        }
        if (j > r.bells) {
            int u = x - 134;
            Ink col = a.scanning() ? Blood : a.amber() ? Gold : Ice;
            c.rect(u - 20, 59, 40, 16, Black);
            c.light(u, 75, col, 228);
            if (j == r.bells + 1) {
                int width = ir(34 + 57 * (1 + sin(t * 3)) * .5f);
                for (int h = 1; h < 200; h++) {
                    int w = 6 + h * width / 200;
                    c.wash(u - w, 75 + h, w * 2, 1, col, a.scanning() ? 93 : 32);
                }
                c.h(u - 94, 273, 188, col);
                c.h(u - 93, 92, 186, Black);
                c.h(u - 93, 92, (a.scanning() ? 480 - a.clock : 312 - a.clock) * 186 / 312, col);
            }
        }
    }
    int cabinet = 959 - cam;
    c.rect(cabinet - 26, 169, 52, 105, Black);
    for (int k = 0; k < 5; k++) {
        int y = 173 + k * 19;
        c.rect(cabinet - 22, y, 44, 17, 0x506468);
        c.h(cabinet - 6, y + 6, 12, Bone);
    }
    if (!r.wardCard) {
        c.light(cabinet, 194, Gold);
        int x = ir(a.walker) - cam;
        c.glow(x, 246, 48, Ice, 128);
        actor(c, x, Ground, 1, r.lamp && !a.scanning() && a.walker < r.p.x - 6 ? sin(t * 12) : 0,
              r.observing ? r.observing : 5, 0, t);
        for (int j = 0; j < 12; j++)
            c.h(x - 14, 238 + 3 * j, 29, 0x294856);
        c.ring(x, 221, 4, 4, Ice);
    }
}
} // namespace rail
