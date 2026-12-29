// WickedDifficultyLock.cpp
// Ultra-lightweight deterministic Realm Difficulty Lock for No Rest for the Wicked (PTR 37072).
// Zero runtime hooks, zero background polling, zero UI: patches all 4 RealmDifficulty write sites
// in GameAssembly.dll at startup so Host and Peers stay 100% in sync (zero Photon Quantum desync).

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <cstdarg>

static char g_gameDir[MAX_PATH] = {0};
static char g_logPath[MAX_PATH] = {0};

static void LogLine(const char* fmt, ...) {
    if (!g_logPath[0]) return;
    FILE* f = fopen(g_logPath, "a");
    if (!f) return;
    SYSTEMTIME st;
    GetLocalTime(&st);
    fprintf(f, "[%02d:%02d:%02d] ", st.wHour, st.wMinute, st.wSecond);
    va_list ap;
    va_start(ap, fmt);
    vfprintf(f, fmt, ap);
    va_end(ap);
    fprintf(f, "\n");
    fclose(f);
}

static uint8_t ReadTargetDifficulty() {
    char iniPath[MAX_PATH] = {0};
    snprintf(iniPath, sizeof(iniPath), "%sWickedDifficultyLock.ini", g_gameDir);
    UINT val = GetPrivateProfileIntA("DifficultyLock", "Difficulty", 2, iniPath);
    if (val > 2) val = 2; // Valid RealmDifficulty enum values: 0, 1, 2 (2 = Highest)
    return (uint8_t)val;
}

struct PatchSite {
    const char* name;
    uintptr_t rva;              // Expected RVA of the signature start (PTR 37072)
    const uint8_t* sig;         // Signature bytes (0x00 with mask='?' is wildcard)
    const char* mask;           // 'x' = exact byte, '?' = wildcard
    size_t sigLen;
    size_t patchOffset;         // Offset from sig start to the instruction to patch
    size_t patchLen;            // Number of bytes to overwrite
};

static bool MatchAt(const uint8_t* addr, const uint8_t* sig, const char* mask, size_t len) {
    for (size_t i = 0; i < len; ++i) {
        if (mask[i] == 'x' && addr[i] != sig[i]) return false;
    }
    return true;
}

static bool GetSectionRange(HMODULE mod, const char* secName, uint8_t*& outStart, size_t& outSize) {
    auto* dos = (IMAGE_DOS_HEADER*)mod;
    if (!dos || dos->e_magic != IMAGE_DOS_SIGNATURE) return false;
    auto* nt = (IMAGE_NT_HEADERS*)((uint8_t*)mod + dos->e_lfanew);
    if (nt->Signature != IMAGE_NT_SIGNATURE) return false;
    auto* sec = IMAGE_FIRST_SECTION(nt);
    for (WORD i = 0; i < nt->FileHeader.NumberOfSections; ++i) {
        if (strncmp((const char*)sec[i].Name, secName, 8) == 0) {
            outStart = (uint8_t*)mod + sec[i].VirtualAddress;
            outSize = sec[i].Misc.VirtualSize;
            return true;
        }
    }
    return false;
}

static uint8_t* FindSite(HMODULE mod, uint8_t* secStart, size_t secSize, const PatchSite& site) {
    uint8_t* base = (uint8_t*)mod;
    // Fast path: check exact known RVA first
    uint8_t* exact = base + site.rva;
    if (exact >= secStart && (exact + site.sigLen) <= (secStart + secSize)) {
        if (MatchAt(exact, site.sig, site.mask, site.sigLen)) {
            return exact;
        }
    }
    // Fallback: unique pattern scan inside il2cpp section (only patch if exactly 1 match)
    uint8_t* found = nullptr;
    size_t matches = 0;
    if (secSize >= site.sigLen) {
        size_t limit = secSize - site.sigLen;
        for (size_t i = 0; i <= limit; ++i) {
            if (secStart[i] == site.sig[0] && MatchAt(secStart + i, site.sig, site.mask, site.sigLen)) {
                found = secStart + i;
                ++matches;
                if (matches > 1) break;
            }
        }
    }
    if (matches == 1) {
        LogLine("[Fallback] Matched %s via unique pattern at RVA=0x%llX",
                site.name, (unsigned long long)(found - base));
        return found;
    }
    LogLine("[SKIP] %s signature not uniquely matched (matches=%zu)", site.name, matches);
    return nullptr;
}

