#include "lighting.hpp"
namespace rail::ui {
static void symbol(Canvas &c, int x, int y, int id, Ink ink) {
    // A heart, a wheel flange, a fuel drop and a contact flash.
    static constexpr unsigned shapes[][11] = {
        {0, 0x18c, 0x3de, 0x7ff, 0x7ff, 0x3fe, 0x1fc, 0xf8, 0x70, 0x20, 0},
        {0xf8, 0x104, 0x222, 0x421, 0x471, 0x5fd, 0x471, 0x421, 0x222, 0x104, 0xf8},
        {0x20, 0x20, 0x70, 0x70, 0xf8, 0x1fc, 0x17c, 0x17c, 0x1bc, 0xf8, 0x70},
        {0x08, 0x18, 0x38, 0x70, 0xf0, 0x1fc, 0x38, 0x70, 0xe0, 0xc0, 0x80}};
    for (int j = 0; j < 11; j++)
        for (int i = 0; i < 11; i++)
            if (shapes[id][j] & (1 << (10 - i)))
                c.dot(x + i, y + j, ink);
}
static void instruments(Canvas &c, const Game &g, float t) {
    auto &r = g.r;
    // Leave open sky between the train instruments and the station marker.
    haze(c, 74, 7, 125, 118, 51, 100);
    int levels[] = {r.hp, ir(r.integrity), ir(r.fuel), ir(r.power)};
    Ink inks[] = {0xe78c73, 0xbac9cb, 0xf2b768, 0x91d3d2};
    for (int i = 0; i < 4; i++) {
        int x = 17 + i * 54, v = levels[i];
        Ink ink = v > 20 ? inks[i] : tint(0xf79572, 0xff4439, ir(125 + 115 * sin(t * 4)));
        symbol(c, x, 15, i, ink);
        if (v <= 20)
            c.glow(x + 5, 20, 21, Blood, 55);
        type(c, x + 16, 13, to_wstring(v), moon, 13);
        for (int j = 0; j < 10; j++) {
            int a = clampi(10 * v - 100 * j, 0, 100);
            c.h(x + j * 4, 31, 3, tint(0x333e4d, ink, a * 2));
        }
    }
    Str station = g.branch ? g.branchName(g.branch) : g.name(r.station);
    Str km = to_wstring(r.km) + L" km";
    haze(c, 600, 4, 57, 116, 58, 93);
    type(c, 608, 12, station, moon, 15, Align::Right, 255, g.cfg.en ? 0 : 2);
    type(c, 608, 31, km, mist, 12, Align::Right);
    c.v(620, 23, 17, 0x827456);
    c.v(622, 23, 17, 0x252435);
    node(c, 620, 19, true, t, r.driving ? Ice : warm);
    if (!r.outside && !r.driving && r.food < 1 + g.crewCount()) {
        type(c, 17, 40, g.tr(L"口粮不足", L"Low rations"), warm, 12);
    }
    if (r.outside) {
        auto arms = Str(g.tr(L"弹药 ", L"Ammo ")) + (r.relic == 3 ? L"∞" : to_wstring(r.ammo)) +
                    g.tr(L"    药箱 ", L"    Kits ") + to_wstring(r.kits);
        type(c, 17, 40, arms, mist, 12);
        if (!g.branch) {
            auto &v = g.combat;
            auto s = g.gunName() + L"  " +
                     (r.relic == 3 ? Str(L"∞") : to_wstring(std::min(r.magazine, r.ammo))) + L"/6   " +
                     g.label(Flare) + L" ×" + to_wstring(r.flares);
            if (v.reload)
                s += g.tr(L"   装填中", L"   Reloading");
            else if (r.relic != 3 && r.magazine < (r.ranged == 1 ? 2 : 1) && r.ammo > r.magazine)
                s += L"   " + g.label(Reload) + g.tr(L" 装填", L" reload");
            haze(c, 69, 65, 74, 44, 25, 117);
            type(c, 17, 57, s, v.reload ? Gold : moon, 12);
            if (v.reload || v.focus < 100 || v.guard) {
                c.h(17, 74, 108, 0x273846);
                c.h(17, 74, v.reload ? 108 - v.reload * 108 / g.reloadTime() : v.focus * 108 / 100,
                    v.reload ? Gold : Ice);
            }
        }
    }
}
static void driving(Canvas &c, const Game &g, float t) {
    auto &r = g.r;
    haze(c, 60, 66, 86, 77, 43, 98);
    type(c, 17, 44, to_wstring(ir(r.speed)) + L" km/h", warm, 17);
    type(c, 17, 65,
         Str(g.tr(L"挡位 ", L"Gear ")) + to_wstring(r.throttle) + L"    " + to_wstring(ir(r.heat)) + L" °C",
         moon, 12);
    int right = 151;
    int here = 20 + ir((right - 20) * (1 - r.meters / r.track));
    c.line(20, 87, right, 87, mist, 120);
    c.line(20, 87, here, 87, warm, 223);
    node(c, right, 87, false, t);
    node(c, here, 87, true, t);
    Str brake = g.tr(L"制动 ", L"Brake ") + to_wstring(g.brakingMeters()) + L" m";
    brake += g.grade() > 0   ? g.tr(L"   上坡", L"  uphill")
             : g.grade() < 0 ? g.tr(L"   下坡", L"  downhill")
                             : L"";
    haze(c, 80, 103, 66, 32, 20, 124);
    type(c, 17, 96, brake, moon, 12);
    if (r.dest == Salt || r.dest == Fair || r.autoFlush) {
        haze(c, 59, 127, 45, 58, 27, 120);
        type(c, 17, 116,
             g.tr(L"冷却水 ", L"Water ") + to_wstring(r.water) +
                 (r.autoFlush ? g.tr(L"   自动", L"   Auto") : g.tr(L"   手动", L"   Manual")),
             Ice, 12);
    }
    Str alert;
    if ((r.patient || r.observing) && (!g.online(Ward) || r.power < 16)) {
        haze(c, 516, 69, 95, 38, 24, 152);
        type(c, 516, 62,
             g.online(Ward) ? g.tr(L"隔离车电量低", L"Isolation low power")
                            : g.tr(L"隔离车已停机", L"Isolation offline"),
             Blood, 12, Align::Center);
    }
    if (!r.throttle && !r.autoDrive && r.speed < 1)
        alert = g.label(Up) + g.tr(L" 加挡恢复运行", L" throttle to resume");
    else if (r.fuel <= 0)
        alert = g.tr(L"应急牵引 · 车况持续下降", L"Reserve drive / hull deteriorating");
    else if (g.danger()) {
        if (g.firstRun() && g.r.throttle == (g.ice() ? 1 : 3))
            alert = g.tr(L"保持当前挡位，过线后自动接管", L"Hold gear. Auto resumes after crossing.");
        else
            alert = g.ice() ? g.label(Down) +
                                  g.tr(L"   破损道岔 · 降挡至 50 以下", L"   Broken points / slow below 50")
                            : g.label(Up) + g.tr(L"   追影区 · 加速至 88 以上", L"   Echoes / speed above 88");
        alert += L"   " + to_wstring(ir(r.meters - r.track * .64f)) + L" m";
    }
    if (r.heat > 54 && r.heat <= 74 && !r.tripped && g.online(Engine) && !(r.autoFlush && r.water))
        alert = g.label(Down) + g.tr(L" 降挡散热，动力车即将起火", L" downshift to prevent fire");
    if (g.emergency)
        alert = g.tr(L"紧急制动", L"Emergency brake");
    if (!alert.empty()) {
        int w = measure(alert.c_str(), 14);
        haze(c, 343, 57, w / 2 + 6, 50, 27, 186);
        node(c, 343 - w / 2 - 14, 57, true, t, Blood);
        type(c, 343, 49, alert, warm, 14, Align::Center);
    }
}
static void encounter(Canvas &c, const Game &g, float t) {
    auto &r = g.r;
    haze(c, 320, 18, 50, 71, 54, 135);
    type(c, 320, 11, g.tr(L"检票机", L"The Inspector"), Pearl, 15, Align::Center, 255, g.cfg.en ? 1 : 3);
    for (int j = 0; j < 6; j++)
        node(c, 270 + j * 20, 39, j < r.boss, t, Blood);
    if (r.expose)
        c.line(270, 49, 270 + r.expose * 100 / 760, 49, Ice, 190);
}
static void interact(Canvas &c, const Game &g, float t) {
    Str text = g.prompt();
    if (text.empty())
        return;
    const auto &p = g.r.p;
    Str key = g.label(Use);
    int keyW = std::max(17, measure(key.c_str(), 13) + 8);
    int w = keyW + 7 + measure(text.c_str(), 14);
    int anchor = ir(p.x) - g.viewX();
    int x = clampi(anchor, w / 2 + 12, W - w / 2 - 12);
    int y = std::max(72, ir(p.y) - 68);
    if (g.sand.car >= 0 && p.y < 144) {
        y = ir(p.y) + 31;
    }
    int left = x - w / 2;
    haze(c, x, y, w / 2 - 2, 30, 22, 191);
    // A brass keycap and a small bobbing chevron point back into the world.
    c.wash(left + 2, y - 8, keyW - 4, 17, 0xffbb63, 211);
    c.wash(left, y - 6, 2, 13, 0xffbb63, 211);
    c.wash(left + keyW - 2, y - 6, 2, 13, 0xffbb63, 211);
    c.h(left + 2, y - 8, keyW - 4, Pearl);
    c.text(left + keyW / 2, y - 7, key.c_str(), dusk, 13, Align::Center);
    type(c, left + keyW + 7, y - 8, text, Pearl, 14);
    if (g.sand.car >= 0 && p.y < 144)
        return;
    int yy = y + 14 + ir(sin(t * 3) * 1.6f);
    c.line(anchor - 3, yy, anchor, yy + 3, Gold);
    c.line(anchor, yy + 3, anchor + 3, yy, Gold);
    c.glow(anchor, yy, 9, Gold, 80);
}
void hud(Canvas &c, const Game &g, float t) {
    if (g.clean)
        return;
    instruments(c, g, t);
    if (g.branch == 4) {
        auto &l = g.lake;
        Str s = g.tr(L"体温 ", L"Warmth ") + to_wstring(100 - l.cold / 10) + L"%  " +
                (g.warm()        ? g.tr(L"取暖", L"Warm")
                 : l.storm()     ? g.tr(L"白风", L"Storm")
                 : l.clock > 410 ? g.tr(L"风暴将至", L"Storm soon")
                                 : g.tr(L"风弱", L"Calm"));
        haze(c, 320, 26, 76, 40, 24, 140);
        type(c, 320, 16, s, l.cold > 650 ? Blood : Ice, 13, Align::Center);
    }
    if (g.branch == 2 && !g.r.pump && g.swim) {
        type(c, 320, 15, (Str(g.tr(L"氧气   ", L"Air   ")) + to_wstring(g.air / 12) + L"%"),
             g.air < 320 ? Blood : Ice, 14, Align::Center);
    }
    if (g.r.driving)
        driving(c, g, t);
    if (g.r.outside && g.r.station == Institute && g.r.gate && g.r.pendulum < 3) {
        haze(c, 320, 25, 60, 50, 43, 199);
        type(c, 320, 10, g.tr(L"守秒者", L"The Keeper"), Pearl, 15, Align::Center);
        for (int j = 0; j < 3; ++j)
            node(c, 292 + j * 28, 38, j >= g.r.pendulum, t, Ice);
        if (g.lab.exposed)
            c.h(275, 48, std::min(90, g.lab.exposed / 4), Gold);
    }
    if (g.r.station == Fair && g.r.outside && g.r.bands < 3) {
        haze(c, 464, 25, 66, 50, 43, 186);
        type(c, 464, 10, g.tr(L"报幕人", L"The Announcer"), Pearl, 15, Align::Center);
        for (int j = 0; j < 3; j++)
            node(c, 439 + j * 25, 39, j >= g.r.bands, t, Gold);
    }
    if (g.r.outside && g.r.station == Ridge && g.r.bridge && g.r.rock < 2) {
        const auto &a = g.rescue;
        haze(c, 320, 31, 65, 46, 36, 183);
        type(c, 320, 13, g.tr(L"听轨者", L"Rail Eater"), Pearl, 15, Align::Center);
        c.h(257, 35, 126, 0x44393b);
        c.h(257, 35, ir(126 * (a.lock ? a.lock / 112.f : a.alarm / 100.f)), a.lock ? Blood : Gold);
    }
    if (g.activeBoss())
        encounter(c, g, t);
    if (g.r.outside && g.r.station == 8 && g.r.wing < 3) {
        haze(c, 320, 25, 46, 47, 41, 180);
        type(c, 320, 10, g.tr(L"逐光蛾", L"Glasswing"), Pearl, 15, Align::Center);
        for (int i = 0; i < 3; i++)
            node(c, 292 + i * 28, 38, i >= g.r.wing, t, Blood);
        if (g.stunned)
            c.h(278, 48, g.stunned * 84 / 370, Ice);
    }
    interact(c, g, t);
    Str goal = g.objective();
    if (g.shadeX > 0) {
        goal = g.label(Lamp) + g.tr(L" 手电照住六道影子   ", L" Keep torch on the six shadows   ") +
               (g.shadeX > g.r.p.x ? L">>>" : L"<<<");
    }
    if (g.r.cut && g.r.fire < 0) {
        Str link =
            g.tr(L"中段断电  ", L"Bus fault  ") +
            (abs(g.faultX() - g.r.p.x) < 33 ? g.label(Use) : Str(g.faultX() < g.r.p.x ? L"<<<" : L">>>"));
        haze(c, 320, 20, 88, 40, 26, 166);
        type(c, 320, 12, link, warm, 14, Align::Center);
    }
    if (g.r.fire >= 0 && !g.r.outside) {
        int id = g.r.fire;
        Str fire = g.tr(L"起火  ", L"FIRE  ") + g.carName(id);
        fire += g.carAt(g.r.p.x) == id ? L"   " + g.label(Use) : g.carX(id) < g.r.p.x ? L"   <<<" : L"   >>>";
        haze(c, 320, 21, 80, 40, 27, 136);
        type(c, 320, 13, fire, 0xff9374, 15, Align::Center);
    }
    if (!g.r.towChoice && !g.r.outside && !g.r.driving && !g.r.station && g.nearby() == Spot::Cab)
        goal = g.label(Left) + L" / " + g.label(Right) + g.tr(L"   沿车厢移动", L"   walk through the cars");
    int size = measure(goal.c_str(), 13) > 426 ? 12 : 13;
    int w = measure(goal.c_str(), size);
    haze(c, 23 + w / 2, 338, w / 2 + 10, 68, 27, 121);
    node(c, 20, 337, true, t);
    type(c, 33, 330, goal, moon, size);
    if (g.canCruise()) {
        Str cue = g.cruising ? g.tr(L"快进  ×3", L"Cruise  x3")
                             : g.label(Map) + g.tr(L" 按住快进", L" hold to cruise");
        if (measure(cue, 12) + w < 575)
            type(c, 621, 330, cue, g.cruising ? Gold : mist, 12, Align::Right);
    } else if (g.guide > 0 && !g.danger() && !g.firstRun() &&
               !(g.r.towChoice && g.r.step == 1 && g.r.outside)) {
        Str s = g.label(Log) + g.tr(L"  乘客与编组    ", L"  Crew & cars    ") + g.label(Back) +
                g.tr(L"  暂停", L"  Pause");
        if (g.safeToSave() && g.credit() > 0)
            s = g.label(Log) + g.tr(L"  司机履历   可用 ", L"  Driver training   +") + to_wstring(g.credit());
        if (g.r.driving)
            s = g.label(Jump) + g.tr(L"  紧急制动", L"  Emergency brake");
        if (measure(s.c_str(), 12) + w < 575) {
            haze(c, 596, 341, 94, 70, 32, 96);
            type(c, 621, 330, s, mist, 12, Align::Right, clampi(g.guide * 3, 0, 230));
        }
    }
}
void message(Canvas &c, const Game &g) {
    if ((!g.waiting && g.tipFrames <= 0) || (g.clean && g.page == Page::Play))
        return;
    int size = 13;
    while (size > 10 && measure(g.toast.c_str(), size) > 595)
        --size;
    int w = measure(g.toast.c_str(), size);
    int y = g.page == Page::Play ? 302 : 339;
    int alpha = g.waiting ? 255 : clampi(g.tipFrames * 6, 0, 255);
    haze(c, 320, y, w / 2, 50, 23, alpha * 4 / 5);
    type(c, 320, y - 7, g.toast, warm, size, Align::Center, alpha);
}
} // namespace rail::ui
