#include "art.hpp"
namespace rail {
void Game::leaveWard(int id) {
    if (!id || id == r.patient) {
        r.patient = r.companion = 0;
        r.careMetres = 0;
    }
    if (id == r.companion)
        r.companion = 0;
    if (!id || id == r.observing)
        r.observing = 0;
}
void Game::finishCare() {
    r.careReport = 0;
    if (!r.patient)
        return;
    int id = r.patient, pal = r.companion;
    r.careReport = -id;
    if (r.careMetres >= 6000 && online(Ward)) {
        auto &p = r.staff[id];
        int gain = 30 + (r.wardCard == 3 ? 15 : 0) + (online(Clinic) && adjacent(Clinic, Ward) ? 15 : 0);
        if (pal) {
            auto &q = r.staff[pal];
            gain += r.bonds[id][pal] >= 2 ? 25 : 15;
            q.fatigue = std::min(100, q.fatigue + 12);
            bond(id, pal, 2);
            p.trust = std::min(100, p.trust + 12);
        }
        p.health = std::min(100, p.health + gain);
        p.fatigue = std::max(0, p.fatigue - 25);
        r.careReport = id;
    }
    leaveWard(id);
    for (int i : {id, pal})
        if (i && !fit(i))
            r.staff[i].duty = Rest;
}
Str Game::wardTitle() const {
    if (page == Page::Admit)
        return tr(L"安排休养", L"Admit passenger");
    if (page == Page::Companion)
        return tr(L"选择陪护", L"Choose companion");
    return r.wardCard == 3 ? tr(L"隔离车   /   强化监护 +15", L"Isolation   /   Monitor +15")
                           : tr(L"隔离车   /   夜班记录", L"Isolation   /   Night chart");
}
Str Game::wardBody() const {
    if (page == Page::Admit)
        return tr(L"休养一程，暂停岗位。通电行驶 6 公里并通电抵站，生命 +30，疲劳 −25。",
                  L"One leg off duty. Power for 6 km and at arrival for +30 HP and -25 fatigue.");
    if (page == Page::Companion)
        return tr(L"陪护暂停岗位，额外疲劳 +12。双方关系 +2，伤员多恢复 15 生命，好友多恢复 25。",
                  L"Off duty, +12 fatigue. Both gain 2 bond. Heal 15 more, or 25 for friends.");
    Str supply = Str(online(Ward) ? tr(L"供电 ", L"Power ") : tr(L"停机 ", L"Offline ")) +
                 to_wstring(ir(r.power)) + tr(L"%   入住 +0.65 电/秒   ", L"%   Occupied +0.65/s   ");
    if (r.wardCard == 1)
        return supply + tr(L"病历可为留观重影归还记忆，或升级监护仪，今后每次护理多恢复 15 生命。只能用一次。",
                           L"One chart. Return a separated echo's memory or upgrade care by 15 HP.");
    if (r.observing)
        return supply + person(r.observing) +
               tr(L" 和重影分室留观。断电后重影会领餐，黑暗中会破坏车体。",
                  L" and echo separated. Power loss restores the extra meal and risk of damage in darkness.");
    if (r.patient)
        return supply + person(r.patient) + tr(L" 休养    陪护 ", L" resting    Companion ") +
               (r.companion ? person(r.companion) : Str(tr(L"无", L"None"))) +
               tr(L"   有效里程 ", L"   Powered ") + to_wstring(std::min(6, int(r.careMetres / 1000))) +
               L"/6 km" + (online(Ward) ? L"" : tr(L"   已停电", L"   Offline"));
    if (r.careReport)
        return supply + person(abs(r.careReport)) +
               (r.careReport > 0
                    ? tr(L" 已完成休养。", L" finished treatment.")
                    : tr(L" 护理中断，检查供电和里程。", L" missed treatment. Check distance and power."));
    return supply + tr(L"休养和陪护各一席。留观重号乘客占用两席。",
                       L"Room for a patient and a companion or a duplicate pair.");
}
std::vector<Str> Game::wardRows() const {
    std::vector<Str> a;
    if (page == Page::WardDesk) {
        if (r.observing) {
            a.push_back(tr(L"复查重号票", L"Review duplicate"));
            a.push_back(tr(L"解除留观   /   回到客车", L"Release both to coach"));
        } else if (r.patient) {
            a.push_back(tr(L"安排或更换陪护", L"Assign companion"));
            a.push_back(tr(L"结束休养   /   恢复岗位", L"Discharge and resume duties"));
        } else {
            a.push_back(tr(L"安排乘客休养", L"Admit passenger"));
            if (r.caseState == 1)
                a.push_back(tr(L"复查重号票", L"Review duplicate"));
        }
        if (r.wardCard == 1) {
            if (r.observing)
                a.push_back(tr(L"归还记忆   /   保住真乘客", L"Return memory   /   Keep the real passenger"));
            a.push_back(tr(L"升级监护仪   /   消耗病历", L"Upgrade monitor   /   Use chart"));
        }
    } else {
        for (int i = 1; i <= CrewLimit; i++)
            if (aboard(i)) {
                auto &p = r.staff[i];
                a.push_back(person(i) + tr(L"   生命 ", L"   HP ") + to_wstring(p.health) +
                            tr(L"   疲劳 ", L"   Fatigue ") + to_wstring(p.fatigue) +
                            (page == Page::Companion
                                 ? tr(L"   关系 ", L"   Bond ") + to_wstring(r.bonds[r.patient][i])
                                 : L""));
            }
        if (page == Page::Companion)
            a.push_back(tr(L"取消陪护", L"No companion"));
    }
    a.push_back(tr(L"返回", L"Back"));
    return a;
}
void Game::wardAction() {
    if (choice == int(wardRows().size()) - 1) {
        open(page == Page::WardDesk ? Page::CarControl : Page::WardDesk);
        return;
    }
    if (!safeToSave() || r.split) {
        notify(tr(L"停稳并重联后安排", L"Stop and rejoin first."));
        return;
    }
    if (page == Page::WardDesk) {
        if (r.wardCard == 1 && choice >= int(wardRows().size()) - 2 - int(r.observing != 0)) {
            if (!online(Ward)) {
                notify(tr(L"先恢复隔离车供电", L"Restore isolation power."));
                return;
            }
            if (choice == int(wardRows().size()) - 2) {
                r.wardCard = 3;
                open(Page::WardDesk);
                notify(tr(L"监护仪已升级，护理 +15", L"Monitor upgraded. +15 care."));
            } else {
                int id = r.observing;
                r.returnedVoice = id;
                r.wardCard = 2;
                r.observing = 0;
                r.caseState = 2;
                r.staff[id].trust = 100;
                r.staff[id].fatigue = 0;
                r.trust += 3;
                medal(1);
                open(Page::WardDesk);
                notify(id == 1 ? tr(L"「林葵，今晚换我值班。你睡吧。」玻璃那边只剩一件白衣。",
                                    L"‘Lin, sleep. I will take tonight.’ A white coat falls.")
                               : tr(L"「孟秋，螺栓拧紧了。这次我先松手。」回声停了。",
                                    L"‘Meng, the bolt is tight. This time I let go first.’ Silence."),
                       560);
            }
            saveRequest = true;
            sound(Cue::Chime);
            return;
        }
        if ((r.observing && !choice) || (!r.observing && !r.patient && choice)) {
            open(Page::Inquiry, 3);
            return;
        }
        if (choice) {
            leaveWard(0);
            open(Page::WardDesk);
            return;
        }
        if (!r.crew) {
            notify(tr(L"车内没有乘客", L"No passengers."));
            return;
        }
        open(r.patient ? Page::Companion : Page::Admit);
        return;
    }
    int id = member(choice);
    if (id && (id == r.patient || onProject(id) || id == r.intruder || r.staff[id].health <= 0 ||
               (page == Page::Companion && id != r.companion && (!fit(id) || r.staff[id].duty == Rest)))) {
        notify(tr(L"此人无法承担该安排", L"Unavailable for this assignment."));
        return;
    }
    if (page == Page::Admit) {
        if (!online(Ward)) {
            notify(tr(L"先恢复供电", L"Restore power first."));
            return;
        }
        r.patient = id;
        r.careMetres = 0;
        r.careReport = 0;
    } else
        r.companion = id;
    open(Page::WardDesk);
    sound(Cue::Bell);
}
void wardCar(Canvas &c, const Game &g, int x, float t) {
    auto &r = g.r;
    bool on = g.online(Ward);
    for (int j = 0; j < 2; j++) {
        int u = x + 14 + 119 * j;
        c.rect(u, 183, 96, 88, 0x111c2a);
        c.grad(u + 4, 188, 88, 66, 0x244252, 0x111c26);
        c.box(u + 4, 188, 88, 67, on ? Teal : Dim);
        for (int k = 0; k < 6; k++)
            c.v(u + 12 + k * 14, 190, 52, 0x37505a);
        c.rect(u + 9, 244, 78, 14, 0x675258);
        c.rect(u + 12, 245, 71, 5, Bone);
        c.rect(u + 17, 238, 24, 6, 0xb9cdca);
        c.micro(u + 38, 197, j ? "B" : "A", on ? Ice : Dim);
        if (on) {
            c.h(u + 5, 189, 86, Ice);
            c.glow(u + 49, 201, 54, Ice, 89);
            for (int i = 0; i < 70; i++) {
                int beat = (i + 120 - int(t * 40) % 60) % 60;
                int amp = beat < 4 ? beat * 3 : beat < 7 ? 12 - (beat - 4) * 6 : 0;
                c.dot(u + 12 + i, 225 - amp, (r.observing && j + 1 == r.echo) ? Blood : Ice);
            }
        }
        if (j && r.observing && (!r.split || g.behind(Ward) == bool(r.rear)))
            actor(c, u + 49, Ground, -1, 0, r.observing, 0, t);
    }
    c.rect(x + 113, 174, 16, 100, Black);
    c.light(x + 121, 201, on ? Ice : Blood);
}
} // namespace rail
