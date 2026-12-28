#include "game.hpp"
namespace rail {
Str Game::branchName(int area) const {
    if (area == 7)
        return tr(L"夜班候诊室", L"Night ward");
    if (area == 6)
        return tr(L"倒悬车厢", L"Inverted car");
    if (area == 5)
        return tr(L"绯林旧苗圃", L"Old Nursery");
    if (area == 4)
        return tr(L"白潮冰原", L"Whitewater Icefield");
    if (area == 1)
        return tr(L"乌铜矿井", L"Umber Mine");
    if (area == 2)
        return tr(L"沉城泵房", L"Floodworks");
    return tr(L"无名站", L"Nameless");
}
Str Game::branchGoal() const {
    if (branch == 7)
        return roundsGoal();
    if (branch == 6)
        return mirrorGoal();
    if (branch == 5)
        return seedGoal();
    if (branch == 4)
        return lakeGoal();
    auto &p = r.p;
    if (branch == 1) {
        if (!r.mineSwitch)
            return label(Up) + tr(L" 爬上梯子 · 接通高处的绞盘", L" climb ladder / power the winch above");
        if (r.wall < 3)
            return label(Strike) + tr(L" 击碎东侧木障 · 留意蒸汽", L" break the east barricade / avoid steam");
        if (!r.survivor)
            return tr(L"向右寻找失踪的灯工", L"Look for the keeper to the east");
        if (!(r.finds & 1))
            return tr(L"打开尽头工具箱取得绳索", L"Find the rope in the far tool chest");
        if (!(r.tools & 2))
            return label(Up) + tr(L" 攀上中段绳索，取呼吸器", L" climb the central rope for a respirator");
    } else if (branch == 2) {
        if (!r.pump)
            return p.x < 430 ? label(Down) + tr(L" 潜过闸门，寻找水底阀门",
                                                L" dive under the gate to the submerged valve")
                             : tr(L"向下潜 · 转动红色排水阀", L"Dive to turn the red drain valve");
        if (!(r.tools & 1))
            return tr(L"需要绳索 · 回矿井寻找或在工务车制作", L"Need rope from the mine or workshop");
        if (!(r.tools & 4))
            return label(Up) + tr(L" 攀绳越过东墙，取发电芯", L" climb over the east wall for the rotor");
    } else if (branch == 3 && !(r.finds & 4)) {
        if (p.x < 305)
            return label(Lamp) +
                   tr(L" 熄灯穿过黑影，点灯照出栈桥", L" go dark through shadows, light the bridge");
        if (p.x < 643)
            return tr(L"开灯让断桥显形，跳上桥面", L"Light the bridge and jump across");
        return tr(L"红眼前熄灯，取回站名牌", L"Go dark at the red eye. Find the nameplate");
    }
    return label(Map) + tr(L" 返回站台", L" return to platform");
}
void Game::enterBranch(int id) {
    inverted = false;
    nursery = {};
    rounds = {};
    lake = {};
    combat = {};
    branch = id;
    climb = swim = phase = 0;
    air = 1200;
    r.p = Body{68, Ground};
    if (id == 7) {
        rounds.walker = float(Rounds::posts[r.bells]);
        r.p.x = rounds.walker + 28;
    }
    r.inv = 65;
    r.dodge = r.attack = r.gun = 0;
    sound(Cue::Whisper);
    open(Page::Play);
    if (id == 7) {
        notify(label(Lamp) +
                   tr(L" 开灯引路，红光时熄灯躲避。", L" guide with light, go dark during red scans."),
               340);
        return;
    }
    notify(label(Map) + tr(L" 可随时返回站台 · 返车后保存", L" to retreat at any time. Board to save."), 336);
}
void Game::leaveBranch() {
    inverted = false;
    bool ward = branch == 7;
    bool upper = branch >= 4;
    branch = swim = climb = phase = 0;
    r.p = ward ? Body{301, Ground} : upper ? Body{824, float(height(824))} : Body{949, Ground};
    r.inv = 115;
    r.dodge = r.gun = r.attack = 0;
    sound(Cue::StepOn);
    open(Page::Play);
    if (ward && !r.relay) {
        notify(tr(L"继续向右寻找道岔", L"Continue east to the switch."));
        return;
    }
    notify(label(Map) + tr(L" 登车，或再次进入支线", L" board or enter the siding again."));
}
Spot Game::branchSpot() const {
    if (branch == 7)
        return roundsSpot();
    if (branch == 6)
        return mirrorSpot();
    if (branch == 5)
        return seedSpot();
    if (branch == 4)
        return lakeSpot();
    auto near = [&](int x, int y) { return abs(r.p.x - x) < 32 && abs(r.p.y - y) < 32; };
    if (near(60, Ground))
        return Spot::ExitTunnel;
    if (branch == 1) {
        if (!r.mineSwitch && near(265, 151))
            return Spot::Winch;
        if (!r.survivor && near(712, Ground))
            return Spot::Rescue;
        if (!(r.finds & 1) && near(925, Ground))
            return Spot::Locker;
        if (!(r.tools & 2) && near(522, 132))
            return Spot::Breaker;
    }
    if (branch == 2) {
        if (!r.pump && near(581, Ground))
            return Spot::Valve;
        if (r.pump && !(r.tools & 4) && near(913, Ground))
            return Spot::Locker;
    }
    if (branch == 3 && !(r.finds & 4) && near(918, Ground))
        return Spot::Locker;
    return Spot::None;
}
void Game::branchUse() {
    if (branch == 7) {
        roundsUse();
        return;
    }
    if (branch == 6) {
        mirrorUse();
        return;
    }
    if (branch == 5) {
        seedUse();
        return;
    }
    if (branch == 4) {
        lakeUse();
        return;
    }
    switch (branchSpot()) {
    case Spot::ExitTunnel:
        leaveBranch();
        return;
    case Spot::Winch:
        r.mineSwitch = 1;
        sound(Cue::Start);
        return;
    case Spot::Rescue:
        r.survivor = 1;
        r.food += 3;
        ++r.trust;
        storyBeat = 0;
        break;
    case Spot::Valve:
        r.pump = 1;
        swim = 0;
        air = 1200;
        r.p.vy = 0;
        sound(Cue::Brake);
        return;
    case Spot::Breaker:
        r.tools |= 2;
        storyBeat = 2;
        break;
    case Spot::Locker:
        if (branch == 1) {
            r.tools |= 1;
            r.finds |= 1;
            r.scrap += 4;
            storyBeat = 1;
        }
        if (branch == 2) {
            r.tools |= 4;
            r.scrap += 3;
            r.power = 100;
            storyBeat = 3;
        }
        if (branch == 3) {
            r.finds |= 4;
            r.trust += 2;
            r.fuel += 12;
            storyBeat = 4;
        }
        break;
    default:
        return;
    }
    sound(Cue::Bell);
    open(Page::Salvage);
}
Str Game::discovery() const {
    if (branch == 7)
        return tr(L"病历夹里压着两行相同的名字。第二行的笔迹突然歪斜：「我记得疼，却没有伤口。」药箱 "
                  L"+1。带回隔离车可分离重影，或加强今后的护理。",
                  L"Two identical signatures. The second trails off. ‘I remember the pain but I have no "
                  L"wound.’ +1 kit. Take this chart to isolation to separate an echo or improve care.");
    if (branch == 5)
        return tr(L"玻璃罐里的灯果种子还活着，水 "
                  L"+2。标签上写着：「姐姐，把果子种出来。沉城水下刻着我们的班次，我在中央枢纽东台等你。」",
                  L"Living lantern seeds. +2 water. 'Sis, grow the fruit. Our service number is under the "
                  L"floodwater. Meet me on the high east platform at Central.'");
    const Text notes[] = {
        {L"灯工爬回了避险室。他把最后三份干粮递给你。『下面的人还在等交班，灯却已经亮了十年。』",
         L"The keeper reaches the refuge and hands over three rations. 'They still wait for relief down there. "
         L"The lamp has burned for ten years.'"},
        {L"绞盘线轴与 4 零件。沿原路回到矿井中段，攀上新绳可取得呼吸器。",
         L"A winch spool and four parts. Double back to the new rope in the middle of the mine for a "
         L"respirator."},
        {L"长管呼吸器。水下耗氧减半。滤盒里有一缕还没散去的白昼。",
         L"Long-hose respirator. Doubles dive time. A thread of daylight is still caught in its filter."},
        {L"潮汐发电芯与 3 零件。动力车回充提升，电池已充满。外壳刻着程音的工号。",
         L"Tidal rotor and three parts. Power car output boosted. Battery full. Yin's number is scratched into "
         L"the housing."},
        {L"你拂去站牌背面的灰。『程音值守，禁止停车。』你的指纹也在上面。信任 +2，油 +12。",
         L"On the back of the sign, 'Yin on duty. No stopping.' Your fingerprints are there too. Trust +2, "
         L"fuel +12."},
        {L"守线人把防冻毡送给你。客车与卧铺供暖耗电减半，口粮 +4。吊舱底下刻着一行小字：妈妈，学校的灯亮了。",
         L"The keeper gives you thermal felt and four rations. Coach and sleeper heating now uses half power. "
         L"A child carved this under the gondola. Mum, the lights are on at school."}};
    return tr(notes[storyBeat]);
}
void Game::sideStep(Input in) {
    if (branch == 7) {
        roundsStep(in);
        return;
    }
    if (branch == 6) {
        mirrorStep(in);
        return;
    }
    if (branch == 5) {
        seedStep(in);
        return;
    }
    if (branch == 4) {
        lakeStep(in);
        return;
    }
    auto &p = r.p;
    phase = (phase + 1) % 420;
    float lastX = p.x, lastY = p.y;
    bool wet = branch == 2 && !r.pump && p.x >= 145;
    int dx = int(in.down(Right)) - int(in.down(Left));
    int dy = int(in.down(Down)) - int(in.down(Up));
    int ladder = 0, top = 0;
    if (branch == 1 && abs(p.x - 192) < 15) {
        ladder = 192;
        top = 151;
    }
    if (branch == 1 && (r.tools & 1) && abs(p.x - 485) < 15) {
        ladder = 485;
        top = 132;
    }
    if (branch == 2 && r.pump && (r.tools & 1) && abs(p.x - 683) < 15) {
        ladder = 683;
        top = 132;
    }
    if (ladder && dy && !dx && p.y >= top - 2)
        climb = 1;
    if (!ladder || dx || in.tap(Jump))
        climb = 0;
    if (climb) {
        p.x = float(ladder);
        p.y = clampf(p.y + dy * .96f, float(top), Ground);
        p.vy = p.vx = 0;
        r.coyote = 8;
        if (p.y == Ground)
            climb = 0;
    } else if (wet) {
        r.dodge = 0;
        p.x = clampf(p.x + dx * .96f, 36, 1012);
        p.vx = dx * 115.f;
        p.y = clampf(p.y + dy * 1.17f, 172, Ground);
        p.vy = dy * 40.f;
        if (dx)
            p.face = dx;
        if (r.inv)
            --r.inv;
        if (p.y > 193) {
            air -= ((r.tools & 2) ? 1 : 2);
            if (air <= 0) {
                injure(18);
                p = Body{110, Ground};
                air = 1200;
                notify(tr(L"缺氧 · 被冲回入口", L"Out of air. Washed back to the entrance."));
            }
        } else
            air = std::min(1200, air + 8);
    } else {
        walk(in);
        auto land = [&](int a, int b, int y) {
            if (p.x >= a && p.x <= b && lastY <= y && p.y >= y && p.vy >= 0 && !in.down(Down)) {
                p.y = float(y);
                p.vy = 0;
                r.coyote = 11;
            }
        };
        if (branch == 1) {
            land(160, 306, 151);
            land(458, 568, 132);
        }
        if (branch == 2)
            land(659, 778, 132);
        if (branch == 3 && r.lamp) {
            land(337, 430, 228);
            land(450, 526, 187);
            land(557, 645, 226);
        }
    }
    swim = wet;
    if (!wet)
        air = 1200;
    if (branch == 1) {
        if (!r.mineSwitch && p.x > 339)
            p.x = 339;
        if (r.wall < 3) {
            p.x = std::min(p.x, 568.f);
            if (p.x >= 520 && p.face > 0 && p.y > 220 && !r.attack && (in.down(Strike) || in.tap(Strike))) {
                r.wall += helper(Scout) ? 2 : 1;
                r.attack = 42;
                sound(Cue::Hit);
                if (r.wall >= 3) {
                    r.scrap++;
                    notify(tr(L"拆下木障 · 零件 +1", L"Barricade cleared. One part salvaged."));
                }
            }
        }
        if (phase > 308 && abs(p.x - 406) < 27 && p.y > 224)
            injure(12);
    }
    if (branch == 2) {
        if (!r.pump && p.x > 390 && p.x < 441 && p.y < 253) {
            if (lastX <= 390)
                p.x = 390;
            else if (lastX >= 441)
                p.x = 441;
            else
                p.y = 253;
        }
        if (p.x > 736 && p.x < 767 && p.y > 146) {
            if (lastY <= 146 && r.pump) {
                p.y = 132;
                p.vy = 0;
            } else
                p.x = lastX <= 736 ? 736.f : 767.f;
        }
    }
    if (branch == 3) {
        bool eye = (abs(p.x - 245) < 34 || abs(p.x - 746) < 34) && r.lamp;
        if (eye || (p.x > 390 && p.x < 618 && p.y >= Ground)) {
            p = Body{eye && lastX > 650 ? 665.f : 107.f, Ground};
            sound(Cue::Whisper);
            notify(eye ? tr(L"它看见了手电光", L"It saw the torch.")
                       : tr(L"桥面只能在光里承重", L"The bridge only holds in the light."));
        }
    }
}
} // namespace rail
