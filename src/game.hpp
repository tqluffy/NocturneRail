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
    Shot = 16384,
    Guard = 32768,
    Flare = 65536,
    Cycle = 131072,
    Reload = 262144
};
struct Input {
    unsigned held = 0, press = 0;
    int hover = -1, aimX = -1, aimY = -1;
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
    Relations,
    Team,
    TeamReport,
    Salvage,
    WardDesk,
    Admit,
    Companion,
    Family,
    Recorder,
    Sidings,
    Hold,
    Berths,
    Coupler,
    Crane,
    Receipt,
    Knock,
    Returnee,
    Survivors,
    Epilogue,
    TrackLog,
    Audit,
    Expel,
    Records,
    Arsenal,
    Transmit,
    Manual,
    Junction,
    Dispatch,
    Reservoir,
    Message,
    Caravan,
    Points,
    Excursions,
    HubStock,
    Ledger,
    WinchDesk,
    Sacrifice,
    Capstan,
    Extraction,
    CargoLift,
    Career,
    Training,
    Parcel,
    Garden,
    Growers,
    ClearBed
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
    Whisper,
    DoorAnswer,
    Parry,
    Chime,
    Throw,
    Rack,
    Sweep,
    Latch,
    Hiss
};
enum class Spot {
    None,
    Parcel,
    SeedTrail,
    Treadle,
    MistValve,
    Seeds,
    Family,
    NightEntrance,
    NurseBell,
    ClaimChart,
    MirrorDoor,
    Seal,
    Deck,
    Glass,
    IceTrail,
    BeaconPole,
    IceLift,
    HomeLift,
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
    Talk,
    CraneDesk,
    Freight,
    Passage,
    Bait,
    ClearTrack,
    LostDoor,
    Radar,
    GunBox,
    DelayPanel,
    Link,
    Console,
    EastGate,
    Fill,
    Aerial,
    SouthExit,
    Ride,
    Unhook,
    Refuge,
    Ticket,
    Lift,
    Routing,
    Reserve,
    Registry,
    LinkLine,
    HubExit,
    BrakePost,
    Ramp,
    RearHatch,
    Evacuate,
    Tow,
    Luggage,
    Traverse,
    CableCar
};
enum Mode { Story, Hard, Endless, Challenge };
constexpr int Actions = 19, CrewLimit = 11, StationCount = 15, EndingCount = 9;
constexpr int Ridge = 14, Linesman = 11;
constexpr int Hub = 13, Dispatcher = 10;
constexpr int Salt = 11, Fair = 12, Guide = 8, Rigger = 9;
constexpr int Fort = 9, Institute = 10, Sentry = 6, Physicist = 7;
constexpr int home(int id) {
    if (id == Linesman)
        return Ridge;
    return id == Dispatcher  ? Hub
           : id == Guide     ? Salt
           : id == Rigger    ? Fair
           : id == Sentry    ? Fort
           : id == Physicist ? Institute
                             : id;
}
struct Settings {
    int en = 0, volume = 8, music = 6, ambient = 7, effects = 8, sync = 1, fps = 60, full = 0, snow = 2,
        assist = 0;
    int keys[Actions][2] = {{'A', 37}, {'D', 39}, {'W', 38}, {'S', 40}, {32, 0},  {'E', 13}, {'J', 0},
                            {16, 0},   {27, 0},   {9, 0},    {'M', 0},  {'H', 0}, {116, 0},  {'F', 0},
                            {'K', 0},  {'L', 0},  {'G', 0},  {'Q', 0},  {'R', 0}};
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
enum Car {
    Engine,
    Works,
    Coach,
    Cab,
    Clinic,
    Kitchen,
    Bunk,
    FreightA,
    FreightB,
    BunkB,
    Radio,
    Still,
    Greenhouse,
    Ward,
    Cars
};
constexpr bool sleeper(int id) {
    return id == Bunk || id == BunkB;
}
constexpr bool freight(int id) {
    return id == FreightA || id == FreightB;
}
enum Duty { Profession, Watch, Scout, Rest, Gardener };
struct Passenger {
    int duty = Profession, health = 100, fatigue = 0, hunger = 0, trust = 55, helped = 0;
    float x = 655;
    int bed = -1;
};
constexpr int TeamCount = 6;
enum Skill { Engineer, Medic, Fighter, Survey };
struct Run {
    int bells = 0;
    int patient = 0, companion = 0, observing = 0, careReport = 0, wardCard = 0, returnedVoice = 0;
    float careMetres = 0;
    int seals = 0, archivePart = 0, voicePlayed = 0;
    int releaseTicks = 0, roof = 0, wireHits = 0, towChoice = 0, roofClock = 0, answer = 0;
    int crop = 0, seedBank = 0, lanternFruit = 0, gathered = 0, repeatCrop = 0;
    float growth = 0;
    int mist = 0, reunion = 0;
    int poles = 0, insulated = 0;
    int shared = 0, project = 0, projectReport = 0, completed = 0, improvised = 0;
    int rank[4]{}, boxes = 0, parcel = 0, deliveries = 0, brakeUsed = 0, revived = 0;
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
    int count = 4;
    int order[Cars] = {Engine, Works, Coach, Cab, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1};
    int condition[Cars] = {100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100};
    int offline = 0, fire = -1, blaze = 0, tripped = 0;
    int hook[Cars] = {100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100};
    int cargo[Cars]{}, supply[Cars]{};
    int contract = 0, scanned = 0, missing = 0, lost = 0, dead = 0, left = 0, rescuedId = 0, intruder = 0;
    int crane = 0, magnet = 0, dispatched = 0, receipt = 0, wing = 0, tunnelSeal = 0, interviewed = 0;
    int arrival = 0, grid[6]{}, gridLive = 0, gridTurns = 0, hubGrant = 0, charter = 0, reunions = 0,
        stamps = 0, firstDock = 0;
    int abandoned = 0;
    int split = 0, rear = 0, trapped = 0, evacuated = 0, bridge = 0, rock = 0, shortcut = 0, recovered = 0,
        savedStock = 0;
    Passenger staff[CrewLimit + 1]{};
    int bonds[CrewLimit + 1][CrewLimit + 1]{};
    int flares = 3, magazine = 6, ranged = 0, guns = 1;
    int sentryOff = 0, pass = 0, armory = 0, alert = 0, gate = 0, pendulum = 0, broadcast = 0, visitor = 0;
    int kite = 0;
    int water = 2, autoFlush = 0, coolant = 0;
    int dial = 0, clues = 0, linked = 0, forecast = 0, rescued = 0;
    int valves = 0, bands = 0, ticket = 0, paradeReward = 0;

