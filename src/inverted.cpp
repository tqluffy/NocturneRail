#include "art.hpp"
namespace rail {
namespace {
constexpr int ceiling = 103, span = 40;
constexpr int levers[] = {318, 588, 858};
constexpr int coils[] = {189, 462, 731};
constexpr int feet(int i) {
    return i % 2 ? Ground : ceiling + span;
}
} // namespace
Spot Game::mirrorSpot() const {
    auto &p = r.p;
    if (p.x < 93 && p.y == Ground)
        return Spot::ExitTunnel;
    if (r.seals < 3 && abs(p.x - levers[r.seals]) < 35 && p.y == feet(r.seals))
        return Spot::Seal;
    if (r.seals == 3 && p.x > 922 && p.y == Ground && !r.archivePart)
        return Spot::Deck;
    return Spot::None;
}
Str Game::mirrorGoal() const {
    if (r.archivePart)
        return label(Map) + tr(L" 返站   ·   录音已经停了", L" return / The tape falls silent");
    if (r.seals == 3)
        return tr(L"回到地板，检查尽头的录音机", L"Return to the floor. Check the tape at the end.");
    return label(Jump) + tr(L" 反转重力   ·   避开红线，扳下", L" reverse gravity / Avoid red beams, use ") +
           (r.seals % 2 ? tr(L"地面铜闸", L"floor lever") : tr(L"顶部铜闸", L"ceiling lever")) + L"   " +
           to_wstring(r.seals) + L"/3";
}
void Game::mirrorUse() {
    switch (mirrorSpot()) {
    case Spot::ExitTunnel:
        leaveBranch();
        return;
    case Spot::Seal:
        ++r.seals;
        sound(Cue::Latch);
        tipFrames = 0;
        return;
    case Spot::Deck:
        open(Page::Recorder);
        sound(Cue::Wire);
        return;
    default:
        return;
    }
}
void Game::mirrorStep(Input in) {
    auto &p = r.p;
    if (r.inv)
        --r.inv;
    if (in.tap(Jump)) {
        inverted = !inverted;
        p.vy = 0;
        sound(Cue::Sweep);
    }
    int dir = int(in.down(Right)) - int(in.down(Left));
    if (dir)
        p.face = dir;
    p.vx += clampf(dir * 167.f - p.vx, -19, 19);
    p.x = clampf(p.x + p.vx * Step, 36, r.seals < 3 ? float(levers[r.seals] + 54) : 1012.f);
    p.vy += Step * (inverted ? -1070 : 1070);
    p.y = clampf(p.y + p.vy * Step, ceiling + span, Ground);
    if (p.y == Ground || p.y == ceiling + span)
        p.vy = 0;
    if (r.seals < 3 && abs(p.x - coils[r.seals]) < 15 && (r.seals % 2 ? p.y - span < 192 : p.y > 183)) {
        int n = r.seals;
        p = Body{n ? float(levers[n - 1]) : 68.f, n ? float(feet(n - 1)) : Ground};
        inverted = n % 2 != 0;
        sound(Cue::Warning);
        notify(label(Jump) + tr(L" 提前翻转，避开红线", L" flip earlier to clear the beam"), 180);
    }
}
void Game::recorderAction() {
    if (choice == 2 || r.archivePart) {
        open(Page::Play);
        return;
    }
    r.archivePart = choice + 1;
    open(Page::Play);
    if (r.archivePart == 1) {
        notify(tr(L"录音机已装上客车 · 重号验票和隧道搜救时可用",
                  L"Recorder fitted. Use for duplicates and tunnel rescue."),
               420);
        sound(Cue::Rack);
    } else {
        if (r.weapon < 2)
            ++r.weapon;
        else
            r.scrap += 4;
        sound(Cue::Hit);
        notify(tr(L"录音机拆解完毕。车厢安静下来。", L"The tape deck comes apart. Silence returns."));
    }
}
void mirrorScene(Canvas &c, const Game &g, float t) {
    auto &r = g.r;
    auto &p = r.p;
    int cam = g.viewX();
    landscape(c, t, -float(cam), 6, false);
    c.wash(0, 0, W, H, 0x0f1424, 63);
    for (int i = 0; i < 12; i++) {
        int x = i * 92 - cam;
        int base = i % 2 ? ceiling : Ground;
        int sign = i % 2 ? 1 : -1;
        c.rect(x, ceiling, 12, Ground - ceiling, 0x121222);
        c.v(x + 3, ceiling, Ground - ceiling, 0x91675d);
        c.rect(x + 12, ceiling, 80, 26, 0x222033);
        c.rect(x + 12, Ground - 44, 80, 44, 0x272133);
        c.h(x + 12, Ground - 42, 80, 0x795049);
        c.h(x + 12, ceiling + 25, 80, 0x8e6861);
        c.v(x + 52, ceiling + 25, 97, Black);
        c.line(x + 19, 212, x + 47, 153, 0xcbcedf, 81);
        for (int j : {18, 66}) {
            c.rect(x + j, std::min(base, base + sign * 47), 10, 47, 0x401f2d);
            c.rect(x + j + 2, std::min(base, base + sign * 43), 4, 43, 0x994839);
        }
        c.rect(x + 18, base + (sign > 0 ? 18 : -25), 58, 7, 0x7c3531);
        c.h(x + 18, base + 20 * sign, 58, 0xaf654c);
        c.rect(x + 25, sign > 0 ? Ground - 9 : ceiling + 3, 50, 4, Gold);
        c.glow(x + 50, sign > 0 ? Ground - 10 : ceiling + 7, 42, Amber, 108);
    }
    c.rect(0, ceiling - 19, W, 19, Black);
    c.h(0, ceiling - 1, W, Gold);
    c.rect(0, Ground, W, 18, Black);
    c.h(0, Ground, W, Gold);
    for (int i = 0; i < W; i++) {
        for (int y = 294; y < H; y++)
            c.dot(i, y, tint(c.at(i, 568 - y), 0x0d1321, 153 + (y - 294)));
    }
    for (int i = 0; i < 3; i++) {
        int x = coils[i] - cam, base = i % 2 ? ceiling : Ground, dir = i % 2 ? 1 : -1;
        if (i >= r.seals) {
            for (int k : {-7, 0, 7}) {
                c.v(x + k, dir == 1 ? base : base - 91, 91, Blood);
                for (int h = 0; h < 91; h += 18)
                    c.glow(x + k, base + h * dir, 20, Blood, 101);
            }
            c.light(x, base + 91 * dir, Blood);
        }
        int u = levers[i] - cam, y = i % 2 ? Ground : ceiling;
        c.rect(u - 18, i % 2 ? y - 28 : y, 36, 28, Black);
        Ink ink = i < r.seals ? Ice : Gold;
        c.line(u, y - dir * 8, u + (i < r.seals ? 8 : -8), y - dir * 23, ink);
        c.light(u + (i < r.seals ? 8 : -8), y - dir * 23, ink);
        c.micro(u, y + dir * 12, i == 0 ? "01" : i == 1 ? "02" : "03", ink, Align::Center);
        if (i == r.seals)
            for (int k = 0; k < 5; k++)
                c.v(u + 51 + k * 6, ceiling, Ground - ceiling, 0x301d2a);
    }
    int tape = 968 - cam;
    c.rect(tape - 28, 227, 56, 46, Black);
    for (int off : {-12, 12}) {
        c.ring(tape + off, 244, 10, 10, Gold);
        float angle = r.archivePart ? 0 : t * 5;
        c.line(tape + off, 244, tape + off + ir(9 * cos(angle)), 244 + ir(9 * sin(angle)), Gold);
    }
    if (!r.archivePart)
        c.glow(tape, 245, 43, Amber, 150);
    int x = ir(p.x) - cam, y = ir(p.y);
    // Reverse the sprite in place while preserving the underlying scene.
    auto flip = [&]() {
        if (!g.inverted)
            return;
        for (int j = 0; j < 24; j++)
            for (int u = std::max(0, x - 30); u <= std::min(W - 1, x + 30); u++)
                std::swap(c.row(y - 44 + j)[u], c.row(y + 3 - j)[u]);
    };
    flip();
    actor(c, x, y, p.face, abs(p.vx) > 1 ? sin(t * 14) : 0, 0, 0, t);
    flip();
}
} // namespace rail
