// TWRPG boss damage recorder. 32-bit DLL renamed to .mix; Warcraft III 1.28.5.7680.
// It only reads the game. It never creates script handles and never changes a value other players also have.
#include <windows.h>
#include <intrin.h>
#include <math.h>
#include <stdio.h>
#include <stdarg.h>
#include <stdlib.h>
#include <string.h>
#include "tables.h"
#include "formulas.h"
#include "names.h"
#include "shared.h"
struct NamePair { char a[4], b[4]; };       // map079a.h, map079b.h: what a later map calls something of 0.78g
#include "map079a.h"
#include "map079b.h"
typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32;
#define VERSION "v1.1.1"
template<class T, int N> constexpr int Count(T(&)[N]) { return N; }
static u8* g_game; static char g_dir[MAX_PATH]; static CRITICAL_SECTION g_cs; static DWORD g_main;
static bool g_dirty = true; struct Lock { Lock() { EnterCriticalSection(&g_cs); } ~Lock() { LeaveCriticalSection(&g_cs); } };
static bool Bad(const void* p, size_t n) { if ((u32)p < 0x10000) return true; __try { volatile u8 a = *(const u8*)p; a = ((const u8*)p)[n - 1]; } __except (1) { return true; } return false; }
static u32 Code4(const char* s) { return (u32)(u8)s[0] << 24 | (u32)(u8)s[1] << 16 | (u32)(u8)s[2] << 8 | (u8)s[3]; }
static void Id4(u32 id, char* o) { for (int i = 0; i < 4; i++) { o[i] = (char)(id >> (24 - 8 * i)); if (o[i] < 32 || o[i] > 126 || o[i] == '"' || o[i] == '\\') o[i] = '-'; } o[4] = 0; if (!id) o[0] = 0; }

// ------------------------------------------------------------------------------------------------ files, log
#ifdef DEBUGLOG
static ULONG64 g_logCyc; struct LogTime { ULONG64 a; LogTime() { QueryThreadCycleTime(GetCurrentThread(), &a); } ~LogTime() { ULONG64 b; QueryThreadCycleTime(GetCurrentThread(), &b); g_logCyc += b - a; } };
#endif
static void Log(const char* f, ...)
{
#ifdef DEBUGLOG
    LogTime lt;
    char b[1400]; SYSTEMTIME t; GetLocalTime(&t); int n = _snprintf(b, 40, "%02u:%02u:%02u.%03u ", t.wHour, t.wMinute, t.wSecond, t.wMilliseconds);
    va_list a; va_start(a, f); int m = _vsnprintf(b + n, sizeof b - n - 3, f, a); va_end(a); if (m < 0) m = sizeof b - n - 3; n += m; b[n++] = '\r'; b[n++] = '\n';
    char p[MAX_PATH + 40]; sprintf(p, "%sTWRPGBossDamage_debug.log", g_dir);
    HANDLE h = CreateFileA(p, FILE_APPEND_DATA, 3, 0, OPEN_ALWAYS, 0, 0); if (h != INVALID_HANDLE_VALUE) { DWORD w; WriteFile(h, b, n, &w, 0); CloseHandle(h); }
#endif
}
static bool WriteTo(const char* name, const char* d, int n, bool append)          // share mode 1: two Warcrafts never write into one file at the same moment. The live file is tried again at the next look, a finished fight waits here for its turn (half a second at most)
{
    char p[MAX_PATH + 40]; sprintf(p, "%s%s", g_dir, name); HANDLE h = INVALID_HANDLE_VALUE; for (int i = 0; i < (append ? 20 : 1); i++) { if (i) Sleep(25); h = CreateFileA(p, append ? FILE_APPEND_DATA : GENERIC_WRITE, 1, 0, OPEN_ALWAYS, 0, 0); if (h != INVALID_HANDLE_VALUE) break; }          // not emptied first: a game that is closed right here would leave an empty file
    if (h == INVALID_HANDLE_VALUE) { static int told; if (told < 20) { told++; Log("%s: cannot be written now (error %u)", name, GetLastError()); } return false; }
    DWORD w = 0; bool ok = WriteFile(h, d, n, &w, 0) && w == (DWORD)n; if (ok && !append && !SetEndOfFile(h)) { static int told; if (told < 20) { told++; Log("%s: the old end could not be cut off (error %u)", name, GetLastError()); } ok = false; } CloseHandle(h); return ok;
}
// Who writes the live file. A closed Warcraft can stay in the background for a while (or for good) with its fight still open: without this its recorder would go on writing the old fight over the new game's.
// The newest Warcraft of this folder owns the file; when it is gone, an older one takes over only if its game goes on (not one that is stuck).
struct Owner { volatile LONG pid; volatile DWORD born, tick, others; }; static Owner* g_own; static DWORD g_pid, g_born; static bool g_shut, g_mine, g_plays;       // g_shut: this Warcraft has no window any more; g_plays: a game is on and its clock runs
static char g_loaded[24];
static void OwnFile()
{
    u32 h = 2166136261u; for (const char* s = g_dir; *s; s++) { h ^= (u8)(*s >= 'A' && *s <= 'Z' ? *s + 32 : *s); h *= 16777619u; } char n[48]; sprintf(n, "Local\\TWRPGBossDamage_%08X", h); g_pid = GetCurrentProcessId(); g_born = GetTickCount();
    SYSTEMTIME t; GetLocalTime(&t); sprintf(g_loaded, "%04u-%02u-%02uT%02u:%02u:%02u", t.wYear, t.wMonth, t.wDay, t.wHour, t.wMinute, t.wSecond);
    HANDLE m = CreateFileMappingA(INVALID_HANDLE_VALUE, 0, PAGE_READWRITE, 0, sizeof(Owner), n); if (m) g_own = (Owner*)MapViewOfFile(m, FILE_MAP_ALL_ACCESS, 0, 0, sizeof(Owner)); if (!g_own) { Log("no shared memory (error %u): writes the live file without asking", GetLastError()); return; }          // the mapping stays open as long as the game lives
    if (g_own->pid && g_own->pid != (LONG)g_pid) Log("another Warcraft (process %u) had the live file, %u ms ago: this newer one takes it", g_own->pid, GetTickCount() - g_own->tick); g_own->tick = g_born; g_own->born = g_born; InterlockedExchange(&g_own->pid, (LONG)g_pid); g_mine = true;
}
static bool Mine()          // asked at every look (4 times a second), so the owner's tick is never old while it lives
{
    if (!g_own) return true; DWORD now = GetTickCount(); LONG p = g_own->pid; bool me = p == (LONG)g_pid;
    if (!me && !g_shut && ((int)(g_born - g_own->born) >= 0 || (g_plays && (!p || now - g_own->tick > 5000))) && InterlockedCompareExchange(&g_own->pid, (LONG)g_pid, p) == p) { g_own->born = g_born; me = true; Log("live file taken over from process %d", p); }
    if (me) g_own->tick = now; else g_own->others = now | 1; if (me != g_mine) { g_mine = me; g_dirty = true; Log(me ? "this Warcraft writes the live file" : "a newer Warcraft writes the live file now"); } return me;
}
static bool Others() { static DWORD from; DWORD now = GetTickCount(); if (!g_own || !g_own->others || now - g_own->others > 3000) { from = 0; return false; } if (!from) from = now | 1; return now - from > 10000; }          // an older Warcraft is still there, for longer than closing takes
static void LetGo() { if (g_own) InterlockedCompareExchange(&g_own->pid, 0, (LONG)g_pid); }
static bool NoWindow()          // asked once a second: the game's window was there and has been gone for 3 s, so this Warcraft was closed and only its process is left
{
    static bool seen; static int gone; HWND w = 0; DWORD p = 0; while ((w = FindWindowExA(0, w, "Warcraft III", 0)) != 0) { GetWindowThreadProcessId(w, &p); if (p == GetCurrentProcessId()) { if (!seen) Log("game window %p", w); seen = true; gone = 0; return false; } } return seen && ++gone >= 3;
}
struct Out {        // a text buffer that stops at its limit
    char* b; int n, cap; bool full;
    void f(const char* s, ...) { if (cap - n < 600) { full = true; return; } va_list a; va_start(a, s); int m = _vsnprintf(b + n, cap - n - 1, s, a); va_end(a); if (m < 0) full = true; else n += m; b[n] = 0; }
    void q(const char* s) { if (cap - n < 300) { full = true; return; } b[n++] = '"'; for (int k = 0; s && *s && k < 79; s++, k++) { if (*s == '"' || *s == '\\') b[n++] = '\\'; b[n++] = (u8)*s < 32 ? ' ' : *s; } b[n++] = '"'; b[n] = 0; }
};
static void Commas(u32 v, char* o) { char t[16]; int n = sprintf(t, "%u", v), k = 0; for (int i = 0; i < n; i++) { if (i && (n - i) % 3 == 0) o[k++] = ','; o[k++] = t[i]; } o[k] = 0; }
static void Strip(const char* s, char* o, int cap)          // removes the colour codes
{
    int n = 0; if (s) while (*s && n < cap - 1) {
        if (*s == '|') { char c = s[1] | 32; if (c == 'r' || c == 'n') { s += 2; continue; } if (c == 'c') { s += 2; for (int i = 0; i < 8 && *s; i++) s++; continue; } }
        o[n++] = *s++; }
    while (n > 0 && o[n - 1] == ' ') n--; o[n] = 0;
}
static u32 U(double v) { return v <= 0 ? 0 : v >= 4294967295.0 ? 4294967295u : (u32)(v + .5); }

// ------------------------------------------------------------------------------------------------ bosses and phases (TWRPGBossPhases.ini)
enum { NB = 6, NP = 8, NA = 4, PL = 12, ADDS = 8, TRAIN = 5 };
static int g_white[PL]; static signed char g_mainStat[PL];       // 1 Str, 2 Agi, 3 Int
struct Phase { char name[24]; float end; int life; int mana; };
struct Boss { const char* name; u32 type[6]; int lives, nph; Phase ph[NP]; int first[5]; u32 lifeType[4][6]; bool byType; int nadd; struct { char name[32]; u32 type[6]; } add[NA]; };
static Boss g_boss[NB] = { { "Duke Lazarus", { 'h08K', 'h08L' } }, { "Gaia", { 'h09B' } }, { "Arcane Construct", { 'h09V' } }, { "Styrix", { 'h0A1', 'h0A2' } }, { "Kamael", { 'h0AB', 'h0AG' } }, { "Training Dummy", { 'nfbr' } } };
static int g_showDealt; static volatile bool g_save = true; static char n_script[64], n_source[96], n_item[96], n_timer[32], n_combat[32], n_stat[400];
static int Types(const char* s, u32* o) { int n = 0; while (n < 6) { while (*s == ' ' || *s == ',') s++; if (strlen(s) < 4) break; o[n++] = Code4(s); s += 4; } return n; }
static void AddUnit(int b, const char* name, const char* types) { Boss& B = g_boss[b]; if (B.nadd >= NA) return; strcpy(B.add[B.nadd].name, name); if (Types(types, B.add[B.nadd].type)) B.nadd++; }
static void SaveSetting()          // SaveHistory=0 in TWRPG_BossDamage_settings.txt: no history file, no report, and the live file is emptied when Warcraft closes. Looked at again when the file was changed (the page has a switch for it), never while the game closes.
{                                  // Its own .txt since 1.0.1: Chrome and Edge hide .ini files from pages (dangerous file type), so nobody ever saw the switch. Made once, when the recorder starts, with the value 1.0.0 had in the .ini
    char p[MAX_PATH + 40]; sprintf(p, "%sTWRPG_BossDamage_settings.txt", g_dir); WIN32_FILE_ATTRIBUTE_DATA a; static FILETIME was; static bool read, made;
    if (!made) { made = true; char q[MAX_PATH + 40], t[400]; sprintf(q, "%sTWRPGBossPhases.ini", g_dir); int v = GetPrivateProfileIntA("Options", "SaveHistory", 1, q) != 0;
        HANDLE h = CreateFileA(p, GENERIC_WRITE, 0, 0, CREATE_NEW, 0, 0); if (h != INVALID_HANDLE_VALUE) { DWORD w; int n = sprintf(t, "; SaveHistory=1: every boss fight is saved. SaveHistory=0: nothing is kept, no history and no report;\r\n; fights are only shown live until Warcraft closes. Works at once. The page's \"Save fights\" switch writes it here.\r\n[Options]\r\nSaveHistory=%d\r\n", v); WriteFile(h, t, n, &w, 0); CloseHandle(h); } }
    if (!GetFileAttributesExA(p, GetFileExInfoStandard, &a)) return; if (read && !CompareFileTime(&a.ftLastWriteTime, &was)) return;
    was = a.ftLastWriteTime; read = true; bool on = GetPrivateProfileIntA("Options", "SaveHistory", 1, p) != 0; if (on != g_save) { g_save = on; g_dirty = true; Log(on ? "fights are saved" : "fights are not saved (SaveHistory=0)"); }
}
static void LoadIni()
{
    AddUnit(4, "Sacred Guardian", "h0AD"); AddUnit(4, "Sword of Judgment", "h0AF,h0AH"); AddUnit(0, "Blood Baron", "h08M"); AddUnit(0, "Servant of Blood", "h08P"); AddUnit(0, "Vampiric Monstrosity", "h08Q"); AddUnit(0, "Spike", "h08R");
    AddUnit(1, "Large Spirit Bomb", "h09G"); AddUnit(1, "Spirit Bomb", "h09F"); AddUnit(1, "Life Sucker", "h09D"); AddUnit(1, "Venom Spitter", "h09C"); AddUnit(2, "Orb of Purification", "h09W"); AddUnit(3, "Soul Lantern", "h0A3"); AddUnit(3, "Evil Soul", "h0A4");
    char p[MAX_PATH + 40], v[512], k[32]; sprintf(p, "%sTWRPGBossPhases.ini", g_dir);
    if (GetFileAttributesA(p) != INVALID_FILE_ATTRIBUTES && GetPrivateProfileIntA("File", "Version", 1, p) < 12) { sprintf(v, "%s.old", p); MoveFileExA(p, v, MOVEFILE_REPLACE_EXISTING); Log("phases file upgraded (old one kept as .ini.old)"); }
    HANDLE h = CreateFileA(p, GENERIC_WRITE, 0, 0, CREATE_NEW, 0, 0); if (h != INVALID_HANDLE_VALUE) { DWORD w; WriteFile(h, kIni, sizeof kIni - 1, &w, 0); CloseHandle(h); }
    g_showDealt = GetPrivateProfileIntA("Options", "ShowDealt", 0, p);
    GetPrivateProfileStringA("Script", "Names", "", n_script, sizeof n_script, p); GetPrivateProfileStringA("Script", "SourceNames", "", n_source, sizeof n_source, p); GetPrivateProfileStringA("Script", "ItemNames", "", n_item, sizeof n_item, p);
    GetPrivateProfileStringA("Script", "HitTimerFn", "Ebf", n_timer, sizeof n_timer, p); GetPrivateProfileStringA("Script", "CombatName", "Cb", n_combat, sizeof n_combat, p); GetPrivateProfileStringA("Script", "StatNames", "", n_stat, sizeof n_stat, p);
    for (int b = 0; b < NB; b++) {
        Boss& B = g_boss[b]; int lives = GetPrivateProfileIntA(B.name, "Lives", 1, p); u32 t[6] = { 0 };
        if (GetPrivateProfileStringA(B.name, "Types", "", v, sizeof v, p) > 3 && Types(v, t)) memcpy(B.type, t, sizeof t);
        bool own = false; for (int i = 1; i <= NA; i++) {
            sprintf(k, "Add%d", i); if (!GetPrivateProfileStringA(B.name, k, "", v, sizeof v, p)) continue;
            char* c = strchr(v, ':'); if (!c) continue; *c++ = 0; v[31] = 0; if (!own) { memset(B.add, 0, sizeof B.add); B.nadd = 0; own = true; } AddUnit(b, v, c); }
        B.lives = lives < 1 ? 1 : lives > 3 ? 3 : lives; B.nph = 0;
        for (int l = 1; l <= B.lives; l++) {
            B.first[l] = B.nph; sprintf(k, "Life%dTypes", l); if (GetPrivateProfileStringA(B.name, k, "", v, sizeof v, p) > 3 && Types(v, B.lifeType[l])) B.byType = true;
            sprintf(k, "Life%d", l); GetPrivateProfileStringA(B.name, k, "", v, sizeof v, p);
            for (char* s = strtok(v, ","); s && B.nph < NP; s = strtok(0, ",")) {
                while (*s == ' ') s++; if (!*s) continue; Phase& P = B.ph[B.nph++]; memset(&P, 0, sizeof P); P.life = l; char* c = strrchr(s, ':'); if (c) { *c++ = 0; while (*c == ' ') c++; if (!_strnicmp(c, "mana", 4)) P.mana = 1; else P.end = (float)atof(c); }
                int n = (int)strlen(s); while (n && s[n - 1] == ' ') s[--n] = 0; strncpy(P.name, s, 23); }
            if (B.first[l] == B.nph && B.nph < NP) { Phase& P = B.ph[B.nph++]; memset(&P, 0, sizeof P); P.life = l; if (l == 1) strcpy(P.name, "Fight"); else sprintf(P.name, "Life %d", l); } }
        B.first[B.lives + 1] = B.nph; Log("phases for %s: %d lives, %d phases", B.name, B.lives, B.nph); }
}
static int BossOf(u32 t) { for (int b = 0; b < NB; b++) for (int i = 0; i < 6 && g_boss[b].type[i]; i++) if (g_boss[b].type[i] == t) return b; return -1; }
static int AddOf(u32 t, int* a) { for (int b = 0; b < NB; b++) for (int k = 0; k < g_boss[b].nadd; k++) for (int i = 0; i < 6 && g_boss[b].add[k].type[i]; i++) if (g_boss[b].add[k].type[i] == t) { *a = k; return b; } return -1; }
static int PhaseFor(int b, int life, float pct) { Boss& B = g_boss[b]; int r = -1; for (int i = 0; i < B.nph; i++) { if (B.ph[i].life != life) continue; r = i; if (B.ph[i].mana || pct > B.ph[i].end + .5f) return i; } return r < 0 ? 0 : r; }

// ------------------------------------------------------------------------------------------------ engine
struct CUnit; typedef int(__thiscall* fOwner)(CUnit*); typedef void(__thiscall* fHp)(CUnit*, float*); typedef int(__thiscall* fDamage)(CUnit*, float*, struct Ev*, void*, void*);
struct Ev { CUnit* src; int a[3]; float amount; u8 b14, b15, b16, flags; int c18, c1c, c20; };
static CUnit*(__fastcall* e_unit)(int); static int(__cdecl* e_loadInt)(int, int, int); static const char*(__fastcall* e_name)(u32, int); static u8*(__fastcall* e_inst)(int); static struct Var*(__thiscall* e_find)(void*, const char*);
static u8*(__fastcall* e_item)(void*); static void(__thiscall* e_state)(CUnit*, float*, int); static u8* e_ret; static fDamage o_damage;
static u8*(__thiscall* e_player)(void*, int); static const char*(__thiscall* e_pname)(void*);
static int(__cdecl* o_level)(int, u32); static int(__cdecl* o_udata)(int); static int(__cdecl* o_eval)(int); static int(__cdecl* o_addCond)(int, int); static void(__cdecl* o_setState)(int, int, float*); static int (__cdecl *o_addAb)(int, int), (__cdecl *o_remAb)(int, int);
static u32 TypeOf(CUnit* u) { return *(u32*)((u8*)u + 0x30); }
static int OwnerOf(CUnit* u) { return u ? ((fOwner)(*(void***)u)[0xEC / 4])(u) : -1; }
static float HpOf(CUnit* u) { float v = 0; ((fHp)(*(void***)u)[0x12C / 4])(u, &v); return v; }
static void* GameObj() { return g_game ? *(void**)(g_game + 0xD305E0) : 0; }
static u8* Trampoline(u32 rva, const u8* want, int n, int size, void* hook, const char* what)     // chains to another mod's hook if one is there
{
    u8* f = g_game + rva; u8* t = (u8*)VirtualAlloc(0, 32, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE); DWORD o; if (!t) return 0;
    if (f[0] == 0xE9) { t[0] = 0xE9; *(int*)(t + 1) = (int)(f + 5 + *(int*)(f + 1) - (t + 5)); }
    else { if (memcmp(f, want, n)) { Log("%s: code bytes differ, not hooked", what); VirtualFree(t, 0, MEM_RELEASE); return 0; } memcpy(t, f, size); t[size] = 0xE9; *(int*)(t + size + 1) = (int)(f + size - (t + size + 5)); }
    bool chain = f[0] == 0xE9; if (!VirtualProtect(f, size, PAGE_EXECUTE_READWRITE, &o)) return 0;
    *(void**)&t[24] = f; if (what[0] == 'S') o_setState = (void(__cdecl*)(int, int, float*))t; else if (what[0] == 'L') o_level = (int(__cdecl*)(int, u32))t; else if (what[0] == 'U') o_udata = (int(__cdecl*)(int))t; else if (what[0] == 'E') o_eval = (int(__cdecl*)(int))t; else if (what[0] == '+') o_addAb = (int(__cdecl*)(int, int))t; else if (what[0] == '-') o_remAb = (int(__cdecl*)(int, int))t; else o_addCond = (int(__cdecl*)(int, int))t;
    *(int*)(f + 1) = (int)((u8*)hook - (f + 5)); f[0] = 0xE9; if (!chain) for (int i = 5; i < size; i++) f[i] = 0x90;
    VirtualProtect(f, size, o, &o); FlushInstructionCache(GetCurrentProcess(), f, size); Log("%s hooked%s", what, chain ? " (on top of another mod's hook)" : ""); return t;
}
static bool CodeIs(u32 rva, const char* b, int n, bool hookOk = true) { const u8* f = g_game + rva; return (hookOk && f[0] == 0xE9) || !memcmp(f, b, n); }

// game clock in ms: stops while the game is paused
static u32 c_ms, c_tick; static float c_last = -1; static bool c_real, c_init, c_paused;
static double GameSec(double* lap = 0)      // seconds since this game began, -1 = not readable. The engine's clock starts again every 300 s (+0x48) and counts the laps (+0x44)
{
    u8* a = g_game ? *(u8**)(g_game + 0xD04438) : 0; if (!a || !(a = *(u8**)(a + 0x40))) return -1; float f = *(float*)(a + 0x40), p = *(float*)(a + 0x48); u32 n = *(u32*)(a + 0x44);
    if (!(f >= 0 && f < 1e7f)) return -1; if (!(p >= 1 && p < 1e6f) || n > 100000) return -1; if (lap) *lap = p; return (double)n * p + f;
}
// A new game can get the old one's address (and its script too): then only the clock tells, it starts at 0 again. Everything looked up in the old game must be forgotten at once.
static volatile LONG g_again; static int g_gameNo, g_vmNo;
static bool SameGame()     // on the game's own thread: are the script variables still those of the running game?
{
    static void* g0; static double s0; static int no; double lap = 300; void* g = GameObj(); double s = GameSec(&lap);
    if (g && g == g0 && s >= 0 && s < s0 - .5 && no == g_gameNo) {
        if (s0 - s > lap - 1 && s0 - s < lap + .01 && s0 - (int)(s0 / lap) * lap > lap - 1) return !g_again && g_gameNo == g_vmNo;       // the clock began a new lap that is not counted yet
        g_again = 1; Log("the game clock went back from %.2f to %.2f s: a new game at the same address", s0, s); }
    g0 = g; if (s >= 0) s0 = s; no = g_gameNo; return !g_again && g_gameNo == g_vmNo;
}
static u32 Clock()
{
    u32 now = GetTickCount(); float f = -1; if (g_game) { u8* a = *(u8**)(g_game + 0xD04438); if (a && (a = *(u8**)(a + 0x40))) f = *(float*)(a + 0x40); } bool ok = f >= 0 && f < 1e7f;
    if (!c_init) { c_init = true; c_ms = 1000; c_tick = now; c_last = ok ? f : -1; return c_ms; }
    u32 d = now - c_tick; if (ok && c_last >= 0 && f >= c_last) { float g = (f - c_last) * 1000; if (g <= (float)d + 5000) d = (u32)(g + .5f); }
    c_ms += d; c_tick = now; c_last = ok ? f : -1; c_real = !ok; return c_ms;
}

#ifdef DEBUGLOG
struct Cost { double us; u32 n; u32 max; }; static Cost g_cost[9]; static double g_qf;       // 0 hits, 1 snapshots, 2 polling, 3 script calls
static double CycleUs()       // microseconds per processor cycle, measured once
{ LARGE_INTEGER f, a, b; QueryPerformanceFrequency(&f); QueryPerformanceCounter(&a); unsigned long long c = __rdtsc(); do QueryPerformanceCounter(&b); while (b.QuadPart - a.QuadPart < f.QuadPart / 500); return (b.QuadPart - a.QuadPart) * 1e6 / f.QuadPart / (double)(__rdtsc() - c); }
struct Timer { int i; ULONG64 a, l; Timer(int k) : i(k) { if (!g_qf) g_qf = CycleUs(); l = g_logCyc; QueryThreadCycleTime(GetCurrentThread(), &a); } ~Timer() { ULONG64 b; QueryThreadCycleTime(GetCurrentThread(), &b); double u = (b - a - (g_logCyc - l)) * g_qf; g_cost[i].us += u; g_cost[i].n++; if (u > g_cost[i].max) g_cost[i].max = (u32)u; } };
#define TIMED(k) Timer _t(k)
#else
#define TIMED(k)
#endif
// ------------------------------------------------------------------------------------------------ script variables of the map
struct JArr { int a[2]; u32 size; union { int* i; float* r; }; };
struct Var { int pad[5]; const char* name; u8* code; u32 type; union { int i; float r; JArr* arr; }; };
#define VARS(X) X(P,"P",0) X(UC,"UC",1) X(AG,"A_G",1) X(WP,"WP",1) X(Bd,"Bd",1) X(Ge,"Ge",1) X(Gp,"Gp",1) X(cs,"cs",1) X(Ew,"Ew",1) X(J,"J",0) X(QG,"QG",0) X(BC,"BC",1) X(BYr,"BYr",1) \
  X(JV,"JV",0) X(AA,"A_A",1) X(AOO,"AOO",1) X(AOP,"AOP",1) X(Bar,"Bar",1) X(UY,"UY",1) X(Cb,"Cb",1) \
  X(E3,"E3",1) X(ex,"ex",1) X(ol,"ol",1) X(yh,"yh",1) X(bd,"bd",1) X(Ou,"Ou",1) X(AOQ,"AOQ",1) X(AOR,"AOR",1) X(CAy,"CAy",0) X(Aqo,"Aqo",1) X(BX,"BX",1) X(Aqp,"Aqp",1) X(YR,"YR",1) X(sT,"sT",1) \
  X(lz,"lz",1) X(Fn,"Fn",1) X(jc,"jc",1) X(Ax,"Ax",1) X(AH,"AH",1) X(By,"By",1) X(AOV,"AOV",0) X(F,"F",1) X(k,"k",1) X(AB,"AB",1) X(hZ,"hZ",1) X(NN,"NN",1) X(OA,"OA",1) X(Ba1,"Ba1",1) \
  X(zE,"zE",1) X(hQ,"hQ",1) X(jS,"jS",1) X(tA,"tA",1) X(tB,"tB",1) X(ANZ,"ANZ",1) X(cp,"cp",1) X(ag,"ag",1) X(A9F,"A9F",1) X(A9G,"A9G",1) X(A_B,"A_B",1) X(A_C,"A_C",1) X(zV,"zV",1) X(zW,"zW",1) X(Fy,"Fy",1) X(Ap,"Ap",1) X(zG,"zG",1) X(AaV,"AaV",1) X(ANq,"ANq",1) X(BR,"BR",1) X(Dv,"Dv",1) \
  X(JW,"JW",1) X(EZ,"EZ",1) X(N6,"N6",1) X(Mm,"Mm",1) X(Pa,"Pa",1) X(df,"df",1) X(zM,"zM",1) X(Xk,"Xk",1) X(Ra,"Ra",1) X(i9,"i9",1) X(dg,"dg",1) X(dh,"dh",1) X(di,"di",1) X(cg,"cg",1) X(GK,"GK",1) X(Gj,"Gj",1) X(Hz,"Hz",1) X(WO,"WO",1) X(Ic,"Ic",1) X(GR,"GR",1) X(et,"et",1) X(cf,"cf",1) X(ANW,"ANW",1) X(ANX,"ANX",1) X(ANY,"ANY",1) X(o7,"o7",1) X(o6,"o6",1) X(o5,"o5",1) X(jT,"jT",1) X(o4,"o4",1) X(BZw,"BZw",1) X(BZx,"BZx",1) X(BZy,"BZy",1) X(BZu,"BZu",1) X(BZv,"BZv",1) X(A9I,"A9I",1) X(AsI,"AsI",1) X(A9J,"A9J",1) X(AsJ,"AsJ",1) X(AsK,"AsK",1) X(AsL,"AsL",1) X(AN,"AN",0) \
  X(MP,"MP",1) X(Ng,"Ng",1) X(jR,"jR",1) X(CAH,"CAH",1) X(C8,"C8",1) X(zq,"zq",0) X(bz,"bz",1) X(uq,"uq",1) X(BFV,"BFV",1) X(Bh1,"Bh1",1) X(Bm0,"Bm0",1) X(Bm2,"Bm2",1) X(Bm4,"Bm4",1) X(Bm6,"Bm6",1)