static bool ApplyPatchBytes(uint8_t* dst, const uint8_t* bytes, size_t len) {
    DWORD oldProt = 0;
    if (!VirtualProtect(dst, len, PAGE_EXECUTE_READWRITE, &oldProt)) {
        return false;
    }
    memcpy(dst, bytes, len);
    FlushInstructionCache(GetCurrentProcess(), dst, len);
    DWORD tmp = 0;
    VirtualProtect(dst, len, oldProt, &tmp);
    return true;
}

static DWORD WINAPI PatchThread(LPVOID) {
    GetModuleFileNameA(nullptr, g_gameDir, MAX_PATH);
    char* slash = strrchr(g_gameDir, '\\');
    if (slash) *(slash + 1) = '\0';
    snprintf(g_logPath, sizeof(g_logPath), "%sWickedDifficultyLock.log", g_gameDir);

    uint8_t target = ReadTargetDifficulty();
    LogLine("=== WickedDifficultyLock v1.1 (PTR 37072) starting (Target Difficulty = %u) ===", (unsigned)target);

    // Wait up to 60 seconds for GameAssembly.dll to load
    HMODULE ga = nullptr;
    for (int i = 0; i < 1200; ++i) {
        ga = GetModuleHandleA("GameAssembly.dll");
        if (ga) break;
        Sleep(50);
    }
    if (!ga) {
        LogLine("[ERROR] GameAssembly.dll not found within timeout.");
        return 1;
    }

    uint8_t* secStart = nullptr;
    size_t secSize = 0;
    if (!GetSectionRange(ga, "il2cpp", secStart, secSize)) {
        LogLine("[ERROR] Could not locate 'il2cpp' section in GameAssembly.dll.");
        return 1;
    }

    // Site 1: DeserializeRealm normal save load (PTR 37072 RVA 0x1318999)
    //   48 8B B3 68 03 00 00          mov rsi, [rbx+0x368]
    //   44 8A B7 F0 00 00 00          mov r14b, [rdi+0xf0]  --> 41 B6 <target> 90 90 90 90
    //   48 85 F6 0F 84 ?? ?? ?? ??    test rsi, rsi; je ...
    //   44 88 B6 A0 0B 00 00          mov [rsi+0xba0], r14b
    static const uint8_t sig1[] = {
        0x48, 0x8B, 0xB3, 0x68, 0x03, 0x00, 0x00,
        0x44, 0x8A, 0xB7, 0xF0, 0x00, 0x00, 0x00,
        0x48, 0x85, 0xF6, 0x0F, 0x84, 0x00, 0x00, 0x00, 0x00,
        0x44, 0x88, 0xB6, 0xA0, 0x0B, 0x00, 0x00
    };
    static const char mask1[] = "xxxxxxxxxxxxxxxxxxx????xxxxxxx";

    // Site 2: DeserializeRealm UseRealmDifficultyOverride branch (PTR 37072 RVA 0x131897A)
    //   48 85 F6 0F 84 ?? ?? ?? ??    test rsi, rsi; je ...
    //   40 8A 76 34                   mov sil, [rsi+0x34]   --> 40 B6 <target> 90
    //   4D 85 F6 0F 84 ?? ?? ?? ??    test r14, r14; je ...
    //   41 88 B6 A0 0B 00 00          mov [r14+0xba0], sil
    static const uint8_t sig2[] = {
        0x48, 0x85, 0xF6, 0x0F, 0x84, 0x00, 0x00, 0x00, 0x00,
        0x40, 0x8A, 0x76, 0x34,
        0x4D, 0x85, 0xF6, 0x0F, 0x84, 0x00, 0x00, 0x00, 0x00,
        0x41, 0x88, 0xB6, 0xA0, 0x0B, 0x00, 0x00
    };
    static const char mask2[] = "xxxxx????xxxxxxxxx????xxxxxxx";

    // Site 3: WorldEventHandler RealmDifficultyDisabled reset (PTR 37072 RVA 0x1C2FCA4)
    //   45 33 C0                      xor r8d, r8d
    //   B2 01                         mov dl, 1             --> B2 <target>
    //   48 8B CF                      mov rcx, rdi
    //   E8 D7 48 01 02                call SetRealmDifficulty
    //   90 E9 89                      nop; jmp ...
    static const uint8_t sig3[] = {
        0x45, 0x33, 0xC0, 0xB2, 0x01, 0x48, 0x8B, 0xCF,
        0xE8, 0x00, 0x00, 0x00, 0x00, 0x90, 0xE9, 0x89
    };
    static const char mask3[] = "xxxxxxxxx????xxx";

    // Site 4: ExecuteChangeRealmDifficultyCommand (PTR 37072 RVA 0x39DF983)
    //   45 33 C0                      xor r8d, r8d
    //   8A D3                         mov dl, bl            --> B2 <target>
    //   48 8B CF                      mov rcx, rdi
    //   E8 F8 4B 26 00                call SetRealmDifficulty
    //   48 8B 5C                      mov rbx, ...
    static const uint8_t sig4[] = {
        0x45, 0x33, 0xC0, 0x8A, 0xD3, 0x48, 0x8B, 0xCF,
        0xE8, 0x00, 0x00, 0x00, 0x00, 0x48, 0x8B, 0x5C
    };
    static const char mask4[] = "xxxxxxxxx????xxx";

    PatchSite sites[4] = {
        { "DeserializeNormal",   0x1318AC9, sig1, mask1, sizeof(sig1), 7, 7 },
        { "DeserializeOverride", 0x1318AAA, sig2, mask2, sizeof(sig2), 9, 4 },
        { "WorldEventReset",     0x1C2FE04, sig3, mask3, sizeof(sig3), 3, 2 },
        { "ChangeDiffCommand",   0x39DFAE3, sig4, mask4, sizeof(sig4), 3, 2 },
    };

    uint8_t patch1[7] = { 0x41, 0xB6, target, 0x90, 0x90, 0x90, 0x90 };
    uint8_t patch2[4] = { 0x40, 0xB6, target, 0x90 };
    uint8_t patch3[2] = { 0xB2, target };
    uint8_t patch4[2] = { 0xB2, target };
    const uint8_t* patches[4] = { patch1, patch2, patch3, patch4 };

    // Verify all 4 sites first before writing anything (all-or-nothing safety)
    uint8_t* addrs[4] = { nullptr, nullptr, nullptr, nullptr };
    int matched = 0;
    for (int i = 0; i < 4; ++i) {
        addrs[i] = FindSite(ga, secStart, secSize, sites[i]);
        if (addrs[i]) ++matched;
    }

    if (matched < 4) {
        LogLine("[ABORT] Only %d/4 sites matched (all-or-nothing guard; game build may have updated). No memory was modified.", matched);
        return 1;
    }

    int applied = 0;
    for (int i = 0; i < 4; ++i) {
        if (!addrs[i]) continue;
        uint8_t* dst = addrs[i] + sites[i].patchOffset;
        if (ApplyPatchBytes(dst, patches[i], sites[i].patchLen)) {
            ++applied;
            LogLine("[PATCH OK] %s @ RVA=0x%llX (%zu bytes -> diff=%u)",
                    sites[i].name,
                    (unsigned long long)(dst - (uint8_t*)ga),
                    sites[i].patchLen,
                    (unsigned)target);
        } else {
            LogLine("[PATCH FAIL] VirtualProtect failed for %s", sites[i].name);
        }
    }

    LogLine("=== Done: %d/4 sites locked to RealmDifficulty=%u (zero background overhead) ===",
            applied, (unsigned)target);
    return 0;
}

BOOL WINAPI DllMain(HINSTANCE h, DWORD reason, LPVOID) {
    if (reason == DLL_PROCESS_ATTACH) {
        DisableThreadLibraryCalls(h);
        HANDLE th = CreateThread(nullptr, 0, PatchThread, nullptr, 0, nullptr);
        if (th) CloseHandle(th);
    }
    return TRUE;
}
