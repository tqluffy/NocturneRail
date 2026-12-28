#pragma once
#include "base.hpp"
#include <string>
#include <vector>
#include <filesystem>
namespace rail {
using Str = std::wstring;
using std::to_wstring;
struct Text {
    const wchar_t *zh;
    const wchar_t *en;
    const wchar_t *get(bool english) const { return english ? en : zh; }
};
enum Key : unsigned {
    Left = 1,
    Right = 2,
    Up = 4,
    Down = 8,
    Jump = 16,
    Use = 32,
    Strike = 64,
    Dash = 128,
    Back = 256,
    Log = 512,
    Map = 1024,
    Heal = 2048,
    Save = 4096,
    Lamp = 8192,
    Shot = 16384
};
struct Input {
    unsigned held = 0, press = 0;
    int hover = -1;
    bool tap(unsigned key) const { return (press & key) != 0; }
    bool down(unsigned key) const { return (held & key) != 0; }
};
enum class Page {
    Title,
    Slots,
    Setup,
    Intro,
    Play,
    Route,
    Arrival,
    Shop,
    Power,
    Manifest,
    Inquiry,
    Recruit,
    Note,
    Journal,
    Pause,
    Options,
    About,
    Loss,
    Report,
    Terminal,
    Ending,
    Archive,
    Review,
    Incident,
    Trade,
    Confirm,
    Retrofit,
    Evidence,
    Keys,
    Relay,
    Relic,
    Bag,
    Medals,
    Fleet,
    CarControl,
    Depot,
    Profile,
    Testimony,
    Salvage,
    Sidings
};
enum class Cue {
    None,
    Move,
    Click,
    Start,
    Brake,
    StepOn,
    Leap,
    Swing,
    Hurt,
    Hit,
    Item,
    Wire,
    Warning,
    Bell,
    Shot,
    Whisper
};
enum class Spot {
    None,
    Cab,
    Door,
    Workbench,
    Switch,
    Seats,
    Cache,
    Archive,
    Person,
    Key,
    Return,
    West,
    East,
    Core,
    Smoke,
    Service,
    Tunnel,
    ExitTunnel,
    Winch,
    Locker,
    Valve,
    Breaker,
    Rescue,
    Talk
};
enum Mode { Story, Hard, Endless, Challenge };
struct Settings {
    int en = 0, volume = 8, music = 6, ambient = 7, effects = 8, sync = 1, fps = 60, full = 0, snow = 2,
        assist = 0;
    int keys[15][2] = {{'A', 37}, {'D', 39}, {'W', 38}, {'S', 40}, {32, 0},  {'E', 13}, {'J', 0}, {16, 0},
                       {27, 0},   {9, 0},    {'M', 0},  {'H', 0},  {116, 0}, {'F', 0},  {'K', 0}};
};
struct History {
    unsigned endings = 0, notes = 0, rescued = 0, medals = 0;
    int km = 0, best = 0, kills = 0;
};
struct Body {
    float x = 0, y = Ground, vx = 0, vy = 0;
    int face = 1;
};
struct Enemy {
    float x = 0, home = 0;
    int hp = 0, stun = 0, wind = 0, kind = 0;
};
// Frozen prefix read by the v1 importer. Do not append new fields here.
struct RunV1 {
    unsigned seed = 1;
    int mode = 0, step = 0, station = 0, dest = 0, km = 0, visited = 0, notes = 0, crew = 0, echo = 0,
        caseState = 0, trust = 0;
    int hp = 100, food = 6, kits = 2, scrap = 4, ammo = 6, weapon = 0, armor = 0;
    float fuel = 55, integrity = 94, power = 84, speed = 0, meters = 0, track = 0, heat = 0;
    int throttle = 2, lights = 1, heater = 1, autoDrive = 1, driving = 0, outside = 0;
    int looted = 0, relay = 0, refused = 0, signal = 0, cleared = 0, read = 0;
    Body p{927, Ground};
    Enemy mobs[3]{};
    int attack = 0, dodge = 0, recover = 0, inv = 0, jump = 0, coyote = 0, gun = 0, lamp = 1;
    int boss = 6, expose = 0, cycle = 0, pattern = 0, bossHit = 0;
    int event = 0, handled = 0, hazard = 0, evidence = 0, ending = -1, job = 0, gear = 0, lamps = 0, relic = 0,
        pulse = 0;
    float distance = 0;
};
enum Car { Engine, Works, Coach, Cab, Clinic, Kitchen, Bunk, Cars };
enum Duty { Profession, Watch, Scout, Rest };
struct Passenger {
    int duty = Profession, health = 100, fatigue = 0, hunger = 0, trust = 55, helped = 0;
    float x = 655;
};
struct Run : RunV1 {
    int count = 4;
    int order[Cars] = {Engine, Works, Coach, Cab, -1, -1, -1};
    int condition[Cars] = {100, 100, 100, 100, 100, 100, 100};
    int offline = 0, fire = -1, blaze = 0, tripped = 0;
    Passenger staff[6]{};
    int bonds[6][6]{};
    int tools = 0, finds = 0, wall = 0, pump = 0, mineSwitch = 0, survivor = 0;
};
struct Platform {
    int x, y, w;
};
struct Game {
    Run r;
    Settings cfg;
    History hist;
    Page page = Page::Title, previous = Page::Title;
    int choice = 0, slot = 0, mode = 0, editSeed = 71, review = 0, tipFrames = 0, tab = 0;
    int column = 0, bank = 0;
    bool waiting = false, clean = false;
    int guide = 1080;
    Str bindingName(int index, int columnIndex) const;
    unsigned key(int vk) const;
    void bind(int vk);
    std::vector<Str> bindings() const;
    bool quit = false, saveRequest = false, loadRequest = false, dirty = false, copy = false, pad = false;
    int files[3]{}, progress[3]{};
    Str toast;
    Cue cue = Cue::None;
    float pan = 0;
    const wchar_t *tr(const wchar_t *zh, const wchar_t *en) const { return cfg.en ? en : zh; }
    const wchar_t *tr(Text t) const { return t.get(cfg.en != 0); }
    void sound(Cue c, float pos = 0) {
        cue = c;
        pan = pos;
    }
    void notify(Str msg, int frames = 255) {
        toast = msg;
        tipFrames = frames;
    }
    void open(Page p, int row = 0) {
        if (p != Page::Play && p != page)
            tipFrames = 0;
        page = p;
        choice = row;
    }
    int selected = 0, guest = 1, branch = 0, air = 1200, climb = 0, swim = 0;
    int phase = 0, storyBeat = 0;
    bool emergency = false;
    float grade() const;
    float braking() const;
    int brakingMeters() const;
    Str shiftReport() const;
    void argument(int option);
    Str branchGoal() const;
    Str branchName(int id) const;
    Str discovery() const;
    void enterBranch(int id);
    void leaveBranch();
    Spot branchSpot() const;
    void sideStep(Input in);
    void branchUse();
    int carIndex(int id) const;
    int carX(int id) const;
    int carAt(float x) const;
    int limit() const { return r.outside ? 1012 : carX(Cab) + 182; }
    int cameraMax() const { return limit() - 602; }
    bool online(int id) const;
    bool adjacent(int a, int b) const;
    int tonnes() const;
    float balance() const;
    void fireStep();
    void extinguish(int by);
    Str carName(int id) const;
    Str fleetBody() const;
    std::vector<Str> fleetRows() const;
    void fleetAction();
    void openFleet();
    void cardAction();
    int member(int row) const;
    int nearestGuest() const;
    bool aboard(int id) const { return (r.crew & (1 << id)) != 0; }
    bool working(int id, int duty = Profession) const;
    int post(int id) const;
    void duties();
    void settle();
    void bond(int a, int b, int delta);
    Str crewBody() const;
    std::vector<Str> crewRows() const;
    Str dutyName(int d) const;
    int helper(int duty) const;
    void tick(Input in);
    void action(int delta = 0);
    void start();
    void embark(int id);
    Str relicName(int i) const;
    void medal(int i);
    void explore();
    void interact();
    void travel(Input in);
    void walk(Input in);
    void fight(Input in);
    void injure(int damage);
    void arrive();
    void finish(int option);
    void board();
    void complete();
    int next(int row) const;
    int crewCount() const;
    bool danger() const { return r.driving && !r.hazard && r.meters < r.track * .91f; }
    bool ice() const { return r.dest == 1 || r.dest == 4 || r.dest == 5; }
    bool fitted(int module) const { return (r.gear & (1 << module)) != 0; }
    void checkpoint();
    int height(int x) const;
    int cacheX() const { return 172 + int(mix(r.seed + r.station) % 64); }
    int noteX() const;
    int doorX() const { return carX(Coach) + 180; }
    int bossLamp() const { return r.boss > 3 ? 470 : 816; }
    int bossPeriod() const { return r.boss > 3 ? 340 : 255; }
    bool activeBoss() const { return r.station == 6 && r.outside && r.boss > 0; }
    bool finalStop() const { return r.station == 6 && r.mode != Endless; }
    bool safeToSave() const { return !r.driving && !r.outside && r.ending < 0; }
    std::array<Platform, 4> platforms() const;
    Spot nearby() const;
    Str prompt() const;
    Str objective() const;
    Str title() const;
    Str body() const;
    std::vector<Str> rows() const;
    Str name(int id) const;
    Str person(int id) const;
    Str label(unsigned key) const;
};
struct Store {
    std::filesystem::path dir;
    void init(Game &g, std::filesystem::path path);
    void scan(Game &g);
    void update(Game &g);
    bool save(Game &g);
    bool load(Game &g);
};
} // namespace rail
