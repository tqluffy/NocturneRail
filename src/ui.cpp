#include "art.hpp"
namespace rail {
const Ink slate = 0x111c2a, brass = 0x966548;
Layout layout(const Game &g) {
    int n = int(g.rows().size());
    if (g.page == Page::Title)
        return {46, 164, 165, 28, n};
    int spacing = n > 11 ? 18 : n > 7 ? 20 : n > 5 ? 22 : 25;
    return {117, (n <= 3 && g.page != Page::Route ? 285 : 302) - spacing * n, 406, spacing, n};
}
static void hud(Canvas &c, const Game &g) {
    auto &r = g.r;
    auto bar = [&](int x, int val, const wchar_t *name, Ink col) {
        c.text(x, 10, name, Dim, 12);
        c.text(x + 78, 10, to_wstring(val).c_str(), Pearl, 12, Align::Right);
        c.rect(x, 26, 78, 3, 0x293849);
        c.rect(x, 26, clampi(val * 78 / 100, 0, 78), 3, val > 20 ? col : Blood);
    };
    c.wash(0, 0, W, 39, 0x060e19, 231);
    c.h(0, 38, W, 0x574439);
    bar(15, r.hp, g.tr(L"生命", L"HP"), 0xef7056);
    bar(106, ir(r.integrity), g.tr(L"车况", L"Hull"), 0xc0c7bb);
    bar(197, ir(r.fuel), g.tr(L"燃油", L"Fuel"), Gold);
    bar(288, ir(r.power), g.tr(L"电力", L"Cell"), Ice);
    auto stats = Str(g.tr(L"粮 ", L"Food ")) + to_wstring(r.food) + g.tr(L"    零件 ", L"   Parts ") +
                 to_wstring(r.scrap) + g.tr(L"    弹 ", L"   Ammo ") + to_wstring(r.ammo) +
                 g.tr(L"    药 ", L"   Kits ") + to_wstring(r.kits);
    c.text(621, 13, stats.c_str(), Bone, 13, Align::Right);
    c.wash(0, 319, W, 41, Black, 227);
    c.h(0, 319, W, brass);
    auto goal = g.objective();
    c.text(15, 331, goal.c_str(), Pearl, measure(goal.c_str(), 14) > 455 ? 12 : 14);
    Str hint = g.label(Log) + g.tr(L" 日志    ", L" Log   ") + g.label(Back) + g.tr(L" 暂停", L" Pause");
    c.text(622, 332, hint.c_str(), Dim, 12, Align::Right);
    Str location = g.name(r.station) + L"     /    " + to_wstring(r.km) + L" km";
    c.wash(12, 47, measure(location.c_str(), 13) + 24, 23, Black, 185);
    c.text(24, 52, location.c_str(), Pearl, 13);
    if (r.driving) {
        if (!r.throttle && !r.autoDrive && r.speed < 1) {
            c.wash(210, 61, 200, 23, Black, 212);
            c.text(310, 65, (g.label(Up) + g.tr(L" 加挡恢复运行", L" throttle to resume")).c_str(), Gold, 13,
                   Align::Center);
        }
        if (g.danger()) {
            c.wash(140, 102, 360, 34, Black, 229);
            Str instruction =
                g.ice() ? g.label(Down) + g.tr(L" 破损道岔 · 降挡至 50 以下", L" Broken points / slow below 50")
                        : g.label(Up) + g.tr(L" 追影区 · 加速至 88 以上", L" Echoes / speed above 88");
            c.text(320, 109,
                   (instruction + L"   /   " + to_wstring(ir(r.meters - r.track * .64f)) + L" m").c_str(), Gold,
                   14, Align::Center);
            c.h(146, 131, clampi(ir(348 * (r.meters / r.track - .64f) / .27f), 0, 348), Gold);
        }
        c.wash(430, 47, 196, 53, Black, 217);
        if (r.fuel <= 0)
            c.text(320, 78, g.tr(L"应急牵引 · 车况持续下降", L"Reserve drive / hull deteriorating"), Blood, 13,
                   Align::Center);
        c.text(442, 54, (to_wstring(ir(r.speed)) + L" km/h").c_str(), Gold, 18);
        c.text(
            614, 58,
            (Str(g.tr(L"挡位 ", L"Gear ")) + to_wstring(r.throttle) + L"    " + to_wstring(ir(r.heat)) + L" C")
                .c_str(),
            Bone, 12, Align::Right);
        c.h(444, 85, 166, 0x445468);
        c.h(444, 85, ir(166 * (1 - r.meters / r.track)), Gold);
        c.oval(444 + ir(166 * (1 - r.meters / r.track)), 85, 2, 2, Pearl);
    }
    if (g.activeBoss()) {
        c.wash(210, 46, 220, 39, Black, 217);
        c.text(320, 50, g.tr(L"检票机", L"The Inspector"), Gold, 14, Align::Center);
        for (int j = 0; j < 6; j++)
            c.rect(225 + 32 * j, 72, 29, 4, j < r.boss ? Blood : 0x4a3939);
        if (r.expose)
            c.h(225, 79, r.expose / 4, Ice);
    }
    auto p = g.prompt();
    if (!p.empty()) {
        int w = measure(p.c_str(), 14) + 24, x = clampi(ir(r.p.x), 320, 730);
        x = clampi(ir(r.p.x) - x + 320, w / 2 + 6, W - w / 2 - 6);
        int y = ir(r.p.y) - 78;
        c.rect(x - w / 2, y, w, 24, Black);
        c.box(x - w / 2, y, w, 24, brass);
        c.text(x, y + 4, p.c_str(), Gold, 14, Align::Center);
    }
}
void render(Canvas &c, const Game &g, float t) {
    Page p = g.page;
    bool title = p == Page::Title;
    if (title || p == Page::Slots || p == Page::Setup || p == Page::Confirm || p == Page::Archive ||
        p == Page::Review || p == Page::Intro || (p == Page::Options && g.previous == Page::Title))
        cover(c, t, g.cfg.en != 0);
    else if (p == Page::About || p == Page::Ending) {
        landscape(c, t, 0, p == Page::About ? 1 : 6, true);
        for (int i = 0; i < 7; i++) {
            int x = 4 + i * 12;
            tree(c, x, 360, 170 + i * 19, 0x0c1222, i);
        }
        signal(c, 570, 260, p == Page::About);
        track(c, 0, 260);
        weather(c, t, 105, 9, 1);
    } else
        world(c, g, t);
    if (p == Page::Play)
        hud(c, g);
    else {
        auto rows = g.rows();
        auto l = layout(g);
        if (!title) {
            c.wash(0, 0, W, H, Black, 114);
            c.rect(94, 25, 460, 311, Black);
            c.rect(90, 21, 460, 311, slate);
            c.box(90, 21, 460, 311, brass);
            c.box(94, 25, 452, 303, 0x3b3939);
            for (int a : {99, 540})
                for (int b : {30, 322})
                    c.oval(a, b, 2, 2, brass);
            c.text(118, 40, g.title().c_str(), Pearl, 22);
            c.micro(518, 51, "NR / 07", Gold, Align::Right, 2);
            c.h(118, 72, 403, brass);
            WrappedText body;
            body.append(g.body().c_str(), 14, 397);
            for (int j = 0; j < body.count; j++)
                c.text(119, 86 + j * 20, body.lines[j], Bone, 14);
            if (p == Page::Relay) {
                for (int j = 0; j < 3; j++) {
                    int x = 227 + j * 93;
                    bool lit = g.r.lamps & (1 << j);
                    c.oval(x, 157, 15, 15, Black);
                    c.ring(x, 157, 14, 14, brass);
                    c.oval(x, 157, 9, 9, lit ? Gold : 0x393235);
                    if (lit)
                        c.glow(x, 157, 31, Amber, 141);
                }
            }
            if (p == Page::Medals) {
                const Text goals[] = {
                    {L"看清信号   /   安全通过危险区", L"Observe the signal   /   Cross safely"},
                    {L"温度差   /   隔离重影", L"Body heat   /   Isolate an echo"},
                    {L"一路同行   /   完成护送", L"Alongside   /   Complete escort"},
                    {L"三盏灯   /   解开联锁", L"Three lights   /   Solve the interlock"},
                    {L"剪票钳   /   击败检票机", L"Clippers   /   Defeat the Inspector"},
                    {L"交班   /   剪断旁路", L"Relief shift   /   Cut the bypass"}};
                for (int j = 0; j < 6; j++) {
                    bool got = g.hist.medals & (1 << j);
                    c.text(123, 118 + j * 21, ((got ? L"[+]  " : L"[  ]  ") + Str(g.tr(goals[j]))).c_str(),
                           got ? Gold : Dim, 14);
                }
            }
            if (l.n <= 3 && p != Page::Route && p != Page::Medals && body.count <= 5) {
                for (int j = 0; j < 55; j++)
                    c.h(118 + 7 * j, 192, 4, 0x434348);
                for (int j = 0; j < 24; j++)
                    c.rect(467 + j * 2, 185, 1, j % 3 == 0 ? 15 : 11, 0x786353);
                c.micro(123, 201, "EAST  /  07", brass);
            }
            if (p == Page::Route) {
                for (int i = 0; i < l.n - 1; i++) {
                    Ink ink = i == g.choice ? Gold : Dim;
                    c.line(206, 168, 255, 146 + 44 * i, ink);
                    c.h(255, 146 + 44 * i, 160, ink);
                    c.oval(415, 146 + 44 * i, 4, 4, ink);
                    c.text(433, 139 + 44 * i, g.name(g.next(i)).c_str(), ink, 13);
                }
                c.h(136, 168, 70, Gold);
                c.oval(136, 168, 4, 4, Gold);
            }
            c.text(
                318, 307,
                g.pad
                    ? g.tr(L"方向键选择    B 确定    Start 返回", L"D-pad select    B accept    Start back")
                    : g.tr(L"方向键选择    回车确定    Esc 返回", L"Arrows select    Enter accept    Esc back"),
                Dim, 12, Align::Center);
        }
        for (int j = 0; j < l.n; j++) {
            int y = l.y + j * l.spacing;
            bool hot = j == g.choice;
            if (hot) {
                c.wash(l.x, y, l.w, l.spacing - 2, title ? 0x9e4929 : 0x77432d, 186);
                c.rect(l.x, y, 3, l.spacing - 2, Gold);
                c.micro(l.x + 11, y + l.spacing / 2 - 4, ">", Gold);
            }
            int font = title ? 16 : 14;
            while (font > 11 && measure(rows[j].c_str(), font) > l.w - 34)
                --font;
            c.text(l.x + 25, y + (l.spacing - font) / 2 - 2, rows[j].c_str(), hot ? Pearl : Bone, font);
        }
        if (title)
            c.text(49, 303,
                   g.pad ? g.tr(L"方向键   /   B 确定", L"D-pad   /   B accept")
                         : g.tr(L"方向键   /   回车确定", L"Arrows   /   Enter"),
                   Dim, 12);
    }
    if (g.tipFrames > 0 || g.waiting) {
        int size = 13;
        while (size > 10 && measure(g.toast.c_str(), size) > 598)
            size--;
        int w = measure(g.toast.c_str(), size) + 30;
        int y = p == Page::Play ? 290 : 332;
        c.rect(320 - w / 2, y, w, 23, Black);
        c.text(320, y + 4, g.toast.c_str(), Gold, size, Align::Center);
    }
}
} // namespace rail