#define X(id,name,arr) V_##id,
enum { VARS(X) V_N };
#undef X
#define X(id,name,arr) { name, arr },
static struct { const char* name; int arr; } kVar[] = { VARS(X) };
#undef X
// All tables and the page use the script names of map 0.78g; later maps (the same script, scrambled anew each time) are translated where their names come in (map079a.h, map079b.h, made by make_map.py)
static const struct MapNames { const char* ver; const NamePair* var; int nvar; const NamePair* fn; int nfn; } kMaps[] = { { "0.78g" }, { "0.79a", kVar79, Count(kVar79), kFn79, Count(kFn79) }, { "0.79b", kVar79b, Count(kVar79b), kFn79b, Count(kFn79b) } };
static int g_map;       // the running map: its place in kMaps
static const char* Pair(const NamePair* t, int n, const char* s) { int a = 0, b = n - 1; while (a <= b) { int m = (a + b) / 2, c = strcmp(t[m].a, s); if (!c) return t[m].b; if (c < 0) a = m + 1; else b = m - 1; } return s; }
static const char* VarHere(const char* s, int map) { return s[0] ? Pair(kMaps[map].var, kMaps[map].nvar, s) : s; }        // a variable of 0.78g: its name in that map
static const char* FnWas(const char* s) { return Pair(kMaps[g_map].fn, kMaps[g_map].nfn, s); }                       // a function of the running map: its name in 0.78g
static Var* g_v[V_N]; static void *g_vm, *g_vmGame; static u8* g_vmBase; static bool g_vars, g_src, g_items, g_stats, g_crit; static u32 g_nextTry; static int g_boxFmt = 0; static u32* g_codeBase;
#define I(id) (g_v[V_##id]->i)
#define A(id, n) AI(g_v[V_##id], n)
#define R(id, n) AR(g_v[V_##id], n)
static inline int AI(Var* v, int n) { JArr* a = v ? v->arr : 0; return a && (u32)n < a->size ? a->i[n] : 0; }
static inline float AR(Var* v, int n) { JArr* a = v ? v->arr : 0; return a && (u32)n < a->size ? a->r[n] : 0.f; }
static void* VmNow() { u8* o = e_inst ? e_inst(5) : 0; void** l = o ? *(void***)(o + 0x90) : 0; return l ? l[1] : 0; }
static void ClearGameCaches(); static void NewGameTables(); static void FindNames(void* table);
static bool Js()            // are the script variables of this game's map known? looks them up when the game changes
{
    if (!e_find || !e_inst || GetCurrentThreadId() != g_main) return false; void* vm = VmNow(), *g = GameObj(); bool same = SameGame() && vm == g_vm && g == g_vmGame;
    if (vm && same && g_vars) return true;
    if (same && (int)(GetTickCount() - g_nextTry) < 0) return false;
    if (!same) { memset(g_v, 0, sizeof g_v); ClearGameCaches(); NewGameTables(); g_vmNo = g_gameNo; } g_vars = g_src = g_items = g_stats = false; g_vm = vm; g_vmGame = g; g_nextTry = GetTickCount() + 2000; if (!vm || !g) return false; TIMED(5);
    u8* o = e_inst(5); void** list = *(void***)(o + 0x90); static bool names = false; static char buf[4][400];
    if (!names) { names = true; struct { const char* s; int from, n; } o[] = { { n_script, V_P, 4 }, { n_source, V_Ge, 8 }, { n_item, V_JV, 6 }, { n_stat, V_E3, V_MP - V_E3 } };       // names of another map version, from the ini
        for (int i = 0; i < 4; i++) { strcpy(buf[i], o[i].s); int k = 0; for (char* s = strtok(buf[i], ", "); s && k < o[i].n; s = strtok(0, ", ")) kVar[o[i].from + k++].name = s; } kVar[V_Cb].name = n_combat; }
    __try { for (int m = 0; m < 8 && !g_vars; m++) {
        u8* v = (u8*)list[m]; if (Bad(v, 0x28A0)) continue; void* t = *(void**)(v + 0x285C); if (Bad(t, 0x28)) continue; int fit[Count(kMaps)] = {}, best = 0; for (int k = 0; k < Count(kMaps); k++) { for (int i = 0; i < V_N; i++) { Var* x = e_find(t, VarHere(kVar[i].name, k)); fit[k] += x && (kVar[i].arr ? x->type - 9 <= 4 : x->type - 4 <= 4); } if (fit[k] > fit[best]) best = k; }
        g_map = best; int miss = 0; if (!e_find(t, VarHere(kVar[V_P].name, g_map)) || !e_find(t, VarHere(kVar[V_UC].name, g_map))) continue;
        if (fit[g_map] < V_N - 1 && !n_script[0]) { static u32 said; if (said != g_gameNo + 1) { said = g_gameNo + 1; Log("script variables: this map fits none of the known ones (best %s, %d of %d): left alone", kMaps[g_map].ver, fit[g_map], V_N); } continue; }      // a known map fits completely (one name may be another in the ini: Combat); in an unknown one many names exist by chance (0.79b with those of 0.79a: 108 of 125) and would give wrong numbers
        for (int i = 0; i < V_N; i++) { Var* x = e_find(t, VarHere(kVar[i].name, g_map)); if (x && (kVar[i].arr ? x->type - 9 > 4 : x->type - 4 > 4)) { Log("script variable %s: unexpected type %u", kVar[i].name, x->type); x = 0; } if (!x) { Log("script variable %s: not found", kVar[i].name); miss++; } g_v[i] = x; }
        auto all = [](int a, int b) { for (int i = a; i <= b; i++) if (!g_v[i]) return false; return true; };
        g_vars = all(V_P, V_WP); if (!g_vars) continue; g_vmBase = v; g_codeBase = 0; g_src = all(V_Bd, V_BYr) && e_loadInt; g_items = g_src && all(V_JV, V_UY); g_stats = g_items && all(V_E3, V_AN); g_crit = g_stats && all(V_MP, V_N - 1); if (g_stats) FindNames(t);
        Log("map script variables found (map %s, VM %d): kinds %d, sources %d, items %d, combat %d, contributions %d; %d missing", kMaps[g_map].ver, m, g_vars, g_src, g_items, !!g_v[V_Cb], g_stats, miss); } } __except (1) { Log("script variables: exception"); g_vars = g_src = g_items = g_stats = false; }
    return g_vars;
}
static int LI(int t, int a, int b) { return e_loadInt(t, a, b); }
static const char* GameName(u32 id, int how = 7) { TIMED(how); const char* n = e_name && id > 0xFFFFFF ? e_name(id, 0) : 0; return Bad(n, 1) ? "" : n; }       // slow: only ask once per thing

// ------------------------------------------------------------------------------------------------ damage sources of this game ("slots")
enum { MAXS = 1023 }; struct Slot { int k; u32 id; int parent; bool ask; char name[48]; }; static Slot g_slot[MAXS + 1]; static int g_nslot = 1, g_nask;       // ask: the game must still be asked for the name (done in Warm, one at a time, never during a hit)
static int OverLimit() { for (int i = 1; i < g_nslot; i++) if (g_slot[i].k == 6) return i; if (g_nslot > MAXS) return 0; Slot& s = g_slot[g_nslot]; s.k = 6; s.id = 0; s.parent = 0; s.ask = false; strcpy(s.name, "Over the source limit"); return g_nslot++; }
static int SlotOf(int k, u32 id, int parent = 0, const char* name = 0)
{
    for (int i = 1; i < g_nslot; i++) if (g_slot[i].k == k && g_slot[i].id == id && g_slot[i].parent == parent) return i; if (g_nslot >= MAXS) return OverLimit();
    Slot& s = g_slot[g_nslot]; s.k = k; s.id = id; s.parent = parent; s.ask = false; s.name[0] = 0; const char* n = name && name[0] ? name : k == 4 ? "Basic Attack" : k == 0 ? "Other damage" : 0; if (n) Strip(n, s.name, 48); else if (id > 0xFFFFFF) { s.ask = true; g_nask++; } return g_nslot++;
}

// ------------------------------------------------------------------------------------------------ contributors: what raised (or lowered) a hit
enum { C_DEBUFF = 1, C_BUFF, C_ITEM, C_ONHIT, C_CRIT, C_BASE, C_PASSIVE, C_ARMOR, C_STAT, C_OWN, C_TSTAT, C_TBONUS };       // C_STAT: main stat and attack power an item gives, C_OWN: hits an item makes itself, C_TSTAT / C_TBONUS: stats and bonuses an item gives only for a time (stacks, actives)
 enum { ON_BOSS = 1, ON_HERO };
struct Ctb { u8 kind, on; signed char by; bool ask; u32 id; char name[48]; }; enum { MAXC = 1000 }; static Ctb g_ctb[MAXC]; static int g_nctb = 1; struct Give { short str, agi, in, main; int atk, hp, mana; short dmg, el[7]; }; static Give g_give[MAXC];      // what an item gives, for the page
// One contributor can act in several ways ("effects"): by a list of the damage formula (1-10, see kList), by stats, or by a hit or a hit bonus of its own (then the script function's name tells which)
enum { FX_STAT = 11, FX_PERIODIC = 20, FX_PROC, FX_CRIT, FX_CRITDMG, FX_ELEM = 24, FX_HIT = 31, FX_FN = 32, MAXFN = 400, FX_ITEM = 0x1FF, HG = 26, FX_HERO = 448 };       // FX_ITEM: the whole item, everything it does together
static char g_fn[MAXFN][12]; static int g_nfn; static float g_fxv[MAXC][FX_FN][2];       // smallest and largest size seen in this game, in %; stats: main stat
enum { OT_ATKP, OT_ATK, OT_HPP, OT_HP, OT_N }; static float g_oth[MAXC][OT_N][PL + 1][2];          // the same for what a contributor gives beside main stat, as the hits had it: attack power in %, attack power, HP in %, HP (the last row: all players together)
static float g_fxp[MAXC][FX_FN][PL][2]; static int g_hp = -1;          // the same for each player; g_hp: the player whose hit is being split
static int FnFx(const char* s) { if (!s || !*s) return FX_HIT; for (int i = 0; i < g_nfn; i++) if (!strncmp(g_fn[i], s, 11)) return FX_FN + i; if (g_nfn >= MAXFN) return FX_HIT; strncpy(g_fn[g_nfn], s, 11); g_fn[g_nfn][11] = 0; return FX_FN + g_nfn++; }
static void NoteFx(int c, int fx, double v, int pl = -2) { if ((u32)c >= MAXC || fx <= 0 || fx >= FX_FN || fabs(v) < 1e-3) return; if (pl == -2) pl = g_hp; if ((u32)pl < PL) { float* q = g_fxp[c][fx][pl]; if (q[0] == 0) q[0] = q[1] = (float)v; else { if (fabs(v) < fabs(q[0])) q[0] = (float)v; if (fabs(v) > fabs(q[1])) q[1] = (float)v; } }
    float* q = g_fxv[c][fx]; if (q[0] == 0 && q[1] == 0) { q[0] = q[1] = (float)v; return; } if (fabs(v) < fabs(q[0])) q[0] = (float)v; if (fabs(v) > fabs(q[1])) q[1] = (float)v; }

// Some bonuses carry a type: of all bonuses of one type in a list the game counts only the largest (e.g. main stat %: Aegis of Avalon 4 %, Aeon Sphere 3 %). Remembered for the page: which one held back which
struct Over { u16 win, lose; u8 list; float xl, xw; DWORD t; }; static Over g_over[256]; static int g_nover;
static u8 g_held[12]; static int g_nheld;          // which of them happened in the hit that is being taken apart
static void HeldNow(int i) { for (int k = 0; k < g_nheld; k++) if (g_held[k] == i) return; if (g_nheld < 12) g_held[g_nheld++] = (u8)i; }
static void NoteOver(int win, int lose, int list, double xl, double xw)
{ if (!g_ctb[win].id || !g_ctb[lose].id) return; for (int i = 0; i < g_nover; i++) { Over& o = g_over[i]; if (o.win == win && o.lose == lose && o.list == list) { HeldNow(i); o.t = GetTickCount(); if (fabs(xl) > fabs(o.xl)) o.xl = (float)xl; if (fabs(xw) > fabs(o.xw)) o.xw = (float)xw; return; } } if (g_nover < 256) HeldNow(g_nover), g_over[g_nover++] = { (u16)win, (u16)lose, (u8)list, (float)xl, (float)xw, GetTickCount() }; }
static int CtbOf(int kind, int on, u32 id, int by, const char* name = 0, bool make = true)      // make = false: only if it is already known (asks the game for nothing)
{
    for (int i = 1; i < g_nctb; i++) if (g_ctb[i].id == id && g_ctb[i].kind == kind && g_ctb[i].on == on && g_ctb[i].by == by) return i; if (!make) return 0; if (g_nctb >= MAXC - 1) { Ctb& o = g_ctb[MAXC - 1]; o.kind = C_PASSIVE; o.on = ON_HERO; o.by = -1; o.id = 0; o.ask = false; strcpy(o.name, "Over the limit"); return MAXC - 1; }
    Ctb& c = g_ctb[g_nctb]; c.kind = kind; c.on = on; c.by = by; c.id = id; c.ask = false; c.name[0] = 0; if (name) Strip(name, c.name, 48); else if (id > 0xFFFFFF) { c.ask = true; g_nask++; } if (!g_nctb) g_nctb = 1; memset(&g_give[g_nctb], 0, sizeof(Give)); memset(g_fxv[g_nctb], 0, sizeof g_fxv[0]); memset(g_fxp[g_nctb], 0, sizeof g_fxp[0]); memset(g_oth[g_nctb], 0, sizeof g_oth[0]); return g_nctb++;
}
// records ("StatModifier"): the owners of the stat bonuses. A snapshot, renewed on the main thread every 400 ms or when an unknown one appears.
enum { NI = 8192 }; static u16 r_ofStat[NI], r_buff[NI]; static u8 r_ix[NI]; static DWORD r_none[NI]; static u16 r_ctb[NI], r_next[NI], r_first[NI]; static int r_q[NI], r_n; static u32 r_tick; static void* r_vm; static bool r_ok, r_now;
static Var *v_buff[Count(kBuffVar)], *v_stat[Count(kStatArr)], *v_stage[Count(kStageArr)]; static bool g_names;       // the script variables of names.h
static Var* v_arm[5];       // armour of a physical hit: penetration list by hero, "the engine took the armour off already", amount without armour (known?, value), share of damage the target's armour lets through
static struct { Var *v, *idx, *flag; bool ok; u32 id; } s_sh[Count(kShared)];        // counters of the bonuses that are added straight to a shared number (shared.h)
static void FindNames(void* t)
{
    int miss = 0; for (int i = 0; i < Count(kShared); i++) { const SharedRow& r = kShared[i]; auto& q = s_sh[i]; q.ok = true; q.id = Code4(r.id); auto f = [&](const char* n) -> Var* { if (!n[0]) return 0; Var* x = e_find(t, VarHere(n, g_map)); if (!x || x->type - 9 > 4) { q.ok = false; return 0; } return x; }; q.v = f(r.var); q.idx = f(r.idx); q.flag = f(r.flag); miss += !q.ok; } if (miss) Log("shared bonuses: %d of %d counters not found", miss, Count(kShared));
    const char* an[5] = { "zG", "A_G", "AFg", "AFh", "ChI" }; for (int i = 0; i < 5; i++) { v_arm[i] = e_find(t, VarHere(an[i], g_map)); if (v_arm[i] && v_arm[i]->type - 9 > 4) v_arm[i] = 0; }
    auto look = [&](const NameRow* r, Var** v, int n, bool arr) { int k = 0; for (int i = 0; i < n; i++) { Var* x = e_find(t, VarHere(r[i].var, g_map)); v[i] = x && (arr ? x->type - 9 <= 4 : x->type - 4 <= 4) ? x : 0; k += !!v[i]; } return k; };
    int a = look(kBuffVar, v_buff, Count(kBuffVar), false), b = look(kStatArr, v_stat, Count(kStatArr), true), c = look(kStageArr, v_stage, Count(kStageArr), true);
    g_names = a == Count(kBuffVar) && b == Count(kStatArr) && c == Count(kStageArr); if (!g_names) Log("names: this is another version of the map (%d %d %d variables found) - buffs without a name of their own show a number", a, b, c);
}
static u32 HeldVersion(CUnit* u, u32 id); static CUnit* UnitAt(int ix) { int h = ix > 0 ? A(F, ix) : 0; return h && e_unit ? e_unit(h) : 0; } static int PlayerAt(int ix) { CUnit* u = UnitAt(ix); int o = u ? OwnerOf(u) : -1; return o < PL ? o : -1; }
static u32 ItemIn(CUnit* u, int i);
static bool Wears(CUnit* u, u32 id) { u32 v = u ? HeldVersion(u, id) : 0; for (int i = 0; u && i < 6; i++) { u32 x = ItemIn(u, i); if (x && (x == id || x == v)) return true; } return false; }
static int OtherWearer(int unit, u32 id)         // an item effect on a hero who doesn't wear the item is another player's aura: whose? -1 = the hero's own, or nobody has it now
{ if (!e_item || Wears(UnitAt(unit), id)) return -1; for (int p = 0; p < PL; p++) { int x = A(Ap, p); if (x > 0 && x != unit && Wears(UnitAt(x), id)) return p; } return -1; }
static int OtherSkiller(int unit, u32 id)        // the same for a skill: who has it, if this hero doesn't
{ if (!o_level || unit <= 0 || !A(F, unit) || o_level(A(F, unit), id) > 0) return -1; for (int p = 0; p < PL; p++) { int x = A(Ap, p); if (x > 0 && x != unit && A(F, x) && o_level(A(F, x), id) > 0) return p; } return -1; }
static inline bool IsItem(u32 id) { return id >> 24 == 'I' || id >> 24 >= 'a'; }
static int CtbNamed(u32 id, int side, int unit, int by, bool hit)      // something the script keeps by hero, not by record
{
    if (!id) return CtbOf(C_PASSIVE, side, 0, -1, "Skills and passives"); if (side == ON_HERO && by >= 0 && by == PlayerAt(unit)) by = -1;
    if (IsItem(id)) { int o = side != ON_HERO ? -1 : by >= 0 ? by : hit ? -1 : OtherWearer(unit, id); if (o >= 0) return CtbOf(C_BUFF, side, HeldVersion(UnitAt(A(Ap, o)), id), o); if (e_item) id = HeldVersion(UnitAt(by >= 0 ? 0 : unit), id); return CtbOf(side == ON_BOSS ? C_DEBUFF : hit ? C_ONHIT : C_TBONUS, side, id, side == ON_BOSS ? by : -1); }
    if (side == ON_HERO && by < 0 && id >> 24 == 'A' && (by = OtherSkiller(unit, id)) < 0) by = PlayerAt(unit);        // the hero's own skill: a buff they give themself
    return CtbOf(by >= 0 ? side == ON_BOSS ? C_DEBUFF : C_BUFF : C_PASSIVE, side, id, by);
}
static u32 b_id[1024]; static u8 b_known[1024];        // buff type -> the skill or item it belongs to: its display ability, the script variable that holds it, or the item it was registered for
static u32 BuffId(int ty)
{
    if ((u32)ty >= 1024) return A(By, ty); if (b_known[ty]) return b_id[ty]; u32 id = A(By, ty); if (!ty) return 0;
    if (!id && g_names) for (int i = 0; i < Count(kBuffVar); i++) if (v_buff[i]->i == ty) { if (kBuffVar[i].id[0]) id = Code4(kBuffVar[i].id); else Log("buff type %d (script variable %s) has no name", ty, kBuffVar[i].var); break; }
    if (!id) { JArr* p = g_v[V_Dv]->arr; int n = p ? (int)p->size : 0; if (n > NI) n = NI; for (int k = 1; k < n; k++) if (p->i[k] == ty) { id = A(UY, k); break; } }
    if (!id) Log("buff type %d: no name found", ty); b_known[ty] = 1; return b_id[ty] = id;
}
static u32 ItemOfAb(u32 id, int giver)       // the item behind a buff that only carries a display ability; one ability may serve several items: then the one the giver wears
{
    if (id >> 24 != 'A') return id; static u32 ab[Count(kByItem)], it[Count(kByItem)]; if (!ab[0]) for (int i = Count(kByItem) - 1; i >= 0; i--) { it[i] = Code4(kByItem[i].item); ab[i] = Code4(kByItem[i].ab); }
    for (int i = 0; i < Count(kByItem); i++) if (ab[i] == id && (kByItem[i].sure || (giver && Wears(UnitAt(giver), it[i])))) return it[i]; return id;
}
static u32 b_it[1024]; static u8 b_itk[1024]; static u32 BuffItem(int ty) { if ((u32)ty >= 1024) return 0; if (!b_itk[ty] || !b_known[ty]) { b_it[ty] = ItemOfAb(BuffId(ty), 0); b_itk[ty] = 1; } return b_it[ty]; }
static int CtbOfBuff(int c, int side, bool make)
{
    int ty = A(Fn, c), w = A(Ax, c), by = PlayerAt(w); u32 id = ItemOfAb(BuffId(ty), w); char n[48]; const char* nm = 0;
    if (id) { if (id >> 24 == 'I' || id >> 24 >= 'a') id = HeldVersion(UnitAt(w), id); } else { sprintf(n, "Buff #%d", ty); nm = n; id = ty; } return CtbOf(side == ON_BOSS ? C_DEBUFF : C_BUFF, side, id, by, nm, make);
}
static u32 c_key[NI]; static u16 c_ctb[NI], c_n[NI];
static int BuffCtb(int c, int side, bool make = true)      // the same, remembered per buff
{ u32 k = (u32)A(Fn, c) | (u32)A(Ax, c) << 10 | (u32)side << 30; if (c_key[c] == k && (c_ctb[c] || (!make && c_n[c] == g_nctb))) return c_ctb[c]; c_key[c] = k; c_ctb[c] = (u16)CtbOfBuff(c, side, make); c_n[c] = (u16)g_nctb; return c_ctb[c]; }
static int CtbOfRec(int E, int side)
{
    if (r_ctb[E]) return r_ctb[E]; int t = A(Bar, E), c = r_buff[E], r;
    if (c) r = BuffCtb(c, side); else if (t && A(Aqo, t) == 1 && A(UY, t)) { r = CtbOf(C_ITEM, side, A(UY, t), -1); Give& g = g_give[r]; g.str = A(N6, t); g.agi = A(Mm, t); g.in = A(Pa, t); g.main = A(EZ, t); g.atk = A(df, t); g.hp = A(et, t); g.mana = A(cf, t); g.dmg = (short)(R(BX, t) * 10 + .5f); const int el[7] = { V_Xk, V_Ra, V_i9, V_dg, V_dh, V_di, V_cg }; for (int i = 0; i < 7; i++) g.el[i] = (short)(AR(g_v[el[i]], t) * 10 + .5f); }
    else { char n[32]; sprintf(n, "Effect #%d", t); r = CtbOf(C_PASSIVE, side, t, -1, t ? n : "Skills and passives"); }
    return r_ctb[E] = (u16)r;
}
// The stat lists of the damage formula, numbered as in names.h
enum { L_VS_SKILL = 1, L_VS, L_SKILL, L_MAGIC, L_DEALT, L_MTAKEN, L_TAKEN, L_AMPLIFY, L_MRESIST, L_REDUCE, L_STR, L_AGI, L_INT, L_ALLSTATS, L_MAINPC, L_MAIN, L_ATTACK, L_HP }; static const char* const kList[] = { "", "target bonus (skills)", "target bonus", "skill damage", "magic damage", "damage dealt", "magic damage taken", "damage taken", "amplify", "magic resistance", "damage reduction", "Str %", "Agi %", "Int %", "all stats %", "main stat %", "main stat", "attack %", "HP %" };
// A stat bonus that is in no record: the script keeps it in an array of its own. Numbers are used again and old ones stay in the arrays, so the array must feed this very list and belong to this very unit.
struct SOwn { short arr; u16 idx, ctb, unit; u8 list; }; static SOwn s_own[NI]; static u16 g_loose[400]; static int g_nloose;
static void NoteLoose(int D) { int i = 0; while (i < g_nloose && g_loose[i] != D) i++; if (i < g_nloose) return; if (i == Count(g_loose)) { int z = 0; for (int k = 0; k < g_nloose; k++) { const SOwn& q = s_own[g_loose[k]]; if (q.arr >= 0 && AI(v_stat[q.arr], q.idx) == g_loose[k]) g_loose[z++] = g_loose[k]; } g_nloose = z; } if (g_nloose < Count(g_loose)) g_loose[g_nloose++] = (u16)D; }
static bool AtStage(int i, int unit, int D) { int g = A(BR, AI(v_stage[i], unit)), q = g > 0 ? A(AaV, g) : 0; if (q > 0) for (int k = 0, n = A(ANq, g); k < n && k < 32; k++) if (LI(I(J), q, k) == D) return true; return false; }
static int CtbOfStat(int D, int unit, int side, int list)          // g_loose: these bonuses, for their times; when it is full, the ones that are gone make room
{
    if (!g_names || (u32)D >= NI) return 0; SOwn& o = s_own[D]; TIMED(6); const int NA_ = Count(kStatArr); int a = -1, x = 0, m = I(AOV), h1 = list * 10 + 1; if (m > NI - 1) m = NI - 1; o.ctb = 0; o.arr = -1; o.list = (u8)list; o.unit = (u16)unit;
    for (int i = 0; i < NA_ && a < 0; i++) if (kStatArr[i].how == h1 && AI(v_stat[i], unit) == D) { a = i; x = unit; }                    // kept under the unit
    for (int c = 1; c <= m && a < 0; c++) if (A(lz, c)) { bool on = A(AH, c) == unit, by = A(Ax, c) == unit; if (on || by) for (int i = 0; i < NA_; i++) if (((on && kStatArr[i].how == h1 + 1) || (by && kStatArr[i].how == h1 + 2)) && AI(v_stat[i], c) == D) { a = i; x = c; break; } }      // under a living buff
    if (a < 0) for (int i = 0; i < Count(kStageArr); i++) if (AtStage(i, unit, D)) { o.ctb = (u16)CtbNamed(Code4(kStageArr[i].id), side, unit, -1, false); o.arr = -2; o.idx = (u16)i; NoteLoose(D); return o.ctb; }
    for (int i = 0; i < NA_ && a < 0; i++) if (kStatArr[i].how == h1 + 3) { JArr* p = v_stat[i]->arr; int n = p ? (int)p->size : 0; if (n > NI) n = NI; for (int k = 1; k < n; k++) if (p->i[k] == D) { a = i; x = k; break; } }
    if (a < 0) return 0; NoteLoose(D); o.arr = (short)a; o.idx = (u16)x; u32 id = kStatArr[a].id[0] ? Code4(kStatArr[a].id) : 0; int rel = kStatArr[a].how - list * 10; bool buff = rel == 2 || rel == 3;
    if (buff && id && !BuffId(A(Fn, x)) && (u32)A(Fn, x) < 1024) { b_id[A(Fn, x)] = id; memset(c_key, 0, sizeof c_key); }       // a buff without a name of its own: named after the bonus it gives
    o.ctb = (u16)(buff ? BuffCtb(x, side) : CtbNamed(id, side, unit, rel == 4 && side == ON_HERO && x != unit && A(JW, x) ? PlayerAt(x) : -1, false));      // kept under another hero: that one gives it
#ifdef DEBUGLOG
    static u8 seen[NA_]; if (!seen[a]) { seen[a] = 1; Log("stat in array %s[%d] of unit %d (%s %d/1000): %s", kStatArr[a].var, x, unit, kList[list], (int)(R(ex, D) * 1000), g_ctb[o.ctb].name); }
#endif
    return o.ctb;
}
static inline int RecKey(int e, int c) { return A(AOQ, e) ^ A(Bar, e) << 8 ^ c << 18 ^ A(Ou, e) ^ (c ? (int)((u32)(A(Fn, c) | A(Ax, c) << 11) * 0x9E3779B1u) : 0); }       // what makes a record this very one: also which buff it is and from whom, because the script uses its numbers again at once
static void Snapshot()
{
    TIMED(1);
    int J = I(J), n = I(CAy), m = I(AOV); if (n > NI - 1) n = NI - 1; if (m > NI - 1) m = NI - 1; memset(r_ofStat, 0, sizeof r_ofStat); memset(r_buff, 0, sizeof r_buff); memset(r_first, 0, sizeof r_first); r_tick = GetTickCount(); r_vm = g_vm;
    for (int c = 1; c <= m; c++) if (A(lz, c)) { int e = A(jc, c); if ((u32)e < NI) r_buff[e] = (u16)c; }
    for (int e = 1; e <= n; e++) {
        int q = A(AA, e) ? A(AOQ, e) : 0; if (!A(AA, e)) { r_q[e] = 0; r_ctb[e] = 0; continue; } int key = RecKey(e, r_buff[e]); if (key != r_q[e]) { r_q[e] = key; r_ctb[e] = 0; }
        int u = A(Ou, e); if ((u32)u < NI) { r_next[e] = r_first[u]; r_first[u] = (u16)e; }
        if (q) for (int i = 0, k = A(AOR, e); i < k && i < 64; i++) { int s = LI(J, q, i); if ((u32)s < NI) { r_ofStat[s] = (u16)e; r_ix[s] = (u8)i; } } }
    r_n = n; r_ok = r_now = true;
}
static inline void Fresh(u32 ms) { if (!r_ok || r_vm != g_vm || GetTickCount() - r_tick >= ms) Snapshot(); }

struct Parts { int n; struct { u16 c, fx; float f, g, t, w, x, k; } p[128];      // contributor, its effect, share; g: what would be missing without this effect (first as ln, in the finished hit as part of the damage), t: the same for all effects of the contributor, kept at its first entry; w: the same for a whole item of the hero (stats, bonuses, own hits, its buffs on them, its debuffs), kept at the item's first entry
    void add(int c, double f, int fx = 0, double g = 0, double w = 0) { if ((f == 0 && g == 0) || !c) return; for (int i = 0; i < n; i++) if (p[i].c == c && p[i].fx == fx) { p[i].f += (float)f; p[i].g += (float)g; p[i].w += (float)w; return; } if (n < 128) { p[n].c = (u16)c; p[n].fx = (u16)fx; p[n].f = (float)f; p[n].t = p[n].x = p[n].k = 0; p[n].w = (float)w; p[n++].g = (float)g; } else p[127].f += (float)f; }
    void size(int c, int fx, double x, double part) { if (fabs(x) < 1e-3 || part == 0) return; for (int i = 0; i < n; i++) if (p[i].c == c && p[i].fx == fx) { if (p[i].k != 0) p[i].x += (float)x; else { p[i].x = (float)x; p[i].k = (float)(part / x); } return; } } };       // x: how large the bonus was in this hit (%, main stat), k: the part of the hit that one unit of it made. The average weighted with k is the steady bonus that would have given the same damage
