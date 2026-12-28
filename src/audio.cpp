#include "audio.hpp"
#include <fstream>
namespace rail {
void Audio::loadMusic() {
    wchar_t path[32768]{};
    GetModuleFileName(nullptr, path, 32768);
    std::ifstream f(std::filesystem::path(path).parent_path() / L"night.pcm", std::ios::binary);
    if (!f)
        return;
    theme.resize(45 * 32000 * 2);
    if (!f.read(reinterpret_cast<char *>(theme.data()), theme.size() * 2))
        theme.clear();
}
bool Audio::init() {
    loadMusic();
    WAVEFORMATEX fmt{WAVE_FORMAT_PCM, 2, 32000, 128000, 4, 16, 0};
    if (waveOutOpen(&dev, WAVE_MAPPER, &fmt, 0, 0, CALLBACK_NULL) != MMSYSERR_NOERROR) {
        dev = nullptr;
        return false;
    }
    for (auto &b : queue) {
        b.h.lpData = reinterpret_cast<LPSTR>(b.data);
        b.h.dwBufferLength = sizeof b.data;
        if (waveOutPrepareHeader(dev, &b.h, sizeof b.h) != MMSYSERR_NOERROR)
            return false;
    }
    return true;
}
Audio::~Audio() {
    if (dev) {
        waveOutReset(dev);
        for (auto &b : queue)
            waveOutUnprepareHeader(dev, &b.h, sizeof b.h);
        waveOutClose(dev);
    }
}
void Audio::play(Cue cue, float pan) {
    if (cue == Cue::None)
        return;
    auto hit = [&](float hz, float volume, float hiss, float duration, float bend = 0) {
        auto &v = bank[cursor++ % 16];
        v = {0, hz, clampf(pan, -1, 1), hiss, volume, expf(-6.f / (duration * 32000)), bend};
    };
    switch (cue) {
    case Cue::Parry:
        hit(918, .13f, .13f, .32f, .047f);
        hit(1860, .10f, .21f, .5f);
        break;
    case Cue::Chime:
        hit(720, .085f, .02f, .94f);
        hit(1434, .04f, .06f, 1.3f);
        break;
    case Cue::Throw:
        hit(168, .11f, .71f, .51f, -.006f);
        break;
    case Cue::Sweep:
        hit(475, .06f, .35f, .55f, .05f);
        break;
    case Cue::Latch:
        hit(110, .21f, .3f, .75f, -.013f);
        hit(612, .07f, .17f, .37f);
        break;
    case Cue::Hiss:
        hit(115, .12f, .93f, 1.4f, -.003f);
        break;
    case Cue::Rack:
        hit(400, .11f, .78f, .13f, -.014f);
        break;
    case Cue::DoorAnswer:
        knock = 0;
        realSide = pan > 0 ? 1 : -1;
        break;
    case Cue::Move:
        hit(544, .07f, .4f, .046f);
        break;
    case Cue::Click:
        hit(890, .13f, .2f, .11f);
        hit(210, .08f, .6f, .09f);
        break;
    case Cue::Start:
        hit(69, .23f, .2f, 1.7f, .001f);
        hit(151, .15f, .13f, 1.2f);
        break;
    case Cue::Brake:
        hit(1250, .075f, .68f, 1.7f, -.013f);
        hit(134, .15f, .3f, .7f);
        break;
    case Cue::Leap:
        hit(145, .1f, .3f, .23f, .018f);
        break;
    case Cue::Shot:
        hit(122, .33f, .7f, .42f, -.01f);
        break;
    case Cue::Swing:
        hit(220, .13f, .82f, .21f, -.018f);
        break;
    case Cue::Hit:
    case Cue::Hurt:
        hit(88, .34f, .48f, .55f, -.005f);
        hit(1218, .085f, .2f, .17f);
        break;
    case Cue::Wire:
        hit(1040, .08f, .25f, .63f);
        hit(963, .07f, .1f, .38f);
        break;
    case Cue::Bell:
        hit(483, .13f, .02f, 2.5f);
        hit(1018, .11f, .03f, 1.1f);
        break;
    case Cue::Warning:
        hit(212, .16f, .04f, .6f, .006f);
        hit(207, .11f, .1f, .8f);
        break;
    case Cue::Whisper:
        hit(65, .17f, .4f, 2.7f, -.0005f);
        hit(134, .16f, .21f, 2.8f);
        break;
    default:
        hit(318, .13f, .42f, .3f, -.002f);
    }
}
void Audio::synth(short *dest, const Game &g, bool active, int count) {
    const auto &r = g.r;
    float speed = r.roof ? .96f : r.speed * .01f;
    float firePan = r.fire < 0 ? 0 : clampf((g.carX(r.fire) + 125 - r.p.x) / 420.f, -1, 1);
    float motorDistance = abs(g.carX(Engine) + 145 - r.p.x);
    float engineScale = 1.25f - .6f * clampf(motorDistance / 1100, 0, 1);
    for (int j = 0; j < count; j++) {
        float noise = rand.unit() * 2 - 1;
        lp += .039f * (noise - lp);
        wind += .004f * (lp - wind);
        phase += (34 + speed * 29) / 32000;
        phase -= floorf(phase);
        wheel += (2 + speed * 4) / 32000;
        wheel -= floorf(wheel);
        if (wheel < .00025f || (wheel > .21f && wheel < .2103f))
            clack = .15f;
        clack *= .996f;
        float engine = .043f * sinf(phase * Tau) + .017f * sinf(phase * 2 * Tau) + lp * .12f;
        float bg = (r.outside ? lp * .13f + wind * .34f : engine + speed * clack * (lp + sin(phase * 18))) *
                   g.cfg.ambient * .1f;
        if (!r.outside)
            bg *= engineScale;
        if (r.roof)
            bg += (lp * .075f + wind * .44f) * g.cfg.ambient * .1f;
        ambientPhase += 1.f / 32000;
        if (ambientPhase >= 1) {
            ambientPhase -= 1;
            thump = 1;
        }
        thump *= .9991f;
        float fx = 0;
        if (g.branch == 1) {
            fx = thump * (.038f * sinf(ambientPhase * Tau * 129) + .12f * lp);
            if (g.phase > 308)
                fx += .052f * noise * (1 - clampf(abs(r.p.x - 406) / 360, 0, 1));
        } else if (g.branch == 2) {
            fx = .046f * sinf(ambientPhase * Tau * (r.pump ? 68 : 41)) + .37f * wind;
            if (g.swim)
                bg *= .33f;
        } else if (g.branch == 3) {
            bg *= .24f;
            fx = thump * (.115f * noise + .05f * sinf(ambientPhase * Tau * 465));
        }
        if (r.station == 8 && r.outside && r.wing < 3) {
            float flap = sinf(ambientPhase * Tau * 5);
            fx += wind * .33f + lp * (.06f + .21f * flap * flap);
            if (g.lockTime > 0)
                fx += noise * (126 - g.lockTime) * .0006f;
        }
        if (r.station == Fort && r.outside)
            fx += wind * .58f + lp * .03f;
        if (r.station == Institute && r.outside)
            fx += .022f * sinf(ambientPhase * Tau * 52) + .05f * thump * sinf(ambientPhase * Tau * 311);
        if (g.combat.flareTime > 0)
            fx += .017f * noise;
        if (r.outside && r.station == Salt)
            fx += wind * .72f + lp * (g.dusty() ? .69f : .12f);
        if (r.outside && r.station == Fair)
            fx += .04f * thump * sinf(ambientPhase * Tau * 191) + .035f * lp;
        if (g.page == Page::Dispatch) {
            float strength = 1.f - std::min(1.f, abs(g.channel() - r.dial) * .08f);
            fx += .039f * (1 - strength) * noise + strength * thump * .082f * sinf(ambientPhase * Tau * 740);
        }
        bg += fx * g.cfg.ambient * .1f;
        float crackle = r.fire >= 0 ? (lp * .25f + noise * .04f) * (1 - .5f * abs(firePan)) : 0;
        float l = crackle * (1 - firePan), h = crackle * (1 + firePan);
        // Three close taps. Each door replies from its own side after a short silence.
        if (knock >= 0) {
            int side = knock < 24000 ? 0 : knock < 50000 ? -1 : 1;
            int n = knock - (side == 0 ? 0 : side < 0 ? 24000 : 50000);
            if (n / 5400 < (side == realSide ? 2 : 3) && n % 5400 < 4100) {
                float sec = (n % 5400) / 32000.f;
                float tap = .24f * expf(-43 * sec) *
                                (sinf(sec * Tau * (side ? 126 : 182)) + .35f * sinf(sec * Tau * 493)) +
                            .12f * noise * expf(-170 * sec);
                l += tap * (1 - .78f * side);
                h += tap * (1 + .78f * side);
            }
            if (++knock >= 68000)
                knock = -1;
        }
        for (auto &v : bank)
            if (v.amp > .0001f) {
                v.phase += v.freq / 32000;
                v.freq = std::max(24.f, v.freq + v.sweep);
                v.phase -= floorf(v.phase);
                float a = (sinf(v.phase * Tau) * (1 - v.noise) + noise * v.noise) * v.amp;
                l += a * (1 - v.pan);
                h += a * (1 + v.pan);
                v.amp *= v.decay;
            }
        float gain = active ? g.cfg.volume * 2900.f : 0;
        float ml = 0, mr = 0;
        if (!theme.empty()) {
            float level = (g.page == Page::Title || g.page == Page::Ending || g.page == Page::Intro) ? .93f
                          : g.activeBoss()                                                           ? .12f
                          : r.outside                                                                ? .22f
                                                                                                     : .52f;
            musicLevel += (level - musicLevel) * .00008f;
            float k = musicLevel * g.cfg.music / (10 * 32768.f);
            ml = k * theme[at++];
            mr = k * theme[at++];
            if (at >= theme.size())
                at = 0;
        }
        *dest++ = short(clampf((ml + bg + l * g.cfg.effects * .1f) * gain, -32760, 32760));
        *dest++ = short(clampf((mr + bg + h * g.cfg.effects * .1f) * gain, -32760, 32760));
    }
}
void Audio::pump(const Game &g, bool active) {
    if (!dev)
        return;
    for (auto &b : queue)
        if ((b.h.dwFlags & WHDR_PREPARED) && !(b.h.dwFlags & WHDR_INQUEUE)) {
            synth(b.data, g, active);
            waveOutWrite(dev, &b.h, sizeof b.h);
        }
}
} // namespace rail
