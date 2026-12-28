#include "game.hpp"
#include <windows.h>
#include <fstream>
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
template <class T> bool read(const fs::path &path, T &v) {
    std::ifstream in(path, std::ios::binary);
    Header h{};
    T temp{};
    if (!in.read(reinterpret_cast<char *>(&h), sizeof(h)) || h.magic != Header{}.magic || h.version != 1 ||
        h.size != sizeof(T) || !in.read(reinterpret_cast<char *>(&temp), sizeof(temp)) ||
        digest(temp) != h.check || in.peek() != EOF)
        return false;
    v = temp;
    return true;
}
template <class T> bool write(const fs::path &path, const T &v, bool backup) {
    Header h;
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
bool valid(const fs::path &f, Run &r) {
    return read(f, r) && r.station >= 0 && r.station <= 6 && r.mode >= 0 && r.mode <= Challenge &&
           r.step >= 0 && r.hp > 0 && r.hp <= 100 && r.integrity > 0 && !r.driving && !r.outside &&
           r.ending == -1 && r.p.x >= 36 && r.p.x <= 1012;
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
    bool ok = write(p, g.r, valid(p, old));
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
