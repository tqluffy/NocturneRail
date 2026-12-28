#include "display.hpp"
#include "art.hpp"
#include "audio.hpp"
#include <windowsx.h>
#include <xinput.h>
#include <shlobj.h>
#include <chrono>
#include <memory>
#ifdef RAIL_REPLAY
#include "replay.hpp"
#endif
using namespace rail;
namespace {
Display screen;
Canvas frame;
Game game;
Audio audio;
Store store;
Input in;
int mx = -1, my = -1;
bool mouse = false, active = true, fullscreen = false;
RECT last{};
void windowMode(HWND w) {
    if (fullscreen == bool(game.cfg.full))
        return;
    fullscreen = !fullscreen;
    RECT box = last;
    if (fullscreen) {
        GetWindowRect(w, &last);
        MONITORINFO mi{sizeof(mi)};
        GetMonitorInfo(MonitorFromWindow(w, MONITOR_DEFAULTTONEAREST), &mi);
        box = mi.rcMonitor;
    }
    SetWindowLong(w, GWL_STYLE, WS_VISIBLE | (fullscreen ? WS_POPUP : WS_OVERLAPPEDWINDOW));
    SetWindowPos(w, HWND_TOP, box.left, box.top, box.right - box.left, box.bottom - box.top, SWP_FRAMECHANGED);
}
void clipboard(HWND w) {
    game.copy = false;
    auto text = game.rows()[game.choice];
    size_t n = (text.size() + 1) * sizeof(wchar_t);
    if (!OpenClipboard(w))
        return;
    HGLOBAL mem = GlobalAlloc(GMEM_MOVEABLE, n);
    if (void *dest = GlobalLock(mem)) {
        memcpy(dest, text.c_str(), n);
        GlobalUnlock(mem);
        EmptyClipboard();
        if (SetClipboardData(CF_UNICODETEXT, mem)) {
            mem = nullptr;
            game.notify(game.tr(L"已复制", L"Copied."));
        }
    }
    if (mem)
        GlobalFree(mem);
    CloseClipboard();
}
unsigned controller() {
    static DWORD retry = 0;
    XINPUT_STATE s{};
    if (int(GetTickCount() - retry) < 0 && retry)
        return 0;
    if (XInputGetState(0, &s) != ERROR_SUCCESS) {
        retry = GetTickCount() + 1500;
        return 0;
    }
    auto &p = s.Gamepad;
    unsigned v = 0;
    constexpr unsigned map[] = {Up,  Down, Left, Right, Back, Map, Lamp,   Heal,
                                Log, Shot, 0,    0,     Jump, Use, Strike, Dash};
    for (int j = 0; j < 16; j++)
        if (p.wButtons & (1 << j))
            v |= map[j];
    if (p.bLeftTrigger > 90)
        v |= Guard;
    if (p.bRightTrigger > 90)
        v |= Flare;
    if (p.sThumbRX > 21000)
        v |= Cycle;
    if (p.sThumbRX < -21000)
        v |= Reload;
    if (p.sThumbLX > 16000)
        v |= Right;
    if (p.sThumbLX < -16000)
        v |= Left;
    if (p.sThumbLY > 16000)
        v |= Up;
    if (p.sThumbLY < -16000)
        v |= Down;
    return v;
}
static LRESULT CALLBACK proc(HWND w, UINT msg, WPARAM k, LPARAM l) {
    switch (msg) {
    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;
    case WM_SIZE:
        if (screen.window)
            screen.resize();
        return 0;
    case WM_ERASEBKGND:
        return 1;
    case WM_SETCURSOR:
        if (LOWORD(l) == HTCLIENT) {
            SetCursor(nullptr);
            return TRUE;
        }
        break;
    case WM_ACTIVATEAPP:
        active = k != 0;
        if (!active) {
            in = {};
            if (game.page == Page::Play)
                game.open(Page::Pause);
        }
        return 0;
    case WM_DPICHANGED: {
        RECT *r = reinterpret_cast<RECT *>(l);
        SetWindowPos(w, nullptr, r->left, r->top, r->right - r->left, r->bottom - r->top,
                     SWP_NOZORDER | SWP_NOACTIVATE);
        return 0;
    }
    case WM_KEYDOWN:
        if (!(l & (1L << 30))) {
            if (game.waiting) {
                game.bind(int(k));
                in = {};
                return 0;
            }
            if (k == VK_F2 && game.page == Page::Play) {
                game.clean = !game.clean;
                return 0;
            }
            if (k == VK_F11) {
                game.cfg.full ^= 1;
                game.dirty = true;
            }
            in.press |= game.key(int(k));
            in.held |= game.key(int(k));
            game.pad = mouse = false;
        }
        return 0;
    case WM_KEYUP: {
        unsigned released = game.key(int(k));
        for (int i = 0; i < Actions; i++)
            for (int j = 0; j < 2; j++)
                if (game.cfg.keys[i][j] == int(k))
                    released |= 1u << i;
        in.held &= ~released;
        return 0;
    }
    case WM_MOUSEMOVE:
    case WM_LBUTTONDOWN:
    case WM_RBUTTONDOWN: {
        auto &a = screen.area;
        if (a.right <= a.left || a.bottom <= a.top)
            return 0;
        int x = (GET_X_LPARAM(l) - a.left) * W / (a.right - a.left),
            y = (GET_Y_LPARAM(l) - a.top) * H / (a.bottom - a.top);
        if (x == mx && y == my && msg == WM_MOUSEMOVE)
            return 0;
        mx = x;
        my = y;
        mouse = true;
        game.pad = false;
        if (game.page != Page::Play) {
            auto b = layout(game);
            if (mx >= b.x && mx < b.x + b.w && my >= b.y && my < b.y + b.n * b.spacing) {
                in.hover = (my - b.y) / b.spacing;
                if (msg == WM_LBUTTONDOWN)
                    in.press |= Use;
            }
            if (msg == WM_RBUTTONDOWN)
                in.press |= Back;
        } else if (msg != WM_MOUSEMOVE) {
            unsigned code = msg == WM_LBUTTONDOWN ? Strike : Shot;
            in.press |= code;
            in.held |= code;
            SetCapture(w);
        }
        return 0;
    }
    case WM_LBUTTONUP:
    case WM_RBUTTONUP:
        in.held &= ~(msg == WM_LBUTTONUP ? Strike : Shot);
        ReleaseCapture();
        return 0;
    }
    return DefWindowProc(w, msg, k, l);
}
} // namespace
int WINAPI wWinMain(HINSTANCE inst, HINSTANCE, PWSTR args, int show) {
    SetProcessDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    WNDCLASS wc{};
    wc.lpfnWndProc = proc;
    wc.hInstance = inst;
    wc.lpszClassName = L"NocturneRail";
    wc.hIcon = LoadIcon(inst, MAKEINTRESOURCE(1));
    RegisterClass(&wc);
    RECT rc{0, 0, 1280, 720}, area{};
    SystemParametersInfo(SPI_GETWORKAREA, 0, &area, 0);
    if (area.bottom - area.top < 780 || area.right - area.left < 1300) {
        rc.right = 960;
        rc.bottom = 540;
    }
    AdjustWindowRect(&rc, WS_OVERLAPPEDWINDOW, FALSE);
    HWND w =
        CreateWindow(wc.lpszClassName, L"无灯线   /   Nocturne Rail", WS_OVERLAPPEDWINDOW, CW_USEDEFAULT,
                     CW_USEDEFAULT, rc.right - rc.left, rc.bottom - rc.top, nullptr, nullptr, inst, nullptr);
    if (!w)
        return 1;
    screen.init(w);
    screen.resize();
#ifdef RAIL_REPLAY
    (void)args;
    (void)show;
    return replay(screen, frame);
#else
    wchar_t path[32768]{};
    GetModuleFileName(nullptr, path, 32768);
    auto dir = std::filesystem::path(path).parent_path() / L"saves";
    if (!wcsstr(args, L"--portable") &&
        SUCCEEDED(SHGetFolderPath(nullptr, CSIDL_LOCAL_APPDATA, nullptr, SHGFP_TYPE_CURRENT, path)))
        dir = std::filesystem::path(path) / L"NocturneRail";
    store.init(game, dir);
    if (!audio.init())
        game.notify(game.tr(L"音频设备不可用", L"Audio device unavailable."));
    ShowWindow(w, show);
    windowMode(w);
    using Clock = std::chrono::steady_clock;
    auto before = Clock::now(), lastRender = before;
    double acc = 0;
    float t = 0;
    MSG m{};
    unsigned prior = 0;
    timeBeginPeriod(1);
    while (!game.quit) {
        while (PeekMessage(&m, nullptr, 0, 0, PM_REMOVE)) {
            if (m.message == WM_QUIT) {
                game.quit = true;
                break;
            }
            TranslateMessage(&m);
            DispatchMessage(&m);
        }
        if (game.quit)
            break;
        if (!active || IsIconic(w)) {
            MsgWaitForMultipleObjectsEx(0, nullptr, 100, QS_ALLINPUT, MWMO_INPUTAVAILABLE);
            before = Clock::now();
            continue;
        }
        auto now = Clock::now();
        acc += std::min(.1, std::chrono::duration<double>(now - before).count());
        before = now;
        while (acc >= Step) {
            unsigned p = controller();
            if (p & ~prior) {
                game.pad = true;
                mouse = false;
            }
            if (game.waiting) {
                if ((p & ~prior) & Back || in.press & Back)
                    game.bind(VK_ESCAPE);
            } else
                game.tick({in.held | p, in.press | (p & ~prior), in.hover, mouse ? mx : -1, mouse ? my : -1});
            prior = p;
            in.press = 0;
            in.hover = -1;
            if (game.copy)
                clipboard(w);
            store.update(game);
            windowMode(w);
            audio.play(game.cue, game.pan);
            game.cue = Cue::None;
            acc -= Step;
            t += Step;
        }
        audio.pump(game, true);
        double until = 1. / game.cfg.fps - std::chrono::duration<double>(now - lastRender).count();
        if (until <= .00045) {
            lastRender = now;
            render(frame, game, t);
            if (mouse && game.page == Page::Play && game.r.outside && !game.branch && !game.clean) {
                frame.ring(mx, my, 6, 6, Gold);
                frame.h(mx - 10, my, 6, Pearl);
                frame.h(mx + 5, my, 6, Pearl);
                frame.v(mx, my - 10, 6, Pearl);
                frame.v(mx, my + 5, 6, Pearl);
                frame.dot(mx, my, Amber);
            } else if (mouse && !(game.clean && game.page == Page::Play)) {
                frame.poly({{mx, my}, {mx + 5, my + 14}, {mx + 7, my + 7}, {mx + 14, my + 5}}, Black);
                frame.line(mx, my, mx + 5, my + 13, Gold);
                frame.line(mx, my, mx + 13, my + 5, Pearl);
                frame.rect(mx + 4, my + 4, 3, 3, Amber);
            }
            screen.present(frame, game.cfg.sync != 0);
        } else
            MsgWaitForMultipleObjectsEx(0, nullptr, std::max(1ul, DWORD(std::min(until, .007) * 1000)),
                                        QS_ALLINPUT, MWMO_INPUTAVAILABLE);
    }
    timeEndPeriod(1);
    return 0;
#endif
}