struct Tag { bool ex; int bt, nb; int bslot[3]; float bfrac[3]; Parts c; float hero[HG]; u8 nheld, held[12]; };        // what one hit is made of
static int kBase(int on) { return CtbOf(C_BASE, on, 0, -1, "Base stats"); }
#ifdef DEBUGLOG
static int g_unknown; static void NoteUnknown(const char* what, int inst) { static int seen[64], n; for (int i = 0; i < n; i++) if (seen[i] == inst) return; if (n < 64) { seen[n++] = inst; Log("stat instance %d in %s has no owner record (value %d/1000, group %d)", inst, what, (int)(R(ex, inst) * 1000), A(yh, inst)); } g_unknown++; }
#else
#define NoteUnknown(a, b)
#endif
static int RecOf(int D)       // numbers of records and buffs are used again: only if nothing changed since the snapshot
{ int e = (u32)D < NI ? r_ofStat[D] : 0; if (!e || !A(AA, e) || LI(I(J), A(AOQ, e), r_ix[D]) != D) return 0; int c = r_buff[e]; if (c && (!A(lz, c) || A(jc, c) != e)) return 0; return RecKey(e, c) == r_q[e] ? e : 0; }
static u8 b_vs[1024];       // buff types that lie on the target but raise only the giver's damage to it (Call of Gehenna, Horn of Demon God)
static int OwnerRec(int e, int side, int list) { int c = r_buff[e]; if (c && (list == L_VS || list == L_VS_SKILL)) { int ty = A(Fn, c); if ((u32)ty < 1024) b_vs[ty] = 1; } return CtbOfRec(e, side); }
static int OwnerCtb(int D, int unit, int side, int list)      // who gave the bonus D: a record, an array of the script, or nobody we know
{
    int e = RecOf(D), c; if (e) return OwnerRec(e, side, list);
    if ((u32)D < NI) { SOwn& o = s_own[D]; if (o.ctb && o.list == list && o.unit == unit && (o.arr >= 0 ? AI(v_stat[o.arr], o.idx) == D : o.arr == -2 && AtStage(o.idx, unit, D))) return o.ctb; DWORD now = GetTickCount();
        if (!r_none[D] || (int)(now - r_none[D]) >= 0) { if (!r_now) { Snapshot(); if ((e = RecOf(D))) return OwnerRec(e, side, list); } if ((c = CtbOfStat(D, unit, side, list))) return c; r_none[D] = now + 500 ? now + 500 : 1; } }
    NoteUnknown(kList[list], D); return CtbOf(C_PASSIVE, side, 0, -1, "Skills and passives");
}
// ---- who gave what is left of a shared number (skill damage, elements, crit, ...): the script counts its stacks and actives in variables of its own
static int s_lb[256], s_nlb;       // living buffs that a 'b' row asks for, looked through once per tick
static void LiveBuffs()
{
    static DWORD at; static void* vm; DWORD t = GetTickCount(); if (t == at && vm == g_vm) return; at = t; vm = g_vm; s_nlb = 0; static u32 want[Count(kShared)]; static int nw; if (!nw) for (int i = 0; i < Count(kShared); i++) if (kShared[i].how == 'b') { u32 id = Code4(kShared[i].id); int k = 0; while (k < nw && want[k] != id) k++; if (k == nw) want[nw++] = id; }
    int m = I(AOV); if (m > NI - 1) m = NI - 1; for (int b = 1; b <= m && s_nlb < 256; b++) if (A(lz, b)) { u32 id = BuffItem(A(Fn, b)); if (id) for (int k = 0; k < nw; k++) if (want[k] == id) { s_lb[s_nlb++] = b; break; } }
}
template<class F> static void SharedOf(int u, int field, double rest, bool now, F add)       // rest: what nobody else gave, in the script's unit; now = true: everything that is on right now, whatever the rest. add(contributor, amount)
{
    if (!g_names || (u32)(u - 1) >= NI - 1) return; double tol = field == 9 ? .002 : .05; if (!now && fabs(rest) < tol) return;
    for (int pass = 0; pass < (now ? 1 : 2); pass++) for (int i = 0; i < Count(kShared); i++) {
        const SharedRow& r = kShared[i]; const auto& q = s_sh[i]; if (r.field != field || !q.ok || (pass == 1) != (r.how == 'f' || r.how == 'x')) continue; int x = q.idx ? AI(q.idx, u) : u; double v = 0; if (x <= 0) continue;
        auto flag = [&](int k) { return !q.flag || (r.flagVal ? AI(q.flag, k) == r.flagVal : AI(q.flag, k) != 0); }; auto fits = [&](double v) { return v != 0 && (now || (v * rest > 0 && fabs(v) <= fabs(rest) * 1.02 + tol)); };
        if (r.how == 'b') { LiveBuffs(); for (int j = 0, b; j < s_nlb; j++) if (b = s_lb[j], A(AH, b) == u && A(lz, b) && BuffItem(A(Fn, b)) == q.id && flag(b)) { v = r.step * (q.v ? AI(q.v, b) : 1); if (fits(v)) { add(BuffCtb(b, ON_HERO), v); rest -= v; } } continue; }
        if (!flag(x)) continue; bool item = IsItem(q.id);
        switch (r.how) { case 'n': v = r.step * AI(q.v, x); break; case 'm': v = AI(q.v, x) >= r.least ? r.step : 0; break; case 'c': v = AI(q.v, x) ? r.step : 0; break; case 'r': v = AR(q.v, x) * r.step; break;
            case 'a': v = o_level && A(F, u) && o_level(A(F, u), q.id) > 0 ? r.step : 0; break; case 'f': case 'x': if (item ? Wears(UnitAt(u), q.id) : o_level && A(F, u) && o_level(A(F, u), q.id) > 0) v = r.how == 'x' ? rest : fabs(rest - r.step) < tol ? r.step : 0; break; }
        if (fits(v)) { add(r.how == 'a' ? CtbOf(C_ITEM, ON_HERO, q.id, -1, "Set bonus") : CtbNamed(q.id, ON_HERO, u, -1, false), v); rest -= v; } }
}
// ---- the split. Debuffs on the boss come out first, then the buffs on the hero (from others, the hero's own, stacks of the boss fight): their part is what would really be missing without them.
// The rest is split evenly by weight among items, main stat and passives. A buff that the hero's own item gives belongs to the item.
static bool Outer(int c) { const Ctb& b = g_ctb[c]; return b.kind == C_DEBUFF ? b.by < 10 : b.kind == C_BUFF && b.on == ON_HERO && !(b.by == g_hp && IsItem(b.id)); }
struct Mem { int c; double w, x, a = 0, o = 0; };        // who, weight in the split, size of the bonus; a: the size of the next one of the same type, which would step in without it; o: the next one that another hero gives
// All buffs of one hero together, all debuffs of one hero together: what a hit would lose without them (as a logarithm while the hit is taken apart). 0-11 buffs from player 0-11, 12-23 debuffs from them, 24 all buffs, 25 all debuffs
static double g_hero[HG]; static u8 g_ofFight[MAXC]; static signed char g_sole[MAXC]; static DWORD g_soleT[MAXC];
static int HeroOf(int c)
{
    const Ctb& b = g_ctb[c]; int by = b.by; if (b.kind == C_DEBUFF) { if (by < 0 && IsItem(b.id) && e_item) { DWORD t = GetTickCount(); if (!g_soleT[c] || t - g_soleT[c] > 2000) { g_soleT[c] = t | 1; int w = -1; for (int p = 0; p < 10; p++) if (Wears(UnitAt(A(Ap, p)), b.id)) w = w == -1 ? p : -2; g_sole[c] = (signed char)w; } by = g_sole[c]; } return by >= 0 && by < 10 ? 12 + by : -1; }          // nobody signed it: from the only one who wears the item
    if (b.kind != C_BUFF || b.on != ON_HERO || by < 0 || by >= 10) return -1; if (b.id >> 24 != 'A') return by;
    if (!g_ofFight[c]) { u8 k = strstr(b.name, " - ") ? 2 : 1; if (b.ask) return k == 2 ? -1 : by; g_ofFight[c] = k; } return g_ofFight[c] == 2 ? -1 : by;          // "Kamael - Absolute Power" comes from the boss fight
}
static void Split(Parts& o, const Mem* m, int n, double T, double k, int ty, double lnf, int fx, int side)        // the factor is 1 + k x T, T is made of the bonuses x: added up, or multiplied (ty 3), or multiplied as 1 - x (ty 4)
{
    auto less = [&](double T, double x) { return ty == 3 ? x > -.999 ? (1 + T) / (1 + x) - 1 : T : ty == 4 ? x < .999 ? 1 - (1 - T) / (1 - x) : T : T - x; }; auto more = [&](double T, double a) { return ty == 3 ? (1 + T) * (1 + a) - 1 : ty == 4 ? 1 - (1 - T) * (1 - a) : T + a; }; auto LN = [&](double T) { double v = 1 + k * T; return log(v < .01 ? .01 : v); };
    double full = LN(T), To = T, sg = 0, h[66];        // g: its part, h: what would be missing without it alone
    double W = 0, B = 0, g[66]; int no = 0; for (int i = 0; i < n; i++) { g[i] = full - LN(less(T, m[i].x)); h[i] = m[i].a != 0 ? full - LN(more(less(T, m[i].x), m[i].a)) : g[i]; if (fx != FX_STAT) NoteFx(m[i].c, fx, m[i].x * 100); if (Outer(m[i].c)) { To = less(To, m[i].x); sg += g[i]; no++; } else { W += m[i].w; B += fabs(m[i].w); } }
    double out = no ? full - LN(To) : 0, q = fabs(sg) > 1e-9 ? out / sg : 1, rest = lnf; if (!(q > .3 && q < 3)) q = 1; if (no) for (int i = 0; i < n; i++) if (Outer(m[i].c)) { o.add(m[i].c, g[i] * q, fx, h[i]); rest -= g[i] * q; }
    { int who[66]; u32 seen = 0; for (int i = 0; i < n; i++) { who[i] = HeroOf(m[i].c); if (who[i] >= 0) seen |= 1u << who[i] | 1u << (who[i] < 12 ? 24 : 25); } for (int q = 0; seen >> q; q++) if (seen >> q & 1) { double R0 = T; for (int i = 0; i < n; i++) if (who[i] >= 0 && (who[i] == q || (q >= 24 && (who[i] >= 12) == (q == 25)))) { R0 = less(R0, m[i].x); if (q < 24 && m[i].o != 0) R0 = more(R0, m[i].o); } g_hero[q] += full - LN(R0); } }
    bool nil = W == 0 || fabs(W) < .05 * B; if (nil) o.add(kBase(side), rest);          // plus and minus nearly cancel: not split
    for (int i = 0; i < n; i++) if (!Outer(m[i].c)) o.add(m[i].c, nil ? 0 : rest * m[i].w / W, fx, g_ctb[m[i].c].kind == C_BASE ? 0 : h[i]);
    if (fx != FX_STAT) for (int i = 0; i < n; i++) o.size(m[i].c, fx, m[i].x * 100, 1 - exp(-g[i]));
}
static int Collect(int L, int side, int unit, int list, Mem* m, int& ty)         // the bonuses in one stat list
{
    int D = L, H = -1, n = 0, top = -1; ty = A(bd, L); auto put = [&](int c, double w, double x) { if (n < 64) { m[n].c = c; m[n].w = w; m[n].a = m[n].o = 0; m[n++].x = x; } };
    for (int g = 0; g < 256; g++) {
        int y = A(yh, D); if (y == 0 || y != H) { H = y; top = -1; double x = R(ex, D), w = ty == 3 ? (x > -.999 ? log(1 + x) : -7) : ty == 4 ? (x < .999 ? log(1 - x) : -7) : x;
            if (w != 0) { if (D != L) { put(OwnerCtb(D, unit, side, list), w, x); if (y && n < 64) top = n - 1; }
                else if (list == L_MAGIC) { double rest = x; for (int e = r_first[unit]; e; e = r_next[e]) if (A(AA, e) && A(Ou, e) == unit) { int t = A(Bar, e); if (!t || A(Aqp, t)) continue; double v = R(BX, t) * .01; if (v != 0) { put(CtbOfRec(e, side), v, v); rest -= v; } }
                    SharedOf(unit, 1, rest * 100, false, [&](int c, double v) { put(c, v * .01, v * .01); rest -= v * .01; }); static float left[NI]; if (fabs(rest) > 1e-4 && !r_now && (u32)unit < NI && fabs(rest - left[unit]) > 1e-4) { Snapshot(); return Collect(L, side, unit, list, m, ty); }          // something new since the last look: look again, once per hit
                    if ((u32)unit < NI) left[unit] = (float)rest; if (fabs(rest) > 1e-5) put(kBase(side), rest, rest); }
                else { int c = 0; if (side == ON_HERO && (list == L_DEALT || list == L_SKILL)) SharedOf(unit, list == L_DEALT ? 12 : 13, x * 100, false, [&](int q, double) { c = q; }); put(c ? c : kBase(side), w, x); } } }
        else if (top >= 0 && R(ex, D) != 0) { int c = OwnerCtb(D, unit, side, list); if (c != m[top].c) { double v = R(ex, D), k = ty == 1 ? 1 : 100; NoteOver(m[top].c, c, list, v * k, m[top].x * k); if (m[top].a == 0) m[top].a = v; if (m[top].o == 0 && HeroOf(c) != HeroOf(m[top].c)) m[top].o = v; } }       // the same type, smaller: does not count while the larger one is there
        D = A(ol, D); if (D == L || !D) break; }
    return n;
}
static void Share(Parts& o, int L, double lnf, int side, int unit, int list, double T, double k = 1) { if (lnf == 0 || !L) return; Mem m[66]; int ty, n = Collect(L, side, unit, list, m, ty); Split(o, m, n, T, k, ty, lnf, list, side); }
static void SharePlain(Parts& o, double total, double lnf, int unit, Var* field, int shared, int fx)     // plain unit fields (no list): split by the records' templates
{
    if (lnf == 0 || total == 0) return; double rest = total; Mem m[66]; int n = 0; auto put = [&](int c, double v) { if (n < 64) { m[n].c = c; m[n].w = v; m[n++].x = v; } rest -= v; };
    for (int e = r_first[unit]; e; e = r_next[e]) if (A(AA, e) && A(Ou, e) == unit) { int t = A(Bar, e); double v = t ? AR(field, t) * .01 : 0; if (v != 0) put(CtbOfRec(e, ON_HERO), v); }
    SharedOf(unit, shared, rest * 100, false, [&](int c, double v) { put(c, v * .01); }); if (fabs(rest) > 1e-5) put(kBase(ON_HERO), rest); Split(o, m, n, total, 1, 1, lnf, fx, ON_HERO);
}

// ------------------------------------------------------------------------------------------------ ring of the last damage instances
struct Fac { float ear, zE, hQ, eat, jS, a9f, a9g, crit, tA, tB, anz, cp, ag; };
struct Raw { float ear, zE, hQs, hQ, eat, jS, a9f, a9g, tA, tB, anz, cp, ag; };
static int (__cdecl* e_stat[4])(int, int);       // GetHeroStr, Agi, Int
struct Ring { int hs, ht, inst, jv; u32 item; CUnit *us, *ut; DWORD tick; int nb; u32 bid[3]; float bfrac[3]; float bd0; double rh; int nh; struct { int c, fx; float v; } h[8]; int nl; struct { int c, fx; float v; } l[8]; Raw w; int H, S, Asl; bool tracked; float raw0; int no; int frm, uh, st[7]; float aff; const char* stk[6]; };       // frm: its damage formula; uh: the hero whose stats count; st: attack without the main stat, Str, Agi, Int, max HP, main stat (1-3), max mana
enum { RN = 64 }; static Ring g_ring[RN]; static int g_head; static int a_state, a_target, a_level0, a_src, a_inst; static u32 a_item; static int a_frm;
static double Total(const Fac& f) { double m = 1; m *= 1. + f.ear; m *= (1. + f.zE) * (1. + f.hQ); m *= 1. + f.eat; m *= 1. + f.jS; m *= 1. + f.a9f; m *= 1. + f.a9g; m *= f.crit; m *= (1. + f.tA * (1. + f.anz)) * (1. - f.cp); m *= (1. + f.tB * (1. + f.anz)) * (1. - f.ag); return m; }
static float PerTarget(Var* on, Var* list, int H, int S, int* head) { if (head) *head = 0; if (!AI(on, H)) return 0; int L = LI(I(J), A(Fy, AI(list, H)), S); if (head) *head = L; return L ? R(E3, L) : 0; }
static void ReadRaw(const Ring& r, Raw& w, int* hEar, int* hEat)          // every stat that DK3 may use, as it is now. Which of them count depends on the hit's flags, and those are final only after the hit
{
    memset(&w, 0, sizeof w); if (hEar) *hEar = *hEat = 0; int H = r.H, S = r.S, s = r.Asl; w.anz = R(E3, A(ANZ, S)); w.tA = R(E3, A(tA, S)); w.cp = R(E3, A(cp, S)); w.tB = R(E3, A(tB, S)); w.ag = R(E3, A(ag, S)); if (!r.hs || r.hs == r.ht) return;
    w.ear = PerTarget(g_v[V_A_B], g_v[V_zV], s, S, hEar); w.zE = R(E3, A(zE, s)); w.hQs = R(E3, A(hQ, s)); w.hQ = R(E3, A(hQ, H)); w.eat = PerTarget(g_v[V_A_C], g_v[V_zW], H, S, hEat); w.jS = R(E3, A(jS, H)); w.a9f = R(A9F, H); w.a9g = R(A9G, H) + (o_level(r.ht, 'B02V') == 1 ? .05f : 0);
}
static void Factors(const Ring& r, const Raw& w, Fac& f)       // the factors of DK3
{
    memset(&f, 0, sizeof f); f.crit = 1; int c = r.inst, uc = A(UC, c); if (A(WP, c) == 1) f.crit = R(Ba1, c);
    if (r.hs && r.hs != r.ht) {
        if (A(Ew, c)) { f.ear = w.ear; f.zE = w.zE; f.hQ = w.hQs; } else if (uc == 2 || uc == 3) f.hQ = w.hQ;
        if (A(hZ, c) != 3) { f.eat = w.eat; f.jS = w.jS; } if (A(NN, c)) f.a9f = w.a9f; if (A(cs, c) || A(OA, c)) f.a9g = w.a9g; }
    f.anz = w.anz; if (uc == 2) { f.tA = w.tA; f.cp = w.cp; } f.tB = w.tB; f.ag = w.ag;
}
static bool Tracked(CUnit* u) { int a; u32 t = u ? TypeOf(u) : 0; return t && (BossOf(t) >= 0 || AddOf(t, &a) >= 0); }

// the item (or record) an event handler belongs to
struct HRow { int node, rec, idx; DWORD until; }; static HRow g_hand[256];
static int HandlerRec(int node)
{
    if (node <= 0 || !g_items) return 0; HRow& h = g_hand[node & 255]; int J = I(J); DWORD now = GetTickCount();
    if (h.node == node) { if (h.rec) { if (A(AA, h.rec) && LI(J, A(AOO, h.rec), h.idx) == node) return h.rec; } else if ((int)(now - h.until) < 0) return 0; }
    h.node = node; h.rec = 0; h.until = now + 5000; JArr* a = g_v[V_AA]->arr; int n = a ? (int)a->size : 0; if (n > 0x4000) n = 0x4000;
    for (int e = 1; e < n; e++) { if (!A(AA, e)) continue; int q = A(AOO, e), k = A(AOP, e); if (q <= 0 || (u32)(k - 1) > 63) continue; for (int i = 0; i < k; i++) if (LI(J, q, i) == node) { h.rec = e; h.idx = i; return e; } }
    return 0;
}
static u32 RecItem(int e) { int t = e ? A(Bar, e) : 0; int u = t > 0 ? A(UY, t) : 0; return u > 0 ? u : 0; }

// the running script functions -> item
struct CodePos { u32* at; u32 item, pas; const char* name; short frm; }; static CodePos* g_code; static int g_ncode, g_capcode; static void* g_eng[8]; struct TrigItem { int trig; u32 item, pas; const char* fn; }; static TrigItem g_trig[16384];
// The item whose handler hangs on a trigger, noted once, when the script adds the handler. Before, a trigger had one fixed place out of 4096, and a later trigger with the same place pushed it out:
// in the middle of a game a hero's Ordius lost its +14 % to "Skills and passives". Now the next free place is taken; nothing is ever emptied, so a search may stop at the first empty one
static TrigItem* TrigAt(int t, bool add)
{
    if (!t) return 0; const u32 M = Count(g_trig) - 1, h = (u32)t * 0x9E3779B1u >> 18; for (u32 i = 0; i <= 256; i++) { TrigItem& e = g_trig[(h + i) & M]; if (e.trig == t) return &e; if (!e.trig) return add ? &e : 0; }
    static bool said; if (add && !said) { said = true; Log("table of item handlers is full here: an old one is replaced"); } return add ? &g_trig[h] : 0;
}
#ifdef TRIGTEST         // how often the table before would have lost an item's handler
static void TrigOld(int t, const TrigItem& now) { static TrigItem old[4096]; static void* vm; static int n, lost; if (vm != g_vm) { vm = g_vm; memset(old, 0, sizeof old); n = lost = 0; } TrigItem& e = old[(u32)t * 0x9E3779B1u >> 20]; n++; if (e.trig && e.trig != t) { lost++; if (e.item) { char id[8]; Id4(e.item, id); Log("TRIGTEST: v22 loses %s %s (trigger %X) to %X after %d handlers, %d lost so far", id, e.fn ? e.fn : "?", e.trig, t, n, lost); } } e = now; }
#endif
template<class T> static int Walk(u8* tab, T fn)      // all entries of an engine hash table
{
    if (Bad(tab, 0x28)) return -1; u32 mask = *(u32*)(tab + 0x24); u8* b = *(u8**)(tab + 0x1C); if (mask > 0x100000 || Bad(b, (mask + 1) * 12)) return -1; int n = 0;
    for (u32 i = 0; i <= mask; i++, b += 12) { u8* e = *(u8**)(b + 8); int off = *(int*)b; while ((int)e > 0) { if (Bad(e, 0x24) || n > 100000) return -1; fn(e); n++; u8** nx = (u8**)(e + off + 4); if (Bad(nx, 4)) break; e = *nx; } }
    return n;
}
static int cmpPos(const void* a, const void* b) { u32 x = (u32)((CodePos*)a)->at, y = (u32)((CodePos*)b)->at; return x < y ? -1 : x > y; }
static u32 FnItemOf(const char* s) { int a = 0, b = sizeof kFn / sizeof *kFn - 1; while (a <= b) { int m = (a + b) / 2, c = strcmp(kFn[m].fn, s); if (!c) return Code4(kFn[m].item); if (c < 0) a = m + 1; else b = m - 1; } return 0; }
static u32 FnPasOf(const char* s) { int a = 0, b = Count(kHandFn) - 1; while (a <= b) { int m = (a + b) / 2, c = strcmp(kHandFn[m].var, s); if (!c) return Code4(kHandFn[m].id); if (c < 0) a = m + 1; else b = m - 1; } return 0; }
static int FormOf(const char* s) { int a = 0, b = Count(kForm) - 1; while (a <= b) { int m = (a + b) / 2, c = strcmp(kForm[m].fn, s); if (!c) return m; if (c < 0) a = m + 1; else b = m - 1; } return -1; }
static void CodeTable(u8* vm, u32* base)       // every function of the script, by its place in the code
{
    if (g_codeBase == base) return; TIMED(3); g_codeBase = base; g_ncode = 0; u8* tab = *(u8**)(vm + 0x2884); int n = Walk(tab, [](u8*) {}); if (n <= 0) return; if (n > g_capcode) { free(g_code); g_code = (CodePos*)malloc(n * sizeof(CodePos)); g_capcode = g_code ? n : 0; } int own = 0;
    if (g_capcode) Walk(tab, [&](u8* e) { const char* nm = *(const char**)(e + 0x14); if (g_ncode < g_capcode && !Bad(nm, 1)) { CodePos& c = g_code[g_ncode++]; nm = FnWas(nm); c.at = *(u32**)(e + 0x18); c.name = nm; c.item = FnItemOf(nm); c.pas = c.item ? 0 : FnPasOf(nm); c.frm = (short)FormOf(nm); own += !!c.item; } }); qsort(g_code, g_ncode, sizeof(CodePos), cmpPos); Log("item damage via call stack: %d map functions, %d belong to an item", g_ncode, own);
}
static u8* (__fastcall* e_bool)(int);
static const CodePos* CondFn(int cond)         // the script function inside a condition: filter -> its handler -> code number -> place in the code
{
    if (!e_bool || !cond) return 0;
    __try {
        u8* vm = (u8*)g_vmBase; u32* base = **(u32***)(vm + 0x2858); if (!base) return 0; CodeTable(vm, base); u8* f = e_bool(cond); if (Bad(f, 0x28)) return 0; u8* h = *(u8**)(f + 0x24); if (Bad(h, 0x28)) return 0; u32 code = *(u32*)(h + 0x24), *tab = *(u32**)(vm + 0x2888); if (code >= tab[1]) return 0; u32* at = (u32*)((u32*)tab[2])[code]; if ((u32)at < 0x100000) at = base + (u32)at;
        int a = 0, b = g_ncode - 1; while (a <= b) { int m = (a + b) / 2; if (g_code[m].at == at) return &g_code[m]; if (g_code[m].at < at) a = m + 1; else b = m - 1; }
        static int bad; if (bad++ < 3) Log("condition: code %u at %08X is no function start (table from %08X)", code, at, g_ncode ? g_code[0].at : 0);
    } __except (1) { static int e; if (e++ < 3) Log("condition: exception"); }
    return 0;
}
static const char* a_stk[8]; static int a_nstk;
static u32 StackItem(u32* frame, int* frm = 0, int names = 6)        // the item whose script function runs, and the nearest function with a damage formula; frame = our hook's ebp; its caller must be the script engine
{
    u32 it = 0; if (frm) { *frm = -1; a_nstk = 0; } if (!e_ret || !frame || (u8*)frame[1] != e_ret) return 0;
    __try {
        u8* vm = *(u8**)(*(u8**)frame - 0x98); int s = 0; while (s < 8 && g_eng[s] != vm) s++;
        if (s == 8) { void** l = *(void***)(e_inst(5) + 0x90); int f = 0; for (int i = 0; i < 8; i++) if (vm && l[i] == vm) f = 1; if (!f) return 0; for (s = 0; s < 7 && g_eng[s]; s++); g_eng[s] = vm; }
        u8* fr = *(u8**)(vm + 0x2868); u32* base = **(u32***)(vm + 0x2858); if ((int)fr <= 0 || !base) return 0;
        CodeTable(vm, base);
        for (int up = 0; up < 24; up++) {
            fr = *(u8**)(fr + 4); if ((int)fr <= 0 || fr == vm + 0x2864) break; int n = *(int*)(fr + 0x8C); if ((u32)(n - 1) > 0xFFE) continue;
            for (int i = n - 1; i >= 0; i--) { u8* v = *(u8**)(fr + 0xC + 4 * i); if ((int)v <= 0x10000 || Bad(v + 0x1C, 8) || *(int*)(v + 0x1C) != 1) continue; u32* ip = base + *(int*)(v + 0x20); int a = 0, b = g_ncode - 1, r = -1; while (a <= b) { int m = (a + b) / 2; if (g_code[m].at <= ip) { r = m; a = m + 1; } else b = m - 1; } if (r >= 0) { if (!it) it = g_code[r].item; if (frm) { if (*frm < 0) *frm = g_code[r].frm; if (a_nstk < names) a_stk[a_nstk++] = g_code[r].name; } if (names > 6 ? a_nstk == names : it && (!frm || *frm >= 0)) return it; } break; } }
    } __except (1) {}
    return it;
}
static int HasItem(CUnit* u, u32 id)       // 1 yes, 0 no, -1 unknown
{
    if (!e_item || !u) return -1; __try { u8* inv = *(u8**)((u8*)u + 0x1F8); if (!inv) return -1; int n = *(int*)(inv + 0x6C); if ((u32)(n - 1) > 5) n = 6; for (int i = 0; i < n; i++) { int* s = (int*)(inv + 0x70 + 12 * i); if ((s[0] & s[1]) == -1) continue; u8* it = e_item(s); if (it && *(u32*)(it + 0x30) == id) return 1; } return 0; } __except (1) { return -1; }
}
static u32 ItemIn(CUnit* u, int i)       // item in this slot of the hero, 0 = none
{
    if (!e_item || !u) return 0; __try { u8* inv = *(u8**)((u8*)u + 0x1F8); if (!inv || (u32)i >= 6 || i >= *(int*)(inv + 0x6C)) return 0; int* s = (int*)(inv + 0x70 + 12 * i); if ((s[0] & s[1]) == -1) return 0; u8* it = e_item(s); return it ? *(u32*)(it + 0x30) : 0; } __except (1) { return 0; }
}
// One buff or counter that several items of an upgrade line use, stored under the first of them (kChain goes from the finished item down to its parts, these go the other way or sideways).
// Checked in the map script: Soul of Abyss - Gate of Abyss - Illumination (Empowerment), the horns, Crown of Cleansing, ... Only used when the hero does not hold the item it is stored under.
static const char kSame[] = "I0M1:I0LM,I0BF\nI0ON:I0IR,I06H,I01T,tint\nI02G:I028\nI0CM:flag\nI02A:I01R,I0JR\nI0E2:I0OD,I02F\nI012:I00Z\nI0J9:I0NK,I031,tstr\nI099:I0D5\nI0OG:I01S\n";
static u32 HeldVersion(CUnit* u, u32 id)   // an effect shared by several item versions: which one does the hero hold?
{
    static u32 base[128], ver[128][40]; static int n = -1, cnt[128]; if (n < 0) { int m = 0; const char* const both[2] = { kChain, kSame }; for (int z = 0; z < 2; z++) for (const char* s = both[z]; *s && m < 128;) { base[m] = Code4(s); s += 5; int k = 0; while (*s && *s != '\n') { if (*s == ',') s++; if (k < 40) ver[m][k++] = Code4(s); s += 4; } if (*s) s++; cnt[m++] = k; } n = m; }
    bool asked = false; for (int i = 0; i < n; i++) if (base[i] == id) { if (!asked && HasItem(u, id) != 0) return id; asked = true; for (int k = 0; k < cnt[i]; k++) if (HasItem(u, ver[i][k]) == 1) return ver[i][k]; } return id;
}

// ------------------------------------------------------------------------------------------------ classify one hit
static Tag g_tag; static struct { u32 n, ok, phys, off; float lo, hi; } g_chk;
static struct { u32 n, miss; double sum, missSum; } g_match;
#ifdef DEBUGLOG
struct EvKind { int fl, a, b, c, d; u32 n[3]; double sum[3]; }; static EvKind g_ek[24]; static int g_nek;       // how the engine marks a hit, against what the recorder takes it for (0 basic attack, 1 other, 2 not exactly identified)
static void NoteEvent(Ev* e, const Tag& g, double amt)
{ if (!e) return; int d = e->b14 | e->b15 << 8 | e->b16 << 16, i = 0; for (; i < g_nek; i++) { EvKind& k = g_ek[i]; if (k.fl == e->flags && k.a == e->c18 && k.b == e->c1c && k.c == e->c20 && k.d == d) break; } if (i == 24) return; if (i == g_nek) { memset(&g_ek[i], 0, sizeof *g_ek); g_ek[i].fl = e->flags; g_ek[i].a = e->c18; g_ek[i].b = e->c1c; g_ek[i].c = e->c20; g_ek[i].d = d; g_nek++; }
  int w = !g.ex ? 2 : g.bt & 4 ? 0 : 1; g_ek[i].n[w]++; g_ek[i].sum[w] += amt; }
