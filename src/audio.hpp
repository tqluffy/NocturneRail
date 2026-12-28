#pragma once
#include "game.hpp"
#include <windows.h>
#include <mmsystem.h>
namespace rail {
class Audio {
    static constexpr int frames = 640;
    struct Block {
        WAVEHDR h{};
        short data[frames * 2]{};
    } queue[5]{};
    struct Voice {
        float phase = 0, freq = 0, pan = 0, noise = 0, amp = 0, decay = 0, sweep = 0;
    };
    Voice bank[16]{};
    HWAVEOUT dev = nullptr;
    Dice rand{407};
    float lp = 0, phase = 0, wheel = 0, clack = 0, wind = 0;
    int cursor = 0, knock = -1, realSide = 0;
    std::vector<short> theme;
    size_t at = 0;
    float musicLevel = 0, ambientPhase = 0, thump = 0;

  public:
    void synth(short *dest, const Game &g, bool active, int count = frames);
    void loadMusic();
    bool init();
    void play(Cue cue, float pan);
    void pump(const Game &g, bool active);
    ~Audio();
};
} // namespace rail
