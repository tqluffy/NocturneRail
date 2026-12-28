#include "game.hpp"
#include <windows.h>
namespace rail {
static const Text names[] = {{L"向左", L"Left"},
                             {L"向右", L"Right"},
                             {L"加挡", L"Throttle up"},
                             {L"减挡 / 穿下", L"Brake / Drop"},
                             {L"跳跃", L"Jump"},
                             {L"交互", L"Interact"},
                             {L"近战", L"Strike"},
                             {L"闪避", L"Dash"},
                             {L"暂停", L"Pause"},
                             {L"日志", L"Log"},
                             {L"线路 / 返回", L"Route / Board"},
                             {L"治疗", L"Heal"},
                             {L"保存", L"Save"},
                             {L"手电", L"Torch"},
                             {L"射击", L"Shoot"},
                             {L"格挡", L"Guard"},
                             {L"诱光弹", L"Throw flare"},
                             {L"换枪", L"Switch gun"},
                             {L"装填", L"Reload"}};
static Str keyName(int k) {
    if (!k)
        return L"-";
    if ((k >= 'A' && k <= 'Z') || (k >= '0' && k <= '9'))
        return Str(1, wchar_t(k));
    if (k == VK_RETURN)
        return L"Enter";
    if (k == VK_ESCAPE)
        return L"Esc";
    if (k == VK_SPACE)
        return L"Space";
    if (k == VK_SHIFT)
        return L"Shift";
    if (k == VK_TAB)
        return L"Tab";
    if (k >= VK_F1 && k <= VK_F12)
        return L"F" + to_wstring(k - VK_F1 + 1);
    if (k >= VK_LEFT && k <= VK_DOWN) {
        const wchar_t *arrows[] = {L"Left", L"Up", L"Right", L"Down"};
        return arrows[k - VK_LEFT];
    }
    wchar_t buf[48]{};
    GetKeyNameTextW(MapVirtualKey(k, MAPVK_VK_TO_VSC) << 16, buf, 48);
    return buf[0] ? Str(buf) : L"VK" + to_wstring(k);
}
unsigned Game::key(int vk) const {
    if (!vk)
        return 0;
    if (page != Page::Play) {
        if (vk == VK_RETURN)
            return Use;
        if (vk == VK_ESCAPE)
            return Back;
        if (vk >= VK_LEFT && vk <= VK_DOWN) {
            constexpr unsigned map[] = {Left, Up, Right, Down};
            return map[vk - VK_LEFT];
        }
    }
    for (int i = 0; i < Actions; i++)
        for (int j = 0; j < 2; j++)
            if (cfg.keys[i][j] == vk)
                return 1u << i;
    return 0;
}
Str Game::label(unsigned k) const {
    static const wchar_t *padKeys[] = {L"<",  L">",     L"Up", L"Down",     L"A",      L"B", L"X",
                                       L"Y",  L"Start", L"LB", L"View",     L"R3",     L"-", L"L3",
                                       L"RB", L"LT",    L"RT", L"RS Right", L"RS Left"};
    for (int i = 0; i < Actions; i++)
        if (k == (1u << i))
            return pad ? padKeys[i] : keyName(cfg.keys[i][0]);
    return {};
}
void Game::bind(int vk) {
    if (vk == VK_ESCAPE) {
        waiting = false;
        return;
    }
    int id = bank * 8 + choice;
    if (vk == VK_DELETE && column == 1) {
        cfg.keys[id][1] = 0;
        waiting = false;
        dirty = true;
        return;
    }
    if (vk <= 0 || vk > 254 || vk == VK_MENU || vk == VK_F2 || vk == VK_F11 || vk == VK_LWIN || vk == VK_RWIN) {
        notify(tr(L"系统保留键", L"Reserved key"));
        return;
    }
    for (int i = 0; i < Actions; i++)
        for (int j = 0; j < 2; j++) {
            if (cfg.keys[i][j] == vk && (i != id || j != column)) {
                notify(Str(tr(L"按键已用于 ", L"Already bound to ")) + tr(names[i]));
                return;
            }
        }
    cfg.keys[id][column] = vk;
    dirty = true;
    waiting = false;
    tipFrames = 0;
}
Str Game::bindingName(int i, int j) const {
    return choice == i % 8 && column == j && waiting ? L"..." : keyName(cfg.keys[i][j]);
}
std::vector<Str> Game::bindings() const {
    std::vector<Str> out;
    for (int i = 8 * bank; i < std::min(Actions, 8 * bank + 8); i++) {
        Str s = tr(names[i]);
        for (int j = 0; j < 2; j++) {
            bool active = choice == i % 8 && column == j;
            s += active ? L"     [ " : L"      ";
            s += active && waiting ? L"..." : keyName(cfg.keys[i][j]);
            if (active)
                s += L" ]";
        }
        out.push_back(s);
    }
    out.push_back(tr(L"翻页   ", L"Page   ") + to_wstring(bank + 1) + L"/3");
    out.push_back(tr(L"恢复默认", L"Restore defaults"));
    out.push_back(tr(L"返回", L"Back"));
    return out;
}
} // namespace rail