#endif
// The running damage instance of this hit: same target and amount. Before the hit lands its instance still holds the amount. A normal attack is different: the engine hits first,
// then the map makes an instance that starts with the engine's amount (after = true) and deals what it adds to it as a second hit.
static Ring* FindRing(int hs, int ht, CUnit* us, CUnit* ut, float amount, bool after, bool nested, bool& exact)
{
    Ring *newest = 0, *other = 0, *atk = 0; int seen[RN], ns = 0; exact = false; DWORD now = GetTickCount(); float tol = amount * .001f; if (tol < 2) tol = 2;
    for (int i = 0; i < RN; i++) {
        Ring& r = g_ring[(g_head - i) & (RN - 1)]; if (!r.tick || now - r.tick > 1000) break; bool src = !us || r.us == us; bool old = false; if (r.inst >= 0) { for (int k = 0; k < ns && !old; k++) old = seen[k] == r.inst; if (!old) seen[ns++] = r.inst; }
        if (ut ? r.ut != ut : r.ht != ht) continue; if (src && !newest && now - r.tick <= 200) newest = &r; if (old || r.inst < 0 || amount <= 0) continue;        // a number used again belongs to the newer hit
        float v = R(Bd, r.inst); if (fabsf(v - amount) < tol) { if (src) { exact = true; return &r; } if (!other) other = &r; }
        if (!atk && src && now - r.tick <= 200 && ((after && fabsf(r.bd0 - amount) < tol) || (nested && v > r.bd0 && fabsf(v - r.bd0 - amount) < tol))) atk = &r; }
    if (atk || other) { exact = true; return atk ? atk : other; } return newest;
}
// a physical hit: the map takes the amount without armour and applies the armour that the hero's penetration leaves. 0 = no armour step or not known
static double ArmourStep(Ring& r)
{
    for (int i = 0; i < 5; i++) if (!v_arm[i]) return 0; double Z = R(E3, AI(v_arm[0], r.H)), E = AR(v_arm[4], r.S), raw = AR(v_arm[3], r.inst); if (!AI(v_arm[2], r.inst) || raw <= 0) return 0; if (Z >= 1) return raw; if (E <= 0) return 0; if (Z == 0) return raw * E;
    double arm = (1 - Z) * (E <= 1 ? (1 - E) / (.02 * E) : -(log(2 - E) / -.061875)); return arm >= 0 ? raw / (1 + .02 * arm) : raw * (2 - pow(.94, -arm));
}
// Stats that the script adds to a hero directly, without a record. The script puts every change of a stat on the unit as hidden abilities right away: at that moment the call stack tells which function (skill, item or buff) does it.
struct Led { int u, last[4], n; struct { u16 c; int v[4]; } e[40]; }; static Led g_led[32]; static int g_nled;
static Led* LedOf(int u, bool make) { for (int i = 0; i < g_nled; i++) if (g_led[i].u == u) return &g_led[i]; if (!make || g_nled >= 32) return 0; Led& l = g_led[g_nled++]; memset(&l, 0, sizeof l); l.u = u; return &l; }
static const NameRow* GiveFn(const char* s) { int a = 0, b = Count(kGiveFn) - 1; while (a <= b) { int m = (a + b) / 2, c = strcmp(kGiveFn[m].var, s); if (!c) return &kGiveFn[m]; if (c < 0) a = m + 1; else b = m - 1; } return 0; }
static int StatCtbOf(int c);
__declspec(noinline) static void StatEvent(int h, u32* frame)
{
    if (!g_vars || !g_stats || !e_unit || GetCurrentThreadId() != g_main || GameObj() != g_vmGame || VmNow() != g_vm || !SameGame()) return;
    __try {
        CUnit* c = e_unit(h); if (!c || TypeOf(c) >> 24 != 'H') return; int u = *(int*)((u8*)c + 0x27C); if ((u32)(u - 1) >= NI - 1 || !A(JW, u)) return; int now[4] = { A(zM, u), A(A9I, u) + A(AsI, u), A(A9J, u) + A(AsJ, u), A(AsK, u) + A(AsL, u) };
        Led* l = LedOf(u, true); if (!l || !memcmp(now, l->last, sizeof now)) return; int d[4]; for (int i = 0; i < 4; i++) { d[i] = now[i] - l->last[i]; l->last[i] = now[i]; }
        int fr = -1; StackItem(frame, &fr, 8); const NameRow* g = 0; for (int i = 0; i < a_nstk && !g; i++) { const char* s = a_stk[i]; if (!strcmp(s, "BsT") || !strcmp(s, "BNu") || !strcmp(s, "CTU") || (s[0] == 'E' && s[1] == 'X' && s[2] >= 'u' && s[2] <= 'y' && !s[3])) return; g = GiveFn(s); }
        int k = 0, b = g && g->how == 1 ? I(AN) : 0; if (b > 0 && b < NI && A(lz, b) && A(AH, b) == u) k = BuffCtb(b, ON_HERO); else if (g && g->id[0]) k = CtbNamed(Code4(g->id), ON_HERO, u, -1, false); k = StatCtbOf(k);
        int at = -1; for (int i = 0; i < l->n; i++) if (l->e[i].c == k) at = i; bool less = d[0] + d[1] + d[2] + d[3] < 0;
        if (less && at < 0) for (int i = 0; i < l->n; i++) if (!((l->e[i].v[0] + d[0]) | (l->e[i].v[1] + d[1]) | (l->e[i].v[2] + d[2]) | (l->e[i].v[3] + d[3]))) at = i;        // taken away by another function: the entry of the same size
        if (at < 0 && !less && l->n < 40 && k) { at = l->n++; memset(&l->e[at], 0, sizeof l->e[at]); l->e[at].c = (u16)k; }
        if (at >= 0) { bool any = false; for (int i = 0; i < 4; i++) { int& v = l->e[at].v[i]; v += d[i]; if (v < 0) v = 0; any |= v != 0; } if (!any) l->e[at] = l->e[--l->n]; }
#ifdef DEBUGLOG
        static const char* seen[160]; static int ns; const char* s = g ? g->var : a_nstk > 3 ? a_stk[3] : "?"; int z = 0; while (z < ns && seen[z] != s) z++; if (z == ns && ns < 160) { seen[ns++] = s; Log("stat given: unit %d attack %+d Str %+d Agi %+d Int %+d by %s (%s>%s>%s>%s>%s) = %s, player %d", u, d[0], d[1], d[2], d[3], s, a_nstk > 0 ? a_stk[0] : "", a_nstk > 1 ? a_stk[1] : "", a_nstk > 2 ? a_stk[2] : "", a_nstk > 3 ? a_stk[3] : "", a_nstk > 4 ? a_stk[4] : "", k ? g_ctb[k].name : "?", k ? g_ctb[k].by : -1); }
#endif
    } __except (1) { static int e; if (e++ < 3) Log("stat event: exception"); }
}
// How the hero's stats made the amount: attack power (3 x main stat + weapons) and stats by the formula. Without any item or buff only the hero's own stats are left.
static int StatCtbOf(int c) { if (!c || (g_ctb[c].kind != C_ITEM && g_ctb[c].kind != C_TBONUS)) return c; int kind = g_ctb[c].kind == C_ITEM ? C_STAT : C_TSTAT; static u16 same[MAXC]; if (same[c] && g_ctb[same[c]].kind == kind && g_ctb[same[c]].id == g_ctb[c].id) return same[c]; int k = CtbOf(kind, ON_HERO, g_ctb[c].id, -1, g_ctb[c].ask ? 0 : g_ctb[c].name); if (kind == C_STAT) g_give[k] = g_give[c]; same[c] = (u16)k; return k; }       // what items give is kept under their stats
static int StatCtb(int e) { return StatCtbOf(CtbOfRec(e, ON_HERO)); }
static void AddMain(Parts& a, int c, double f, double main, double g = 0, double w = 0) { a.add(c, f, 0, g, w); if (main != 0) for (int i = 0; i < a.n; i++) if (a.p[i].c == c) { a.p[i].t += (float)main; return; } }          // t here: how much main stat that is
// Attack power and HP that a buff, a stack or an active gives (Aura of Retribution: +8 % attack power): no main stat, so the effect "main stat" has no size for them. Added up per contributor for one hit, then noted
static struct { int c; float v[OT_N]; } s_ot[64]; static int s_not;
static void OtAdd(int c, int k, double v) { if (!c || v == 0) return; int i = 0; while (i < s_not && s_ot[i].c != c) i++; if (i == s_not) { if (i == Count(s_ot)) return; memset(&s_ot[i], 0, sizeof *s_ot); s_ot[i].c = c; s_not++; } s_ot[i].v[k] += (float)v; }
static void OtNote() { for (int i = 0; i < s_not; i++) for (int k = 0; k < OT_N; k++) { float v = s_ot[i].v[k]; if (fabs(v) < 1e-3) continue; for (int z = 0; z < 2; z++) { int p = z ? g_hp : PL; if (p < 0 || p > PL) continue; float* q = g_oth[s_ot[i].c][k][p]; if (q[1] == 0) q[0] = q[1] = v; else { if (fabs(v) < fabs(q[0])) q[0] = v; if (fabs(v) > fabs(q[1])) q[1] = v; } } } }
static void ShareStat(Parts& o, int L, double amount, int unit, int list, double main = 0)        // a stat that a list of bonuses raises: split like the damage bonuses, but what items give is kept under their stats
{
    if (amount == 0 || !L) return; Mem m[66]; int ty, n = Collect(L, ON_HERO, unit, list, m, ty); double W = 0, B = 0; for (int i = 0; i < n; i++) { W += m[i].w; B += fabs(m[i].w); } if (W == 0 || fabs(W) < .05 * B) return; if (list == L_ATTACK || list == L_HP) for (int i = 0; i < n; i++) if (g_ctb[m[i].c].kind != C_BASE) OtAdd(StatCtbOf(m[i].c), list == L_ATTACK ? OT_ATKP : OT_HPP, m[i].x * (ty == 1 ? 1 : 100)); for (int i = 0; i < n; i++) if (g_ctb[m[i].c].kind != C_BASE) AddMain(o, StatCtbOf(m[i].c), amount * m[i].w / W, amount * m[i].w / W * main, amount * m[i].a / W, amount * m[i].o / W);        // g here: what the next one of the same type would give instead
}
static double StatGivers(int u, int m, const double k[4], double wa, double wh, double wm, Parts& a, bool again = true)       // what items and buffs add to: k[1] x Str + k[2] x Agi + k[3] x Int + wa x attack + wh x HP + wm x mana
{
    bool had = r_now; a.n = 0; bool oth = wa != 0 || wh != 0; if (oth) s_not = 0; for (int e = r_first[u]; e; e = r_next[e]) if (A(AA, e) && A(Ou, e) == u) { int t = A(Bar, e); if (!t) continue; if (wa != 0 && A(df, t)) OtAdd(StatCtb(e), OT_ATK, A(df, t)); if (wh != 0 && A(et, t)) OtAdd(StatCtb(e), OT_HP, A(et, t)); double x = k[1] * A(N6, t) + k[2] * A(Mm, t) + k[3] * A(Pa, t) + k[m] * A(EZ, t) + wa * A(df, t) + wh * A(et, t) + wm * A(cf, t); if (x != 0) AddMain(a, StatCtb(e), x, (m == 1 ? A(N6, t) : m == 2 ? A(Mm, t) : A(Pa, t)) + A(EZ, t)); }
    // the bonuses that raise a stat by a percentage, and flat main stat: the script adds them up in one number per stat
    const int num[4] = { 0, A(BZw, u), A(BZx, u), A(BZy, u) }, own[4] = { 0, A(ANW, u), A(ANX, u), A(ANY, u) }, all = A(o7, u), mp = A(o6, u), fl = A(o5, u);
    for (int i = 1; i < 4; i++) { if (k[i] == 0 || !num[i]) continue; double flat = i == m && fl ? R(E3, fl) : 0, pc = num[i] - flat, p1 = own[i] ? R(E3, own[i]) : 0, p2 = all ? R(E3, all) : 0, p3 = i == m && mp ? R(E3, mp) : 0, p = p1 + p2 + p3, in = i == m ? 1 / k[i] : 0;
        if (flat != 0) ShareStat(a, fl, k[i] * flat, u, L_MAIN, in); if (fabs(p) > 1e-4) { if (p1 != 0) ShareStat(a, own[i], k[i] * pc * p1 / p, u, L_STR + i - 1, in); if (p2 != 0) ShareStat(a, all, k[i] * pc * p2 / p, u, L_ALLSTATS, in); if (p3 != 0) ShareStat(a, mp, k[i] * pc * p3 / p, u, L_MAINPC, in); } }
    if (wa != 0 && A(BZu, u) && A(jT, u)) ShareStat(a, A(jT, u), wa * A(BZu, u), u, L_ATTACK); if (wh != 0 && A(BZv, u) && A(o4, u)) ShareStat(a, A(o4, u), wh * A(BZv, u), u, L_HP);
    if (Led* l = LedOf(u, false)) for (int i = 0; i < l->n; i++) { const int* v = l->e[i].v; if (wa != 0) OtAdd(l->e[i].c, OT_ATK, v[0]); AddMain(a, l->e[i].c, wa * v[0] + k[1] * v[1] + k[2] * v[2] + k[3] * v[3], v[m]); }
    if (!had && r_now && again) return StatGivers(u, m, k, wa, wh, wm, a, false);       // the list of records was renewed on the way: count again with the new one
    if (oth) OtNote();
    double X = 0; for (int i = 0; i < a.n; i++) X += a.p[i].f; return X;
}
static double StatParts(const Ring& r, Parts& ln, double* pred)
{
    *pred = 0; bool atk = A(AG, r.inst) > 0; if (r.frm < 0 && !atk) return 0; static const float only[8] = { 1 }; const float* w = atk ? only : kForm[r.frm].w; int u = r.uh, m = r.st[5]; if (m < 1 || m > 3) return 0; double k[4] = { 0, w[1], w[2], w[3] };
    int b = r.st[2] > r.st[1] ? 2 : 1; if (r.st[3] > r.st[b]) b = 3; k[m] += w[4] + 3 * w[0]; k[b] += w[5]; double tot = w[0] * r.st[0] + w[6] * r.st[4] + w[7] * r.st[6], L = 0; for (int i = 1; i < 4; i++) tot += k[i] * r.st[i]; if (tot <= 0) return 0; *pred = tot * r.aff;
    k[1] += 5 * w[6]; k[3] += 5 * w[7];          // 1 Str gives 5 HP, 1 Int 5 mana
    Parts a; double X = StatGivers(u, m, k, w[0], w[6], w[7], a);
    if (X > 0) { double own = tot - X; if (own < .02 * tot) own = .02 * tot; L = log(tot / own); Mem mm[66]; int n = 0; for (int i = 0; i < a.n && n < 64; i++) { mm[n].c = a.p[i].c; mm[n].w = a.p[i].f; mm[n].a = a.p[i].g / own; mm[n].o = a.p[i].w / own; mm[n++].x = a.p[i].f / own; } Split(ln, mm, n, tot / own - 1, 1, 1, L, FX_STAT, ON_HERO); for (int i = 0; i < a.n; i++) ln.size(a.p[i].c, FX_STAT, a.p[i].t, a.p[i].f / tot); }
#ifdef PROBE
    { static FILE* q; static DWORD last[NI]; DWORD now = GetTickCount(); if (!q) q = fopen("TWRPGBossDamage\\stats.txt", "w"); if (q && now - last[u] > 400) { last[u] = now; int bonus = 0, wt = e_stat[m](A(F, u), 0); fprintf(q, "%.2f\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%s\t%.4g\t%.4g", GameSec(), OwnerOf(r.us), m, r.st[m], wt, m == 1 ? A(BZw, u) : m == 2 ? A(BZx, u) : A(BZy, u), A(o5, u) ? (int)R(E3, A(o5, u)) : 0, r.st[0], r.frm >= 0 ? kForm[r.frm].fn : "attack", tot, X); (void)bonus; for (int i = 0; i < a.n; i++) fprintf(q, "\t%d:%s:%d:%.4g", g_ctb[a.p[i].c].kind, g_ctb[a.p[i].c].name, g_ctb[a.p[i].c].by, a.p[i].f / k[m]); fputc('\n', q); fflush(q); } }
#endif
    int el = atk ? 0 : kForm[r.frm].aff; if (el && r.aff > .1f && fabsf(r.aff - 1) > 1e-4f) { static const int f[9] = { 0, V_Xk, V_Ra, V_i9, V_dg, V_dh, V_di, V_Xk, V_Ra }; double l = log(r.aff), rest = r.aff - 1., all = rest;
        Mem mm[66]; int n = 0; auto put = [&](int c, double v) { if (n < 64) { mm[n].c = c; mm[n].w = v; mm[n++].x = v; } rest -= v; }; int e6 = el == 7 ? 1 : el == 8 ? 2 : el;
        for (int e = r_first[u]; e; e = r_next[e]) if (A(AA, e) && A(Ou, e) == u) { int t = A(Bar, e); double v = t ? (AR(g_v[f[el]], t) + R(cg, t)) * .01 : 0; if (v != 0) put(CtbOfRec(e, ON_HERO), v); }
        SharedOf(u, e6 + 1, rest * 100, false, [&](int c, double v) { put(c, v * .01); }); if (fabs(rest) > 1e-4) put(kBase(ON_HERO), rest); Split(ln, mm, n, all, 1, 1, l, FX_ELEM + e6, ON_HERO); L += l; }
    return L;
}
#ifdef PROBE
static void Probe(const Ring& r, const Tag& t, double pred, float fin)
{
    static FILE* q; if (!q && !(q = fopen("TWRPGBossDamage\\probe.txt", "w"))) return; int s = t.bt >> 8; fprintf(q, "H\t%.2f\t%d\t%s\t%d\t%d\t%.2f\t%.2f\t%.3f\t%.1f\t%d\t%d\t%d\t%d\t%d\t%d\t%s", GameSec(), OwnerOf(r.us), s > 0 && s < g_nslot ? g_slot[s].name : "?", s > 0 && s < g_nslot ? g_slot[s].k : 0, A(AG, r.inst), r.raw0, pred, r.aff, fin, r.st[0], r.st[1], r.st[2], r.st[3], r.st[4], r.st[5], r.frm >= 0 ? kForm[r.frm].fn : "-");
    for (int i = 0; i < 6 && r.stk[i]; i++) fprintf(q, "%c%s", i ? '>' : '\t', r.stk[i]); fputc('\n', q); static int k; if (!(++k & 63)) fflush(q);
}
#endif
// A crit is there because of the crit chance (0 without items, buffs and Agi) and is as strong as the crit damage (2x without them): both go back to whoever gives them. A skill that always crits keeps its crit.
static bool AlwaysCrits(const Ring& r) { if (A(AG, r.inst) > 0) return false; for (int i = 0; i < 3 && r.stk[i]; i++) { int a = 0, b = Count(kForce) - 1; while (a <= b) { int m = (a + b) / 2, c = strcmp(kForce[m], r.stk[i]); if (!c) return true; if (c < 0) a = m + 1; else b = m - 1; } } return false; }
static void CritParts(const Ring& r, Parts& ln, double x, double mul, u32 item, int itemFx)
{
    int own = CtbOf(C_CRIT, ON_HERO, 0, -1, "Critical hits"), u = r.uh; if (!g_crit || (u32)(u - 1) >= NI - 1 || mul <= 1) { ln.add(own, x); return; } Parts z; z.n = 0; double hd[HG] = { 0 }, hc[HG] = { 0 }; auto hero = [](double* h, int c, double v) { int q = HeroOf(c); if (q >= 0) { h[q] += v; h[q < 12 ? 24 : 25] += v; } }; auto lg = [](double part) { return -log(1 - (part > .98 ? .98 : part)); };
    bool always = AlwaysCrits(r); double more = mul > 2 ? mul - 2 : 0, wd = more / (1 + more) * (always ? 1 : .5), wc = 1 - wd; Parts a; a.n = 0; double X = 0;
    if (more > 1e-4) {        // crit damage above 2x
        auto put = [&](int c, double v) { a.add(c, v); X += v; }; for (int e = r_first[u]; e; e = r_next[e]) if (A(AA, e) && A(Ou, e) == u) { int t = A(Bar, e); double v = t ? R(Ng, t) : 0; if (v != 0) put(CtbOfRec(e, ON_HERO), v); }
        SharedOf(u, 9, more - X, false, put); double all = X > more ? X : more; for (int i = 0; i < a.n; i++) { NoteFx(a.p[i].c, FX_CRITDMG, a.p[i].f * 100); hero(hd, a.p[i].c, a.p[i].f / mul); z.add(a.p[i].c, x * wd * a.p[i].f / all, FX_CRITDMG, lg(a.p[i].f / mul)); z.size(a.p[i].c, FX_CRITDMG, a.p[i].f * 100, a.p[i].f / mul); } if (all - X > 1e-4) z.add(own, x * wd * (all - X) / all); }
    double ch = 0, ag = 0; if (always) z.add(item ? CtbOf(C_OWN, ON_HERO, item, -1) : own, x * wc, item ? itemFx : 0); else {
        ch = R(jR, u); ag = R(CAH, u); a.n = 0; X = 0; auto put = [&](int c, double v) { NoteFx(c, FX_CRIT, v); a.add(c, v); X += v; }; for (int e = r_first[u]; e; e = r_next[e]) if (A(AA, e) && A(Ou, e) == u) { int t = A(Bar, e); double v = t ? R(MP, t) : 0; if (v != 0) put(CtbOfRec(e, ON_HERO), v); }
        SharedOf(u, 8, ch - X - ag, false, put);
        if (ag > 0 && r.st[2] > 0) { const double k[4] = { 0, 0, 1, 0 }; Parts q; double g = StatGivers(u, r.st[5], k, 0, 0, 0, q), all = g > r.st[2] ? g : r.st[2]; for (int i = 0; i < q.n; i++) a.add(q.p[i].c, ag * q.p[i].f / all, FX_STAT, ag * q.p[i].g / all, ag * q.p[i].w / all); a.add(kBase(ON_HERO), ag * (all - g) / all); X += ag; }
        double all = X > ch ? X : ch; if (all < .01) z.add(own, x * wc); else { for (int i = 0; i < a.n; i++) hero(hc, a.p[i].c, (a.p[i].f - a.p[i].w) / all * (1 - 1 / mul)); for (int i = 0; i < a.n; i++) z.add(a.p[i].c, x * wc * a.p[i].f / all, a.p[i].fx ? a.p[i].fx : FX_CRIT, g_ctb[a.p[i].c].kind == C_BASE ? 0 : lg((a.p[i].f - a.p[i].g) / all * (1 - 1 / mul))); for (int i = 0; i < a.n; i++) if (!a.p[i].fx) z.size(a.p[i].c, FX_CRIT, a.p[i].f, a.p[i].f / all * (1 - 1 / mul)); if (all - X > .01) z.add(own, x * wc * (all - X) / all); } }
    for (int q = 0; q < HG; q++) { if (hd[q] != 0) g_hero[q] += lg(hd[q]); if (hc[q] != 0) g_hero[q] += lg(hc[q]); }
    double so = 0, si = 0; for (int i = 0; i < z.n; i++) if (Outer(z.p[i].c)) so += z.p[i].g; else si += z.p[i].f; double q = si > 1e-9 ? (x - so) / si : 1; for (int i = 0; i < z.n; i++) { ln.add(z.p[i].c, Outer(z.p[i].c) ? z.p[i].g : z.p[i].f * q, z.p[i].fx, z.p[i].g); ln.size(z.p[i].c, z.p[i].fx, z.p[i].x, z.p[i].x * z.p[i].k); }
#ifdef DEBUGLOG
    static u32 seen; u32 bit = 1u << (OwnerOf(r.us) & 31); if (!(seen & bit)) { seen |= bit; Log("crit of player %d: x%d/100, chance %d/10 %%, given by items, buffs and Agi %d/10 %%, Agi alone %d/10 %%", OwnerOf(r.us), (int)(mul * 100 + .5), (int)(ch * 10 + .5), (int)(X * 10 + .5), (int)(ag * 10 + .5)); }
#endif
}
// what would be missing without a whole item of the one who hits: all it does multiplied together (the parts' g still are logarithms here)
static void WholeItems(Parts& c, int me)
{
    int ix[128], n = 0; bool mine[128]; for (int i = 0; i < c.n; i++) { const Ctb& x = g_ctb[c.p[i].c]; c.p[i].w = 0; if (!IsItem(x.id)) continue; bool worn = x.kind == C_ITEM || x.kind == C_ONHIT || x.kind >= C_STAT, put = x.kind == C_BUFF || x.kind == C_DEBUFF; mine[n] = worn || (put && me >= 0 && x.by == me); if (mine[n] || (x.kind == C_DEBUFF && x.by < 0)) ix[n++] = i; }
    for (int a = 0; a < n; a++) { u32 id = g_ctb[c.p[ix[a]].c].id; bool first = true, has = false; for (int b = 0; b < n; b++) if (g_ctb[c.p[ix[b]].c].id == id) { if (b < a) { first = false; break; } has |= mine[b]; } if (!first || !has) continue; double sum = 0; for (int b = a; b < n; b++) if (g_ctb[c.p[ix[b]].c].id == id) sum += c.p[ix[b]].g; c.p[ix[a]].w = (float)(1 - exp(-sum)); }       // a debuff nobody signed counts for the one who wears its item
}
static float g_amount; static const char* g_how = "";
static void Contributions(Ring& r, Tag& t, u32 item)        // item: the hit is one the item itself makes
{
    float fin = R(Bd, r.inst); if (fin <= 0) return; Fresh(400); int hEar, hEat; Raw nw; ReadRaw(r, nw, &hEar, &hEat); Fac now, was; Factors(r, nw, now); Factors(r, r.w, was); int uc = A(UC, r.inst);
    // which version of the formula gives the final amount: stats of now or of before the hit (the hit itself may change some); a physical hit may have the armour step, which starts again from the amount without armour
    double q = uc == 1 && r.bd0 > 0 ? ArmourStep(r) / r.bd0 : 0, best = 0; int how = 0; for (int k = 0; k < 8; k++) { if (k & 6 && q <= 0 || (k & 6) == 4) continue; double v = Total(k & 1 ? was : now) * r.bd0 * (k & 4 ? 1 : r.rh) * (k & 2 ? q : 1); if (!k || fabs(v - fin) < fabs(best - fin) - 1e-6 * fin) { best = v; how = k; } }
    Fac f = how & 1 ? was : now; bool ok = fabs(best - fin) <= fin * .005 + 1 || (uc == 1 && !v_arm[0]); if (how & 4) r.nh = r.nl = 0;
    double sumH = 0; for (int i = 0; i < r.nh; i++) sumH += r.h[i].v; memset(g_hero, 0, sizeof g_hero); g_nheld = 0; double lnF = 0; Parts ln; ln.n = 0; auto L = [](double v) { return v < .01 ? log(.01) : log(v); };
    int Hs = r.H, S = r.S, as = r.Asl; double x;
    int fxOwn = FX_HIT; if (item) for (int i = 0; i < 6 && r.stk[i]; i++) if (FnItemOf(r.stk[i])) { fxOwn = FnFx(r.stk[i]); break; } g_hp = r.us ? OwnerOf(r.us) : -1;
    if (f.crit != 1 && f.crit > 0) { x = L(f.crit); lnF += x; CritParts(r, ln, x, f.crit, item, fxOwn); }
    if (f.ear != 0) { x = L(1. + f.ear); lnF += x; Share(ln, hEar, x, ON_HERO, as, L_VS_SKILL, f.ear); } if (f.zE != 0) { x = L(1. + f.zE); lnF += x; Share(ln, A(zE, as), x, ON_HERO, as, L_SKILL, f.zE); }
    if (f.hQ != 0) { int u = A(Ew, r.inst) ? as : Hs; x = L(1. + f.hQ); lnF += x; Share(ln, A(hQ, u), x, ON_HERO, u, L_MAGIC, f.hQ); }
    if (f.eat != 0) { x = L(1. + f.eat); lnF += x; Share(ln, hEat, x, ON_HERO, Hs, L_VS, f.eat); } if (f.jS != 0) { x = L(1. + f.jS); lnF += x; Share(ln, A(jS, Hs), x, ON_HERO, Hs, L_DEALT, f.jS); }
    if (f.a9f != 0) { x = L(1. + f.a9f); lnF += x; SharePlain(ln, f.a9f, x, Hs, g_v[V_YR], 10, FX_PERIODIC); } if (f.a9g != 0) { x = L(1. + f.a9g); lnF += x; SharePlain(ln, f.a9g, x, Hs, g_v[V_sT], 11, FX_PROC); }
    double za = f.anz / (1. + f.anz); if (f.tA != 0) { x = L(1. + f.tA * (1. + f.anz)); lnF += x; Share(ln, A(tA, S), x * (1 - za), ON_BOSS, S, L_MTAKEN, f.tA, 1 + f.anz); Share(ln, A(ANZ, S), x * za, ON_BOSS, S, L_AMPLIFY, f.anz, f.tA / (1 + f.tA)); }
    if (f.tB != 0) { x = L(1. + f.tB * (1. + f.anz)); lnF += x; Share(ln, A(tB, S), x * (1 - za), ON_BOSS, S, L_TAKEN, f.tB, 1 + f.anz); Share(ln, A(ANZ, S), x * za, ON_BOSS, S, L_AMPLIFY, f.anz, f.tB / (1 + f.tB)); }
    if (f.cp != 0) { x = L(1. - f.cp); lnF += x; Share(ln, A(cp, S), x, ON_BOSS, S, L_MRESIST, f.cp, -1); } if (f.ag != 0) { x = L(1. - f.ag); lnF += x; Share(ln, A(ag, S), x, ON_BOSS, S, L_REDUCE, f.ag, -1); }
    for (int i = 0; i < r.nl; i++) { lnF += r.l[i].v; ln.add(r.l[i].c, r.l[i].v, r.l[i].fx, r.l[i].v); ln.size(r.l[i].c, r.l[i].fx, 100 * (exp(r.l[i].v) - 1), 1 - exp(-r.l[i].v)); int q = HeroOf(r.l[i].c); if (q >= 0) { g_hero[q] += r.l[i].v; g_hero[q < 12 ? 24 : 25] += r.l[i].v; } }
    // what the boss itself resists or absorbs belongs to the base: base = what this hit does to this boss without any bonus
    int bo = OwnerOf(r.ut); double own = 0; int n = 0; for (int i = 0; i < ln.n; i++) { const Ctb& c = g_ctb[ln.p[i].c]; if (c.on == ON_BOSS && (c.kind == C_BASE || (ln.p[i].f < 0 && (c.by < 0 || c.by >= 10 || c.by == bo)))) own += ln.p[i].f; else ln.p[n++] = ln.p[i]; } ln.n = n; lnF -= own;
    double pred; lnF += StatParts(r, ln, &pred);
#ifdef PROBE
    Probe(r, t, pred, fin);
#endif
    double D = 0, Bf = 0; for (int i = 0; i < ln.n; i++) if (Outer(ln.p[i].c)) (g_ctb[ln.p[i].c].kind == C_DEBUFF ? D : Bf) += ln.p[i].f; lnF -= D + Bf;
    auto mean = [](double z) { return fabs(z) < 1e-7 ? 1. : (1 - exp(-z)) / z; }; double pD = mean(D), sD = exp(-D), pB = sD * mean(Bf), In = sD * exp(-Bf);      // debuffs outermost, then the buffs, inside them what the hero wears and is
    double rest = 1 - sumH, base = rest * exp(-lnF), per = fabs(lnF) < 1e-7 ? rest : (rest - base) / lnF; for (int i = 0; i < r.nh; i++) t.c.add(r.h[i].c, In * r.h[i].v, r.h[i].fx, -log(1 - (r.h[i].v > .999f ? .999 : r.h[i].v))); if (item) {         // without the item there would be no such hit: the item is one more partner (its part = the mean of the hit while everything else grows from nothing to full)
        double F = exp(lnF), b0 = rest / F, me = fabs(lnF) < 1e-3 ? 1 + lnF / 2 : (F - 1) / lnF; per = b0 * (fabs(lnF) < 1e-3 ? .5 + lnF / 3 : (F - me) / lnF); t.c.add(CtbOf(C_OWN, ON_HERO, item, -1), In * b0 * me, fxOwn, 30); }
    for (int i = 0; i < ln.n; i++) { const Ctb& c = g_ctb[ln.p[i].c]; t.c.add(ln.p[i].c, ln.p[i].f * (!Outer(ln.p[i].c) ? In * per : c.kind == C_DEBUFF ? pD : pB), ln.p[i].fx, ln.p[i].g); t.c.size(ln.p[i].c, ln.p[i].fx, ln.p[i].x, ln.p[i].x * ln.p[i].k); }
    { double hh[HG] = { 0 }; for (int i = 0; i < r.nh; i++) { int q = HeroOf(r.h[i].c); if (q >= 0) { hh[q] += r.h[i].v; hh[q < 12 ? 24 : 25] += r.h[i].v; } } for (int q = 0; q < HG; q++) { if (hh[q] != 0) g_hero[q] -= log(1 - (hh[q] > .999 ? .999 : hh[q])); t.hero[q] = g_hero[q] != 0 ? (float)(1 - exp(-g_hero[q])) : 0; } }
    t.nheld = (u8)g_nheld; memcpy(t.held, g_held, sizeof t.held); WholeItems(t.c, r.us ? OwnerOf(r.us) : -1);
    for (int i = 0; i < t.c.n; i++) { auto& p = t.c.p[i]; if (p.t < 0) { p.t = 0; continue; } double sum = p.g; for (int k = i + 1; k < t.c.n; k++) if (t.c.p[k].c == p.c) { sum += t.c.p[k].g; t.c.p[k].t = -1; } p.t = (float)(1 - exp(-sum)); } for (int i = 0; i < t.c.n; i++) t.c.p[i].g = (float)(1 - exp(-(double)t.c.p[i].g));
    g_chk.n++; if (ok && !(how & 2)) g_chk.ok++; else if (ok) { g_chk.phys++; float x = (float)q; if (!g_chk.lo || x < g_chk.lo) g_chk.lo = x; if (x > g_chk.hi) g_chk.hi = x; } else { g_chk.off++; t.c.n = t.nheld = 0; memset(t.hero, 0, sizeof t.hero); static int nlog; if (nlog < 400) { nlog++; Log("formula: instance %d type %d Ew %d cs %d NN %d OA %d hZ %d WP %d ge %d gp %08X: base %.1f x handlers %.4f x factors %.4f (now %.4f) = %.1f, final %.1f [ear %.3f zE %.3f hQ %.3f eat %.3f jS %.3f f %.3f g %.3f tA %.3f tB %.3f anz %.3f cp %.3f ag %.3f crit %.2f] armour: without %.1f known %d taken off %d through %.4f penetration %.3f | raw at start %.1f, %u ms ago, %d captures since, handlers %d+%d, hit %.1f %s", r.inst, uc, A(Ew, r.inst), A(cs, r.inst), A(NN, r.inst), A(OA, r.inst), A(hZ, r.inst), A(WP, r.inst), A(Ge, r.inst), A(Gp, r.inst), r.bd0, r.rh, Total(was), Total(now), best, fin, now.ear, now.zE, now.hQ, now.eat, now.jS, now.a9f, now.a9g, now.tA, now.tB, now.anz, now.cp, now.ag, now.crit, AR(v_arm[3], r.inst), AI(v_arm[2], r.inst), AI(v_arm[1], r.inst), AR(v_arm[4], r.S), R(E3, AI(v_arm[0], r.H)), r.raw0, GetTickCount() - r.tick, g_ring[g_head].no - r.no, r.nh, r.nl, g_amount, g_how); } }
}
static const Tag& Classify(int hs, int ht, CUnit* us, CUnit* ut, float amount, bool after = false, bool nested = false)
{
    TIMED(0); Tag& t = g_tag; t.ex = false; t.bt = 0; t.nb = 0; t.c.n = t.nheld = 0; memset(t.hero, 0, sizeof t.hero); r_now = false; if (!Js()) return t; bool exact; Ring* rp = FindRing(hs, ht, us, ut, amount, after, nested, exact); t.ex = exact; if (!rp || rp->inst < 0) return t; Ring& r = *rp; int i = r.inst, uc = A(UC, i); bool atk = A(AG, i) > 0;
    __try {
        if ((u32)(uc - 1) < 3) t.bt = uc; if (atk) t.bt |= 4; if (A(WP, i) == 1) t.bt |= 8; if (!g_src) return t;
        int ge = A(Ge, i), k = 0; u32 id = 0; bool item = false;
        if (ge) { id = A(Gp, i); if (ge > 4) return t; k = ge; if (ge == 1 && id) { int q = LI(I(J), I(QG), id), g = q > 0 ? A(BC, q) : 0, y = g > 0 ? A(BYr, g) : 0; if (y > 0) id = y; } }
        else if (A(cs, i) > 0) { if (atk) k = 4; else if (A(Ew, i) > 0) item = true; else if (r.item) item = true; else k = 4; } else if (!atk) item = true;
        if (item && g_items) { id = r.item; if (!id) id = RecItem(HandlerRec(r.jv)); if (id) { k = 2; id = HeldVersion(r.us, id); } }
        int s = SlotOf(k, id); t.bt |= s << 8;
        for (int b = 0; b < r.nb && s; b++) { if (k == 2 && r.bid[b] == id) continue; if (r.bfrac[b] <= 0) continue; const char* nm = 0; int o = SlotOf(2, r.bid[b]); nm = g_slot[o].name; int z = SlotOf(5, r.bid[b], s, nm); if (z) { t.bslot[t.nb] = z; t.bfrac[t.nb++] = r.bfrac[b]; } }
        if (g_stats && r.tracked && (exact || amount < 0)) {          // -1: the map set the life itself, the amount is not known; an event without damage (0) has nothing to split
            g_amount = amount; g_how = after ? "after" : nested ? "nested" : "before"; Contributions(r, t, s > 0 && s < g_nslot && g_slot[s].k == 2 ? g_slot[s].id : 0); }
    } __except (1) { static int e; if (e++ < 5) Log("classify: exception"); }
    return t;
}