    int parries = 0, flawless = 1, surge = 0, cut = 0, jumper = 0, dispatchDelay = 0;

    int tools = 0, finds = 0, wall = 0, pump = 0, mineSwitch = 0, survivor = 0;
};
struct Platform {
    int x, y, w;
};
struct Combat {
    int focus = 100, guard = 0, window = 0, recovery = 0, spark = 0, reload = 0;
    int flareTime = 0, fireFlash = 0;
    float fx = 0, fy = 0, vx = 0, vy = 0;
    float aimX = 1, aimY = 0, reach = 0;
    float kx = 615, ky = 145, tx = 0, ty = 0;
    int kiteClock = 0, kiteLock = 0, bolt = 0;
};
struct Delay {
    static constexpr int Lag = 300;
    Body trace[Lag]{};
    Body echo{};
    int clock = 0, age = 0, cycle = 0, exposed = 0, lock = 0, target = 0, flash = 0;
};
struct Dunes {
    int clock = 0, car = -1, deflected = 0, attack = 0, lock = 0, lash = 0, stagger = 0, blink = 0;
    float target = 0, level = 0;
};
struct Rescue {
    int clock = 0, alarm = 0, lock = 0, stun = 0, point = 0, attack = 0, wind = 0, teeth = 0, selected = 0;
    float beast = 907;
};
struct Lake {
    static constexpr int poles[] = {310, 610, 920}, gaps[] = {202, 475, 775};
    int clock = 0, cold = 0, checkpoint = 68;
    bool towing = false;
    float car = 920;
    bool storm() const { return clock >= 560; }
};
struct Rounds {
    static constexpr int posts[] = {68, 336, 604, 872};
    float walker = 68;
    int clock = 0;
    bool scanning() const { return clock >= 312; }
    bool amber() const { return clock >= 228 && clock < 312; }
};
struct Game {
    Rounds rounds;
    bool waitingRoom() const { return (r.station == 3 || r.station == 4) && !r.wardCard; }
    Spot roundsSpot() const;
    void roundsUse();
    void roundsStep(Input in);
    Str roundsGoal() const;
    bool wardPage() const { return page == Page::WardDesk || page == Page::Admit || page == Page::Companion; }
    bool inWard(int i) const { return i > 0 && (r.patient == i || r.companion == i || r.observing == i); }
    bool sealed() const { return r.observing && online(Ward); }
    void leaveWard(int id);
    void finishCare();
    void wardAction();
    Str wardTitle() const;
    Str wardBody() const;
    std::vector<Str> wardRows() const;
    bool inverted = false;
    Spot mirrorSpot() const;
    Str mirrorGoal() const;
    void mirrorStep(Input in);
    void mirrorUse();
    void recorderAction();
    int launchSlot() const;
    void launch();
    void beginRoof();
    void roofStep(Input in);
    bool calling() const {
        return !r.archivePart && r.towChoice && r.answer == 1 && r.step < 2 && (!r.driving || !r.step);
    }
    Str firstGoal() const;
    void reachCab(int result);
    Str roofHint() const;
    bool firstRun() const { return r.towChoice && !r.step; }
    void grow(float metres);
    void harvest(bool automatic);
    void clearGarden();
    int growthPercent() const;
    int grower() const;
    int waterCost(int crop) const;
    Str gardenTitle() const;
    Str gardenBody() const;
    std::vector<Str> gardenRows() const;
    void gardenAction();
    struct Nursery {
        int pressure = 0, pulse = 0;
        float scout = 44, velocity = 0;
        bool posted = false;
    } nursery;
    bool seedPressure() const;
    bool sisterWaiting() const {
        return !r.reunion && r.lanternFruit && r.pump && aboard(3) && r.intruder != 3;
    }
    Spot seedSpot() const;
    Str seedGoal() const;
    void seedUse();
    void seedStep(Input in);
    void familyAction();
    Lake lake;
    bool warm() const;
    int pole() const;
    Spot lakeSpot() const;
    Str lakeGoal() const;
    void lakeStep(Input in);
    void lakeUse();
    int course = 0;
    int teamFor(int id) const;
    bool onProject(int i) const;
    bool fit(int i) const;
    Str teamTitle() const;
    Str teamBody() const;
    Str teamEnding(int i) const;
    std::vector<Str> teamRows() const;
    void teamAction();
    void finishProject();
    int earned() const;
    int credit() const;
    bool revive(int i);
    int reloadTime() const { return r.rank[Fighter] ? 50 : 85; }
    Platform boxPos() const;
    bool boxVisible() const;
    Str careerTitle() const;
    Str careerBody() const;
    std::vector<Str> careerRows() const;
    void careerAction();
    Rescue rescue;
    int junctionX() const { return r.split ? carX(r.order[r.split]) : 0; }
    bool stranded(int i) const { return (r.trapped & (1 << i)) != 0; }
    bool behind(int car) const { return r.split && carIndex(car) >= 0 && carIndex(car) < r.split; }
    bool tidefall() const;
    int tideIndex() const { return 4 + int(r.broadcast == 1) + int(r.ticket != 0); }
    bool canShed() const;
    int ropeMeter() const;
    int winchCost() const;
    void divide();
    void rejoin(int method);
    void ridgeWalk(Input in);
    void ridgeUse();
    void rescueAction();
    Spot ridgeSpot() const;
    Str ridgeGoal() const;
    Str rescueTitle() const;
    Str rescueBody() const;
    std::vector<Str> rescueRows() const;
    int elevator = Ground, liftTo = Ground;
    int gridMask(int n) const;
    int litGrid() const;
    void hubStep(Input in);
    Spot hubSpot() const;
    void hubUse();
    void hubAction(int delta);
    Str hubGoal() const;
    Str hubTitle() const;
    Str hubBody() const;
    std::vector<Str> hubRows() const;
    int siding(int index) const;
    void dock();
    Dunes sand;
    bool southern() const { return r.station == Salt || r.station == Fair; }
    bool dusty() const { return r.station == Salt && sand.clock % 600 >= 420; }
    bool sheltered() const;
    int cabinX(int seat) const;
    int cabinY(int seat) const;
    bool atLatch() const;
    bool beacon() const;
    int returnOption() const { return r.broadcast == 1 ? 5 : 4; }
    Spot desertSpot() const;
    Str desertGoal() const;
    void desertUse();
    void desertStep(Input in);

