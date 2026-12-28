#include "game.hpp"
#include <windows.h>
#include <fstream>
#include <bit>
namespace rail {
namespace fs = std::filesystem;
namespace {
struct Header {
    unsigned magic = 0x37524e4e, version = 1, size = 0, check = 0;
};
template <class T> unsigned digest(const T &v) {
    static_assert(std::is_trivially_copyable_v<T>);
    auto *p = reinterpret_cast<const unsigned char *>(&v);
    unsigned n = 2166136261u;
    for (size_t i = 0; i < sizeof(v); i++)
        n = (n ^ p[i]) * 16777619u;
    return n;
}
template <class T> bool read(const fs::path &path, T &v, unsigned version = 1) {
    std::ifstream in(path, std::ios::binary);
    Header h{};
    T temp{};
    if (!in.read(reinterpret_cast<char *>(&h), sizeof(h)) || h.magic != Header{}.magic ||
        h.version != version || h.size != sizeof(T) ||
        !in.read(reinterpret_cast<char *>(&temp), sizeof(temp)) || digest(temp) != h.check || in.peek() != EOF)
        return false;
    v = temp;
    return true;
}
template <class T> bool write(const fs::path &path, const T &v, bool backup, unsigned version = 1) {
    Header h;
    h.version = version;
    h.size = sizeof(v);
    h.check = digest(v);
    auto temp = path.wstring() + L".tmp", bak = path.wstring() + L".bak";
    HANDLE f =
        CreateFile(temp.c_str(), GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (f == INVALID_HANDLE_VALUE)
        return false;
    DWORD n = 0;
    bool ok = WriteFile(f, &h, sizeof(h), &n, nullptr) && n == sizeof(h) &&
              WriteFile(f, &v, sizeof(v), &n, nullptr) && n == sizeof(v) && FlushFileBuffers(f);
    CloseHandle(f);
    if (!ok)
        return false;
    if (backup)
        return ReplaceFile(path.c_str(), temp.c_str(), bak.c_str(), REPLACEFILE_IGNORE_MERGE_ERRORS, nullptr,
                           nullptr) != 0;
    return MoveFileEx(temp.c_str(), path.c_str(), MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH) != 0;
}
// Version 2 uses a fixed 340-byte legacy section followed by explicit 32-bit fields.
static_assert(sizeof(RunV1) == 340 && sizeof(int) == 4);
struct DiskRun {
    RunV1 legacy;
    int count, order[7], condition[7], offline, fire, blaze, tripped;
    int crew[5][7], bonds[10], tools, finds, wall, pump, mineSwitch, survivor;
};
static_assert(sizeof(DiskRun) == 620);
DiskRun pack(const Run &r) {
    DiskRun d{};
    d.legacy = r;
    d.count = r.count;
    for (int i = 0; i < Cars; i++) {
        d.order[i] = r.order[i];
        d.condition[i] = r.condition[i];
    }
    d.offline = r.offline;
    d.fire = r.fire;
    d.blaze = r.blaze;
    d.tripped = r.tripped;
    int k = 0;
    for (int i = 1; i <= 5; i++) {
        const auto &p = r.staff[i];
        int *a = d.crew[i - 1];
        a[0] = p.duty;
        a[1] = p.health;
        a[2] = p.fatigue;
        a[3] = p.hunger;
        a[4] = p.trust;
        a[5] = p.helped;
        a[6] = std::bit_cast<int>(p.x);
        for (int j = i + 1; j <= 5; j++)
            d.bonds[k++] = r.bonds[i][j];
    }
    d.tools = r.tools;
    d.finds = r.finds;
    d.wall = r.wall;
    d.pump = r.pump;
    d.mineSwitch = r.mineSwitch;
    d.survivor = r.survivor;
    return d;
}
bool unpack(const DiskRun &d, Run &r) {
    if (d.count < 4 || d.count > Cars || d.order[d.count - 1] != Cab)
        return false;
    static_cast<RunV1 &>(r) = d.legacy;
    r.count = d.count;
    int mask = 0;
    for (int i = 0; i < Cars; i++) {
        int id = d.order[i];
        if (i < d.count) {
            if (id < 0 || id >= Cars || (mask & (1 << id)))
                return false;
            mask |= 1 << id;
        }
        if (d.condition[i] < 0 || d.condition[i] > 100)
            return false;
        r.order[i] = id;
        r.condition[i] = d.condition[i];
    }
    if ((mask & 15) != 15 || d.fire < -1 || d.fire >= Cars || (d.fire >= 0 && !(mask & (1 << d.fire))))
        return false;
    r.offline = d.offline;
    r.fire = d.fire;
    r.blaze = d.blaze;
    r.tripped = d.tripped;
    int k = 0;
    for (int i = 1; i <= 5; i++) {
        auto a = d.crew[i - 1];
        float x = std::bit_cast<float>(a[6]);
        if (a[0] < 0 || a[0] > Rest || !(x >= 0 && x <= 2000))
            return false;
        for (int j = 1; j <= 4; j++)
            if (a[j] < 0 || a[j] > 100)
                return false;
        r.staff[i] = {a[0], a[1], a[2], a[3], a[4], a[5], x};
        for (int j = i + 1; j <= 5; j++)
            r.bonds[i][j] = r.bonds[j][i] = d.bonds[k++];
    }
    r.tools = d.tools;
    r.finds = d.finds;
    r.wall = d.wall;
    r.pump = d.pump;
    r.mineSwitch = d.mineSwitch;
    r.survivor = d.survivor;
    return true;
}
bool valid(const fs::path &f, Run &r) {
    r = Run{};
    DiskRun data{};
    if (read(f, data, 2)) {
        if (!unpack(data, r))
            return false;
    } else if (!read(f, static_cast<RunV1 &>(r)))
        return false;
    return r.station >= 0 && r.station <= 6 && r.mode >= 0 && r.mode <= Challenge && r.step >= 0 && r.hp > 0 &&
           r.hp <= 100 && r.integrity > 0 && !r.driving && !r.outside && r.ending == -1 && r.p.x >= 36 &&
           r.p.x <= 1012 + 255 * (r.count - 4) && !(r.crew & ~62);
}
Str file(int i) {
    return L"line" + to_wstring(i + 1) + L".sav";
}
} // namespace
void Store::scan(Game &g) {
    for (int i = 0; i < 3; i++) {
        Run t{};
        auto p = dir / file(i);
        g.files[i] = valid(p, t)                                               ? 1
                     : valid(p.wstring() + L".bak", t)                         ? 2
                     : GetFileAttributes(p.c_str()) != INVALID_FILE_ATTRIBUTES ? -1
                                                                               : 0;
        g.progress[i] = g.files[i] > 0 ? t.km : 0;
    }
}
void Store::init(Game &g, fs::path path) {
    dir = path;
    std::error_code e;
    fs::create_directories(dir, e);
    g.cfg.en = PRIMARYLANGID(GetUserDefaultUILanguage()) != LANG_CHINESE;
    read(dir / L"options.dat", g.cfg);
    read(dir / L"archive.dat", g.hist);
    scan(g);
}
bool Store::save(Game &g) {
    if (!g.safeToSave() || g.r.hp <= 0 || g.r.integrity <= 0)
        return false;
    auto p = dir / file(g.slot);
    Run old;
    bool ok = write(p, pack(g.r), valid(p, old), 2);
    scan(g);
    return ok;
}
bool Store::load(Game &g) {
    auto p = dir / file(g.slot);
    Run s{};
    bool backup = !valid(p, s);
    if (backup && !valid(p.wstring() + L".bak", s))
        return false;
    g.r = s;
    g.clean = false;
    g.guide = 960;
    g.branch = 0;
    g.emergency = false;
    g.open(s.station && !s.cleared ? Page::Arrival : Page::Play);
    g.tipFrames = 0;
    if (backup)
        g.notify(g.tr(L"已从备份恢复", L"Recovered from backup."));
    return true;
}
void Store::update(Game &g) {
    if (g.loadRequest) {
        g.loadRequest = false;
        if (!load(g))
            g.notify(g.tr(L"存档无法读取", L"Unreadable save."));
    }
    if (g.saveRequest) {
        g.saveRequest = false;
        if (!save(g))
            g.notify(g.tr(L"保存失败", L"Save failed."));
    }
    if (g.dirty) {
        g.dirty = false;
        if (!write(dir / L"options.dat", g.cfg, false) || !write(dir / L"archive.dat", g.hist, false))
            g.notify(g.tr(L"档案写入失败", L"Archive write failed."));
    }
}
} // namespace rail