// ------------------------------------------------------------------------------------------------ one fight
enum { TN = 120, SRC = 255, LOCKS = 32, CH = 16384, CF = 320, TB = 512, REST = 0x7FF, FH = 8192, FM = 64, LV = 400, OV = 48, NS = 4096 };
struct Cell { u32 key; float v; }; struct CInfo { u16 c; u32 up, last, upH; u32 pu[PL], puH[PL]; u16 m[TB]; short full; float top[PL + 1]; };       // m: who had it, one bit per hero (1 = the boss), per step of time; top: its greatest size per hero (last: the boss); full: the same as m for the times at that size (-1 = its size never changed)
struct FxCell { u32 key; float f, g; u32 n; float a, b, v, x0; int lv; u32 t0; u16 sf, sg, so; bool asked; };       // contributor, effect, player: share, what would be missing without it, hits. Effect 0: all effects of the contributor together
struct Fight {
    int active; CUnit* unit; int boss, game, kill; DWORD rt0; u32 t0, last, gameTime; SYSTEMTIME gameStart, started; double dmg[PL], dealt[PL]; u32 hits[PL]; char name[PL][40]; int cls[PL];
    float hp, maxhp; const char* state; int life, pending; u32 pendT; int phase; int seen[NP]; u32 pStart[NP], pLast[NP]; double pDmg[NP][PL], pDealt[NP][PL];
    double aDmg[NA][PL], aDealt[NA][PL]; int aSeen[NA]; u32 aStart[NA], aLast[NA];
    int bigOn; u32 bigT; int bigPl, bigPh; float bigHp; double bigAmt; Tag bigTag; u32 jumpT; float jumpHp, jumpMax; int jumpPh;
    u32 lcT; int lcPl, lcPh; double lcAmt; Tag lcTag; int hitPl; u32 hitT; int lockN; u32 lockT; float lockTop; struct { int pl, ph; double amt; Tag tag; } lock[LOCKS];
    u32 utype; void* vt; float manaMax; int combat; u32 outT; double ty[NP + 1][PL][6]; int nsrc; u16 srcId[SRC]; float src[SRC][NP + 1][PL]; float srcTy[SRC][PL][6];
    int tn; u32 tStep, tNext; u32 tt[TN + 1]; u8 tph[TN + 1]; float tk[TN + 1][PL]; float tty[TN + 1][PL][6];
    int ncell; Cell cell[CH]; u32 cStep, upLast, upPrev; int nci; CInfo ci[CF]; bool stats; int nfx, nfull; FxCell fx[FH]; u16 fm[FM][TB]; int nlv; u16 lv[LV][TB]; u32 hit0[PL][FX_FN]; int nov; u8 ovp[OV], ovPart[OV]; u16 ovH[OV][TB], ovN[OV][TB];
    int ns; u16 sat[NS];               // series over time: which cell, and in the upper 3 bits what of it (S_F share, S_G missing without it, S_V damage while it was on, S_A / S_B for the average size)
    float ts[TN + 1][SRC][PL];         // only the used rows are copied for the live file
    float sv[TN + 1][NS];              // the series at every moment of the timeline; not copied for the live file: only a finished fight writes them
};
static Fight* g_f[8]; static int g_cur = -1, g_kills[NB], g_repGame, g_lastTrain; static bool g_newGame; static void* g_gameCur; static u32 g_gameT0; static SYSTEMTIME g_gameSt; static u32 g_seq;
static char* g_recent[60]; static int g_nrecent; static char* g_train[20]; static int g_ntrain; static CUnit* h_unit[16]; static void* h_game[16]; static int h_cls[16];
static void ClearGameCaches() { r_ok = false; memset(b_vs, 0, sizeof b_vs); memset(s_own, 0, sizeof s_own); memset(b_known, 0, sizeof b_known); memset(b_itk, 0, sizeof b_itk); memset(c_key, 0, sizeof c_key); memset(r_none, 0, sizeof r_none); memset(r_q, 0, sizeof r_q); memset(r_ctb, 0, sizeof r_ctb); memset(g_ring, 0, sizeof g_ring); memset(g_hand, 0, sizeof g_hand); memset(g_trig, 0, sizeof g_trig); memset(g_eng, 0, sizeof g_eng); g_codeBase = 0; a_state = 0; g_nled = 0; g_nloose = 0; }
#define EACH(f) for (int _i = 0; _i < 8; _i++) if (Fight* f = g_f[_i]) if (f->active)
static void SetName(Fight& f, int p)
{
    if ((u32)p >= PL) return; if (!f.name[p][0]) { void* g = GameObj(); const char* s = 0; __try { u8* o = g && e_player ? e_player(g, p) : 0; s = o ? e_pname(o + 0x24) : 0; if (Bad(s, 1)) s = 0; } __except (1) { s = 0; } if (s && *s) Strip(s, f.name[p], 40); if (!f.name[p][0]) sprintf(f.name[p], "Player %d", p + 1); }
    if (h_cls[p] >= 0 && h_game[p] == GameObj()) f.cls[p] = h_cls[p];
}
static CInfo* InfoOf(Fight& f, int c) { for (int i = 0; i < f.nci; i++) if (f.ci[i].c == c) return &f.ci[i]; if (f.nci >= CF) return 0; CInfo& x = f.ci[f.nci++]; memset(&x, 0, sizeof x); x.c = (u16)c; x.full = -1; return &x; }
// Over time, for a part of the fight picked on the page: every contributor's share and what would be missing without it (effect 0), whole items, everything of one hero, and an item's single effects
enum { S_F, S_G, S_V, S_A, S_B };
static int SerNew(Fight& f, int cell, int what) { if (f.ns >= NS) return 0; int i = f.ns++; f.sat[i] = (u16)(cell | what << 13); for (int k = 0; k < f.tn; k++) f.sv[k][i] = 0; return i + 1; }
static void SerAsk(Fight& f, int cell, int c, int fx)
{
    FxCell& x = f.fx[cell]; x.asked = true; int k = g_ctb[c].kind; bool given = k == C_DEBUFF || k == C_BUFF || k == C_TSTAT || k == C_TBONUS;
    if (!fx) { x.sf = (u16)SerNew(f, cell, S_F); if (given) x.sg = (u16)SerNew(f, cell, S_G); } else if (fx == FX_ITEM || fx >= FX_HERO) x.sg = (u16)SerNew(f, cell, S_G); else { if (k == C_ITEM || k == C_ONHIT || k == C_OWN || k == C_TSTAT || k == C_TBONUS) x.sf = (u16)SerNew(f, cell, S_F);
        if (given && fx < FX_FN && f.ns + 3 <= NS) { x.so = (u16)SerNew(f, cell, S_V); SerNew(f, cell, S_A); SerNew(f, cell, S_B); } }          // so + 1, so + 2: for its average size
}
static void FxAdd(Fight& f, int c, int fx, int pl, bool add, double v, double g, bool hit, double a = 0, double b = 0, double on = 0) { u32 key = 1u << 31 | c << 14 | fx << 5 | pl << 1 | (int)add; u32 h = key * 0x9E3779B1u >> 19; for (int i = 0; i < FH; i++, h = (h + 1) & (FH - 1)) { FxCell& x = f.fx[h]; if (!x.key) { if (f.nfx > FH * 7 / 8) return; f.nfx++; x.key = key; } if (x.key == key) { if (!x.asked && !add) SerAsk(f, (int)h, c, fx); x.f += (float)v; x.g += (float)g; x.n += hit; x.a += (float)a; x.b += (float)b; x.v += (float)on; return; } } }
static void CellAdd(Fight& f, int c, int slot, int pl, bool add, double v) { u32 key = 1u << 31 | c << 16 | slot << 5 | pl << 1 | (int)add; u32 h = key * 0x9E3779B1u >> 18; for (int i = 0; i < CH; i++, h = (h + 1) & (CH - 1)) { Cell& x = f.cell[h]; if (x.key == key) { x.v += (float)v; return; } if (!x.key) { if (f.ncell > CH * 7 / 8 && slot != REST) { CellAdd(f, c, REST, pl, add, v); return; } f.ncell++; x.key = key; x.v = (float)v; InfoOf(f, c); return; } } }
static void SrcAdd(Fight& f, int bucket, int pl, double v, int bt, int slot)
{
    int i = 0; for (; i < f.nsrc; i++) if (f.srcId[i] == slot) break;
    if (i == f.nsrc) { if (i >= SRC - 1) { slot = OverLimit(); for (i = 0; i < f.nsrc; i++) if (f.srcId[i] == slot) break; } if (i == f.nsrc) { if (i >= SRC) return; f.nsrc++; f.srcId[i] = (u16)slot; memset(f.src[i], 0, sizeof f.src[i]); memset(f.srcTy[i], 0, sizeof f.srcTy[i]); for (int k = 0; k < f.tn; k++) memset(f.ts[k][i], 0, sizeof f.ts[k][i]); } }
    float x = (float)v; float& d = f.src[i][bucket][pl]; d += x; if (d < 0) d = 0; float* t = f.srcTy[i][pl]; t[bt & 3] += x; if (bt & 4) t[4] += x; if (bt & 8) t[5] += x; for (int k = 0; k < 6; k++) if (t[k] < 0) t[k] = 0;
}
enum { LV_GONE = 65535 };
// Stacks: how large a bonus was, step by step (from the hits). x0: its first size; a row of steps is only taken when the size changes. In 1/100 %, main stat in points
static void LevelNote(Fight& f, int c, int fx, int pl, double x, bool gone = false)        // gone: the hit went without this part of the bonus, while another part of it was there
{
    int kind = g_ctb[c].kind; if (fx >= FX_FN || fx == FX_CRIT || fx == FX_CRITDMG || !(kind == C_DEBUFF || kind == C_BUFF || kind == C_TSTAT || kind == C_TBONUS) || (!gone && fabs(x) < .01)) return; u32 key = 1u << 31 | c << 14 | fx << 5 | pl << 1, h = key * 0x9E3779B1u >> 19; FxCell* q = 0;
    for (int i = 0; i < FH; i++, h = (h + 1) & (FH - 1)) { FxCell& e = f.fx[h]; if (!e.key) { if (gone || f.nfx > FH * 7 / 8) return; f.nfx++; e.key = key; } if (e.key == key) { q = &e; break; } } if (!q || (gone && q->x0 == 0)) return;
    auto code = [&](double x) { double v = fabs(x) * (fx == FX_STAT ? 1 : 100) + .5; return (u16)(v > 65534 ? 65534 : v < 1 ? 1 : v); }; if (!f.cStep) f.cStep = 500; u32 t = Clock() - f.t0, at = t / f.cStep; if (at >= TB) return;
    bool late = false; u32 h0 = f.hit0[pl][fx] ? (f.hit0[pl][fx] - 1) / f.cStep : at;          // late: hits of this kind went without this part before, while the bonus was on
    if (q->x0 == 0) { q->x0 = (float)x; q->t0 = t; bool two = false; for (int y = 1; y < FX_PERIODIC && !two; y++) two = y != fx && g_fxp[c][y][pl][0] != 0; CInfo* ci = two && h0 + 1 < at ? InfoOf(f, c) : 0; int bit = g_ctb[c].on == ON_BOSS ? 1 : 1 << pl; if (ci) for (u32 k = h0; k < at && !late; k++) late = (ci->m[k] & bit) != 0; if (!late) return; }
    if (!q->lv) { if ((!late && !gone && fabs(x - q->x0) <= .02 * fabs(q->x0)) || f.nlv >= LV) return; u16* m = f.lv[f.nlv++]; q->lv = f.nlv; memset(m, 0, sizeof f.lv[0]); u32 s0 = q->t0 / f.cStep; for (u32 k = 0; k < at; k++) m[k] = k >= s0 || h0 >= s0 ? code(q->x0) : (u16)LV_GONE; }
    u16& to = f.lv[q->lv - 1][at]; if (!gone) to = code(x); else if (!to) to = LV_GONE;
}
static void LevelGone(Fight& f, const Tag& g, int pl, bool add)
{
    if ((u32)pl >= PL) return; u32 has = 0; for (int i = 0; i < g.c.n; i++) { const auto& p = g.c.p[i]; if (p.k != 0 && p.fx > 0 && p.fx < FX_FN) has |= 1u << p.fx; }
    for (int i = 0; i < g.c.n; i++) { const auto& p = g.c.p[i]; if (p.k == 0 || p.fx <= 0 || (add && g_ctb[p.c].on == ON_BOSS)) continue; u32 own = 0; bool first = true; for (int j = 0; j < g.c.n; j++) if (g.c.p[j].c == p.c && g.c.p[j].k != 0 && g.c.p[j].fx > 0) { if (j < i) first = false; if (g.c.p[j].fx < FX_FN) own |= 1u << g.c.p[j].fx; }
        if (first) for (int x = 1; x < FX_FN; x++) if ((has & ~own) >> x & 1 && g_fxp[p.c][x][pl][0] != 0 && !(add && (x == L_VS || x == L_VS_SKILL))) LevelNote(f, p.c, x, pl, 0, true); }
}
static int LevelRuns(const u16* m, int k, int end, double tol, Out* o)      // as runs "size x steps"; no hit in a step: as before
{
    int n = 0, len = 0, prev = 0, last = 0; for (int i = 0; i < end && !last; i++) last = m[i]; if (last == LV_GONE) last = 0;
    for (int i = 0; i < end + k; i += k) { int v = -1; if (i < end) { for (int j = i; j < i + k && j < end; j++) if (m[j]) last = m[j] == LV_GONE ? 0 : m[j]; v = last; if (len && fabs((double)v - prev) <= tol * prev) v = prev; } if (len && v != prev) { if (o) o->f("%s%dx%d", n ? "," : "", prev, len); n++; len = 0; } if (i >= end) break; prev = v; len++; }
    return n;
}
// When was a bonus held back by a larger one of its type? ovH: this player's hit went without it, ovN: a hit in which nothing held it back; ovPart: the rest of its effects counted all the same
static void HeldNote(Fight& f, const Tag& g, int pl, bool add)
{
    if (!g.c.n || (!g.nheld && !f.nov)) return; if (!f.cStep) f.cStep = 500; u32 at = (Clock() - f.t0) / f.cStep; if (at >= TB) return; u32 low = 0, high = 0; auto skip = [&](int q) { return add && g_ctb[g_over[q].lose].on == ON_BOSS; };
    for (int k = 0; k < g.nheld; k++) { int q = g.held[k], i = 0; if (skip(q)) continue; while (i < f.nov && f.ovp[i] != q) i++; if (i == f.nov) { if (i >= OV) continue; f.nov++; f.ovp[i] = (u8)q; f.ovPart[i] = 0; memset(f.ovH[i], 0, sizeof f.ovH[0]); memset(f.ovN[i], 0, sizeof f.ovN[0]); }
        f.ovH[i][at] |= 1 << pl; (i < 32 ? low : high) |= 1u << (i & 31); for (int n = 0; n < g.c.n && !f.ovPart[i]; n++) if (g.c.p[n].c == g_over[q].lose && g.c.p[n].k != 0) f.ovPart[i] = 1; }
    for (int i = 0; i < f.nov; i++) if (!((i < 32 ? low : high) >> (i & 31) & 1) && !skip(f.ovp[i])) f.ovN[i][at] |= 1 << pl;
}
static void TyAdd(Fight& f, int bucket, int pl, double v, const Tag& g)          // every counted piece of damage ends up here
{
    double* t = f.ty[bucket][pl]; t[g.bt & 3] += v; if (g.bt & 4) t[4] += v; if (g.bt & 8) t[5] += v; for (int k = 0; k < 6; k++) if (t[k] < 0) t[k] = 0;
    double rest = v; for (int i = 0; i < g.nb; i++) { double p = v * g.bfrac[i]; SrcAdd(f, bucket, pl, p, g.bt, g.bslot[i]); rest -= p; } int s = g.bt >> 8 & 0xFFF; SrcAdd(f, bucket, pl, rest, g.bt, s);
    if (v > 0 && (u32)pl < PL) { u32 t = Clock() - f.t0 + 1; for (int i = 0; i < g.c.n; i++) { const auto& p = g.c.p[i]; if (p.k != 0 && p.fx > 0 && p.fx < FX_FN && !f.hit0[pl][p.fx] && !(bucket == ADDS && g_ctb[p.c].on == ON_BOSS)) f.hit0[pl][p.fx] = t; } }
    for (int i = 0; i < g.c.n; i++) { const auto& p = g.c.p[i]; bool add = bucket == ADDS; if (p.f != 0) CellAdd(f, p.c, s, pl, add, v * p.f); if (p.t != 0 || p.f != 0) FxAdd(f, p.c, 0, pl, add, v * p.f, v * p.t, false); if (p.w != 0) FxAdd(f, p.c, FX_ITEM, pl, add, 0, v * p.w, false); if (!add && p.fx) FxAdd(f, p.c, p.fx, pl, false, v * p.f, v * p.g, v > 0 && p.fx >= FX_HIT, v * p.k * p.x, v * p.k, p.k != 0 ? v : 0);
        if (p.k != 0 && v > 0 && !(add && (g_ctb[p.c].on == ON_BOSS || p.fx == L_VS || p.fx == L_VS_SKILL))) LevelNote(f, p.c, p.fx, pl, p.x); }
    if (v > 0) { HeldNote(f, g, pl, bucket == ADDS); LevelGone(f, g, pl, bucket == ADDS); }
    for (int q = 0; q < HG; q++) if (g.hero[q] != 0) FxAdd(f, 0, FX_HERO + q, pl, bucket == ADDS, 0, v * g.hero[q], false);
}
static void Credit(Fight& f, int pl, int ph, double amt, u32 now, const Tag& g)
{
    if ((u32)pl >= PL || amt <= 0 || ph < 0) return; if (amt >= 1e6) Log("BIG credit: %s player %d phase %d: %u, HP now %u of %u, lock group(s) %d", g_boss[f.boss].name, pl, ph, U(amt), U(f.hp), U(f.maxhp), f.lockN);
    TyAdd(f, ph, pl, amt, g); f.dmg[pl] += amt; f.hits[pl]++; f.pDmg[ph][pl] += amt; if (!f.seen[ph]) { f.seen[ph] = 1; f.pStart[ph] = now; } f.pLast[ph] = now; SetName(f, pl);
}
static void Sample(Fight& f, u32 now, bool force)      // the timeline
{
    if (f.phase < 0) return; u32 t = now - f.t0; if (!force && t < f.tNext) return; if (force) { while (f.tn && f.tt[f.tn - 1] >= t) f.tn--; } else if (f.tn && f.tt[f.tn - 1] >= t) return;
    if (f.tn >= TN) { for (int i = 0; 2 * i < f.tn; i++) { f.tt[i] = f.tt[2 * i]; f.tph[i] = f.tph[2 * i]; memcpy(f.tk[i], f.tk[2 * i], sizeof f.tk[0]); memcpy(f.tty[i], f.tty[2 * i], sizeof f.tty[0]); memcpy(f.ts[i], f.ts[2 * i], sizeof f.ts[0]); memcpy(f.sv[i], f.sv[2 * i], f.ns * sizeof f.sv[0][0]); } f.tn = (f.tn + 1) / 2; f.tStep *= 2; }
    int n = f.tn++, np = g_boss[f.boss].nph; f.tt[n] = t; f.tph[n] = (u8)f.phase; f.tNext = t + f.tStep; for (int p = 0; p < PL; p++) { f.tk[n][p] = (float)f.dmg[p]; for (int k = 0; k < 6; k++) { double s = 0; for (int i = 0; i < np; i++) s += f.ty[i][p][k]; f.tty[n][p][k] = (float)s; } }
    for (int i = 0; i < f.nsrc; i++) for (int p = 0; p < PL; p++) { float s = 0; for (int k = 0; k < np; k++) s += f.src[i][k][p]; f.ts[n][i][p] = s; }
    for (int i = 0; i < f.ns; i++) { const FxCell& x = f.fx[f.sat[i] & (FH - 1)]; int w = f.sat[i] >> 13; f.sv[n][i] = w == S_F ? x.f : w == S_G ? x.g : w == S_V ? x.v : w == S_A ? x.a : x.b; }
}

static int FightIdx(Fight& f) { for (int i = 0; i < 8; i++) if (g_f[i] == &f) return i; return -1; }
static void SettleLock(Fight& f, float hp, u32 now)     // the map held the boss's HP; when it lets go, the lost HP is shared out by the damage of the locked hits
{
    double d = f.hp; if (hp > 0) d -= hp; double sum = 0; int n = 0; for (int i = 0; i < f.lockN; i++) if (f.lock[i].pl >= 0) { sum += f.lock[i].amt; n++; }
    if (n && d > 0) { for (int i = 0; i < f.lockN; i++) { auto& e = f.lock[i]; if (e.pl < 0) continue; double v = sum > 0 ? d * e.amt / sum : d / n; Credit(f, e.pl, e.ph, v, now, e.tag); f.dealt[e.pl] += v; f.pDealt[e.ph][e.pl] += v; }
        static u32 t; if (now - t > 10000 || d >= 1e6) { t = now; Log("%s: HP lock: %u HP lost during %d locked hit group(s), shared out", g_boss[f.boss].name, U(d), n); } }
    if (hp > 0) f.hp = hp; f.lockN = 0;
}
static void SettleBig(Fight& f, bool restored, float hp, u32 now)
{
    double v = f.bigAmt; if (restored) { double d = (double)f.bigHp - hp; if (d < v) v = d; } if (v < 0) v = 0;
    Log("%s: big hit settled: %u of %u counted (%s)", g_boss[f.boss].name, U(v), U(f.bigAmt), restored ? "HP was put back to a cap" : "HP stayed down"); Credit(f, f.bigPl, f.bigPh, v, now, f.bigTag); f.bigOn = 0;
}

