#include "lighting.hpp"
#include "story.hpp"
#include <bit>
namespace rail {
Layout layout(const Game &g) {
    int n = int(g.rows().size());
    if (g.page == Page::Archive)
        return {39, 122, 390, 17, n};
    if (g.page == Page::Fleet && n >= 10)
        return {39, 109, 389, n > 15 ? 12 : n > 14 ? 13 : n > 12 ? 14 : 16, n};
    if ((g.page == Page::Admit || g.page == Page::Companion || g.page == Page::Growers ||
         g.page == Page::Relations || g.page == Page::Manifest || g.page == Page::Survivors ||
         g.page == Page::Berths) &&
        n >= 9)
        return {39, 138, 386, std::min(17, 176 / n), n};
    if (g.page == Page::Points)
        return {39, 160, 320, 21, n};
    if (g.page == Page::Journal)
        return {39, 165, 386, 16, n};
    if (g.page == Page::Route && n == 4)
        return {39, 202, 404, 26, n};
    if (g.page == Page::Title)
        return {43, 150, 170, 24, n};
    if (g.page == Page::Depot)
        return {39, 133, 386, 16, n};
    if (g.page == Page::Profile)
        return {39, 143, 390, n > 8 ? 18 : 21, n};
    int spacing = n > 11 ? 19 : n > 8 ? 21 : n > 6 ? 24 : n > 4 ? 26 : 29;
    int bottom = n > 8 ? 310 : n > 4 ? 309 : n == 1 ? 288 : 302;
    int width = g.page == Page::Options || g.page == Page::Keys ? 309 : 390;
    return {39, bottom - spacing * n, width, spacing, n};
}
namespace ui {
static bool exterior(const Game &g) {
    switch (g.page) {
    case Page::Title:
    case Page::Slots:
    case Page::Setup:
    case Page::Archive:
    case Page::Medals:
    case Page::Review:
    case Page::Confirm:
    case Page::Intro:
        return true;
    case Page::Keys:
    case Page::Options:
        return g.previous == Page::Title;
    default:
        return false;
    }
}
static void backdrop(Canvas &c, const Game &g, float t) {
    auto p = g.page;
    if ((p == Page::Ending || p == Page::Review || p == Page::Survivors || p == Page::Epilogue) &&
        (p == Page::Review ? g.review : g.r.ending) == 8)
        tideStation(c, g, t);
    else if ((p == Page::Ending || p == Page::Review || p == Page::Survivors || p == Page::Epilogue) &&
             (p == Page::Review ? g.review : g.r.ending) == 7)
        desertEnding(c, g, t);
    else if ((p == Page::Ending || p == Page::Review || p == Page::Survivors || p == Page::Epilogue) &&
             ((p == Page::Review ? g.review : g.r.ending) == 6)) {
        sunrise(c, g, t);
    } else if (exterior(g))
        cover(c, t, g.cfg.en != 0, p == Page::Title);
    else if (p == Page::About || p == Page::Ending || p == Page::Survivors || p == Page::Epilogue) {
        landscape(c, t, 0, p == Page::About ? 1 : 6, true);
        for (int i = 0; i < 7; i++)
            tree(c, 4 + i * 12, 360, 170 + i * 19, 0x0c1222, i);
        signal(c, 570, 260, p == Page::About);
        track(c, 0, 260);
        actor(c, 496, 260, -1, 0, p == Page::Epilogue ? g.reportId : 0, 0, t);
        weather(c, t, g.cfg.snow * 67, 9, 1);
    } else
        world(c, g, t);
    if (p == Page::Title || p == Page::Play)
        return;
    // Draw the menu in the shade of the scene, with the eastern skyline kept open.
    bool wide = p == Page::Route || p == Page::Shop || p == Page::Relay || p == Page::Keys;
    for (int x = 0; x < W; x++) {
        float u = clampf((x - (wide ? 263 : 223)) / 310.f, 0, 1);
        u = u * u * (3 - 2 * u);
        c.wash(x, 0, 1, H, 0x060d1b, ir(217 - 197 * u));
    }
    if (p == Page::Loss || p == Page::Incident)
        c.glow(0, 130, 300, 0xb23221, 33, 243);
    else
        c.glow(33, 45, 250, 0x315880, 35, 204);
    if (p == Page::Returnee && g.r.missing) {
        for (int j = 0; j < 2; j++) {
            int x = 477 + j * 34;
            actor(c, x, Ground, j ? -1 : 1, 0, g.r.missing, 0, t);
            int delay = 255 - g.replyTicks - (j ? 188 : 90);
            if (g.replyTicks > 0 && delay >= 0 && delay < 59 && delay % 20 < 8)
                c.glow(x, 216, 29, Gold, 116);
        }
    }
    if (p == Page::Coupler) {
        for (int j = 0; j < 15; j++) {
            float u = fmodf(t * 2 + j * .31f, 1.f);
            c.line(595 - ir(u * j), 285 + ir(32 * u), 596 - ir(u * j), 289 + ir(32 * u), Gold,
                   ir(199 * (1 - u)));
        }
    }
    if (p == Page::Inquiry || p == Page::Evidence) {
        // Both copies stand under the same compartment lamp.
        int a = (g.r.crew & 2) ? 1 : 2;
        haze(c, 498, 243, 42, 54, 66, 195);
        for (int i = 0; i < 2; i++) {
            int x = 466 + i * 66;
            actor(c, x, 274, i ? -1 : 1, 0, a, 0, t);
            type(c, x, 211, i ? L"B" : L"A", warm, 15, Align::Center);
            if (g.r.evidence || p == Page::Evidence)
                node(c, x, 231, g.r.echo != i + 1, t);
        }
    }
}
static void switchboard(Canvas &c, const Game &g, float t) {
    for (int j = 0; j < 3; j++) {
        int x = 86 + j * 73;
        bool lit = g.r.lamps & (1 << j);
        c.line(x, 128, x, 143, 0x9e805b, 149);
        c.ring(x, 156, 12, 12, 0x795947);
        c.ring(x, 156, 10, 10, lit ? warm : 0x655244);
        c.oval(x, 156, 8, 8, lit ? Gold : 0x232439);
        if (lit) {
            c.glow(x, 156, 31, Amber, 142);
            node(c, x, 156, true, t);
        }
        if (j < 2)
            c.line(x + 13, 156, x + 60, 156, 0x937456, 132);
    }
}
static void route(Canvas &c, const Game &g, float t, int n) {
    int count = n - 1;
    int y0 = 153;
    c.line(56, y0, 108, y0, mist, 170);
    node(c, 56, y0, true, t, Ice);
    for (int i = 0; i < count; i++) {
        bool hot = i == g.choice;
        int y = count == 1 ? y0 : count == 3 ? 124 + 28 * i : 133 + 40 * i;
        Ink col = hot ? warm : mist;
        c.line(108, y0, 143, y, col, hot ? 245 : 124);
        c.line(143, y, 202, y, col, hot ? 245 : 124);
        node(c, 202, y, hot, t);
        type(c, 218, y - 8, g.name(g.next(i)), col, 14);
    }
}
static void record(Canvas &c, const Game &g, float t) {
    const Text goals[] = {{L"看清信号   /   安全通过危险区", L"Observe the signal   /   Cross safely"},
                          {L"温度差   /   隔离重影", L"Body heat   /   Isolate an echo"},
                          {L"一路同行   /   完成护送", L"Alongside   /   Complete escort"},
                          {L"三盏灯   /   解开联锁", L"Three lights   /   Solve the interlock"},
                          {L"剪票钳   /   击败检票机", L"Clippers   /   Defeat the Inspector"},
                          {L"交班   /   剪断旁路", L"Relief shift   /   Cut the bypass"},
                          {L"盲点   /   无伤通过哨塔", L"Blind spot   /   Clear tower unharmed"},
                          {L"同一秒   /   击败守秒者", L"One second   /   Defeat the Keeper"},
                          {L"守听   /   接通九号舱", L"Listening   /   Contact car nine"},
                          {L"谢幕   /   解开三道金扣", L"Curtain call   /   Release all locks"}};
    for (int j = 0; j < 10; j++) {
        bool got = g.hist.medals & (1 << j);
        node(c, 55, 107 + j * 15, got, t);
        type(c, 72, 99 + j * 15, g.tr(goals[j]), got ? warm : mist, 14);
    }
}
static void inventory(Canvas &c, const Game &g) {
    auto &r = g.r;
    const Text labels[] = {{L"生命", L"Health"}, {L"车况", L"Hull"},  {L"燃油", L"Fuel"},   {L"电力", L"Cell"},
                           {L"口粮", L"Food"},   {L"零件", L"Parts"}, {L"子弹", L"Rounds"}, {L"药箱", L"Kits"}};
    int values[] = {r.hp, ir(r.integrity), ir(r.fuel), ir(r.power), r.food, r.scrap, r.ammo, r.kits};
    for (int j = 0; j < 8; j++) {
        int x = 48 + (j / 4) * 155, y = 86 + j % 4 * 24;
        type(c, x, y, g.tr(labels[j]), mist, 14);
        type(c, x + 95, y, r.relic == 3 && j == 6 ? Str(L"∞") : to_wstring(values[j]), moon, 14, Align::Right);
    }
    type(c, 48, 190,
         g.tr(L"扳手与枪械   Lv.", L"Wrench and pistol   Lv.") + to_wstring(r.weapon) +
             g.tr(L"      护甲   Lv.", L"      Armour   Lv.") + to_wstring(r.armor),
         moon, 14);
    type(c, 48, 214,
         Str(g.tr(L"遗物    ", L"Relic    ")) + g.relicName(r.relic) +
             g.tr(L"      模块   ", L"      Modules   ") + to_wstring(std::popcount(unsigned(r.gear))),
         warm, 14);
    auto gear = g.tr(L"种子    ", L"Seed    ") + to_wstring(r.seed);
    if (r.tools & 1)
        gear += g.tr(L"   攀爬绳", L"   Rope");
    if (r.tools & 2)
        gear += g.tr(L"   呼吸器", L"   Respirator");
    if (r.tools & 4)
        gear += g.tr(L"   发电芯", L"   Rotor");
    if (r.paradeReward)
        gear += g.tr(L"   安全索", L"   Safety cable");
    type(c, 48, 235, gear, mist, 12);
}
static void notes(Canvas &c, const Game &g, float t, Layout l) {
    Page p = g.page;
    auto name = g.title();
    int size = measure(name.c_str(), 26) > 342 ? 20 : 26;
    type(c, 45, 32, name, Pearl, size, Align::Left, 255, g.cfg.en ? 0 : 2);
    if (p == Page::Bag) {
        inventory(c, g);
        return;
    }
    if (p == Page::Keys || p == Page::Options)
        return;
    WrappedText body;
    body.append(g.body().c_str(), 14, 340);
    if (body.count)
        haze(c, 286, 75 + body.count * 10, 75, 86, 30 + body.count * 12, 82);
    for (int j = 0; j < body.count; j++)
        type(c, 47, 75 + j * 20, body.lines[j], moon, 14);
    if (p == Page::Fleet || p == Page::CarControl || p == Page::Depot) {
        auto &r = g.r;
        int spacing = r.count > 10 ? 20 : r.count > 7 ? 23 : 30;
        int start = 500 - r.count * spacing / 2;
        haze(c, 500, 68, 100, 55, 46, 160);
        for (int i = 0; i < r.count; i++) {
            int id = r.order[i], x = start + spacing * i;
            bool lit = g.online(id);
            bool mark = p == Page::Fleet ? g.choice == i : p == Page::CarControl && id == g.selected;
            if (r.count > 7) {
                c.h(x, 69, spacing, 0x5c626c);
                c.rect(x, 58, 20, 10, dusk);
                c.h(x, 58, 20, mark ? Gold : mist);
                for (int j = 2; j < 19; j += 5)
                    c.rect(x + j, 61, 3, 4, lit ? Gold : 0x374256);
                if (mark || id == r.fire)
                    node(c, x + 10, 49, true, t, id == r.fire ? Blood : warm);
                continue;
            }
            c.line(x, 78, x + 29, 78, mist, 142);
            c.rect(x, 62, 28, 12, dusk);
            c.h(x + 1, 61, 26, mark ? Gold : mist);
            for (int j = 3; j < 24; j += 6)
                c.rect(x + j, 65, 4, 5, lit ? 0xe59951 : 0x364158);
            for (int j : {5, 21})
                c.oval(x + j, 75, 3, 2, Black);
            if (id == Cab)
                c.light(x + 28, 67, Gold);
            if (mark || id == r.fire)
                node(c, x + 13, 52, true, t, id == r.fire ? Blood : warm);
        }
        if (p == Page::Depot && g.choice < Cars - Clinic) {
            const Text effects[] = {{L"靠近客车，加倍治疗", L"Double healing beside coach"},
                                    {L"靠近动力车，多做热餐", L"More meals beside power car"},
                                    {L"远离动力车，改善休息", L"Quieter away from engine"},
                                    {L"可接收编组场委托", L"Accept freight at the yard"},
                                    {L"独立存储第二批货物", L"Separate reserve storage"},
                                    {L"可多安排两张床", L"Two additional berths"},
                                    {L"预报线路，接收求救", L"Forecasts and distress calls"},
                                    {L"冷却发动机，补充饮水", L"Engine cooling and water"},
                                    {L"种粮制药，紧邻净水车可省水", L"Grow food and herbs. Pair with still."},
                                    {L"重号留观或安排陪护", L"Observe duplicates or treat passengers"}};
            static_assert(std::size(effects) == Cars - Clinic);
            type(c, 48, 113, g.tr(effects[g.choice]), warm, 14);
        }
    }
    if (p == Page::Profile) {
        haze(c, 481, 98, 68, 72, 39, 147);
        type(c, 481, 89, g.carName(g.post(g.guest)), warm, 14, Align::Center);
    }
    if (p == Page::Capstan)
        winchGauge(c, g, t);
    if (p == Page::Points)
        pointsDiagram(c, g, t);
    if (p == Page::Dispatch || p == Page::Reservoir)
        servicePanel(c, g, t);
    if (p == Page::Pause && g.r.driving)
        type(c, 47, 169, g.label(Jump) + g.tr(L"   紧急制动", L"   Emergency brake"), warm, 12);
    if (p == Page::Pause) {
        const auto &r = g.r;
        auto pack = Str(g.tr(L"口粮 ", L"Food ")) + to_wstring(r.food) + g.tr(L"     零件 ", L"     Parts ") +
                    to_wstring(r.scrap) + g.tr(L"     弹药 ", L"     Ammo ") + to_wstring(r.ammo) +
                    g.tr(L"     药箱 ", L"     Kits ") + to_wstring(r.kits);
        type(c, 47, 127, pack, warm, 13);
        type(c, 47, 150, g.tr(L"F2   隐藏或显示游戏界面", L"F2   Toggle in-game display"), mist, 12);
    }
    if (p == Page::Route)
        route(c, g, t, l.n);
    if (p == Page::Relay)
        switchboard(c, g, t);
    if (p == Page::Medals)
        record(c, g, t);
}
static void options(Canvas &c, const Game &g, int i, int y, const Str &row, Ink col) {
    auto split = row.find(L"    ");
    type(c, 68, y, row.substr(0, split), col, 14);
    if (split == Str::npos)
        return;
    Str value = row.substr(row.find_first_not_of(L' ', split));
    if (g.page == Page::Options && ((i >= 1 && i <= 3) || i == 10)) {
        int n = i == 1 ? g.cfg.volume : i == 2 ? g.cfg.ambient : i == 3 ? g.cfg.effects : g.cfg.music;
        for (int j = 0; j < 10; j++) {
            int h = 2 + j / 2;
            c.v(192 + j * 9, y + 9 - h, h + 1, j < n ? col : 0x384253);
            c.v(193 + j * 9, y + 9 - h, h + 1, j < n ? col : 0x384253);
        }
    }
    type(c, 320, y, value, col, 14, Align::Right);
}
static void menu(Canvas &c, const Game &g, float t) {
    auto l = layout(g);
    auto rows = g.rows();
    bool title = g.page == Page::Title;
    if (!title)
        notes(c, g, t, l);
    int x = l.x + 9, cy = l.y + l.spacing / 2 - 1;
    for (int j = 0; j < l.n - 1; j++)
        c.line(x, cy + j * l.spacing + 4, x, cy + (j + 1) * l.spacing - 4, 0x8e9aa1, 69);
    for (int j = 0; j < l.n; j++) {
        bool hot = g.choice == j;
        int y = cy + j * l.spacing;
        node(c, x, y, hot, t);
        if (hot)
            c.glow(x + 29, y, 76, 0xf88328, 24, 19);
        Ink color = hot ? warm : (title ? 0xbdc9cd : 0xc3cfd4);
        int font = title ? 16 : l.spacing < 16 ? 12 : 14;
        auto &row = rows[j];
        if (g.page == Page::Options || g.page == Page::Setup)
            options(c, g, j, y - 8, row, color);
        else if (g.page == Page::Keys && j < g.bindRows()) {
            size_t end = row.find(L"    ");
            type(c, 68, y - 8, row.substr(0, end), color, 14);
            for (int k = 0; k < 2; k++) {
                bool chosen = hot && g.column == k;
                Str key = g.bindingName(8 * g.bank + j, k);
                type(c, 213 + 86 * k, y - 8, key, chosen ? warm : mist, 14, Align::Center);
                if (chosen)
                    c.line(200 + 86 * k, y + 9, 226 + 86 * k, y + 9, warm, 178);
            }
        } else {
            while (font > 11 && measure(row, font) > l.w - 30)
                --font;
            type(c, x + 18, y - font / 2 - 1, row, color, font, Align::Left, 255, title ? 1 : 0);
        }
    }
    if (g.tipFrames <= 0 && !g.waiting) {
        const wchar_t *hint =
            title
                ? (g.pad ? g.tr(L"方向键    B 确定", L"D-pad    B accept")
                         : g.tr(L"方向键    回车确定", L"Arrows    Enter"))
                : (g.pad ? g.tr(L"方向键选择    B 确定    Start 返回", L"D-pad    B accept    Start back")
                         : g.tr(L"方向键选择    回车确定    Esc 返回", L"Arrows    Enter accept    Esc back"));
        if (g.page == Page::Arrival || g.page == Page::Ending || g.page == Page::Incident ||
            g.page == Page::Loss || g.page == Page::Coupler || g.page == Page::Knock)
            hint = g.pad ? g.tr(L"方向键选择    B 确定", L"D-pad    B accept")
                         : g.tr(L"方向键选择    回车确定", L"Arrows    Enter accept");
        type(c, 47, title ? 305 : 324, hint, mist, 12, Align::Left, 192);
    }
}
} // namespace ui
void render(Canvas &c, const Game &g, float t) {
    ui::backdrop(c, g, t);
    if (g.page == Page::Play) {
        if (!g.r.roof)
            ui::hud(c, g, t);
    } else
        ui::menu(c, g, t);
    ui::message(c, g);
}
} // namespace rail
