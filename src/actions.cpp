#include "game.hpp"
#include "story.hpp"
#include <bit>
namespace rail {
void Game::action(int delta) {
    if (wardPage()) {
        wardAction();
        return;
    }
    if (page >= Page::Garden) {
        gardenAction();
        return;
    }
    if (page >= Page::Career) {
        careerAction();
        return;
    }
    if (page >= Page::WinchDesk) {
        rescueAction();
        return;
    }
    if (page >= Page::Points) {
        hubAction(delta);
        return;
    }
    if (page >= Page::Dispatch) {
        serviceAction(delta);
        return;
    }
    if (page >= Page::Records) {
        eastAction();
        return;
    }
    if (page >= Page::Crane) {
        chapterAction();
        return;
    }
    if (page >= Page::Hold && page <= Page::Coupler) {
        transportAction();
        return;
    }
    if (page >= Page::Fleet && page <= Page::Depot) {
        fleetAction();
        return;
    }
    if (page == Page::Team || page == Page::TeamReport) {
        teamAction();
        return;
    }
    if (page == Page::Profile || page == Page::Testimony || page == Page::Relations || page == Page::Manifest) {
        cardAction();
        return;
    }
    int i = choice, d = delta ? delta : 1;
    auto lack = [&] { notify(tr(L"资源不足或已达上限", L"Insufficient supplies or already at capacity.")); };
    auto spend = [&](int n) {
        if (r.scrap < n) {
            lack();
            return false;
        }
        r.scrap -= n;
        sound(Cue::Item);
        return true;
    };
    switch (page) {
    case Page::Sidings:
        if (i < 3)
            enterBranch(i + 1);
        else
            open(Page::Play);
        break;
    case Page::Recorder:
        recorderAction();
        break;
    case Page::Family:
        familyAction();
        break;
    case Page::Salvage:
        open(Page::Play);
        break;
    case Page::Title:
        if (!i)
            launch();
        if (i == 1)
            open(Page::Slots, slot);
        if (i == 2)
            open(Page::Archive);
        if (i == 3) {
            previous = page;
            open(Page::Options);
        }
        if (i == 4)
            open(Page::About);
        if (i == 5)
            quit = true;
        break;
    case Page::Slots:
        if (i == 3) {
            open(Page::Title);
            break;
        }
        slot = i;
        if (files[slot] > 0)
            open(Page::Confirm);
        else
            open(Page::Setup);
        break;
    case Page::Confirm:
        if (!i)
            loadRequest = true;
        if (i == 1)
            open(Page::Setup);
        if (i == 2)
            open(Page::Slots, slot);
        break;
    case Page::Setup:
        if (i == 0)
            mode = (mode + 4 + d) % 4;
        if (i == 1)
            editSeed = (editSeed + 9998 + d) % 9999 + 1;
        if (i == 2 && !delta) {
            start();
            if (mode == Story)
                beginRoof();
        }
        if (i == 3 && !delta)
            open(Page::Slots, slot);
        break;
    case Page::Intro:
        open(Page::Play);
        saveRequest = true;
        break;
    case Page::Route:
        if (i == int(rows().size()) - 1)
            open(Page::Play);
        else
            embark(next(i));
        break;
    case Page::Arrival:
        if (r.projectReport && i == int(rows().size()) - 1) {
            open(Page::TeamReport);
            break;
        }
        r.projectReport = 0;
        r.arrival = 0;
        r.parcel = 0;
        if (!i)
            explore();
        else if (i == 1)
            open(Page::Play);
        else {
            r.cleared = 1;
            r.integrity -= 5;
            r.trust--;
            open(r.integrity <= 0 ? Page::Loss : Page::Route);
        }
        break;
    case Page::Power:
        if (!i)
            r.lights = !r.lights;
        if (i == 1)
            r.heater = !r.heater;
        if (i < 2 && r.power <= 0) {
            r.heater = r.lights = 0;
            lack();
        }
        if (i == 2 && spend(1))
            r.power = std::min(100.f, r.power + 45);
        if (i == 3)
            openFleet();
        if (i == 4)
            open(Page::Play);
        break;
    case Page::Shop:
        if (i < 5 && !online(Works)) {
            notify(tr(L"工务车停机 · 请检查供电和车况", L"Workshop offline. Check circuits and condition."));
            break;
        }
        if (i == 0) {
            if (r.integrity >= 100)
                lack();
            else if (spend(2))
                r.integrity = std::min(100.f, r.integrity + 30);
        }
        if (i == 1 && spend(2))
            r.kits++;
        if (i == 2 && spend(2))
            r.ammo += 5;
        if (i == 3) {
            if (r.weapon >= 2)
                lack();
            else if (spend(4))
                ++r.weapon;
        }
        if (i == 4) {
            if (r.armor >= 2)
                lack();
            else if (spend(3))
                ++r.armor;
        }
        if (i == 5)
            open(Page::Trade);
        if (i == 6)
            open(Page::Retrofit);
        if (i == 7) {
            if (r.tools & 1 || !online(Works))
                lack();
            else if (spend(3))
                r.tools |= 1;
        }
        if (i == 8)
            open(Page::Arsenal);
        if (i == 9)
            open(Page::Play);
        break;
    case Page::Retrofit:
        if (i == 5)
            open(Page::Shop, 6);
        else if (fitted(i))
            notify(tr(L"该模块已安装", L"Module already fitted."));
        else if (spend(i == 4 ? 6 : 4))
            r.gear |= 1 << i;
        break;
    case Page::Trade:
        if (i == 0 && spend(r.station == 3 ? 1 : 2))
            r.food += 4;
        if (i == 1 && spend(r.station == 2 ? 1 : 2))
            r.fuel += 12;
        if (i == 2) {
            if (r.food >= 4) {
                r.food -= 4;
                r.scrap += r.station == 4 ? 2 : 1;
            } else
                lack();
        }
        if (i == 3)
            open(Page::Shop, 5);
        break;
    case Page::Note:
        if (r.station == 5 && r.relic == 0)
            open(Page::Relic);
        else
            open(Page::Play);
        break;
    case Page::Relic:
        if (i < 3) {
            r.relic = i + 1;
            if (r.relic == 1)
                r.power = 0;
            if (r.relic == 3)
                --r.trust;
            sound(Cue::Whisper);
        } else
            r.relic = -1;
        open(Page::Play);
        break;
    case Page::Relay:
        if (i == 3) {
            open(Page::Play);
            break;
        }
        r.lamps ^= (i == 0 ? 3 : i == 1 ? 6 : 2);
        sound(Cue::Wire);
        if (r.lamps == 7) {
            open(Page::Play);
            medal(3);
            complete();
        }
        break;
    case Page::Bag:
        open(Page::Journal, 2);
        break;
    case Page::Medals:
        open(Page::Archive, EndingCount);
        break;
    case Page::Recruit:
        if (!i) {
            int who = recruitId();
            r.crew |= 1 << who;
            r.staff[who] = Passenger{};
            r.staff[who].x = float(r.split ? junctionX() + 60 : doorX());
            hist.rescued |= r.crew;
            dirty = true;
            r.trust++;
            if (r.station < 3 && !r.charter)
                r.job = 1;
            sound(Cue::Item);
        } else
            r.refused = 1;
        open(Page::Play);
        break;
    case Page::Evidence:
        open(Page::Inquiry);
        break;
    case Page::Inquiry:
        if (i == 5 + int(r.archivePart == 1) && carIndex(Ward) >= 0) {
            int id = r.crew & 2 ? 1 : 2;
            if (!online(Ward) || r.patient || r.split || !aboard(id) || onProject(id)) {
                notify(tr(L"需要空闲且通电的隔离车，乘客不能在合班。",
                          L"Need an empty powered car and a free passenger."));
                return;
            }
            r.observing = id;
            open(Page::Play);
            notify(tr(L"已暂停岗位。通电留观期间重影不再领餐。",
                      L"Duty suspended. Powered isolation stops double meals."),
                   390);
            return;
        }
        if (i == 5 && r.archivePart == 1) {
            r.voicePlayed = 1;
            sound(Cue::DoorAnswer, r.echo == 1 ? -.8f : .8f);
            return;
        }
        if (i == 3) {
            r.evidence = 1;
            open(Page::Evidence);
            break;
        }
        if (i == 4) {
            open(Page::Manifest);
            break;
        }
        if (i == 2) {
            open(Page::Play);
            break;
        }
        r.observing = 0;
        if (i + 1 == r.echo) {
            medal(1);
            if (r.voicePlayed) {
                auto &personSaved = r.staff[(r.crew & 2) ? 1 : 2];
                personSaved.trust = std::min(100, personSaved.trust + 15);
            }
            r.trust += 2;
            r.caseState = 2;
            r.power = std::min(100.f, r.power + 20);
            notify(tr(L"空衣落在座位上 · 已隔离重影，信任 +2", L"An empty coat. Echo isolated. Trust +2."),
                   410);
        } else {
            removePerson((r.crew & 2) ? 1 : 2, false);
            r.job = 0;
            r.trust--;
            r.caseState = 3;
            notify(tr(L"掌心烫伤了票纸 · 你赶走了活人，重影随之消失",
                      L"A warm hand scorched the paper. The passenger and their echo are gone."),
                   420);
        }
        open(Page::Play);
        break;
    case Page::Incident:
        if (r.event == 8) {
            convoyCall(i);
            break;
        }
        if (r.event == 6) {
            argument(i);
            break;
        }
        if (r.event == 2) {
            if (i == 0) {
                if (!spend(1))
                    break;
            } else {
                r.lights = 0;
                r.power = std::max(0.f, r.power - 18);
            }
        }
        if (r.event == 3) {
            if (i == 0) {
                if (r.food < 2) {
                    lack();
                    break;
                }
                r.food -= 2;
                r.trust++;
                r.kits++;
            } else
                r.trust--;
        }
        if (r.event == 4) {
            if (i == 0) {
                r.fuel = std::max(0.f, r.fuel - 6);
                r.scrap += 3;
            } else
                r.integrity -= 9;
        }
        if (r.event == 5) {
            if (i == 0) {
                r.power = std::max(0.f, r.power - 25);
                r.trust++;
            } else
                r.integrity -= 7;
        }
        open(Page::Play);
        break;
    case Page::Journal:
        if (delta) {
            tab = (tab + StationCount + d) % StationCount;
            break;
        }
        if (i == 0)
            tab = (tab + 1) % StationCount;
        if (i == 1)
            open(r.caseState == 1 ? Page::Inquiry : Page::Manifest);
        if (i == 2)
            open(Page::Bag);
        if (i == 3)
            openFleet();
        if (i == 4)
            open(Page::Records);
        if (i == 5)
            open(Page::Dispatch);
        if (i == 6)
            open(Page::Reservoir);
        if (i == 7)
            open(Page::Career);
        if (i == 8)
            open(Page::Play);
        break;
    case Page::Pause:
        if (!i)
            open(Page::Play);
        if (i == 1) {
            if (safeToSave()) {
                saveRequest = true;
                notify(tr(L"已保存行程", L"Journey saved."));
            } else
                notify(tr(L"只能在停车后于车内保存", L"Save on the train after stopping."));
        }
        if (i == 2) {
            previous = page;
            open(Page::Options);
        }
        if (i == 3) {
            open(Page::Title);
            tipFrames = 0;
        }
        break;
    case Page::Keys:
        if (delta)
            column ^= 1;
        else if (i < bindRows()) {
            waiting = true;
            notify(tr(L"按新键 · Esc 取消 · Delete 清除备用键",
                      L"Press key / Esc cancels / Delete clears alternate"));
        } else if (i == bindRows()) {
            bank = (bank + 1) % ((Actions + 7) / 8);
            choice = 0;
        } else if (i == bindRows() + 1) {
            Settings defaults;
            for (int a = 0; a < Actions; a++)
                for (int b = 0; b < 2; b++)
                    cfg.keys[a][b] = defaults.keys[a][b];
            dirty = true;
        } else
            open(Page::Options, 9);
        break;
    case Page::Options: {
        auto cycle = [&](int &v, int n) { v = (v + n + d) % n; };
        if (!i) {
            cfg.en ^= 1;
            tipFrames = 0;
        }
        if (i == 1)
            cycle(cfg.volume, 11);
        if (i == 2)
            cycle(cfg.ambient, 11);
        if (i == 3)
            cycle(cfg.effects, 11);
        if (i == 4)
            cfg.full ^= 1;
        if (i == 5)
            cfg.sync ^= 1;
        if (i == 6)
            cfg.fps = cfg.fps == 60    ? (d > 0 ? 120 : 144)
                      : cfg.fps == 120 ? (d > 0 ? 144 : 60)
                                       : (d > 0 ? 60 : 120);
        if (i == 7)
            cycle(cfg.snow, 3);
        if (i == 8)
            cycle(cfg.assist, 3);
        if (i == 9 && !delta) {
            bank = column = 0;
            open(Page::Keys);
        }
        if (i == 10)
            cycle(cfg.music, 11);
        if (i == 11 && !delta)
            open(previous);
        dirty = true;
        break;
    }
    case Page::About:
        if (i == 3)
            open(Page::Title);
        else
            copy = true;
        break;
    case Page::Loss:
        if (!i)
            loadRequest = true;
        else
            open(Page::Title);
        break;
    case Page::Terminal:
        if (r.gridLive && i == tideIndex()) {
            if (tidefall())
                finish(6);
            else
                notify(tr(L"需要站牌、双站日志、接回乘客和两人心愿，且整列归来",
                          L"Need sign, both logs, rescued rider, intact train and favours."),
                       440);
            break;
        }
        if (r.ticket && i == returnOption()) {
            if (beacon())
                finish(5);
            else
                notify(tr(L"需救下车队、完成沙霁和罗絮的心愿，并排除重影",
                          L"Rescue the convoy, fulfil both favours and clear all echoes."));
            break;
        }
        if (i == 4 && !trueSignal()) {
            notify(tr(L"需温鹭、苏芒完成心愿，找齐两站记录并排除重影",
                      L"Both favours, both records and no echoes required."));
            break;
        }
        if (i == 3 &&
            (std::popcount(unsigned(r.notes)) < 4 || r.caseState != 2 || crewCount() < 2 || r.trust < 2)) {
            notify(tr(L"需四份记录、正确隔离、至少两位乘客及 2 信任",
                      L"Need 4 records, correct isolation, two passengers and 2 trust."));
            break;
        }
        finish(i);
        break;
    case Page::Ending:
        if (i == 0 && (r.crew | r.left | r.dead | r.lost)) {
            open(Page::Survivors);
            break;
        }
        open(Page::Title);
        tipFrames = 0;
        break;
    case Page::Archive:
        if (i == EndingCount + 1)
            open(Page::Title);
        else if (i == EndingCount)
            open(Page::Medals);
        else if (hist.endings & (1 << i)) {
            review = i;
            open(Page::Review);
        } else
            notify(tr(L"未发现此结局", L"Ending not yet discovered."));
        break;
    case Page::Review:
        open(Page::Archive, review);
        break;
    default:
        break;
    }
}
} // namespace rail