// ------------------------------------------------------------------------------------------------ writing a fight as JSON
static const char* B(bool b) { return b ? "true" : "false"; }
static void TyJson(Out& o, const char* key, double t[PL][6]) { bool any = false; for (int p = 0; p < PL; p++) { double s = t[p][0] + t[p][1] + t[p][2] + t[p][3]; if (s < .5) continue; o.f(any ? ",[%d" : ",\"%s\":[[%d", any ? (void*)p : (void*)key, p); for (int k = 0; k < 6; k++) o.f(",%u", U(t[p][k])); o.f("]"); any = true; } if (any) o.f("]"); }
static void Csv(Out& o, Fight& f, const float* first, size_t stride) { u32 prev = 0; for (int i = 0; i < f.tn; i++) { u32 v = U(*(const float*)((const char*)first + stride * i) / 1000); if (i) o.f(","); if (v != prev) o.f("%d", (int)(v - prev)); prev = v; } }
static int cmpCell(const void* a, const void* b) { const Cell *x = (const Cell*)a, *y = (const Cell*)b; u32 i = x->key >> 16, j = y->key >> 16; return i != j ? (i < j ? -1 : 1) : fabs(x->v) > fabs(y->v) ? -1 : 1; }
static Cell g_cells[CH];
static int cmpFx(const void* a, const void* b) { u32 i = ((const FxCell*)a)->key, j = ((const FxCell*)b)->key; return i < j ? -1 : i > j; } static FxCell g_fxc[FH];
static int Runs(const u16* m, int k, Out* o)      // the timeline of one buff as runs "mask x steps", k steps taken together
{
    int n = 0, len = 0, prev = 0, end = TB; while (end > 0 && !m[end - 1]) end--;
    for (int i = 0; i < end + k; i += k) { int v = 0; if (i < end) for (int j = i; j < i + k && j < TB; j++) v |= m[j]; if (i >= end) v = -1; if (len && v != prev) { if (o) o->f("%s%xx%d", n ? "," : "", prev, len); n++; len = 0; } if (i >= end) break; prev = v; len++; }
    return n;
}
static bool g_ser = true, g_ctbCut;
// A series as text: "largest growth in one step of the timeline","one character per step": '#' = 0 up to '~' = the largest (90 sizes, without '\\'). What rounding leaves is carried to the next step, so it never adds up.
// '!' and a character: that many empty steps. A third value: the smallest growth, when it goes below 0
static void SerJson(Out& o, Fight& f, int s)
{
    double hi = 0, lo = 0, prev = 0; for (int i = 0; i < f.tn; i++) { double v = f.sv[i][s], d = v - prev; prev = v; if (d > hi) hi = d; if (d < lo) lo = d; } hi = ceil(hi); lo = floor(lo); if (hi - lo < 1) hi = lo + 1;
    char b[2 * TN + 8]; int n = 0, none = 0; double step = (hi - lo) / 90, err = 0; prev = 0; auto ch = [](int q) { return (char)(35 + q + (35 + q >= 92)); }; auto flush = [&] { if (none >= 3) { while (none) { int k = none > 90 ? 90 : none; b[n++] = '!'; b[n++] = ch(k); none -= k; } } else while (none) { b[n++] = '#'; none--; } };
    for (int i = 0; i < f.tn; i++) { double v = f.sv[i][s], want = v - prev + err; prev = v; int q = (int)floor((want - lo) / step + .5); if (q < 0) q = 0; if (q > 90) q = 90; err = want - (lo + q * step); if (!q && lo == 0) { none++; continue; } flush(); b[n++] = ch(q); } flush(); b[n] = 0;
    o.f("%.0f,\"%s\"", hi, b); if (lo < 0) o.f(",%.0f", lo);
}
static void CtbJson(Out& o, Fight& f, u32 now)
{
    if (!f.stats) return; u32 dur = f.last - f.t0; int n = 0; for (int i = 0; i < CH; i++) if (f.cell[i].key) g_cells[n++] = f.cell[i]; qsort(g_cells, n, sizeof(Cell), cmpCell); float th = .5f; for (;; th *= 2) { int k = 0; for (int i = 0; i < n; i++) if (fabs(g_cells[i].v) >= th) k++; if (k <= 2600) break; }
    int join = 1; for (; join < 64; join *= 2) { int r = 0; for (int i = 0; i < f.nci; i++) if (f.ci[i].last) { r += Runs(f.ci[i].m, join, 0); if (f.ci[i].full >= 0) r += Runs(f.fm[f.ci[i].full], join, 0); } if (r <= 4000) break; }
    int nf = 0; double all = 0; for (int p = 0; p < PL; p++) all += f.dmg[p]; for (int i = 0; i < FH; i++) if (f.fx[i].key) g_fxc[nf++] = f.fx[i]; qsort(g_fxc, nf, sizeof(FxCell), cmpFx); float tf = (float)(all * 2e-5); if (tf < .5f) tf = .5f;
    int lend = (int)(dur / (f.cStep ? f.cStep : 500)) + 1; if (lend > TB) lend = TB; double ltol = .015; for (int go = 0; go < 6; go++, ltol *= 2) { int r = 0; for (int i = 0; i < f.nlv; i++) r += LevelRuns(f.lv[i], join, lend, ltol, 0); if (r <= 3000) break; }
    int save = o.n; o.f(",\"ctb\":["); bool any = false; for (int i = 0; i < n;) {
        int c = g_cells[i].key >> 16 & 0x7FFF, j = i; while (j < n && (g_cells[j].key >> 16 & 0x7FFF) == (u32)c) j++; Ctb& C = g_ctb[c]; char id[8]; if (C.id > 0xFFFFFF) Id4(C.id, id); else sprintf(id, C.id ? "%u" : "", C.id);
        double tot = 0; for (int k = i; k < j; k++) tot += fabs(g_cells[k].v); if (tot < 1) { i = j; continue; }
        o.f("%s{\"k\":%d,\"on\":%d,\"id\":\"%s\",\"n\":", any ? "," : "", C.kind, C.on, id); any = true; o.q(C.name); if (C.by >= 0) o.f(",\"by\":%d", C.by); const Give& G = g_give[c]; if (C.kind == C_ITEM || C.kind == C_STAT) { char g[160]; int q = 0; auto put = [&](char w, int v, bool tenth) { if (v && q < 140) q += tenth && v % 10 ? sprintf(g + q, "%s%c%d.%d", q ? "," : "", w, v / 10, abs(v % 10)) : sprintf(g + q, "%s%c%d", q ? "," : "", w, tenth ? v / 10 : v); };
            put('m', G.main, false); put('s', G.str, false); put('a', G.agi, false); put('i', G.in, false); put('w', G.atk, false); put('h', G.hp, false); put('n', G.mana, false); put('d', G.dmg, true); for (int e = 0; e < 7; e++) put("123456A"[e], G.el[e], true); if (q) o.f(",\"g\":\"%s\"", g); }
        for (int a = 0; a < 2; a++) { double rest[PL] = { 0 }; bool first = true; for (int k = i; k < j; k++) { u32 y = g_cells[k].key; if ((y & 1) != (u32)a) continue; int p = y >> 1 & 15, sl = y >> 5 & 0x7FF; if (sl == REST || fabs(g_cells[k].v) < th) { if (p < PL) rest[p] += g_cells[k].v; continue; } o.f("%s[%d,%d,%.0f]", first ? a ? ",\"ad\":[" : ",\"d\":[" : ",", p, sl, g_cells[k].v); first = false; }
            for (int p = 0; p < PL; p++) if (fabs(rest[p]) >= .5) { o.f("%s[%d,-1,%.0f]", first ? a ? ",\"ad\":[" : ",\"d\":[" : ",", p, rest[p]); first = false; } if (!first) o.f("]"); }
        CInfo* x = 0; for (int k = 0; k < f.nci; k++) if (f.ci[k].c == c) x = &f.ci[k]; if (x && x->last) { o.f(",\"up\":%u,\"st\":%u,\"m\":\"", x->upH < dur ? x->upH : dur, f.cStep * join); Runs(x->m, join, &o); o.f("\""); if (x->full >= 0) { o.f(",\"mf\":\""); Runs(f.fm[x->full], join, &o); o.f("\""); } bool any2 = false; for (int p = 0; p < PL; p++) if (x->puH[p]) { o.f("%s[%d,%u]", any2 ? "," : ",\"pu\":[", p, x->puH[p] < dur ? x->puH[p] : dur); any2 = true; } if (any2) o.f("]"); }
        int z = 0, e = nf; { int b = nf; while (z < b) { int m = (z + b) / 2; if ((g_fxc[m].key >> 14 & 0x3FF) < (u32)c) z = m + 1; else b = m; } } e = z; while (e < nf && (g_fxc[e].key >> 14 & 0x3FF) == (u32)c) e++;       // its effects
        for (int a = 0; a < 4; a++) { bool y = false; for (int k = z; k < e; k++) if ((g_fxc[k].key >> 5 & 0x1FF) == (a & 2 ? FX_ITEM : 0u) && (g_fxc[k].key & 1) == (u32)(a & 1) && fabs(g_fxc[k].g) >= .5f) { o.f("%s[%d,%.0f]", y ? "," : a == 3 ? ",\"wa\":[" : a == 2 ? ",\"wi\":[" : a ? ",\"ga\":[" : ",\"gn\":[", g_fxc[k].key >> 1 & 15, g_fxc[k].g); y = true; } if (y) o.f("]"); }
        if (g_ser && !f.active) for (int a = 0; a < 4; a++) { static const char* const nm[4] = { ",\"sf\":[", ",\"sg\":[", ",\"sw\":[", ",\"sx\":[" }; bool y = false;          // the series: share, missing without it, whole item, single effects of an item
            for (int k = z; k < e; k++) { const FxCell& q = g_fxc[k]; int x = q.key >> 5 & 0x1FF, pl = q.key >> 1 & 15; if (q.key & 1 || pl >= PL || (a == 3 ? !x || x == FX_ITEM : x != (a == 2 ? FX_ITEM : 0))) continue; int s = a == 0 || a == 3 ? q.sf : q.sg; double v = a == 0 || a == 3 ? q.f : q.g, lim = f.dmg[pl] * (a == 3 ? .002 : .001); if (!s || fabs(v) < (lim > 1 ? lim : 1)) continue;
                if (a == 3) { int m = 0; for (int i = z; i < e; i++) m += (g_fxc[i].key >> 5 & 0x1FF) && (g_fxc[i].key >> 5 & 0x1FF) != FX_ITEM && (g_fxc[i].key & 31) == (q.key & 31) && fabs(g_fxc[i].f) >= 1; if (m < 2) continue; } o.f("%s[", y ? "," : nm[a]); y = true; if (a == 3) { if (x >= FX_FN && x - FX_FN < g_nfn) { o.q(g_fn[x - FX_FN]); o.f(","); } else o.f("%d,", x); } o.f("%d,", pl); SerJson(o, f, s - 1); o.f("]"); }
            if (y) o.f("]"); }
        if (g_ser && !f.active) for (int a = 0; a < 3; a++) { static const char* const nm[3] = { ",\"so\":[", ",\"sa\":[", ",\"sb\":[" }; bool y = false;          // the damage while an effect was on (not when it always was, nor twice for effects that came together), and for changing sizes the two sums of the average
            for (int k = z; k < e; k++) { const FxCell& q = g_fxc[k]; int x = q.key >> 5 & 0x1FF, pl = q.key >> 1 & 15; if (q.key & 1 || pl >= PL || !q.so || q.v < f.dmg[pl] * .002 || q.v < 1 || (a ? !q.lv : q.v > f.dmg[pl] * .98)) continue; if (!a) { bool same = false; for (int i = z; i < k && !same; i++) same = g_fxc[i].so && (g_fxc[i].key & 31) == (q.key & 31) && fabs(g_fxc[i].v - q.v) <= .001 * q.v; if (same) continue; }
                o.f("%s[%d,%d,", y ? "," : nm[a], x, pl); y = true; SerJson(o, f, q.so - 1 + a); o.f("]"); } if (y) o.f("]"); }
        int was = 0; for (int k = z; k < e; k++) { const FxCell& q = g_fxc[k]; int x = q.key >> 5 & 0x1FF; if (!x || x == FX_ITEM || (fabs(q.f) < tf && fabs(q.g) < tf)) continue; if (x != was) { o.f(was ? "]," : ",\"fx\":["); if (x >= FX_FN && x - FX_FN < g_nfn) { o.f("["); o.q(g_fn[x - FX_FN]); o.f(",0,0"); } else o.f("[%d,%.4g,%.4g", x, x < FX_FN ? g_fxv[c][x][0] : 0, x < FX_FN ? g_fxv[c][x][1] : 0); was = x; } int pl = q.key >> 1 & 15; o.f(",[%d,%.0f,%.0f,%u", pl, q.f, q.g, q.n); if (pl < PL && (x < FX_FN || q.b != 0)) { static const float no[2]; const float *a = x < FX_FN ? g_fxp[c][x][pl] : no, *b = x < FX_FN ? g_fxv[c][x] : no; if (a[1] == 0) a = b; if (q.b != 0) { o.f(",%.4g,%.4g,%.0f,%.6g,%.0f", a[0], a[1], q.a, q.b, q.v); if (q.lv && x < FX_FN) { o.f(",\""); LevelRuns(f.lv[q.lv - 1], join, lend, ltol, &o); o.f("\""); } } else if (fabs(a[0] - b[0]) > .01 * fabs(b[0]) || fabs(a[1] - b[1]) > .01 * fabs(b[1])) o.f(",%.4g,%.4g", a[0], a[1]); } o.f("]"); } if (was) o.f("]]");
        if (C.kind != C_STAT && C.kind != C_ITEM) { static const int kind[OT_N] = { 12, 14, 15, 16 }; bool y = false; for (int k = 0; k < OT_N; k++) { const float* t = g_oth[c][k][PL]; if (t[1] == 0) continue; o.f("%s[%d,%.6g,%.6g", y ? "," : ",\"ot\":[", kind[k], t[0], t[1]); y = true;
            for (int p = 0; p < PL; p++) { const float* q = g_oth[c][k][p]; if (q[1] != 0 && (fabs(q[0] - t[0]) > .005 * fabs(t[0]) || fabs(q[1] - t[1]) > .005 * fabs(t[1]))) o.f(",[%d,%.6g,%.6g]", p, q[0], q[1]); } o.f("]"); } if (y) o.f("]"); }          // attack power and HP it gives, with the page's numbers for them
        { int k = 0; for (int q = 0; q < g_nover && k < 12; q++) { const Over& v = g_over[q]; if (v.win != c || (int)(v.t - f.rt0) < 0) continue; const Ctb& l = g_ctb[v.lose]; if (l.id > 0xFFFFFF) Id4(l.id, id); else sprintf(id, l.id ? "%u" : "", l.id); o.f("%s[\"%s\",%d,", k++ ? "," : ",\"ov\":[", id, l.by); o.q(l.name); o.f(",%d,%.4g,%.4g", v.list, v.xl, v.xw);
            for (int i = 0; i < f.nov; i++) if (f.ovp[i] == q) { static u16 st[TB]; u16 now = 0; for (int z = 0; z < TB; z++) { u16 H = f.ovH[i][z], N = f.ovN[i][z]; now = (u16)((now & ~N) | H); st[z] = z < lend ? now : 0; } o.f(",%d,\"", f.ovPart[i]); Runs(st, join, &o); o.f("\""); break; } o.f("]"); } if (k) o.f("]"); }       // the smaller ones of the same type that did not count next to it
        o.f("}"); i = j; }
    o.f("]"); for (int a = 0; a < 4; a++) { bool y = false; for (int k = 0; k < nf && !(g_fxc[k].key >> 14 & 0x3FF); k++) { int q = (int)(g_fxc[k].key >> 5 & 0x1FF) - FX_HERO; if (q < 0 || q >= HG || (g_fxc[k].key & 1) != (u32)(a & 1) || (q >= 24 ? q == 25 : q >= 12) != (a >= 2) || fabs(g_fxc[k].g) < .5f) continue; static const char* const nm[4] = { "hb", "hba", "hd", "hda" }; if (y) o.f(","); else o.f(",\"%s\":[", nm[a]); o.f("[%d,%d,%.0f]", q >= 24 ? -1 : q % 12, g_fxc[k].key >> 1 & 15, g_fxc[k].g); y = true; } if (y) o.f("]"); }
    if (g_ser && !f.active) for (int a = 0; a < 2; a++) { bool y = false; for (int k = 0; k < nf && !(g_fxc[k].key >> 14 & 0x3FF); k++) { const FxCell& x = g_fxc[k]; int q = (int)(x.key >> 5 & 0x1FF) - FX_HERO; if (q < 0 || q >= HG || x.key & 1 || (q >= 24 ? q == 25 : q >= 12) != (a == 1) || !x.sg || fabs(x.g) < 1) continue; o.f("%s[%d,%d,", y ? "," : a ? ",\"shd\":[" : ",\"shb\":[", q >= 24 ? -1 : q % 12, x.key >> 1 & 15); y = true; SerJson(o, f, x.sg - 1); o.f("]"); } if (y) o.f("]"); }
    if (o.full) { o.n = save; o.b[save] = 0; o.full = false; g_ctbCut = true; }
}
static void FightJson(Out& o, Fight& f, u32 now)
{
    Boss& B0 = g_boss[f.boss]; if (now < f.last) now = f.last; SYSTEMTIME& s = f.started; SYSTEMTIME& g = f.gameStart; bool alive = f.active;
    o.f("{\"boss\":"); o.q(B0.name); if (f.boss == TRAIN) o.f(",\"training\":true"); o.f(",\"v\":20,\"game_no\":%d,\"kill_no\":%d,\"state\":", f.game, f.kill); o.q(f.state ? f.state : "FIGHTING");
    o.f(",\"started\":\"%04u-%02u-%02uT%02u:%02u:%02u\",\"duration_ms\":%u,\"since_last_hit_ms\":%u", s.wYear, s.wMonth, s.wDay, s.wHour, s.wMinute, s.wSecond, f.last - f.t0, alive ? now - f.last : 0);
    o.f(",\"game_time_ms\":%u,\"game_started\":\"%04u-%02u-%02uT%02u:%02u:%02u\"", f.gameTime, g.wYear, g.wMonth, g.wDay, g.wHour, g.wMinute, g.wSecond);
    o.f(",\"life_no\":%d,\"lives\":%d,\"pending\":%s,\"phase\":%d,\"phases\":[", f.life, B0.lives, B(!!f.pending), f.phase);
    for (int i = 0; i < B0.nph; i++) { Phase& P = B0.ph[i]; o.f("%s{\"name\":", i ? "," : ""); o.q(P.name); o.f(",\"life\":%d,\"end_pct\":%d,\"by_mana\":%s,\"seen\":%s,\"duration_ms\":%u,\"players\":[", P.life, (int)P.end, B(!!P.mana), B(!!f.seen[i]), f.seen[i] ? f.pLast[i] - f.pStart[i] : 0); bool c = false;
        for (int p = 0; p < PL; p++) if (f.pDmg[i][p] > 0 || f.pDealt[i][p] > 0) { o.f("%s[%d,%u,%u]", c ? "," : "", p, U(f.pDmg[i][p]), U(f.pDealt[i][p])); c = true; } o.f("]"); TyJson(o, "ty", f.ty[i]); o.f("}"); }
    o.f("]"); TyJson(o, "add_ty", f.ty[ADDS]); o.f(",\"adds\":["); bool ca = false;
    for (int a = 0; a < B0.nadd; a++) { double t = 0; for (int p = 0; p < PL; p++) t += f.aDmg[a][p]; o.f("%s{\"name\":", ca ? "," : ""); ca = true; o.q(B0.add[a].name); o.f(",\"seen\":%s,\"duration_ms\":%u,\"total\":%u,\"players\":[", B(!!f.aSeen[a]), f.aSeen[a] ? f.aLast[a] - f.aStart[a] : 0, U(t)); bool c = false;
        for (int p = 0; p < PL; p++) if (f.aDmg[a][p] > 0 || f.aDealt[a][p] > 0) { o.f("%s[%d,%u,%u]", c ? "," : "", p, U(f.aDmg[a][p]), U(f.aDealt[a][p])); c = true; } o.f("]}"); }
    o.f("],\"src\":["); bool cs = false, cut = false;
    for (int i = 0; i < f.nsrc; i++) {
        int sl = f.srcId[i]; bool any = false; for (int b = 0; b <= NP && !any; b++) for (int p = 0; p < PL; p++) if (f.src[i][b][p] >= .5f) { any = true; break; } if (!any) continue; if (o.cap - o.n < 90000) { cut = true; break; }
        Slot& S = g_slot[sl]; char id[8]; Id4(sl ? S.id : 0, id); o.f("%s{\"sl\":%d,\"k\":%d,\"id\":\"%s\",\"n\":", cs ? "," : "", sl, sl ? S.k : -1, id); cs = true; o.q(sl ? S.name : ""); o.f(","); if (sl && S.k == 5) { Id4(g_slot[S.parent].id, id); o.f("\"ok\":%d,\"oid\":\"%s\",", g_slot[S.parent].k, id); }
        o.f("\"d\":["); bool c = false; for (int b = 0; b <= NP; b++) for (int p = 0; p < PL; p++) if (f.src[i][b][p] >= .5f) { o.f("%s[%d,%d,%u]", c ? "," : "", b == ADDS ? B0.nph : b, p, U(f.src[i][b][p])); c = true; } o.f("]");
        double t[PL][6]; for (int p = 0; p < PL; p++) for (int k = 0; k < 6; k++) t[p][k] = f.srcTy[i][p][k]; TyJson(o, "ty", t); o.f("}"); }
    o.f("]%s", cut ? ",\"src_cut\":1" : ""); double t = 0, d = 0; for (int p = 0; p < PL; p++) { t += f.dmg[p]; d += f.dealt[p]; }
    o.f(",\"boss_life\":%u,\"boss_max_life\":%u,\"total\":%u,\"total_dealt\":%u,\"players\":[", U(f.hp), U(f.maxhp), U(t), U(d)); bool c = false; bool in[PL];
    for (int p = 0; p < PL; p++) { in[p] = f.hits[p] || f.dealt[p] > 0; if (!in[p]) continue; o.f("%s{\"id\":%d,\"name\":", c ? "," : "", p); c = true; o.q(f.name[p]); o.f(",\"damage\":%u,\"dealt\":%u,\"hits\":%u,\"class\":", U(f.dmg[p]), U(f.dealt[p]), f.hits[p]); if (f.cls[p] > 0) o.q(kClass[f.cls[p]]); else o.f("null"); if (g_mainStat[p] > 0) o.f(",\"ms\":%d", g_mainStat[p]); if (g_white[p]) o.f(",\"ws\":%d", g_white[p]); o.f("}"); }
    o.f("]"); c = false; for (int p = 0; p < PL; p++) if (!in[p] && f.name[p][0]) { o.f("%s{\"id\":%d,\"name\":", c ? "," : ",\"others\":[", p); c = true; o.q(f.name[p]); o.f(",\"class\":"); if (f.cls[p] > 0) o.q(kClass[f.cls[p]]); else o.f("null"); o.f("}"); } if (c) o.f("]");
    CtbJson(o, f, now);
    if (f.tn > 0) {
        o.f(",\"tl\":{\"t\":["); for (int i = 0; i < f.tn; i++) o.f(i ? ",%u" : "%u", f.tt[i] / 100); o.f("],\"ph\":["); for (int i = 0; i < f.tn; i++) o.f(i ? ",%d" : "%d", f.tph[i]); o.f("],\"k\":["); c = false;
        for (int p = 0; p < PL; p++) if (f.tk[f.tn - 1][p] >= .5f) { o.f("%s[%d", c ? "," : "", p); c = true; for (int i = 0; i < f.tn; i++) o.f(",%u", U(f.tk[i][p] / 1000)); o.f("]"); }
        o.f("]"); c = false; for (int p = 0; p < PL; p++) for (int k = 0; k < 6; k++) if (f.tty[f.tn - 1][p][k] >= 500) { o.f("%s[%d,%d,\"", c ? "," : ",\"ty\":[", p, k); c = true; Csv(o, f, &f.tty[0][p][k], sizeof f.tty[0]); o.f("\"]"); } if (c) o.f("]");
        c = false; for (int i = 0; i < f.nsrc; i++) for (int p = 0; p < PL; p++) if (f.ts[f.tn - 1][i][p] >= 500) { o.f("%s[%d,%d,\"", c ? "," : ",\"s\":[", f.srcId[i], p); c = true; Csv(o, f, &f.ts[0][i][p], sizeof f.ts[0]); o.f("\"]"); } if (c) o.f("]"); o.f("}"); }
    o.f("}"); if (o.full) Log("fight JSON did not fit (%d)", o.n);
}
static int StripTl(char* s, int n) { char* t = strstr(s, ",\"tl\":{"); if (!t || s[n - 2] != '}') return n; char* a = strstr(t, ",\"ty\":["); char* b = strstr(t, ",\"s\":["); if (!a || (b && b < a)) a = b; if (!a) return n; strcpy(a, "}}"); return (int)strlen(s); }
static void StripCtb(char* s) { char *a = strstr(s, ",\"ctb\":["), *b = a ? strstr(a, ",\"tl\":{") : 0; if (a && b) memmove(a, b, strlen(b) + 1); }
static void Push(char** list, int& n, int cap, const char* s) { if (n == cap) free(list[--n]); memmove(list + 1, list, n * sizeof *list); list[0] = _strdup(s); if (list[0]) n++; else memmove(list, list + 1, n * sizeof *list); }
static char g_json[400000];

static void Pad(Out& o, const char* s, int w, bool right) { char t[64]; strncpy(t, s, 63); t[63] = 0; if (right) o.f("%*s", w, t); else { o.f("%-*s", w, t); if ((int)strlen(t) >= w) o.f(" "); } }
static void Rows(Out& o, Fight& f, const double* dmg, const double* dealt, u32 ms, bool num)
{
    int id[PL], n = 0; double sum = 0; for (int p = 0; p < PL; p++) { sum += dmg[p]; if (dmg[p] > 0 || dealt[p] > 0) id[n++] = p; } for (int i = 1; i < n; i++) for (int j = i; j && dmg[id[j]] > dmg[id[j - 1]]; j--) { int t = id[j]; id[j] = id[j - 1]; id[j - 1] = t; }
    double s = ms < 1000 ? 1 : ms / 1000; char b[32]; for (int i = 0; i < n; i++) { int p = id[i]; if (num) sprintf(b, "%d", i + 1); else b[0] = 0; Pad(o, b, 3, false); Pad(o, f.name[p][0] ? f.name[p] : "?", 22, false); Pad(o, f.cls[p] > 0 ? kClass[f.cls[p]] : "", 18, false); Commas(U(dmg[p]), b); Pad(o, b, 12, true); sprintf(b, "%.1f%%", sum > 0 ? dmg[p] * 100 / sum : 0.); Pad(o, b, 9, true); Commas(U(dmg[p] / s), b); Pad(o, b, 10, true); if (g_showDealt) { Commas(U(dealt[p]), b); Pad(o, b, 14, true); } o.f("\r\n"); }
}
static void Report(Fight& f, double total)
{
    static char buf[24000]; Out o = { buf, 0, sizeof buf }; Boss& B0 = g_boss[f.boss]; SYSTEMTIME &g = f.gameStart, &s = f.started; char c[32]; u32 d = f.last - f.t0, gt = f.gameTime / 1000;
    if (f.game != g_repGame) { g_repGame = f.game; o.f("######## Game %u (joined %04u-%02u-%02u %02u:%02u) ########\r\n\r\n", f.game, g.wYear, g.wMonth, g.wDay, g.wHour, g.wMinute); }
    if (f.kill) o.f("==== %s - kill #%d ====  %s\r\n", B0.name, f.kill, f.state); else o.f("==== %s - attempt ====  %s\r\n", B0.name, f.state);
    o.f("Started  %04u-%02u-%02u %02u:%02u:%02u   In-game time %u:%02u:%02u   Duration %um %02us\r\n", s.wYear, s.wMonth, s.wDay, s.wHour, s.wMinute, s.wSecond, gt / 3600, gt / 60 % 60, gt % 60, d / 60000, d / 1000 % 60);
    Commas(U(total), c); o.f("Total damage %s\r\n\r\n", c); Pad(o, "#", 3, false); Pad(o, "Player", 22, false); Pad(o, "Class", 18, false); Pad(o, "Damage", 12, true); Pad(o, "Share", 9, true); Pad(o, "DPS", 10, true); if (g_showDealt) Pad(o, "Map dmg", 14, true); o.f("\r\n"); Rows(o, f, f.dmg, f.dealt, d, true);
    if (B0.nph > 1) { o.f("\r\nBy phase:\r\n"); for (int i = 0; i < B0.nph; i++) { if (!f.seen[i]) continue; double t = 0; for (int p = 0; p < PL; p++) t += f.pDmg[i][p]; u32 m = f.pLast[i] - f.pStart[i]; Commas(U(t), c); o.f("-- %s  (%um %02us, total %s)\r\n", B0.ph[i].name, m / 60000, m / 1000 % 60, c); Rows(o, f, f.pDmg[i], f.pDealt[i], m, false); } }
    for (int a = 0; a < B0.nadd; a++) { if (!f.aSeen[a]) continue; double t = 0; for (int p = 0; p < PL; p++) t += f.aDmg[a][p]; u32 m = f.aLast[a] - f.aStart[a]; Commas(U(t), c); o.f("\r\n-- %s (separate from %s)  total %s, %um %02us\r\n", B0.add[a].name, B0.name, c, m / 60000, m / 1000 % 60); Rows(o, f, f.aDmg[a], f.aDealt[a], m, true); }
    double ct = 0; for (int i = 0; i < CH; i++) if (f.cell[i].key && !(f.cell[i].key & 1)) ct += f.cell[i].v;
    if (ct > 0) { Commas(U(ct), c); o.f("\r\nAdded by buffs, debuffs, items and crits: %s\r\n", c); struct { double v; int c; } b[8] = { 0 }; for (int k = 0; k < f.nci; k++) { double v = 0; for (int i = 0; i < CH; i++) if (f.cell[i].key && !(f.cell[i].key & 1) && (int)(f.cell[i].key >> 16 & 0x7FFF) == f.ci[k].c) v += f.cell[i].v; for (int i = 0; i < 8; i++) if (v > b[i].v) { memmove(b + i + 1, b + i, (7 - i) * sizeof *b); b[i].v = v; b[i].c = f.ci[k].c; break; } }
        for (int i = 0; i < 8 && b[i].v > 0; i++) { Commas(U(b[i].v), c); Pad(o, "", 3, false); Pad(o, g_ctb[b[i].c].name, 40, false); Pad(o, c, 15, true); o.f("\r\n"); } }
    o.f("\r\n\r\n"); WriteTo("TWRPG_BossDamage_report.txt", buf, o.n, true);
}
// Two locks: g_cs guards the running fights (the game's thread needs it at every hit), g_csJ guards the texts and files. g_csJ is only ever taken while g_cs is held and nobody waits for g_cs
// while holding g_csJ, so they cannot block each other. A finished fight is handed over; the background thread writes it (the game's thread only when the game itself changes).
static CRITICAL_SECTION g_csJ; static Fight *g_done[8], *g_pool[8]; static int g_ndone, g_npool; static bool g_closing;
static void WarmText(const char* s);
static int FinalJson(Fight& f, int cap, int most)          // the finished fight; if it gets too long, without its series over time
{
    for (g_ser = true;; g_ser = false) { g_ctbCut = false; Out o = { g_json, 0, cap }; FightJson(o, f, f.last); if (!g_ser || (o.n <= most && !g_ctbCut && !o.full)) { g_ser = true; return o.n; } Log("the series over time do not fit (%d)", o.n); }
}
static void PushRecent(const char* s) { Push(g_recent, g_nrecent, 60, s); if (g_nrecent > 10) { char* t = g_recent[10]; int n = (int)strlen(t); StripCtb(t); StripTl(t, (int)strlen(t)); if ((int)strlen(t) < n) if (char* q = (char*)realloc(t, strlen(t) + 1)) g_recent[10] = q; } }          // the live file shows older ones short anyway: do not keep them whole in the game's memory
static void Save(Fight& f)
{
    double total = 0; for (int p = 0; p < PL; p++) total += f.dmg[p];
    if (f.boss == TRAIN) { int n = FinalJson(f, 130000, 90000); if (n > 90000) StripTl(g_json, n); if (!g_closing) Push(g_train, g_ntrain, 20, g_json); return; }
    if (g_save) Report(f, total); int n = FinalJson(f, sizeof g_json, 330000); if (n > 330000) n = StripTl(g_json, n); if (!g_closing) { PushRecent(g_json); WarmText(g_json); } g_json[n] = '\n'; if (g_save) WriteTo("TWRPG_BossDamage_history.jsonl", g_json, n + 1, true);
}
static void SaveDone()
{
    for (;;) {
        Fight* f; bool held = true; { Lock l; if (!g_ndone) return; f = g_done[0]; memmove(g_done, g_done + 1, --g_ndone * sizeof *g_done); if (g_closing) held = TryEnterCriticalSection(&g_csJ) != 0; else EnterCriticalSection(&g_csJ); }
        Save(*f); if (held) LeaveCriticalSection(&g_csJ); Lock l; if (g_npool < 8) g_pool[g_npool++] = f; else VirtualFree(f, 0, MEM_RELEASE); g_dirty = true; }
}
static void HandOver(int i) { if (g_ndone == 8) SaveDone(); g_done[g_ndone++] = g_f[i]; g_f[i] = 0; }
static void Finish(int i, const char* state)
{
    Fight& f = *g_f[i]; double total = 0; for (int p = 0; p < PL; p++) total += f.dmg[p]; g_dirty = true; if (g_cur == i) g_cur = -1;
    if (f.boss == TRAIN) {
        f.active = 0; f.unit = 0; if (total <= 0) return; f.state = state[0] == 'K' ? "KILLED" : "DONE"; Sample(f, f.last, true); g_lastTrain = 1; Log("training session finished: %u damage in %u s (not saved)", U(total), (f.last - f.t0) / 1000); HandOver(i); return; }
    g_lastTrain = 0; f.active = 0; f.unit = 0;
    if (total <= 0 || (state[0] != 'K' && total < f.maxhp * .01)) { Log("fight dropped: %s - %s", g_boss[f.boss].name, total <= 0 && state[0] == 'K' ? "NOT KILLED (no damage recorded)" : state); return; }
    if (state[0] == 'K') f.kill = ++g_kills[f.boss]; f.state = state; double b[6] = { 0 }; int np = 0; for (int k = 0; k < NP; k++) for (int p = 0; p < PL; p++) for (int y = 0; y < 6; y++) b[y] += f.ty[k][p][y]; for (int p = 0; p < PL; p++) np += f.dmg[p] > 0;
    Log("fight finished: %s %s, total %u, %d players", g_boss[f.boss].name, state, U(total), np); Log("  by kind: physical %u, magic %u, pure %u, other %u (basic attacks %u, crits %u)", U(b[1]), U(b[2]), U(b[3]), U(b[0]), U(b[4]), U(b[5]));
    Log("  formula: %u hits on bosses and adds, %u within 0.5%%, %u physical with an armour step that fits (x%.3f to x%.3f), %u off", g_chk.n, g_chk.ok, g_chk.phys, g_chk.lo, g_chk.hi, g_chk.off); Log("  identified: %u hits (%.0f damage), %u not exactly (%.0f damage)", g_match.n, g_match.sum, g_match.miss, g_match.missSum);
#ifdef DEBUGLOG
    static const char* kCost[9] = { "hits (with the records)", "renewing the records", "polling", "table of script functions", "uptime", "finding the script variables", "owners of loose bonuses", "names asked for in the middle of the game", "names asked for in advance" };
    for (int k = 0; k < g_nek; k++) { EvKind& e = g_ek[k]; Log("  engine mark %X %08X %08X %08X %06X: taken as basic attack %u hits (%.0f), other %u (%.0f), not exact %u (%.0f)", e.fl, e.a, e.b, e.c, e.d, e.n[0], e.sum[0], e.n[1], e.sum[1], e.n[2], e.sum[2]); }
    for (int k = 0; k < 9; k++) if (g_cost[k].n) Log("  time in the recorder: %s %u times, %.1f us each, longest %u us", kCost[k], g_cost[k].n, g_cost[k].us / g_cost[k].n, g_cost[k].max); Log("  contributions: %d cells, %d kinds, %d effects, %d series over time", f.ncell, f.nci, f.nfx, f.ns);
#endif
    Sample(f, f.last, true); HandOver(i);
}
static void ClearAdds(); static void GameCheck()     // a new game (or none)?
{
    void* g = GameObj(); if (g == g_gameCur && !g_again) return; Log("game object %p -> %p%s", g_gameCur, g, g_again ? ", clock back" : ""); g_again = 0; g_newGame = true; ClearAdds(); if (g_gameCur) { EACH(f) Finish(_i, "NOT KILLED (left game)"); Log("game %d ended", g_gameNo); } SaveDone(); g_gameCur = g; g_dirty = true; if (!g) return;
    g_gameNo++; GetLocalTime(&g_gameSt); g_gameT0 = Clock(); memset(g_kills, 0, sizeof g_kills); EnterCriticalSection(&g_csJ); while (g_ntrain) free(g_train[--g_ntrain]); LeaveCriticalSection(&g_csJ); g_lastTrain = 0; memset(&g_chk, 0, sizeof g_chk); for (int p = 0; p < 16; p++) { h_unit[p] = 0; h_game[p] = 0; h_cls[p] = -1; } Log("game %d started", g_gameNo);
}
static void NewGameTables() { Lock l; GameCheck(); SaveDone(); EnterCriticalSection(&g_csJ); g_nslot = 1; g_nctb = 1; memset(g_ofFight, 0, sizeof g_ofFight); memset(g_soleT, 0, sizeof g_soleT); g_nover = 0; g_nfn = 0; g_nask = 0; LeaveCriticalSection(&g_csJ); }

