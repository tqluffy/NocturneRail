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
// Development saves follow the current build. No migration between builds.
bool valid(const fs::path &f, Run &r) {
    if (!read(f, r, 3) || r.crane < 0 || r.crane > 333 || r.magnet < 0 || r.magnet > 3 || r.count < 4 ||
        r.count > Cars || r.order[r.count - 1] != Cab)
        return false;
    for (int n = r.crane; n; n /= 10)
        if (n % 10 > 3)
            return false;
    if (r.poles < 0 || r.poles > 7 || r.insulated < 0 || r.insulated > 1 || (r.insulated && r.poles != 7))
        return false;
    if (r.project < 0 || r.project > TeamCount || r.projectReport < -TeamCount || r.projectReport > TeamCount ||
        (r.projectReport && !r.arrival))
        return false;
    int spent = 0;
    for (int rank : r.rank) {
        if (rank < 0 || rank > 2)
            return false;
        spent += rank == 2 ? 3 : rank;
    }
    if (r.revived < 0 || r.revived > CrewLimit || spent > 6 || r.parcel < -1 || r.parcel > 1 ||
        (r.parcel < 0 && !r.arrival))
        return false;
    int mask = 0;
    for (int i = 0; i < r.count; i++) {
        int id = r.order[i];
        if (id < 0 || id >= Cars || (mask & (1 << id)))
            return false;
        mask |= 1 << id;
    }
    for (int i : {r.patient, r.companion, r.observing})
        if (i < 0 || i > CrewLimit || (i && (!(r.crew & (1 << i)) || !(mask & (1 << Ward)))))
            return false;
    if ((r.companion && (!r.patient || r.patient == r.companion)) ||
        (r.observing && (r.patient || r.caseState != 1 || r.observing > 2)) || r.careReport < -CrewLimit ||
        r.careReport > CrewLimit || !(r.careMetres >= 0 && r.careMetres < 100000))
        return false;
    if (r.bells < 0 || r.bells > 3 || r.wardCard < 0 || r.wardCard > 3 || (r.wardCard && r.bells != 3) ||
        r.returnedVoice < 0 || r.returnedVoice > 2)
        return false;
    if (r.seals < 0 || r.seals > 3 || r.archivePart < 0 || r.archivePart > 2 || (r.archivePart && r.seals != 3))
        return false;
    if (r.roof < 0 || r.roof > 5 || r.releaseTicks < 0 || r.releaseTicks > 150 || r.answer < 0 ||
        r.answer > 2 || r.wireHits < 0 || r.wireHits > 2 || r.towChoice < 0 || r.towChoice > 2 ||
        (r.roof && (r.step || r.station || r.towChoice)))
        return false;
    if (r.mist < 0 || r.mist > 1 || (r.seedBank && !r.mist) || r.reunion < 0 || r.reunion > 2 ||
        (r.reunion && (!r.pump || !r.lanternFruit)))
        return false;
    if (r.crop < 0 || r.crop > 3 || r.seedBank < 0 || r.seedBank > 1 || !(r.growth >= 0 && r.growth <= 30000) ||
        (r.crop && !(mask & (1 << Greenhouse))) || (r.crop == 3 && !r.seedBank))
        return false;
    int growers = 0;
    if ((r.trapped & ~r.crew) != 0 || (r.trapped && !r.split))
        return false;
    if (r.split < 0 || r.split >= r.count || (r.split && r.station != Ridge) || (!r.split && r.rear) ||
        r.charter < 0 || r.charter > 4)
        return false;
    if ((mask & 15) != 15 || r.fire != -1 || r.missing < 0 || r.missing > CrewLimit || r.wing < 0 || r.wing > 3)
        return false;
    for (int j = 1; j <= CrewLimit; j++) {
        auto &p = r.staff[j];
        if (p.duty == Gardener && (!(mask & (1 << Greenhouse)) || ++growers > 1))
            return false;
        if (p.duty < 0 || p.duty > Gardener || p.bed < -1 || p.bed >= 2 * Cars ||
            (p.bed >= 0 && (!sleeper(p.bed / 2) || !(mask & (1 << (p.bed / 2))))))
            return false;
    }
    return r.station >= 0 && r.station < StationCount && r.mode >= 0 && r.mode <= Challenge && r.step >= 0 &&
           r.hp > 0 && r.hp <= 100 && r.integrity > 0 && !r.driving && !r.outside && r.ending == -1 &&
           r.p.x >= 36 && r.p.x <= 1012 + 255 * (r.count - 4) && !(r.crew & ~((1 << (CrewLimit + 1)) - 2)) &&
           r.bands >= 0 && r.bands <= 3 && r.water >= 0 && r.water <= 9 && r.dial >= 0 && r.dial < 100 &&
           r.ranged >= 0 && r.ranged <= 2 && r.pendulum >= 0 && r.pendulum <= 3;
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
    bool ok = write(p, g.r, valid(p, old), 3);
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
    g.rescue = {};
    g.liftTo = g.elevator = Ground;
    g.combat = {};
    g.lab = {};
    g.sand = {};
    g.clean = false;
    g.guide = 960;
    g.branch = g.replyTicks = g.swim = g.climb = g.stunned = g.lure = g.hitDelay = g.attackTime = g.lockTime =
        g.targetX = 0;
    g.fault = -1;
    g.shadeX = 0;
    g.claws = g.glare = 0;
    g.emergency = false;
    g.open(s.arrival ? Page::Arrival : Page::Play);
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