    float shadeX = 0;
    int glare = 0, claws = 0;
    void convoyCall(int option);
    void stowaway();
    int channel() const;
    bool receiver() const;
    Str serviceTitle() const;
    Str serviceBody() const;
    std::vector<Str> serviceRows() const;
    void serviceAction(int delta);
    void cool();
    void replenish();
    Combat combat;
    Delay lab;
    int bindRows() const { return std::min(8, Actions - 8 * bank); }
    bool east() const { return r.station == Fort || r.station == Institute; }
    int recruitId() const {
        if (r.station == Ridge)
            return Linesman;
        if (r.station == Hub)
            return Dispatcher;
        return r.station == Salt        ? Guide
               : r.station == Fair      ? Rigger
               : r.station == Fort      ? Sentry
               : r.station == Institute ? Physicist
                                        : r.station;
    }
    bool available(int id) const { return !((r.crew | r.lost | r.dead | r.left) & (1 << id)) && !r.refused; }
    bool guardHit(int facing, int damage);
    void combatStep(Input in);
    bool shoot(Input in);
    bool onRay(float x, float y, float radius) const;
    bool kiteStep(bool bullet, bool sword);
    Str gunName() const;
    int fireRange() const;
    int shotPower() const;
    Spot eastSpot() const;
    void eastUse();
    Str eastGoal() const;
    void eastStep(Input in);
    int beamX() const;
    int plateX(int n) const;
    bool occupied(const Body &p, int i) const;
    bool trueSignal() const;
    Str eastTitle() const;
    Str eastBody() const;
    std::vector<Str> eastRows() const;
    void eastAction();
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
    int fault = -1, reportId = 0;
    int replyTicks = 0;
    bool canAudit() const { return (r.visited & (1 << 8)) != 0 && r.wing == 3; }
    int lockTime = 0, targetX = 0, lure = 0, stunned = 0, hitDelay = 0, attackTime = 0, sweep = 0;
    bool northern() const { return r.station == 7 || r.station == 8; }
    int routes() const;
    void linkDamage(int amount);
    void detach(int id, bool broken);
    void removePerson(int id, bool deceased);
    int bedOwner(int id, int berth) const;
    int freeWagon() const;
    void transportAction();
    Str transportTitle() const;
    Str transportBody() const;
    std::vector<Str> transportRows() const;
    Str outcome(int id) const;
    void chapterAction();
    Str chapterTitle() const;
    Str chapterBody() const;
    std::vector<Str> chapterRows() const;
    Spot northSpot() const;
    Str northGoal() const;
    void northUse();
    void northTick(Input in);
    int carIndex(int id) const;
    int carX(int id) const;
    int carAt(float x) const;
    int limit() const {
        if (r.outside)
            return r.station == Ridge ? 1550 : r.station == Hub ? 1390 : 1012;
        return r.split && r.rear ? junctionX() - 18 : carX(Cab) + 182;
    }
    int cameraMax() const { return std::max(0, limit() - 602); }
    int viewX() const {
        if (r.outside && r.station == Fair && r.bands < 3 && r.p.x > 280)
            return clampi(ir((r.p.x - 280) * 1.75f), 0, 260);
        return clampi(ir(r.p.x) - 320, 0, cameraMax());
    }
    int faultX() const { return r.cut ? carX(r.order[r.cut]) : 0; }
    bool isolated(int id) const;
    void circuits();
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
    void stepOnce(Input in);
    bool canCruise() const;
    bool cruising = false;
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
    bool ice() const { return r.dest == 1 || r.dest == 4 || r.dest == 5 || r.dest == 8; }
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