static int FindFight(CUnit* u, int b, u32 now)
{
    const char* nm = g_boss[b].name; EACH(f) if (f->pending && f->boss == b) { f->unit = u; f->pending = 0; if (!g_boss[b].byType) { f->maxhp = 0; f->life++; Log("%s: life %d (new unit)", nm, f->life); } else Log("%s: hit again after a death-like drop (life decided by unit type)", nm); return _i; }
    EACH(f) if (f->unit == u && (u || f->boss == b)) return _i;
    if (b != TRAIN) { if (u) { EACH(f) if (!f->unit && f->boss == b) { f->unit = u; Log("%s: boss hit, joins the fight its adds started", nm); return _i; } EACH(f) if (!f->pending && f->boss == b && f->utype && f->utype != TypeOf(u)) { f->unit = u; f->utype = TypeOf(u); Log("%s: continued on its next form", nm); return _i; } }
        EACH(f) if (!f->pending && f->boss == b && (int)(now - f->last) < 10000) { f->unit = u; Log("%s: continued on a new unit (form change)", nm); return _i; } }
    int i = -1, old = 0; for (int k = 0; k < 8; k++) { if (i < 0 && (!g_f[k] || !g_f[k]->active)) i = k; if (g_f[k] && g_f[old] && g_f[k]->last < g_f[old]->last) old = k; } if (i < 0) { Finish(old, "NOT KILLED (too many fights)"); i = old; }
    if (!g_f[i] && g_npool) g_f[i] = g_pool[--g_npool];
    if (!g_f[i]) { g_f[i] = (Fight*)VirtualAlloc(0, sizeof(Fight), MEM_COMMIT | MEM_RESERVE | MEM_TOP_DOWN, PAGE_READWRITE); if (!g_f[i]) { Log("out of memory for a fight"); return -1; } }
    Fight& f = *g_f[i]; memset(&f, 0, offsetof(Fight, src)); f.tn = 0; f.ncell = f.nci = 0; f.cStep = f.upLast = f.upPrev = 0; f.ns = 0; f.stats = false; memset(f.cell, 0, sizeof f.cell); f.nfx = f.nfull = f.nlv = f.nov = 0; memset(f.hit0, 0, sizeof f.hit0); memset(f.fx, 0, sizeof f.fx); f.active = 1; f.unit = u; f.boss = b; f.game = g_gameNo; f.rt0 = GetTickCount(); f.t0 = f.last = now; f.gameTime = now - g_gameT0; f.gameStart = g_gameSt; GetLocalTime(&f.started);
    f.life = 1; f.phase = -1; f.hitPl = -1; f.lcPl = -1; f.tStep = 2000; f.tNext = 0; f.stats = false; memset(f.cls, -1, sizeof f.cls); Log("fight started: %s (game %d)", nm, g_gameNo); return i;
}
static void Name2(Fight& f, const Tag& g) { if (g.c.n || g_stats) f.stats = true; for (int i = 0; i < g.c.n; i++) { int by = g_ctb[g.c.p[i].c].by; if (by >= 0 && by < PL && !f.name[by][0]) SetName(f, by); } }

// ------------------------------------------------------------------------------------------------ hits on bosses
static CUnit* s_unit[16]; static double s_inner[16]; static int s_n; static float g_live;
static bool OnStack(CUnit* u) { for (int i = 0; i < s_n; i++) if (s_unit[i] == u) return true; return false; }
static bool Sane(float v) { return v > 0 && v < 1e12f; }
static void SetPhase(Fight& f, int ph, const char* how, float hp) { f.phase = ph; Log("%s: phase %s (life %d, HP %u of %u%s)", g_boss[f.boss].name, g_boss[f.boss].ph[ph].name, f.life, U(hp), U(f.maxhp), how); }
static int PhaseAt(Fight& f, float pct) { Boss& B0 = g_boss[f.boss]; int ph = PhaseFor(f.boss, f.life, pct); if (f.phase >= 0 && ph < f.phase && B0.ph[f.phase].life == f.life) ph = f.phase; return ph; }
static void Death(Fight& f, float hp0, float hp1, u32 now)
{
    Boss& B0 = g_boss[f.boss]; if (f.life >= B0.lives) { Finish(FightIdx(f), "KILLED"); return; }
    f.unit = 0; f.pending = 1; f.pendT = now; Log("%s: life %d down (HP %u -> %u), waiting for life %d", B0.name, f.life, U(hp0), U(hp1), f.life + 1);
}
static void LockAdd(Fight& f, int pl, double w, float hp0, float hp1, u32 now, const Tag& g)
{
    if (f.phase < 0) { f.maxhp = hp0; f.hp = hp0; f.phase = PhaseFor(f.boss, f.life, 100); } int i = 0;
    if (!f.lockN) { f.lockT = now; f.lockTop = hp1; if ((u32)pl >= PL) { f.lock[0].pl = -1; f.lock[0].ph = f.phase; f.lock[0].amt = 0; f.lock[0].tag.bt = 0; f.lock[0].tag.nb = f.lock[0].tag.c.n = 0; f.lockN = 1; } }
    else if (hp1 > f.lockTop) f.lockTop = hp1;
    if ((u32)pl < PL) {
        for (; i < f.lockN; i++) if (f.lock[i].pl == pl && f.lock[i].ph == f.phase && f.lock[i].tag.bt == g.bt) break; if (i == f.lockN) { if (i == LOCKS) i = -1; else { f.lockN++; f.lock[i].pl = pl; f.lock[i].ph = f.phase; f.lock[i].amt = 0; f.lock[i].tag = g; } }
        if (i >= 0) { auto& e = f.lock[i]; if (e.amt > 0 && w > 0) { double a = e.amt / (e.amt + w), b = 1 - a; for (int k = 0; k < e.tag.c.n; k++) e.tag.c.p[k].f *= (float)a; for (int k = 0; k < g.c.n; k++) e.tag.c.add(g.c.p[k].c, g.c.p[k].f * b); for (int k = 0; k < e.tag.nb; k++) { e.tag.bfrac[k] *= (float)a; for (int q = 0; q < g.nb; q++) if (g.bslot[q] == e.tag.bslot[k]) e.tag.bfrac[k] += (float)(g.bfrac[q] * b); } } e.amt += w; } }
    SetName(f, pl); f.last = now; g_dirty = true;
}
static void BossHit(Fight& f, int pl, float hp0, float hp1, double amt, double mapAmt, double dealt, u32 now, const Tag& g)
{
    Boss& B0 = g_boss[f.boss]; bool dying = hp0 > .405f && hp1 <= .405f, ok = (u32)pl < PL; float tol = f.maxhp > 0 ? f.maxhp * 1e-4f : 1;
    // 1. the map's HP lock: it raises the HP and puts it back later (SetUnitState), so the hits in between are only weighed here
    bool lock = false, settleNow = false; auto weight = [&]() { return mapAmt > 0 ? mapAmt : dealt > 0 ? dealt : hp0 > hp1 ? (double)hp0 - hp1 : 0.; };
    if (dying && f.lockN && now - f.lockT <= 400) { lock = settleNow = true; }
    else if (!f.lockN) { if (!dying && hp1 > hp0 + .5f) lock = true; }
    else {
        bool stale = now - f.lockT > 400, toM = !stale;
        if (stale) {
            bool x = hp0 > f.hp + tol; if (x && f.maxhp > 0 && f.lockTop > f.maxhp + tol && f.maxhp + 5e6f + tol >= f.lockTop) { Log("%s: HP lock (top %u over max %u) ended unseen; settled from HP %u", B0.name, U(f.lockTop), U(f.maxhp), U(hp0)); SettleLock(f, hp0, now); x = false; }
            if (x) {       // the HP went up for another reason: what was lost until the last look belongs to the hits, the rest was a heal
                double d = (double)f.lockTop - hp0, sum = 0; int n = 0; for (int i = 0; i < f.lockN; i++) if (f.lock[i].pl >= 0) { sum += f.lock[i].amt; n++; }
                if (n && d > 0) for (int i = 0; i < f.lockN; i++) { auto& e = f.lock[i]; if (e.pl < 0) continue; double v = sum > 0 ? d * e.amt / sum : d / n; Credit(f, e.pl, e.ph, v, now, e.tag); f.dealt[e.pl] += v; f.pDealt[e.ph][e.pl] += v; }
                Log("%s: HP jump %u -> %u was not the map's HP lock (no restore): a heal or a new life", B0.name, U(f.hp), U(hp0)); f.lockN = 0; if (!dying) toM = true; }
            else if (!dying) toM = true; else if (f.lockN) lock = settleNow = true; }
        if (toM && !lock && !dying) { if (hp1 > hp0 + .5f) lock = true; else if (f.lockN) { if (hp0 > f.hp + tol) lock = true; else SettleLock(f, hp0, now); } }
    }
    if (lock) { LockAdd(f, pl, weight(), hp0, hp1, now, g); if (settleNow) SettleLock(f, 0, now); if (dying) Death(f, hp0, hp1, now); return; }
    // 2. which life
    if (B0.byType) { for (int l = B0.lives; l > f.life; l--) { bool m = false; for (int i = 0; i < 6 && B0.lifeType[l][i]; i++) if (B0.lifeType[l][i] == f.utype) m = true; if (m) { f.life = l; f.maxhp = 0; f.phase = -1; Log("%s: life %d (unit type)", B0.name, l); break; } } }
    else {
        bool check = true;
        if (f.jumpT) {
            float pm = f.jumpMax * .005f; if (hp0 >= f.jumpHp - pm && hp0 <= f.jumpHp + pm) {       // the "refill" was only the lock: undo it
                int L = f.life, a = B0.first[L], b = B0.first[L + 1], to = f.jumpPh; for (int i = a; i < b; i++) { if (i == to) continue; for (int p = 0; p < PL; p++) { f.pDmg[to][p] += f.pDmg[i][p]; f.pDmg[i][p] = 0; f.pDealt[to][p] += f.pDealt[i][p]; f.pDealt[i][p] = 0; for (int k = 0; k < 6; k++) { f.ty[to][p][k] += f.ty[i][p][k]; f.ty[i][p][k] = 0; } for (int s = 0; s < f.nsrc; s++) { f.src[s][to][p] += f.src[s][i][p]; f.src[s][i][p] = 0; } } f.seen[i] = 0; }
                f.life--; f.jumpT = 0; f.phase = to; f.maxhp = f.jumpMax; Log("%s: HP jump was the map's HP lock, back to life %d", B0.name, f.life); }
            else if (now - f.jumpT >= 400) f.jumpT = 0; else check = false; }
        if (check && !f.bigOn && f.phase >= 0 && f.life < B0.lives && f.maxhp > 0 && hp0 > f.hp + f.maxhp * .6f) { f.jumpMax = f.maxhp; f.jumpPh = f.phase; f.jumpHp = f.hp; f.maxhp = 0; f.jumpT = now ? now : 1; f.life++; f.phase = -1; Log("%s: life %d (life refilled)", B0.name, f.life); } }
    // 3. the map's own number
    if (ok && dealt > 0) { float m = f.maxhp > hp0 ? f.maxhp : hp0; int ph = PhaseAt(f, m > 0 ? hp0 * 100 / m : 100); f.dealt[pl] += dealt; f.pDealt[ph][pl] += dealt; SetName(f, pl); }
    // 4. a cap put HP back after the last hit
    if (f.lcT && !f.bigOn) {
        if (f.maxhp > 0 && now - f.lcT <= 250) { float d = hp0 - f.hp, pct = hp0 * 100 / f.maxhp; if (d > f.maxhp * 1e-4f && d < f.maxhp * .6f) for (int i = 0; i < B0.nph; i++) if (B0.ph[i].life == f.life && B0.ph[i].end > 0 && fabs(pct - B0.ph[i].end) <= .05f) {
            double x = d < f.lcAmt ? d : f.lcAmt; f.dmg[f.lcPl] -= x; f.pDmg[f.lcPh][f.lcPl] -= x; TyAdd(f, f.lcPh, f.lcPl, -x, f.lcTag); if (f.dmg[f.lcPl] < 0) f.dmg[f.lcPl] = 0; if (f.pDmg[f.lcPh][f.lcPl] < 0) f.pDmg[f.lcPh][f.lcPl] = 0; Log("%s: cap put HP back (%u -> %u), %u of the last hit didn't stick", B0.name, U(f.hp), U(hp0), U(x)); break; } }
        f.lcT = 0; }
    // 5. very big hits wait to see whether a cap puts HP back
    float m = f.maxhp > hp0 ? f.maxhp : hp0; bool big = m > 0 && amt > m * .15f;
    if (f.bigOn) {
        if (hp0 > f.hp + m * .01f) SettleBig(f, true, hp0, now); else if (now - f.bigT > 3000) SettleBig(f, false, hp0, now);
        else { TyAdd(f, 0, 0, 0, g); f.last = now; g_dirty = true; if (hp1 < f.hp) f.hp = hp1 > 0 ? hp1 : 0; if (dying) { SettleBig(f, false, hp1, now); Death(f, hp0, hp1, now); } return; } }
    if (big && ok) {
        int ph = PhaseAt(f, hp0 * 100 / m); f.bigOn = 1; f.bigT = now; f.bigPl = pl; f.bigPh = ph; f.bigHp = hp0; f.bigAmt = amt; f.bigTag = g; if (f.phase < 0) f.phase = ph; Log("%s: big hit %u (HP %u -> %u) - waiting to see if a cap puts HP back", B0.name, U(amt), U(hp0), U(hp1));
        f.last = now; f.hp = hp1 > 0 ? hp1 : 0; if (hp0 > f.maxhp) f.maxhp = hp0; g_dirty = true; if (dying) { SettleBig(f, false, hp1, now); Death(f, hp0, hp1, now); } return; }
    // 6. a normal hit
    f.last = now; if (hp0 > f.maxhp) f.maxhp = hp0; if (hp0 >= hp1) f.hp = hp1 > 0 ? hp1 : 0; int ph = PhaseAt(f, f.maxhp > 0 ? hp0 * 100 / f.maxhp : 100); if (ph != f.phase) SetPhase(f, ph, "", hp0);
    if (amt > 0) { if (!f.seen[ph]) { f.seen[ph] = 1; f.pStart[ph] = now; } f.pLast[ph] = now; } g_dirty = true;
    int nx = -1; if (f.maxhp > 0 && hp1 > .405f && hp0 >= hp1) { int q = PhaseFor(f.boss, f.life, hp1 * 100 / f.maxhp); if (q > ph && B0.ph[q].life == f.life) nx = q; }
    if (ok && amt > 0) { TyAdd(f, ph, pl, amt, g); f.dmg[pl] += amt; f.hits[pl]++; f.pDmg[ph][pl] += amt; SetName(f, pl); f.lcT = now ? now : 1; f.lcPl = pl; f.lcPh = ph; f.lcAmt = amt; f.lcTag = g; f.hitPl = pl; f.hitT = now; }
    if (nx > f.phase) SetPhase(f, nx, ", reached by this hit", hp1);
    if (dying) Death(f, hp0, hp1, now);
}

// other units of a fight ("adds")
struct Add { CUnit* u; u32 last, hitT; int b, a, pl; int pend, n; float hp; struct { int pl; double amt; Tag tag; } e[8]; }; static Add g_add[48]; static void ClearAdds() { memset(g_add, 0, sizeof g_add); }
static Add& AddEntry(CUnit* u, int b, int a, u32 now) { int fr = -1, old = 0; for (int i = 0; i < 48; i++) { if (g_add[i].u == u) return g_add[i]; if (fr < 0 && !g_add[i].u) fr = i; if (g_add[i].last < g_add[old].last) old = i; } Add& e = g_add[fr >= 0 ? fr : old]; e.u = u; e.b = b; e.a = a; e.last = now; e.hitT = 0; e.pl = -1; e.pend = e.n = 0; e.hp = 0; return e; }
static void AddCredit(int b, int a, int pl, double amt, double dealt, u32 now, const Tag& g)
{
    GameCheck(); int i = -1; EACH(f) if (f->boss == b && (i < 0 || f->last > g_f[i]->last)) i = _i; if (i < 0) { i = FindFight(0, b, now); if (i < 0) return; Log("%s: fight started by its add %s", g_boss[b].name, g_boss[b].add[a].name); }
    if ((u32)pl >= PL) return; Fight& f = *g_f[i]; if (amt > 0) { f.aDmg[a][pl] += amt; TyAdd(f, ADDS, pl, amt, g); } if (dealt > 0) f.aDealt[a][pl] += dealt; if (!f.aSeen[a]) { f.aSeen[a] = 1; f.aStart[a] = now; } f.aLast[a] = now; if (f.last < now) f.last = now; SetName(f, pl); Name2(f, g); g_dirty = true;
}
static void AddFlush(Add& e, double d, u32 now) { double sum = 0; for (int i = 0; i < e.n; i++) sum += e.e[i].amt; if (d > 0) for (int i = 0; i < e.n; i++) { double v = sum > 0 ? d * e.e[i].amt / sum : d / e.n; if (v > 0) AddCredit(e.b, e.a, e.e[i].pl, v, v, now, e.e[i].tag); } e.pend = e.n = 0; }

static int __fastcall h_damage(CUnit* u, void*, float* map, Ev* ev, void* a3, void* a4)
{
    if (!g_main) g_main = GetCurrentThreadId(); CUnit* src = ev ? ev->src : 0; u32 t = TypeOf(u);
    if (src) { u32 st = TypeOf(src); if (st >> 24 == 'H') { void* g = GameObj(); int i = 0; while (i < 16 && !(h_unit[i] == src && h_game[i] == g)) i++; if (i == 16) { int o = OwnerOf(src), c = -1; for (auto& r : kCls) if (Code4(r.type) == st) c = r.cls; if ((u32)o < 16) { h_unit[o] = src; h_game[o] = g; h_cls[o] = c; } } } }
    int a = 0, b = BossOf(t), ab = b < 0 ? AddOf(t, &a) : -1;
    if (b < 0 && ab < 0) {
#ifdef DEBUGLOG
        static u32 seen[64]; static int n; int i = 0; while (i < n && seen[i] != t) i++; if (i == n && n < 64) { seen[n++] = t; float h = HpOf(u); if (h >= 1e7f) { char id[8]; Id4(t, id); Log("untracked big unit hit: type %s, life %u", id, U(h)); } }
#endif
        return o_damage(u, map, ev, a3, a4); }
    int pl = src ? OwnerOf(src) : -1; if (s_n >= 16 || (src && (TypeOf(src) == 'n017' || pl == 15))) return o_damage(u, map, ev, a3, a4);        // 'n017' is the map measuring armour
    int idx = s_n++; s_unit[idx] = u; s_inner[idx] = 0; float hp0 = HpOf(u); bool inner = idx > 0 && s_unit[idx - 1] == u; Tag g; { Lock l; g = Classify(0, 0, src, u, ev ? ev->amount : -1, false, inner); } int r = o_damage(u, map, ev, a3, a4); float hp1 = HpOf(u); Lock lk; s_n = idx;
    double d = hp1 > 0 ? (double)hp0 - hp1 : hp0, amt = d - s_inner[idx]; if (amt < 0) amt = 0; bool nested = idx > 0 && s_unit[idx - 1] == u; if (nested && d > 0) s_inner[idx - 1] += d;
    double mapAmt = map && Sane(*map) ? *map : 0, dealt = amt; if (ev && ev->flags & 4 && Sane(ev->amount)) dealt = ev->amount; if (!g.ex) g = Classify(0, 0, src, u, ev ? ev->amount : -1, true, inner); u32 now = Clock();
#ifdef DEBUGLOG
    if (amt > 0) { NoteEvent(ev, g, amt); g_match.n++; g_match.sum += amt; if (!g.ex) { g_match.miss++; g_match.missSum += amt; static int nl; if (amt > 300 && nl < 40) { nl++; char x[300]; int k = 0; x[0] = 0; for (int i = 0; i < 6; i++) { Ring& q = g_ring[(g_head - i) & (RN - 1)]; if (q.tick && q.inst > 0) k += sprintf(x + k, " [%d %s%s bd %.0f was %.0f, %u ms]", q.inst, q.us == src ? "S" : "-", q.ut == u ? "T" : "-", R(Bd, q.inst), q.bd0, GetTickCount() - q.tick); } char id[8] = "-"; if (src) Id4(TypeOf(src), id); Log("not exactly identified: %.0f damage (event %.0f, map %.0f, flags %X) by %s of player %d on %s, nested %d:%s", amt, ev ? ev->amount : -1, mapAmt, ev ? ev->flags : 0, id, pl, b >= 0 ? g_boss[b].name : "an add", idx, x); } } }
#endif
 GameCheck();
    if (b >= 0) { int i = FindFight(u, b, now); if (i < 0) return r; Fight& f = *g_f[i]; f.utype = t; f.vt = *(void**)u; g_cur = i; Name2(f, g); BossHit(f, pl, hp0, hp1, amt, mapAmt, dealt, now, g); return r; }
    Add& e = AddEntry(u, ab, a, now); e.last = now; bool dying = hp0 > .405f && hp1 <= .405f, ok = (u32)pl < PL, held = false;
    if (!e.pend) { if (!nested) { if (!dying && hp1 > hp0 + .5f) { e.hp = hp0; e.pend = 1; e.n = 0; } else e.hp = hp1; } }
    if (e.pend) { held = true; if (ok) { int i = 0; while (i < e.n && !(e.e[i].pl == pl && e.e[i].tag.bt == g.bt)) i++; if (i == e.n) { if (i == 8) i = 7; else { e.n++; e.e[i].pl = pl; e.e[i].amt = 0; e.e[i].tag = g; } } e.e[i].amt += mapAmt > 0 ? mapAmt : 1; } if (dying) { AddFlush(e, e.hp, now); e.hp = 0; } }
    if (dying) e.pl = -1; else if (ok) { e.pl = pl; e.hitT = now; }       // a dead add's place in memory is used again by the next one: it must not inherit the hitter
    if (!held && (amt > 0 || dealt > 0)) AddCredit(ab, a, pl, amt, dealt, now, g); return r;
}

// HP set by the map's script
static int SourceOwner(int target) { DWORD now = GetTickCount(); for (int i = 0; i < RN; i++) { Ring& r = g_ring[(g_head - i) & (RN - 1)]; if (r.tick && r.ht == target && now - r.tick < 1000) { CUnit* u = e_unit(r.hs); int o = u ? OwnerOf(u) : -1; return o < PL ? o : -1; } } return -1; }
static void __cdecl h_setState(int h, int st, float* v)
{
    CUnit* u = !st && v && e_unit ? e_unit(h) : 0; u32 t = u ? TypeOf(u) : 0; int a = 0, b = t ? BossOf(t) : -1, ab = t && b < 0 ? AddOf(t, &a) : -1; if (b < 0 && ab < 0) { o_setState(h, st, v); return; }
    float hp0 = HpOf(u); o_setState(h, st, v); float hp1 = HpOf(u); Lock lk; if (OnStack(u)) return; u32 now = Clock(); bool drop = hp0 - .5f > hp1;
    if (ab >= 0) {
        Add& e = AddEntry(u, ab, a, now); if (!drop && !e.pend) { if (hp1 > hp0 + .5f) e.hp = hp1; e.last = now; return; }
        if (e.pend) AddFlush(e, (double)e.hp - hp1, now); else { int o = SourceOwner(h); const char* how = "its damage source"; const Tag& g = Classify(0, h, 0, 0, -1); if (o < 0 && e.pl >= 0 && now - e.hitT < 10000) { o = e.pl; how = "guess: last hitter"; } if (o >= 0) { AddCredit(ab, a, o, hp0 - hp1, hp0 - hp1, now, g); Log("%s: HP set by the map %u -> %u, credited to player %d (%s)", g_boss[ab].add[a].name, U(hp0), U(hp1), o, how); } else Log("%s: HP set by the map %u -> %u, nobody hit it lately (old hitter %d, %u ms ago): not damage", g_boss[ab].add[a].name, U(hp0), U(hp1), e.pl, e.pl >= 0 ? now - e.hitT : 0); }
        e.hp = hp1; e.last = now; return; }
    if (!drop) { EACH(f) if (f->boss == b && (f->unit == u || !f->unit) && f->lockN > 0) { SettleLock(*f, hp1, now); f->last = now; g_dirty = true; } return; }
    int i = -1; EACH(f) if (i < 0 && f->boss == b && (f->unit == u || !f->unit)) i = _i; if (i < 0) return; Fight& f = *g_f[i];
    if (f.lockN) SettleLock(f, hp1, now); else if (!f.bigOn && f.phase >= 0) {
        double d = (double)f.hp - hp1; int o = SourceOwner(h); const char* how = "its damage source"; const Tag& g = Classify(0, h, 0, 0, -1); if (o < 0 && f.hitPl >= 0 && now - f.hitT < 10000) { o = f.hitPl; how = "guess: last hitter"; }
        if (o >= 0 && d > 0) { Name2(f, g); Credit(f, o, f.phase, d, now, g); f.dealt[o] += d; f.pDealt[f.phase][o] += d; Log("%s: HP set by the map %u -> %u, credited to player %d (%s)", g_boss[b].name, U(f.hp), U(hp1), o, how); }
        f.hp = hp1; f.last = now; g_dirty = true; if (f.maxhp > 0) { int ph = PhaseFor(b, f.life, hp1 * 100 / f.maxhp); if (ph > f.phase && g_boss[b].ph[ph].life == f.life) SetPhase(f, ph, ", set by the map", hp1); } }
    if (hp1 <= .405f && hp0 > .405f && !f.pending && f.phase >= 0) { f.hp = 0; Log("%s: HP set to 0 by the map", g_boss[b].name); Death(f, hp0, hp1, now); }
}

