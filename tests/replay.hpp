#pragma once
#include <fstream>
#include <chrono>
#include <map>
#include <psapi.h>
#include <set>
#include <cstdio>
using namespace rail;
inline void capture(const Str &name, const Canvas &c) {
    std::ofstream out(std::filesystem::path(name + L".bmp"), std::ios::binary);
    BITMAPFILEHEADER f{};
    f.bfType = 0x4d42;
    f.bfOffBits = sizeof(f) + sizeof(BITMAPINFOHEADER);
    f.bfSize = f.bfOffBits + W * H * 4;
    BITMAPINFOHEADER b{};
    b.biSize = sizeof(b);
    b.biWidth = W;
    b.biHeight = -H;
    b.biPlanes = 1;
    b.biBitCount = 32;
    out.write(reinterpret_cast<char *>(&f), sizeof(f));
    out.write(reinterpret_cast<char *>(&b), sizeof(b));
    out.write(reinterpret_cast<const char *>(c.pix.data()), W * H * 4);
}
inline int replay(Display &display, Canvas &c) {
    std::ifstream tape("journey.txt");
    if (!tape)
        return 3;
    std::ofstream report(GetEnvironmentVariable(L"RAIL_VIDEO", nullptr, 0) ? "video-perf.txt" : "perf.txt");
    bool video = GetEnvironmentVariable(L"RAIL_VIDEO", nullptr, 0) != 0;
    std::ofstream film;
    if (video)
        film.open("demo.bgra", std::ios::binary);
    Game test;
    Input keys;
    std::set<Str> seen;
    int ticks = 0;
    std::vector<double> times;
    auto shot = [&](Str name) {
        if (!seen.insert(name).second)
            return;
        for (int en : {0, 1}) {
            test.cfg.en = en;
            int savedTip = test.tipFrames;
            if (en)
                test.tipFrames = 0;
            render(c, test, ticks * Step);
            capture(name + (en ? L"-en" : L""), c);
            test.tipFrames = savedTip;
        }
        test.cfg.en = 0;
    };
    shot(L"title");
    test.open(Page::Options);
    shot(L"options");
    test.open(Page::Keys);
    shot(L"keys");
    test.open(Page::About);
    shot(L"about");
    test.open(Page::Archive);
    shot(L"archive");
    test.open(Page::Medals);
    shot(L"medals");
    test.open(Page::Title);
    auto prev = test.page;
    Audio mix;
    std::ofstream music;
    if (video) {
        mix.loadMusic();
        music.open("demo.pcm", std::ios::binary);
    }
    auto videoFrame = [&](int n) {
        if (video)
            for (int j = 0; j < n; j++) {
                film.write(reinterpret_cast<const char *>(c.pix.data()), W * H * 4);
                short data[3200];
                mix.synth(data, test, true, 1600);
                music.write(reinterpret_cast<char *>(data), sizeof(data));
            }
    };
    render(c, test, 0);
    videoFrame(42);
    while (tape >> keys.held >> keys.press) {
        test.tick(keys);
        ticks++;
        if (video) {
            mix.play(test.cue, test.pan);
            test.cue = Cue::None;
        }
        if (prev != test.page) {
            if (test.page == Page::Fleet && test.r.count == 5)
                shot(L"fleet");
            if (test.page == Page::Profile)
                shot(L"profile");
            if (test.page == Page::Depot)
                shot(L"depot");
            if (test.page == Page::Testimony)
                shot(L"talk");
            shot(L"menu" + to_wstring(int(test.page)));
            if (test.page != Page::Play) {
                render(c, test, ticks * Step);
                videoFrame(32);
            }
            prev = test.page;
        }
        if (test.page == Page::Play) {
            if (!test.r.outside && !test.r.driving && test.r.station == 0) {
                Game preview = test;
                preview.open(Page::Bag);
                render(c, preview, ticks * Step);
                capture(L"bag", c);
                preview.open(Page::Pause);
                render(c, preview, ticks * Step);
                capture(L"pause", c);
            }
            auto &r = test.r;
            if (r.fire >= 0)
                shot(L"fire");
            if (!r.outside && r.count > 4 && abs(r.p.x - test.carX(Clinic) - 125) < 8)
                shot(L"clinic");
            if (test.branch == 1) {
                if (test.climb && r.p.y < 205)
                    shot(L"mine");
                if (r.p.x > 535)
                    shot(L"rescue");
                if (r.tools & 1 && r.p.x < 540)
                    shot(L"spool");
            }
            if (test.branch == 2) {
                if (!r.pump && r.p.x >= 399)
                    shot(L"dive");
                if (r.pump && r.p.x > 696)
                    shot(L"pump");
            }
            if (test.branch == 3 && r.p.x > 468)
                shot(L"blank");
            if (test.danger())
                shot(L"hazard");
            if (!test.r.outside)
                shot(test.r.driving ? L"drive" : L"cab");
            if (!test.branch && test.r.outside && test.r.p.x > 390)
                shot(L"field" + to_wstring(test.r.station));
            if (test.activeBoss() && test.r.p.x > 560)
                shot(L"inspector");
            if (test.r.driving && test.r.speed > 63 && test.r.p.x < 820)
                shot(L"passenger");
        }
        if (ticks % (video ? 6 : 24))
            continue;
        auto t = std::chrono::steady_clock::now();
        render(c, test, ticks * Step);
        display.present(c, false);
        times.push_back(
            std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t).count());
        videoFrame(1);
        MSG m;
        while (PeekMessage(&m, nullptr, 0, 0, PM_REMOVE)) {
            TranslateMessage(&m);
            DispatchMessage(&m);
        }
    }
    PROCESS_MEMORY_COUNTERS mem{};
    GetProcessMemoryInfo(GetCurrentProcess(), &mem, sizeof(mem));
    std::sort(times.begin(), times.end());
    double sum = 0;
    for (double v : times)
        sum += v;
    if (times.empty())
        return 5;
    report << "gpu=" << display.gpu << " frames=" << times.size() << " ticks=" << ticks
           << " mean_ms=" << sum / times.size() << " p95_ms=" << times[times.size() * 95 / 100]
           << " peak_working_set=" << mem.PeakWorkingSetSize << " ending=" << test.r.ending << "\n";
    return test.page == Page::Ending && test.r.ending == 5 ? 0 : 4;
}
