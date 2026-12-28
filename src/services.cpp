#include "lighting.hpp"
namespace rail {
int Game::channel() const {
    return 10 + int(mix(r.seed + 7351) % 89);
}
bool Game::receiver() const {
    return online(Radio) || working(5);
}
void Game::cool() {
    if (r.autoFlush && r.water && r.heat >= 59 && r.fire < 0) {
        --r.water;
        r.heat = std::max(0.f, r.heat - 48);
        ++r.coolant;
        sound(Cue::Hiss);
        notify(tr(L"冷却水喷淋   ·   剩余 ", L"Coolant flush   /   Remaining ") + to_wstring(r.water));
    }
}
void Game::replenish() {
    if (working(Guide))
        r.water = std::min(9, r.water + 1);
    if (online(Still)) {
        int yield = adjacent(Still, Engine) ? 3 : 2;
        r.water = std::min(9, r.water + yield);
    }
    if (r.forecast == 2)
        r.forecast = 0;
}
Str Game::serviceTitle() const {
    if (page == Page::Reservoir)
        return tr(L"水箱与冷却", L"Water and cooling");
    if (page == Page::Message)
        return tr(L"沙海来电", L"Signal in the sand");
    if (page == Page::Caravan)
        return tr(L"失联的车队", L"Missing convoy");
    return tr(L"调度电台", L"Dispatch radio");
}
Str Game::serviceBody() const {
    if (page == Page::Reservoir) {
        return tr(L"水量 ", L"Water ") + to_wstring(r.water) + L"/9    " + tr(L"电池 ", L"Cell ") +
               to_wstring(ir(r.power)) +
               (online(Still)
                    ? tr(L"%    净水车运转中，每站补充清水。", L"%    Distillery live. Refills at stops.")
                    : tr(L"%    净水车未运转。59 °C 时自动喷淋消耗一份水，降温 48 °C。",
                         L"%    Distillery offline. Auto flush spends one water at 59 °C and cools by 48 °C."));
    }
    if (page == Page::Message) {
        return tr(L"「这里是第九观览舱。广播里一直在报我的名字。别相信它。把摩天轮停下来，去右边售票亭找我。」",
                  L"“Gondola nine calling. The announcer keeps reading my name. Don't trust it. Stop the wheel "
                  L"and meet me by the ticket office on the right.”");
    }
    if (page == Page::Caravan)
        return tr(L"隔着沙墙传来敲击声。六个幸存者徒步找到了车站。他们需要饮水才能走到避险所。",
                  L"Knocks through the sand. Six people reached the platform on foot. They need drinking water "
                  L"to walk to the shelter.");
    Str s = tr(L"求救频段   ", L"Distress channel   ");
    int n = channel();
    s += (r.clues & 1 || receiver() || r.linked) ? to_wstring(n / 10) : L"?";
    s += r.clues & 2 || r.linked ? to_wstring(n % 10) : L"?";
    if (r.linked)
        s += tr(L"    已确认信号。", L"    Call authenticated.");
    else
        s += tr(L"    盐海水泵与高台有频号。左右调节。",
                L"    Check the salt pump and high deck. Left/right to tune.");
    if (r.forecast)
        s += tr(L"    进路保护已启用。", L"    Route protection armed.");
    return s;
}
std::vector<Str> Game::serviceRows() const {
    auto back = tr(L"返回", L"Back");
    if (page == Page::Message)
        return {tr(L"记下位置", L"Mark the cabin")};
    if (page == Page::Caravan)
        return {tr(L"分给他们 2 水   /   交换燃料和零件", L"Give 2 water for fuel and parts"),
                tr(L"留下 3 粮和路线图", L"Leave 3 rations and a map"), back};
    if (page == Page::Reservoir)
        return {Str(tr(L"自动喷淋    ", L"Auto flush    ")) +
                    (r.autoFlush ? tr(L"开", L"On") : tr(L"关", L"Off")),
                tr(L"手动冷却   /   1 水", L"Flush now   /   1 water"),
                tr(L"全员饮水   /   2 水，疲劳 -18", L"Water break   /   2 water, fatigue -18"),
                tr(L"紧急净化   /   净水车，8 电换 1 水", L"Distil now   /   Still, 8 charge per unit"), back};
    return {tr(L"十位    ", L"Tens    ") + to_wstring(r.dial / 10),
            tr(L"个位    ", L"Units    ") + to_wstring(r.dial % 10),
            r.linked ? tr(L"重听求救录音", L"Replay call") : tr(L"接收信号", L"Receive"),
            tr(L"进路保护   /   通讯车，6 电", L"Route protection   /   Radio car, 6 charge"), back};
}
void Game::serviceAction(int delta) {
    int i = choice;
    if (page == Page::Dispatch && i < 2) {
        int d = delta ? delta : 1;
        r.dial = !i ? ((r.dial / 10 + d + 10) % 10) * 10 + r.dial % 10
                    : r.dial / 10 * 10 + (r.dial % 10 + d + 10) % 10;
        sound(Cue::Sweep);
        return;
    }
    if (delta)
        return;
    auto fail = [&] { notify(tr(L"检查水量、电力或设施状态", L"Check water, power and facilities.")); };
    if (page == Page::Dispatch) {
        if (i == 2) {
            if (r.linked || r.dial == channel()) {
                r.linked = 1;
                open(Page::Message);
                medal(8);
                sound(Cue::Wire);
            } else {
                notify(abs(r.dial - channel()) <= 4
                           ? tr(L"有人在呼吸。再调近一点。", L"Breathing. Almost there.")
                           : tr(L"只有风声", L"Only wind."));
                sound(Cue::Whisper);
            }
        } else if (i == 3) {
            if (r.outside || !online(Radio) || r.power < 6 || r.forecast || (r.hazard && r.driving)) {
                fail();
                return;
            }
            r.power -= 6;
            r.forecast = r.driving ? 2 : 1;
            notify(tr(L"自动驾驶将按前方信号调速一次", L"Autopilot will handle the next hazard."));
        } else
            open(Page::Play);
        return;
    }
    if (page == Page::Reservoir) {
        if (!i)
            r.autoFlush ^= 1;
        if (i == 1) {
            if (!r.water || r.heat <= 0) {
                fail();
                return;
            }
            r.water--;
            r.heat = std::max(0.f, r.heat - 48);
            sound(Cue::Hiss);
        }
        if (i == 2) {
            if (r.water < 2 || !r.crew) {
                fail();
                return;
            }
            r.water -= 2;
            for (int id = 1; id <= CrewLimit; id++)
                if (aboard(id))
                    r.staff[id].fatigue = std::max(0, r.staff[id].fatigue - 18);
            notify(tr(L"乘客喝了水，疲劳减轻", L"Passengers have had a drink. Fatigue reduced."));
        }
        if (i == 3) {
            if (!online(Still) || r.water >= 9 || r.power < 8) {
                fail();
                return;
            }
            r.power -= 8;
            r.water++;
            sound(Cue::Item);
        }
        if (i == 4)
            open(Page::Play);
        return;
    }
    if (page == Page::Caravan && i < 2) {
        if ((i == 0 && r.water < 2) || (i == 1 && r.food < 3)) {
            notify(tr(L"物资不足，随时可以再来", L"Short on supplies. Return any time."));
            return;
        }
        if (!i) {
            r.water -= 2;
            r.fuel += 15;
            r.scrap += 4;
        } else
            r.food -= 3;
        r.rescued = 1;
        r.trust += 2;
        sound(Cue::Bell);
        notify(tr(L"六人进入避险所 · 信任 +2", L"Six reached shelter. Trust +2."), 320);
    }
    open(Page::Play);
}
void servicePanel(Canvas &c, const Game &g, float t) {
    using namespace ui;
    if (g.page == Page::Reservoir) {
        for (int i = 0; i < 9; i++) {
            int x = 57 + i * 24;
            c.oval(x, 145, 5, 6, i < g.r.water ? 0x65c6d5 : 0x334256);
            c.poly({{x - 4, 143}, {x, 134}, {x + 5, 143}}, i < g.r.water ? Ice : 0x334256);
            if (i < g.r.water)
                c.glow(x, 146, 16, Teal, 80);
        }
        return;
    }
    int level = std::max(0, 100 - abs(g.channel() - g.r.dial) * 4);
    int x = 405, y = 119;
    haze(c, 494, 94, 92, 70, 66, 209);
    c.micro(x, 55, "CH", mist);
    type(c, x + 25, 43, (Str(g.r.dial < 10 ? L"0" : L"") + to_wstring(g.r.dial)), warm, 25, Align::Left, 255,
         3);
    c.h(x, y, 180, 0x56747a);
    for (int j = 0; j < 180; j++) {
        int offset = ir(13 * sin(j * .16f + t * 7));
        int diff = ir((100 - level) * .145f * sin(j * 7.1f + t * 57));
        c.dot(x + j, 95 + offset, 0x898472);
        c.dot(x + j, 95 + offset + diff, Ice);
        if (j % 9 == 0)
            c.v(x + j, y - 4, 4, Dim);
    }
    node(c, x + 177 * g.r.dial / 99, y, true, t, level == 100 ? Ice : Gold);
}
void serviceCar(Canvas &c, int x, int car, const Game &g, float t) {
    bool active = g.online(car);
    if (car == Radio) {
        for (int j = 0; j < 3; j++) {
            int u = x + 21 + 72 * j;
            c.rect(u, 210, 64, 62, Black);
            c.box(u + 1, 211, 62, 60, 0x6f6158);
            c.rect(u + 5, 216, 54, 29, 0x112938);
            for (int k = 0; k < 50; k++)
                c.v(u + 7 + k, 230 + ir((active ? 6 : 0) * sin(t * 4 + k * .4f + j)), 2, active ? Ice : Dim);
            for (int k = 0; k < 4; k++) {
                c.ring(u + 11 + k * 13, 257, 4, 4, Dim);
                c.h(u + 9 + k * 13, 257, 4, Gold);
            }
            if (active)
                c.glow(u + 30, 227, 33, Teal, 94);
        }
        int u = x + 124;
        c.rect(u, 100, 4, 55, Black);
        for (int j = 0; j < 4; j++)
            c.h(u - 21 + j * 4, 107 + 8 * j, 46 - 8 * j, 0x998673);
        c.light(u + 2, 98, Blood, 128 + ir(sin(t * 4) * 92));
    } else {
        for (int j = 0; j < 4; j++) {
            int u = x + 21 + 54 * j;
            c.rect(u, 189, 43, 83, 0x111623);
            c.oval(u + 21, 190, 21, 8, 0x577183);
            c.grad(u + 4, 197, 35, 66, 0x213340, 0x163151);
            int fill = 6 + g.r.water * 6;
            c.grad(u + 5, 261 - fill, 33, fill, 0x57bdb9, 0x185575);
            c.h(u + 6, 261 - fill, 30, Ice);
            c.v(u + 8, 199, 56, 0xa5b3ac);
            for (int a = 0; a < 7; a++)
                c.h(u + 30, 202 + a * 8, 7, Dim);
            c.curve(u + 20, 184, u + 20, 167, u + 53, 171, Black, 255, 4);
            if (active)
                c.glow(u + 20, 239, 33, Teal, 95);
        }
    }
}
} // namespace rail
namespace rail {
void Game::convoyCall(int option) {
    if (option == 2) {
        if (!receiver() && !working(Guide)) {
            notify(tr(L"需要在岗向导、报务员或通电的通讯车", L"Needs a guide, operator or live radio car."));
            return;
        }
        option = r.rescued ? 1 : 0;
    }
    open(Page::Play);
    if (!option && r.rescued) {
        shadeX = std::max(44.f, r.p.x - 252);
        glare = claws = 0;
        if (abs(shadeX - r.p.x) < 100)
            shadeX = r.p.x + 207;
        notify(tr(L"门外没有人，地上却多了六道影子。用手电照住它们！",
                  L"An empty doorway. Six shadows. Hold your torch on them!"),
               396);
        sound(Cue::Whisper);
        return;
    }
    if (option && !r.rescued) {
        --r.trust;
        notify(tr(L"信号越来越弱，直到消失。信任 -1", L"The signal dwindles to silence. Trust -1."));
        return;
    }
    r.trust++;
    if (!r.rescued) {
        r.rescued = 1;
        r.fuel = std::max(0.f, r.fuel - 5);
        notify(tr(L"停车接应六人，安全送至下一处避险所。燃油 -5",
                  L"Six people reached the next shelter. Fuel -5."),
               380);
    } else
        notify(tr(L"门外的声音开始重复上一句。你没有开门。",
                  L"The voice repeats its last sentence. The door stays shut."),
               380);
}
void Game::stowaway() {
    float delta = r.p.x - shadeX;
    bool lit = r.lamp && abs(delta) < 143 && delta * r.p.face <= 12 && r.p.y >= 232;
    if (lit)
        ++glare;
    else
        glare = std::max(0, glare - 1);
    int car = carAt(shadeX);
    float v = lit ? 0.f : r.lights && online(car) ? .74f : 1.05f;
    if (abs(delta) > 24)
        shadeX += clampf(delta, -v, v);
    if (!lit && abs(delta) < 35) {
        if (++claws >= 112) {
            injure(12);
            claws = 0;
            r.power = std::max(0.f, r.power - 4);
        }
    } else
        claws = 0;
    if (glare >= 180) {
        shadeX = 0;
        r.trust++;
        r.scrap += 2;
        sound(Cue::Chime);
        notify(tr(L"六道影子收拢成一把生锈的钥匙。零件 +2", L"Six shadows fold into a rusty key. Parts +2."),
               312);
    }
}
} // namespace rail