// ------------------------------------------------------------------------------------------------ hooks on the script's calls
static int __cdecl h_level(int h, u32 id)
{
    int r = o_level(h, id); if (id != 'Avul') return r; if (!g_main) g_main = GetCurrentThreadId(); a_target = h; a_level0 = r; a_state = r == 0;
    CUnit* u = e_unit ? e_unit(h) : 0; if (u) { Lock lk; EACH(f) if (f->unit == u && f->phase >= 0) { u32 now = Clock(); if (f->last < now) f->last = now; break; } } return r;
}
static bool LooseOn(int D, int boss)          // is this bonus of a hero or the boss in its list right now, with a value?
{
    const SOwn& o = s_own[D]; if (!o.ctb || o.arr == -1 || R(ex, D) == 0 || (o.arr >= 0 ? AI(v_stat[o.arr], o.idx) != D : !AtStage(o.idx, o.unit, D))) return false; int L = o.list == L_SKILL ? A(zE, o.unit) : o.list == L_MAGIC ? A(hQ, o.unit) : o.list == L_DEALT ? A(jS, o.unit) : o.list == L_MTAKEN ? A(tA, o.unit) : o.list == L_TAKEN ? A(tB, o.unit) : o.list == L_AMPLIFY ? A(ANZ, o.unit) : o.list == L_MRESIST ? A(cp, o.unit) : o.list == L_REDUCE ? A(ag, o.unit) : 0;
    if (o.list == L_VS_SKILL && boss) PerTarget(g_v[V_A_B], g_v[V_zV], o.unit, boss, &L); if (o.list == L_VS && boss) PerTarget(g_v[V_A_C], g_v[V_zW], o.unit, boss, &L);
    for (int x = L, g = 0; x && g < 256; g++) { if (x == D) return true; x = A(ol, x); if (x == L) break; } return false;
}
static void Uptime(Fight& f, u32 now)          // which buffs and debuffs are on right now
{
    if (f.pending || !f.unit) return; u32 t = now - f.t0; TIMED(4);
    static u16 on[CF]; static bool is[CF]; static float val[CF][PL + 1]; memset(on, 0, sizeof on); memset(is, 0, sizeof is); memset(val, 0, f.nci * sizeof val[0]);
    int ix[PL + 1], n = 0; signed char who[PL + 1];
    static short at[MAXC]; memset(at, -1, sizeof at); for (int i = 0; i < f.nci; i++) at[f.ci[i].c] = (short)i;
    auto hit = [&](int q, int p, double v) { int i = (u32)q < MAXC ? at[q] : -1; if (q && i >= 0) { is[i] = true; if (p >= 0) on[i] |= 1 << p; val[i][p < 0 ? PL : p] += (float)fabs(v); return; } };
    __try {
        auto put = [&](CUnit* u, int pl) { int i = *(int*)((u8*)u + 0x27C); if ((u32)(i - 1) < NI - 1) { ix[n] = i; who[n++] = (signed char)pl; } };
        if (*(void**)f.unit == f.vt) put(f.unit, -1); void* g = GameObj(); for (int p = 0; p < PL; p++) if (h_unit[p] && h_game[p] == g && !Bad(h_unit[p], 0x280) && TypeOf(h_unit[p]) >> 24 == 'H') put(h_unit[p], p);
        int m = I(AOV); if (m > NI - 1) m = NI - 1;
        for (int c = 1; c <= m; c++) { if (!A(lz, c)) continue; int x = A(AH, c); for (int k = 0; k < n; k++) if (ix[k] == x) { int st = A(C8, c); hit(BuffCtb(c, who[k] < 0 ? ON_BOSS : ON_HERO, false), who[k], st > 1 ? st : 1); int ty = A(Fn, c); if (who[k] < 0 && (u32)ty < 1024 && b_vs[ty]) hit(CtbOfBuff(c, ON_HERO, false), PlayerAt(A(Ax, c)), st > 1 ? st : 1); } }
        int boss = 0; for (int k = 0; k < n; k++) if (who[k] < 0) boss = ix[k];
        for (int j = 0; j < g_nloose; j++) { int D = g_loose[j]; if (s_own[D].arr >= 0) { const SOwn q = s_own[D]; int r = kStatArr[q.arr].how - q.list * 10, E = AI(v_stat[q.arr], q.idx); if (q.ctb && (r == 1 || r == 4) && E != D && (u32)(E - 1) < NI - 1) { bool in = false; for (int z = 0; z < g_nloose; z++) if (g_loose[z] == E) in = true; if (!in) { SOwn was = s_own[E]; s_own[E] = q; if (LooseOn(E, boss)) { g_loose[j] = (u16)E; D = E; } else s_own[E] = was; } } }
            const SOwn& o = s_own[D]; for (int k = 0; k < n; k++) if (ix[k] == o.unit && LooseOn(D, boss)) { int rel = o.arr >= 0 ? kStatArr[o.arr].how - o.list * 10 : 1; hit(o.ctb, who[k], who[k] < 0 ? (rel == 2 || rel == 3 ? 0 : R(ex, D) * 100) : g_ctb[o.ctb].kind != C_BUFF ? R(ex, D) * 100 : 0); } }
        for (int k = 0; k < n; k++) if (who[k] >= 0) {        // what items and skills give for a time without a buff of their own: stats, and bonuses added straight to a shared number
            int u = ix[k], ms = A(JW, u); for (int e = 1; e <= 11; e++) SharedOf(u, e, 0, true, [&](int c, double v) { if (g_ctb[c].kind != C_BUFF) hit(c, who[k], e == 9 ? v * 100 : v); else hit(c, who[k], 0); });
            if (ms >= 1 && ms <= 3) { double w[4] = { 0 }; w[ms] = 1; Parts a; StatGivers(u, ms, w, 0, 0, 0, a); for (int i = 0; i < a.n; i++) { int c = a.p[i].c; static float seen[MAXC][PL]; float& was = seen[c][who[k]]; if (fabs(was - a.p[i].f) <= .01 * fabs(was)) NoteFx(c, FX_STAT, a.p[i].f, who[k]); was = a.p[i].f;       // for an instant after a buff ends, the script's numbers do not fit each other yet: only a size that is there twice in a row counts
                if (g_ctb[c].kind == C_TSTAT) hit(c, who[k], a.p[i].f); } } }
    } __except (1) {}
    if (!f.cStep) f.cStep = 500; while (t / f.cStep >= TB) { auto half = [](u16* m) { for (int k = 0; k < TB; k++) m[k] = k < TB / 2 ? m[2 * k] | m[2 * k + 1] : 0; }; for (int i = 0; i < f.nci; i++) half(f.ci[i].m); for (int i = 0; i < f.nfull; i++) half(f.fm[i]); for (int i = 0; i < f.nov; i++) { half(f.ovH[i]); half(f.ovN[i]); } for (int i = 0; i < f.nlv; i++) for (int k = 0; k < TB; k++) f.lv[i][k] = k < TB / 2 ? f.lv[i][2 * k + 1] ? f.lv[i][2 * k + 1] : f.lv[i][2 * k] : 0; f.cStep *= 2; }
    for (int i = 0; i < f.nci; i++) {
        if (!is[i]) continue; CInfo& x = f.ci[i]; u32 dt = x.last && t - (x.last - 1) <= 1200 ? t - (x.last - 1) : f.upPrev && t - (f.upPrev - 1) <= 1200 ? t - (f.upPrev - 1) : 0; x.up += dt; for (int p = 0; p < PL; p++) if (on[i] >> p & 1) x.pu[p] += dt;
        for (int p = 0; p <= PL; p++) { float v = val[i][p], &top = x.top[p]; if (v <= 0) continue; u16 bit = p == PL ? 1 : 1 << p; bool more = v > top * 1.05f + .01f, less = v < top * .95f; if (top > 0 && (more || less) && x.full < 0 && f.nfull < FM) { x.full = (short)f.nfull++; memcpy(f.fm[x.full], x.m, sizeof x.m); }      // stacks: when was it at its greatest size?
            if (more && x.full >= 0) for (int k = 0; k < TB; k++) f.fm[x.full][k] &= ~bit; if (v > top) top = v; if (!less && x.full >= 0) f.fm[x.full][t / f.cStep] |= bit; }
        x.m[t / f.cStep] |= on[i] ? on[i] : 1; x.last = t + 1; }
    f.upPrev = t + 1; if (f.upLast != f.last) { f.upLast = f.last; for (int i = 0; i < f.nci; i++) { CInfo& x = f.ci[i]; x.upH = x.up; memcpy(x.puH, x.pu, sizeof x.pu); } }       // counted up to the last hit, like the fight's duration
}
// The game needs a few milliseconds the first time somebody asks for the name of a skill or an item. So the likely ones are asked for in advance, one at a time, long before a boss fight needs them.
static u32 w_id[1500]; static volatile int w_n; static int w_at, w_game;
static void WarmAdd(u32 id) { if (id <= 0xFFFFFF) return; int n = w_n; for (int i = 0; i < n; i++) if (w_id[i] == id) return; if (n < 1500) { w_id[n] = id; w_n = n + 1; } }
static void WarmText(const char* s) { while ((s = strstr(s, "id\":\""))) { s += 5; if (s[0] && s[1] && s[2] && s[3] && s[4] == '"') WarmAdd(Code4(s)); } }       // everything an earlier fight mentions; with g_csJ held
static bool AskOne()       // the next missing name of a source or a contributor
{
    if (!g_nask || !TryEnterCriticalSection(&g_csJ)) return g_nask != 0; bool did = false;      // the background thread may be writing them into a file
    auto known = [](u32 id) -> const char* { for (int i = 1; i < g_nslot; i++) if (g_slot[i].id == id && !g_slot[i].ask && g_slot[i].name[0]) return g_slot[i].name; for (int i = 1; i < g_nctb; i++) if (g_ctb[i].id == id && !g_ctb[i].ask && g_ctb[i].name[0]) return g_ctb[i].name; return 0; };
    for (int i = 1; i < g_nctb; i++) if (g_ctb[i].ask && g_ctb[i].id >> 24 != 'H') if (const char* n = known(g_ctb[i].id)) { strcpy(g_ctb[i].name, n); g_ctb[i].ask = false; g_nask--; g_dirty = true; }       // the same item under another heading: no need to ask the game again
    for (int i = 1; i < g_nslot && !did; i++) if (g_slot[i].ask) { Slot& s = g_slot[i]; Strip(GameName(s.id), s.name, 48); s.ask = false; did = true; }
    for (int i = 1; i < g_nctb && !did; i++) if (g_ctb[i].ask) { Ctb& c = g_ctb[i]; bool hero = c.id >> 24 == 'H'; Strip(GameName(c.id), c.name, hero ? 30 : 48); if (hero) { if (!c.name[0]) strcpy(c.name, "Hero"); strcat(c.name, " (passive)"); } c.ask = false; did = true; }
    if (did) { g_nask--; g_dirty = true; } else g_nask = 0; LeaveCriticalSection(&g_csJ); return did;
}
static void Warm()
{
    if (!g_gameCur || !e_name || !Js() || AskOne()) return; static int step; if (w_game != g_gameNo) { w_game = g_gameNo; w_at = 0; step = 0; }
    if (step++ % 20 == 0 && TryEnterCriticalSection(&g_csJ)) {        // heroes and what they hold; then what the script knows
        for (int p = 0; p < PL; p++) if (h_unit[p] && h_game[p] == g_gameCur && !Bad(h_unit[p], 0x280) && TypeOf(h_unit[p]) >> 24 == 'H') { WarmAdd(TypeOf(h_unit[p])); for (int i = 0; i < 6; i++) WarmAdd(ItemIn(h_unit[p], i)); }
        if (step > 200) { for (int i = 0; i < Count(kBuffVar); i++) if (kBuffVar[i].id[0]) WarmAdd(Code4(kBuffVar[i].id)); for (int i = 0; i < Count(kStatArr); i++) if (kStatArr[i].id[0]) WarmAdd(Code4(kStatArr[i].id)); for (int i = 0; i < Count(kStageArr); i++) WarmAdd(Code4(kStageArr[i].id)); }
        LeaveCriticalSection(&g_csJ); }
    LARGE_INTEGER f, a, b; QueryPerformanceFrequency(&f); QueryPerformanceCounter(&a); while (w_at < w_n) { GameName(w_id[w_at++], 8); QueryPerformanceCounter(&b); if ((b.QuadPart - a.QuadPart) * 2000 > f.QuadPart) break; }
}
static void PollMain()      // about four times a second, on the game's own thread (by the game's clock too: a match played back faster is followed just as closely)
{
    static DWORD next; static double last; DWORD tk = GetTickCount(); double gs = GameSec(); if ((int)(tk - next) < 0 && gs >= last && gs - last < .25) return; last = gs; if ((int)(tk - next) >= 0) { Warm(); next = tk + (g_nask ? 50 : 250); } TIMED(2); bool any = false; EACH(f) any = true; if (!any) return; bool js = Js(); Lock lk; u32 now = Clock();
    if (js && g_stats) { bool s = false; EACH(f) if (f->stats) s = true; if (s) { __try { Fresh(400); } __except (1) { r_ok = false; } if (r_ok) EACH(f) if (f->stats) Uptime(*f, now); } }
    EACH(f) {
        if (f->phase < 0 || !f->unit || f->pending || f->boss == TRAIN || Bad(f->unit, 0x280) || *(void**)f->unit != f->vt) continue; Boss& B0 = g_boss[f->boss];
        if (js && g_v[V_Cb]) {       // the map's combat flag: off for a second = the boss was reset
            int ix = *(int*)((u8*)f->unit + 0x27C); if (ix >= 0) { if (A(Cb, ix) > 0) { if (!f->combat) Log("%s: in combat (unit %d)", B0.name, ix); f->combat = 1; f->outT = 0; } else if (f->combat) { if (!f->outT) f->outT = tk ? tk : 1; else if (tk - f->outT >= 1000 && now - f->last >= 10000) { Log("%s: out of combat - the map reset it (%u s since the last hit)", B0.name, (now - f->last) / 1000); Finish(_i, "NOT KILLED (boss reset)"); continue; } } } }
        if (B0.ph[f->phase].mana && e_state) { float m = 0; e_state(f->unit, &m, 2); if (m > f->manaMax) f->manaMax = m; if (f->manaMax > 1 && m <= .5f && f->phase + 1 < B0.nph && B0.ph[f->phase + 1].life == f->life) { f->manaMax = 0; f->phase++; g_dirty = true; Log("%s: phase %s (mana ran out)", B0.name, B0.ph[f->phase].name); } } else f->manaMax = 0; }
}
static float Affinity(int u, int el) { return el == 1 || el == 7 ? R(GK, u) : el == 2 || el == 8 ? R(Gj, u) : el == 3 ? R(Hz, u) : el == 4 ? R(WO, u) : el == 5 ? R(Ic, u) : el == 6 ? R(GR, u) : 1; }
static void ReadStats(Ring& n)          // the hero's stats at this moment
{
    int u = n.H, o = n.us ? OwnerOf(n.us) : -1; memset(n.st, 0, sizeof n.st); n.aff = 1; if (n.us && TypeOf(n.us) >> 24 != 'H') { int x = (u32)o < 16 ? A(Ap, o) : 0; if (x) u = x; } n.uh = u; int h = A(F, u); if (!h || !e_stat[1]) return;
    n.st[0] = A(zM, u); for (int i = 1; i < 4; i++) n.st[i] = e_stat[i](h, 1); n.st[5] = A(JW, u); if ((u32)o < PL) { g_mainStat[o] = (signed char)n.st[5]; if (n.st[5] >= 1 && n.st[5] <= 3) g_white[o] = e_stat[n.st[5]](h, 0); } CUnit* c = e_unit(h); if (c && e_state) { float hp = 0; e_state(c, &hp, 1); n.st[4] = (int)hp; hp = 0; e_state(c, &hp, 3); n.st[6] = (int)hp; } if (n.frm >= 0) n.aff = Affinity(u, kForm[n.frm].aff);
}
__declspec(noinline) static void UserData(int h, int r, u32* frame)
{
    PollMain(); if (a_state == 1) {
        a_state = 2; a_src = h; a_inst = -1; a_item = 0; static int H; if (Js()) { a_inst = I(P); a_frm = -1; if (g_src && a_inst > 0 && A(AG, a_inst) <= 0) { u32 it = StackItem(frame, &a_frm); if (!A(Ge, a_inst)) a_item = it; } } g_ring[(g_head + 1) & (RN - 1)].H = r; return; }
    if (a_state != 2) return; a_state = 0; if (h != a_target || !a_src) return; g_head = (g_head + 1) & (RN - 1); Ring& n = g_ring[g_head]; int H = n.H; n.hs = a_src; n.ht = h; n.H = H; n.S = r; n.inst = a_inst; n.item = a_item; n.nb = n.nh = n.nl = 0; n.rh = 1; n.tick = GetTickCount(); n.ut = e_unit(h); n.us = e_unit(a_src); n.jv = g_items ? I(JV) : 0; n.tracked = false; static int no; n.no = ++no; n.raw0 = AR(v_arm[3], a_inst); n.bd0 = a_inst > 0 && g_src ? R(Bd, a_inst) : 0; if (a_inst <= 0) return;
    if (g_stats && Tracked(n.ut)) __try { n.tracked = true; n.Asl = H; if (A(Ew, a_inst) && n.us && TypeOf(n.us) >> 24 != 'H') { int o = OwnerOf(n.us), x = (u32)o < 16 ? A(Ap, o) : 0; if (x) n.Asl = x; } ReadRaw(n, n.w, 0, 0); n.frm = a_frm; for (int i = 0; i < 6; i++) n.stk[i] = i < a_nstk ? a_stk[i] : 0; ReadStats(n); } __except (1) { n.tracked = false; }
}
#pragma optimize("y", off)
static int __cdecl h_udata(int h) { u32* fr; int r = o_udata(h); __asm { mov fr, ebp } UserData(h, r, fr); return r; }
static int __cdecl h_addCond(int t, int c) { u32* fr; __asm { mov fr, ebp } if (t && Js()) { u32 it = StackItem(fr); const CodePos* p = CondFn(c); if (p && p->item) it = p->item; if (TrigItem* e = TrigAt(t, it || p)) { e->trig = t; e->item = it; e->pas = p ? p->pas : 0; e->fn = p ? p->name : 0;
#ifdef TRIGTEST
        TrigOld(t, *e);
#endif
    } } return o_addCond(t, c); }
#pragma optimize("", on)
#pragma optimize("y", off)
static int __cdecl h_addAb(int h, int a) { u32* fr; __asm { mov fr, ebp } StatEvent(h, fr); return o_addAb(h, a); }
static int __cdecl h_remAb(int h, int a) { u32* fr; __asm { mov fr, ebp } StatEvent(h, fr); return o_remAb(h, a); }
#pragma optimize("", on)
static int __cdecl h_eval(int trig)            // an event handler of the map runs: did it change the running hit?
{
    if (!g_vars || GameObj() != g_vmGame || GetCurrentThreadId() != g_main || !g_items || VmNow() != g_vm || !SameGame()) return o_eval(trig); int jv = I(JV), p = jv > 0 ? I(P) : 0; if (p <= 0) return o_eval(trig);
    float a = R(Bd, p); int r = o_eval(trig); if (VmNow() != g_vm || !g_items) return r; float b = R(Bd, p); if (!(a > 0) || a == b) return r; Ring* q = 0; DWORD now = GetTickCount(); for (int i = 0; i < RN; i++) { Ring& x = g_ring[(g_head - i) & (RN - 1)]; if (!x.tick || now - x.tick > 1000) break; if (x.inst == p) { q = &x; break; } } if (!q || b <= 0) return r;
    __try {
        q->rh *= (double)b / a; int rec = HandlerRec(jv); u32 it = RecItem(rec); static const TrigItem kNone = { 0 }; const TrigItem* at = TrigAt(trig, false); bool known = at != 0; const TrigItem& e = at ? *at : kNone; if (!it && known) it = e.item; u32 pas = known && g_names ? e.pas : 0;
        if (it && b > a * 1.0001f && b < a * 1000) { int i = 0; for (int k = 0; k < q->nb; k++) q->bfrac[k] *= a / b; while (i < q->nb && q->bid[i] != it) i++; if (i == q->nb && i < 3) { q->nb++; q->bid[i] = it; q->bfrac[i] = 0; } if (i < 3) q->bfrac[i] += (b - a) / b; static int n; if (n++ < 20) { char id[8]; Id4(it, id); Log("item bonus: %s raised hit %d from %d to %d", id, p, (int)a, (int)b); } }
        if (q->tracked && g_stats) {
            Fresh(400); bool boss = rec && A(Ou, rec) == q->S; int fx = known ? FnFx(e.fn) : FX_HIT; int c = it && !boss ? CtbOf(C_ONHIT, ON_HERO, it, -1) : rec ? CtbOfRec(rec, boss ? ON_BOSS : ON_HERO) : CtbNamed(pas, ON_HERO, q->H, -1, true);
#ifdef DEBUGLOG
            static const char* seen[96]; static int ns; const char* fn = known ? e.fn : 0; int z = 0; while (z < ns && seen[z] != fn) z++; if (z == ns && ns < 96) { seen[ns++] = fn; Log("hit handler %s (record %d) changed hit %d from %d to %d: %s", fn ? fn : "?", rec, p, (int)a, (int)b, g_ctb[c].name); }
#endif
            if (b > a && b < a * 1000) { for (int k = 0; k < q->nh; k++) q->h[k].v *= a / b; float v = (b - a) / b; int i = 0; while (i < q->nh && (q->h[i].c != c || q->h[i].fx != fx)) i++; if (i == 8) i = 7; if (i == q->nh) { q->h[i].c = c; q->h[i].fx = fx; q->h[i].v = 0; q->nh++; } q->h[i].v += v; } else { if (!rec && !it) c = kBase(ON_BOSS); int i = 0; while (i < q->nl && q->l[i].c != c) i++; if (i == 8) i = 7; if (i == q->nl) { q->l[i].c = c; q->l[i].fx = fx; q->l[i].v = 0; q->nl++; } q->l[i].v += logf(b / a); } }
    } __except (1) {}
    return r;
}

// ------------------------------------------------------------------------------------------------ background thread: ends fights, writes the live file
static char* g_out;
static void WriteLive()
{
    if (!g_out && !(g_out = (char*)malloc(1700000))) return; Out o = { g_out, 0, 1700000 }; static Fight* cp[8]; int n = 0, c = -1; u32 now; bool train;
    {
        Lock lk; g_dirty = false; now = g_closing ? c_ms : Clock(); SYSTEMTIME t, &g = g_gameSt; GetLocalTime(&t);
        o.f("{\"version\":2,\"recorder\":\"" VERSION "\",\"seq\":%u,\"updated\":\"%04u-%02u-%02uT%02u:%02u:%02u\",\"in_game\":%s,\"game_no\":%d,\"game_started\":\"%04u-%02u-%02uT%02u:%02u:%02u\"", ++g_seq, t.wYear, t.wMonth, t.wDay, t.wHour, t.wMinute, t.wSecond, B(!!g_gameCur && !g_shut && !g_closing), g_gameNo, g.wYear, g.wMonth, g.wDay, g.wHour, g.wMinute, g.wSecond);
        o.f(",\"app_started\":\"%s\",\"closed\":%s,\"other_running\":%s,\"saving\":%s", g_loaded, B(g_shut || g_closing), B(Others()), B(g_save));
        o.f(",\"game_runtime_ms\":%u,\"paused\":%s,\"clock\":\"%s\",\"current\":", g_gameCur ? now - g_gameT0 : 0, B(c_paused), c_real ? "real" : "game"); train = g_lastTrain != 0;
        int cur = g_cur; if (cur < 0 || !g_f[cur] || !g_f[cur]->active) { cur = -1; EACH(f) if (cur < 0 || f->last > g_f[cur]->last) cur = _i; }
        EACH(f) { if (!cp[n] && !(cp[n] = (Fight*)VirtualAlloc(0, offsetof(Fight, sv), MEM_COMMIT | MEM_RESERVE | MEM_TOP_DOWN, PAGE_READWRITE))) break; memcpy(cp[n], f, offsetof(Fight, ts) + f->tn * sizeof f->ts[0]); if (_i == cur) c = n; n++; }
        EnterCriticalSection(&g_csJ);
    }
    auto str = [&](const char* s) { int n = (int)strlen(s); if (o.n + n < o.cap - 1000) { memcpy(o.b + o.n, s, n + 1); o.n += n; } };
    if (!g_save && (g_closing || g_shut)) { o.f("null,\"active\":[],\"recent\":[],\"training\":[]}\n"); if (!WriteTo("TWRPG_BossDamage_live.json", o.b, o.n, false)) g_dirty = true; LeaveCriticalSection(&g_csJ); return; }          // nothing is to be kept: the last file of this Warcraft holds no fight
    if (c >= 0) FightJson(o, *cp[c], now); else if (train && g_ntrain) str(g_train[0]); else if (g_nrecent) str(g_recent[0]); else o.f("null");
    o.f(",\"active\":["); bool k = false; for (int i = 0; i < n; i++) if (i != c && o.n < 1000000) { if (k) o.f(","); k = true; FightJson(o, *cp[i], now); } o.f("],\"recent\":[");
#ifndef FULLROOM
#define FULLROOM 900000          // the newest fights with everything, up to this size of the file; older ones short (all of it is in the history file)
#endif
    static char tmp[1000000]; k = false; for (int i = 0; i < g_nrecent && o.n < 1200000; i++) { const char* s = g_recent[i]; if (i >= 10 || o.n > FULLROOM) { strncpy(tmp, s, sizeof tmp - 1); StripCtb(tmp); StripTl(tmp, (int)strlen(tmp)); s = tmp; } if (k) o.f(","); k = true; str(s); }
    o.f("],\"training\":["); k = false; for (int i = 0; i < g_ntrain && o.n < 1500000; i++) { if (k) o.f(","); k = true; str(g_train[i]); } o.f("]}\n"); if (!o.full && !WriteTo("TWRPG_BossDamage_live.json", o.b, o.n, false)) g_dirty = true;
    LeaveCriticalSection(&g_csJ);
}
static void HistoryCleared()          // "Clear all history" on the page empties the file: the fights kept in memory go too, else they would come back in the live file
{
    char p[MAX_PATH + 40]; sprintf(p, "%sTWRPG_BossDamage_history.jsonl", g_dir); WIN32_FILE_ATTRIBUTE_DATA a; if (!GetFileAttributesExA(p, GetFileExInfoStandard, &a)) return; static DWORD was; DWORD n = a.nFileSizeLow; bool gone = was && !n; was = n; if (!gone) return;
    Lock lk; EnterCriticalSection(&g_csJ); Log("the history was emptied: %d fights forgotten", g_nrecent); while (g_nrecent) free(g_recent[--g_nrecent]); LeaveCriticalSection(&g_csJ); g_dirty = true;
}
static DWORD WINAPI Poll(void*)
{
    { Lock lk; LoadIni(); } int n = 0, same = 0; u32 prev = 0;
    for (;; ) {
        Sleep(250); bool any = false; { Lock lk; GameCheck(); u32 now = Clock(); if (g_gameCur && !c_real && now == prev) same++; else same = 0; prev = now; bool p = same > 3; if (p != c_paused) { c_paused = p; g_dirty = true; Log(p ? "game paused (game clock stopped)" : "game resumed"); } g_plays = g_gameCur && !p;
            EACH(f) { any = true; if (!p) Sample(*f, now > f->last ? now : f->last, false); u32 d = now - f->last; if ((int)d < 0) d = 0; if (f->pending) { if (now - (f->last < f->pendT ? f->last : f->pendT) > 60000) Finish(_i, "NOT KILLED (next life never started)"); } else if (f->boss == TRAIN) { if (d > 10000) Finish(_i, "DONE"); } else if (d > 40000) Finish(_i, "NOT KILLED (no damage for 40 s)"); }
#ifdef DEBUGLOG
            static int m; if (++m % 40 == 0 && g_gameCur) Log("clock: game time %u ms (%s), real tick %u", now, c_real ? "REAL TIME - game clock not readable" : "game clock", GetTickCount());
#endif
        }
        static int wait; if (g_nask && g_ndone && g_gameCur && wait < 40) wait++; else { wait = 0; SaveDone(); }        // a finished fight waits (10 s at most) for its last names
        static int look; if (++look >= 8) { look = 0; HistoryCleared(); SaveSetting(); }
        static int sec; if (++sec >= 4) { sec = 0; bool shut = NoWindow(); if (shut != g_shut) { Log(shut ? "the game window is gone: this Warcraft was closed" : "the game window is back"); { Lock lk; g_shut = shut; g_dirty = true; if (shut) EACH(f) Finish(_i, "NOT KILLED (Warcraft closed)"); } SaveDone(); if (shut) { if (Mine()) WriteLive(); LetGo(); } } static bool was; bool o = Others(); if (o != was) { was = o; g_dirty = true; } }
        bool mine = Mine(); if (++n >= 4 || g_dirty) { if (mine && !g_shut && (g_dirty || any)) WriteLive(); n = 0; } }
}

// ------------------------------------------------------------------------------------------------ start
static void LoadHistory()
{
    char p[MAX_PATH + 40]; sprintf(p, "%sTWRPG_BossDamage_history.jsonl", g_dir); HANDLE h = CreateFileA(p, GENERIC_READ, 3, 0, OPEN_EXISTING, 0, 0); if (h == INVALID_HANDLE_VALUE) return; DWORD size = GetFileSize(h, 0), from = size > 0x780000 ? size - 0x780000 : 0, n = 0; char* b = (char*)malloc(size - from + 1);
    if (b) { SetFilePointer(h, from, 0, 0); ReadFile(h, b, size - from, &n, 0); b[n] = 0; char* s = b; if (from) { while (*s && *s != '\n') s++; if (*s) s++; } while (*s) { char* e = strchr(s, '\n'); if (e) *e = 0; int l = (int)strlen(s); if (l > 2 && s[l - 1] == '\r') s[--l] = 0; if (l > 2 && l < 390000 && s[0] == '{' && s[l - 1] == '}') { WarmText(s); PushRecent(s); } if (!e) break; s = e + 1; } free(b); } CloseHandle(h); Log("history: %d earlier kills loaded", g_nrecent);
}
static void Install(u8* game)
{
    IMAGE_NT_HEADERS* nt = (IMAGE_NT_HEADERS*)(game + ((IMAGE_DOS_HEADER*)game)->e_lfanew); Log("Game.dll at %08X, timestamp %08X", game, nt->FileHeader.TimeDateStamp); if (nt->FileHeader.TimeDateStamp != 0x5956EFD4) { Log("wrong Game.dll version - nothing installed"); return; } g_game = game;
    if (!CodeIs(0x2217A0, "\x55\x8B\xEC\x6A\xFF\x68", 6)) { Log("code bytes differ - nothing installed"); g_game = 0; return; } e_unit = (CUnit*(__fastcall*)(int))(game + 0x2217A0);
    if (CodeIs(0x240940, "\x55\x8B\xEC", 3)) e_loadInt = (int(__cdecl*)(int, int, int))(game + 0x240940); e_name = (const char*(__fastcall*)(u32, int))(game + 0x3782B0); e_inst = (u8*(__fastcall*)(int))(game + 0x95DD0); e_find = (Var*(__thiscall*)(void*, const char*))(game + 0x8C4180);
    if (CodeIs(0x8AE90, "\x8B\x51\x04\x8B\x09", 5)) e_item = (u8*(__fastcall*)(void*))(game + 0x8AE90); if (CodeIs(0x232C00, "\x55\x8B\xEC", 3) && CodeIs(0x2329E0, "\x55\x8B\xEC", 3) && CodeIs(0x232A40, "\x55\x8B\xEC", 3)) { e_stat[1] = (int(__cdecl*)(int, int))(game + 0x232C00); e_stat[2] = (int(__cdecl*)(int, int))(game + 0x2329E0); e_stat[3] = (int(__cdecl*)(int, int))(game + 0x232A40); } if (CodeIs(0x6BB400, "\x55\x8B\xEC", 3)) e_state = (void(__thiscall*)(CUnit*, float*, int))(game + 0x6BB400);
    e_player = (u8*(__thiscall*)(void*, int))(game + 0x213720); if (CodeIs(0x21EE60, "\x55\x8B\xEC\x6A\xFF\x68", 6)) e_bool = (u8*(__fastcall*)(int))(game + 0x21EE60); e_pname = (const char*(__thiscall*)(void*))(game + 0x98510); if (!memcmp(game + 0x8CE070, "\xFF\x55\x80", 3)) e_ret = game + 0x8CE073; else Log("script call return: bytes differ, no item lookup by call stack");
    void** slot = (void**)(game + 0xB68A34); DWORD o; if (*slot != game + 0x6CF530) Log("damage function: on top of another mod's hook"); o_damage = (fDamage)*slot; if (!VirtualProtect(slot, 4, PAGE_READWRITE, &o)) return; *slot = (void*)h_damage; VirtualProtect(slot, 4, o, &o); Log("damage hook installed");
    Trampoline(0x247D90, (const u8*)"\x55\x8B\xEC\x56\x8B\x75\x0C", 7, 7, h_setState, "SetUnitState"); Trampoline(0x236120, (const u8*)"\x55\x8B\xEC\x8B\x4D\x08\x56", 7, 7, h_level, "Level (GetUnitAbilityLevel)");
    Trampoline(0x2368C0, (const u8*)"\x55\x8B\xEC\x8B\x4D\x08", 6, 6, h_udata, "UserData (GetUnitUserData)"); Trampoline(0x2493F0, (const u8*)"\x55\x8B\xEC\x8B\x4D\x08", 6, 6, h_eval, "Eval (TriggerEvaluate)"); Trampoline(0x249360, (const u8*)"\x55\x8B\xEC\x8B\x4D\x08", 6, 6, h_addCond, "AddCondition"); Trampoline(0x24A820, (const u8*)"\x55\x8B\xEC\x8B\x4D\x08", 6, 6, h_addAb, "+ability (UnitAddAbility)"); Trampoline(0x24B3C0, (const u8*)"\x55\x8B\xEC\x8B\x4D\x08", 6, 6, h_remAb, "-ability (UnitRemoveAbility)");
    SaveSetting(); if (g_save) LoadHistory(); OwnFile(); CloseHandle(CreateThread(0, 0, Poll, 0, 0, 0));
}
static DWORD WINAPI WaitGame(void*) { for (int i = 0; i < 600; i++) { HMODULE g = GetModuleHandleA("Game.dll"); if (g) { Install((u8*)g); return 0; } Sleep(100); } return 0; }
static void Folder()     // the data folder next to the game, and files of very old versions
{
    char old[MAX_PATH], a[MAX_PATH + 40], b[MAX_PATH + 40]; strcpy(old, g_dir); strcat(g_dir, "TWRPGBossDamage\\"); CreateDirectoryA(g_dir, 0); static const char* n[] = { "TWRPGBossPhases.ini", "TWRPG_BossDamage_history.jsonl", "TWRPG_BossDamage_report.txt", "TWRPGBossDamage_debug.log" }; for (auto s : n) { sprintf(a, "%s%s", old, s); sprintf(b, "%s%s", g_dir, s); MoveFileA(a, b); }
}
static void LastLive() { __try { WriteLive(); } __except (1) {} }
BOOL WINAPI DllMain(HINSTANCE self, DWORD why, void* end)
{
    if (why == DLL_PROCESS_ATTACH) {
        DisableThreadLibraryCalls(self); InitializeCriticalSection(&g_cs); InitializeCriticalSection(&g_csJ); HMODULE pin; GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_PIN, (LPCWSTR)DllMain, &pin);      // stays loaded: its hooks may still be called while the game closes
        GetModuleFileNameA(self, g_dir, MAX_PATH - 60); char* s = strrchr(g_dir, '\\'); if (s) s[1] = 0; for (int p = 0; p < 16; p++) h_cls[p] = -1; Folder(); Log("---- TWRPGBossDamage " VERSION " loaded"); HMODULE g = GetModuleHandleA("Game.dll"); if (g) Install((u8*)g); else CloseHandle(CreateThread(0, 0, WaitGame, 0, 0, 0)); }
    else if (why == DLL_PROCESS_DETACH && !end) {} else if (why == DLL_PROCESS_DETACH) { if (TryEnterCriticalSection(&g_cs)) { g_closing = true; EACH(f) Finish(_i, "NOT KILLED (Warcraft closed)"); SaveDone(); if (!g_shut && g_out && (!g_own || g_own->pid == (LONG)g_pid) && TryEnterCriticalSection(&g_csJ)) { LastLive(); LeaveCriticalSection(&g_csJ); } LetGo(); LeaveCriticalSection(&g_cs); } }          // the page hears that the game was closed
    return TRUE;
}
