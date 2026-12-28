#include "art.hpp"
namespace rail {
Str Game::firstGoal() const {
    if (r.driving) {
        if (!r.throttle && !r.autoDrive)
            return label(Up) + tr(L" 加挡重新出发", L" throttle up to restart");
        if (!r.hazard)
            return tr(L"留意前方信号   ·   通过后恢复自动驾驶",
                      L"Watch the signal. Auto resumes after crossing.");
        if (!calling())
            return name(r.dest) + L"    " + to_wstring(ir(r.meters)) + L" m";
    }
    if (!r.outside) {
        if (calling())
            return r.p.x > doorX() + 33
                       ? label(Left) + tr(L" 去左侧客车，查看发光的窗", L" go left to the glowing coach window")
                       : tr(L"客车门旁传来敲击声", L"Knocking at the coach door");
        if (!r.step)
            return label(Use) + tr(L" 在驾驶室选线   ·   ", L" choose a route at the cab   /   ") + label(Map) +
                   tr(L" 打开线路图", L" map");
        if (!r.cleared)
            return label(Map) + tr(L" 返回站台，接通右侧信号", L" return to power the east signal");
        return label(Map) + tr(L" 选线出发   ·   ", L" depart   /   ") + label(Log) +
               tr(L" 乘客与编组", L" crew and cars");
    }
    if (r.relay && !r.archivePart)
        return label(Use) + tr(L" 高台探查倒悬车厢   ·   ", L" high switch: inverted car   /   ") + label(Map) +
               tr(L" 返车", L" board");
    if (r.relay)
        return label(Map) + tr(L" 返车   ·   右下方还有矿井", L" board   /   Mine below right");
    if (!r.looted && r.p.x < cacheX() + 37)
        return label(Right) + tr(L" 向右走，打开金色物资箱", L" head right and open the supply chest");
    for (auto &m : r.mobs)
        if (m.hp > 0 && abs(m.x - r.p.x) < 143)
            return label(Strike) + tr(L" 按住近战   ·   ", L" hold for melee   /   ") + label(Shot) +
                   tr(L" 射击", L" shoot");
    if (!r.refused && !aboard(r.station) && r.p.x < 693)
        return label(r.p.x > 656 ? Left : Right) + tr(L" 寻找 ", L" look for ") + person(r.station);
    return label(Jump) + tr(L" 跳上右侧高台，扳动道岔", L" jump onto the eastern switch platform");
}
int Game::launchSlot() const {
    if (files[slot] > 0)
        return slot;
    for (int i = 0; i < 3; i++)
        if (files[i] > 0)
            return i;
    for (int i = 0; i < 3; i++)
        if (!files[i])
            return i;
    return -1;
}
void Game::launch() {
    int id = launchSlot();
    if (id < 0) {
        open(Page::Slots);
        return;
    }
    slot = id;
    if (files[id] > 0) {
        loadRequest = true;
        return;
    }
    mode = Story;
    start();
    beginRoof();
}
void Game::beginRoof() {
    open(Page::Play);
    r.roof = 1;
    r.p = Body{84, Ground};
    r.coyote = 11;
    sound(Cue::Warning);
    saveRequest = true;
}
void Game::reachCab(int result) {
    r.releaseTicks = 0;
    r.roof = 0;
    r.roofClock = 0;
    r.towChoice = result;
    r.p = Body{float(carX(Cab) + 100), Ground};
    r.attack = r.dodge = r.jump = r.recover = 0;
    r.coyote = 10;
    guide = 1450;
    if (result == 1) {
        sound(Cue::DoorAnswer);
        notify(tr(L"车窗空了。你的衣袋里多了一张写着「程音」的车票。",
                  L"The window is empty. A ticket in your pocket reads 'Yin'."),
               520);
    } else if (result == 2) {
        r.scrap += 3;
        sound(Cue::Brake);
        notify(tr(L"断钩回收 · 零件 +3。车门内侧却传来了敲门声。",
                  L"Hook salvaged. +3 parts. A knock comes from inside."),
               520);
    } else
        sound(Cue::StepOn);
    saveRequest = true;
}
void Game::roofStep(Input in) {
    if (r.roof >= 4) {
        if (++r.releaseTicks == 42)
            sound(r.roof == 4 ? Cue::Chime : Cue::Hiss);
        if (r.releaseTicks >= 140 || in.tap(Map))
            reachCab(r.roof - 3);
        return;
    }
    if (in.tap(Map)) {
        reachCab(0);
        return;
    }
    if (in.tap(Save)) {
        saveRequest = true;
        notify(tr(L"已保存", L"Saved"));
        return;
    }
    auto &p = r.p;
    r.roofClock = (r.roofClock + 1) % 120000;
    Input run = in;
    run.press &= ~Dash;
    walk(run);
    if (r.roof == 1) {
        if (p.x > 219 && p.x < 274 && p.y > Ground - 35) {
            p.x = 219;
            p.vx = 0;
        }
        if (p.x >= 274) {
            r.roof = 2;
            sound(Cue::Wire);
            saveRequest = true;
        }
    } else if (r.roof == 2) {
        p.x = clampf(p.x, 278, 477);
        if (p.x > 423 && !r.attack && (in.down(Strike) || in.tap(Strike))) {
            p.face = 1;
            r.attack = 39;
            ++r.wireHits;
            sound(Cue::Hit);
            if (r.wireHits == 2) {
                r.roof = 3;
                sound(Cue::Sweep);
                saveRequest = true;
            }
        }
    } else {
        p.x = std::max(475.f, p.x);
        if (in.tap(Use) && p.y >= Ground - 18) {
            if (abs(p.x - 738) < 58)
                r.roof = 4;
            else if (abs(p.x - 935) < 58)
                r.roof = 5;
            if (r.roof >= 4) {
                sound(Cue::Latch);
                p.vx = 0;
            }
        }
    }
}
Str Game::roofHint() const {
    if (r.roof == 4)
        return tr(L"她穿过了玻璃。", L"She passed through the glass.");
    if (r.roof == 5)
        return tr(L"钢索断了。敲门声却越来越近。", L"The cable snaps. The knocking gets closer.");
    if (r.roof == 1 && r.p.x < 145)
        return label(Right) + tr(L"   向右跑，追上那扇亮着的窗", L"   Run right towards the lit window");
    if (r.roof == 1)
        return label(Right) + L" + " + label(Jump) + tr(L"   跳过漏电的线圈", L"   Jump over the live coil");
    if (r.roof == 2 && r.p.x < 424)
        return label(Right) + tr(L"   靠近缠住车顶的黑索", L"   Approach the black cables");
    if (r.roof == 2)
        return label(Strike) + tr(L"   按住挥击，斩断黑索   ", L"   Hold to cut the cables   ") +
               to_wstring(r.wireHits) + L"/2";
    if (abs(r.p.x - 738) < 58)
        return label(Use) + tr(L"   接通两车，拉她过来", L"   Couple the trains and pull her across");
    if (abs(r.p.x - 935) < 58)
        return label(Use) + tr(L"   断钩脱离，回收 3 零件", L"   Cut loose. Salvage 3 parts");
    return r.p.x > 992 ? label(Left) + tr(L"   向左回到拉杆", L"   Move left to the levers")
                       : tr(L"靠近拉杆   ·   左侧接人，右侧断钩",
                            L"Move to a lever. Left to rescue, right to cut loose.");
}
namespace {
void otherTrain(Canvas &c, int x, float t) {
    for (int i = -3; i <= 3; i++) {
        int u = x + 172 * i;
        if (u < -100 || u > W + 100)
            continue;
        c.rect(u - 87, 142, 174, 52, 0x0a101e);
        c.rect(u - 82, 119, 164, 66, 0x18192a);
        c.grad(u - 80, 121, 160, 61, 0x493042, 0x15192a);
        c.rect(u - 77, 115, 154, 5, 0x100e1d);
        c.h(u - 76, 115, 152, 0xcd9784);
        c.h(u - 80, 168, 160, 0x8b4d47);
        c.h(u - 80, 171, 160, 0x0e111e);
        for (int j = -2; j <= 2; j++) {
            int v = u + j * 30;
            bool light = !i && !j;
            c.rect(v - 14, 127, 28, 34, Black);
            c.grad(v - 12, 129, 24, 29, light ? Pearl : 0x233044, light ? 0xf78337 : 0x101524);
            if (light) {
                c.glow(v, 140, 54, Amber, 196);
                c.oval(v, 140, 5, 6, 0x2d1c2c);
                c.rect(v - 6, 146, 12, 12, 0x371b2a);
                c.line(v - 4, 150, v - 9, 141, Black);
                c.line(v - 9, 141, v - 8, 135 + ir(sin(t * 7) * 2), Black);
                c.rect(v - 6, 145, 13, 2, Blood);
            } else {
                if ((i + j) % 2)
                    c.oval(v, 151, 4, 6, Black);
                c.v(v, 129, 30, Black);
                c.line(v - 9, 149, v + 3, 129, 0x6e6781, 82);
            }
            c.h(v - 13, 160, 26, 0x845551);
        }
        for (int k : {-65, -46, 46, 65})
            c.oval(u + k, 190, 8, 8, Black);
        c.light(u + 76, 166, Blood, 132);
    }
    c.rect(0, 197, W, 6, Black);
    c.h(0, 197, W, 0xa15546);
}
} // namespace
void roofScene(Canvas &c, const Game &g, float time) {
    auto &r = g.r;
    auto &p = r.p;
    float t = r.roofClock * Step;
    int cam = clampi(ir(p.x) - 196, 0, 443);
    int dx = ir(p.x) - cam;
    int scroll = ir(t * 413) + cam;
    landscape(c, time, float(scroll), 0, false);
    for (int j = 0; j < 5; j++) {
        int u = j * 185 - (scroll / 2) % 185;
        c.rect(u, 73, 4, 170, 0x192033);
        c.h(u - 7, 78, 18, Black);
        c.chain(u, 78, u + 185, 78, 16, Black, Dim);
        c.light(u + 2, 71, Blood);
    }
    int ghost = ir(346 + .58f * p.x + 10 * sin(t * 2)) - cam;
    float release = r.releaseTicks / 140.f;
    if (r.roof == 5)
        ghost -= ir(665 * release * release);
    otherTrain(c, ghost, t);
    if (r.roof == 4 && r.releaseTicks > 35) {
        c.rect(ghost - 12, 129, 24, 29, 0x192032);
        for (int i = 0; i < 50; i++) {
            float f = clampf((r.releaseTicks - 35 - i) * .018f, 0, 1);
            int x = ir(ghost + (dx - ghost) * f), y = ir(143 + f * 63 - 50 * sin(f * 3.14f));
            c.glow(x, y, 21, Amber, 88);
            c.dot(x + ir(9 * sin(t + i)), y + i % 9, Gold);
        }
    }
    if (r.roof >= 3) {
        int hook = 836 - cam;
        if (r.roof != 5)
            c.chain(hook, 231, ghost + 46, 181, 8, Black, Gold);
        else {
            c.curve(hook, 231, hook - 35, ir(158 + release * 130), hook - 59, ir(190 + release * 90), Gold, 218,
                    2);
            c.glow(hook, 211, 62, Amber, ir(180 * (1 - release)));
        }
    }
    for (int i = 0; i < 92; i++) {
        int x = (i * 181 + 960 - (scroll * (2 + i % 3) / 4) % 960) % 960 - 96;
        int y = int(mix(i) % 219);
        c.line(x, y, x + 6 + i % 15, y - 3, Ice, 55 + i % 103);
    }
    for (int j = 0; j < 4; j++) {
        int x = 274 * j - cam;
        c.rect(x - 4, 255, 278, 105, Black);
        c.grad(x, 235, 266, 88, 0x624035, 0x171827);
        c.rect(x + 3, 230, 260, 9, 0x1b1922);
        c.h(x + 4, 230, 258, Gold);
        for (int k = 0; k < 29; k++)
            c.rect(x + 6 + 9 * k, 233, 6, 2, 0x584147);
        for (int k = 0; k < 5; k++) {
            int v = x + 9 + k * 51;
            c.rect(v, 253, 46, 58, Black);
            c.grad(v + 2, 255, 42, 52, 0xe09a56, 0x522d2e);
            c.v(v + 22, 255, 52, Black);
            c.h(v, 270, 46, 0x633438);
            c.glow(v + 21, 262, 38, Amber, 112);
        }
        c.rect(x, 318, 266, 7, 0x632d2c);
        c.h(x, 319, 266, 0xb26139);
        c.micro(x + 130, 242, "07   /   EASTBOUND", Bone, Align::Center);
    }
    int coil = 247 - cam;
    c.rect(coil - 22, 204, 44, 26, Black);
    for (int j = -3; j <= 3; j++)
        c.rect(coil + j * 6, 208, 3, 19, 0xa96b41);
    for (int k = 0; k < 7; k++) {
        int y = ir(198 + 6 * sin(t * 53 + k * 14));
        c.line(coil - 23 + k * 7, y, coil - 16 + k * 7, ir(198 + 6 * sin(t * 53 + (k + 1) * 14)), Ice);
    }
    c.glow(coil, 203, 58, Ice, 152);
    int wire = 507 - cam;
    for (int i = 0; i < 2 - r.wireHits; i++) {
        int u = wire + 10 * i;
        for (int j = 0; j < 4; j++)
            c.curve(u - 19 + j, 231, u + ir(12 * sin(t * 4 + i)) + 48, 178, u - 25 + j, 120,
                    j == 3 ? 0x874142 : Black, 255, 4);
        c.light(u, 201, Blood);
    }
    if (r.attack > 14) {
        for (int j = 0; j < 20; j++) {
            int a = 39 - r.attack;
            int x = wire + (j % 7 - 3) * a, y = 205 - (j % 5) * a + a * a / 8;
            c.line(x, y, x + j % 7 - 3, y - 4, Gold);
        }
        c.glow(wire, 205, 64, Amber, r.attack * 5);
    }
    for (int j : {738, 935}) {
        int x = j - cam;
        Ink col = j == 738 ? Ice : Blood;
        c.rect(x - 12, 216, 24, 14, Black);
        c.line(x, 217, x + 6, 196, Pearl);
        c.oval(x + 6, 195, 5, 4, col);
        c.glow(x + 6, 195, 37, col, 166);
        c.text(x, 174, j == 738 ? g.tr(L"接人", L"Rescue") : g.tr(L"断钩", L"Cut loose"), col, 13,
               Align::Center);
    }
    int y = ir(p.y) - 44;
    actor(c, dx, y, p.face, abs(p.vx) > 10 ? sin(t * 18) : 0, 0, r.attack > 17 ? 1 : 0, t);
    if (g.clean || g.page != Page::Play)
        return;
    for (int j = 0; j < 76; j++)
        c.wash(0, j, W, 1, Black, ir(146 * clampf((76 - j) / 36.f, 0, 1)));
    if (r.releaseTicks > 90)
        c.wash(0, 0, W, H, Black, (r.releaseTicks - 90) * 5);
    c.micro(24, 14, "ASH QUAY    /    03  17", Gold);
    c.text(616, 12, g.label(Map) + g.tr(L"  跳过序章", L"  Skip prologue"), Bone, 12, Align::Right);
    Str line = r.roof == 1 ? g.tr(L"隔壁那趟车上，是十年前下葬的妹妹。",
                                  L"My sister is on that train. We buried her ten years ago.")
               : r.roof == 2
                   ? g.tr(L"程音   「哥，快！它在把我们往回拖！」", L"Yin   “Hurry! It's dragging us back!”")
                   : g.tr(L"两列车，只剩一根钢索相连。", L"One steel cable still links the trains.");
    if (!r.releaseTicks)
        c.text(23, 33, line, Pearl, 16);
    c.glow(320, 332, 230, Black, 186, 35);
    c.text(320, 329, g.roofHint(), Pearl, 15, Align::Center);
}
} // namespace rail
