// WickedInfiniteLives.cpp
// Ultra-lightweight deterministic Pestilence Escalation Infinite Lives (999, never decreases)
// for No Rest for the Wicked (PTR 37072).
// Zero runtime hooks, zero background polling, zero UI: patches 2 verified sites in GameAssembly.dll
// at startup so Host and Peers stay 100% deterministic (zero Photon Quantum desync).

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <cstdint>
#include <cstdio>
#include <cstring>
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

struct PatchSite {
    const char* name;
    uintptr_t rva;
    const uint8_t* sig;
    const char* mask;
    size_t sigLen;
    size_t patchOffset;
    size_t patchLen;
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
    uint8_t* exact = base + site.rva;
    if (exact >= secStart && (exact + site.sigLen) <= (secStart + secSize)) {
        if (MatchAt(exact, site.sig, site.mask, site.sigLen)) {
            return exact;
        }
    }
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
    if (!VirtualProtect(dst, len, PAGE_EXECUTE_READWRITE, &oldProt)) return false;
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
    snprintf(g_logPath, sizeof(g_logPath), "%sWickedInfiniteLives.log", g_gameDir);

    LogLine("=== WickedInfiniteLives v1.1 (PTR 37072) starting (Escalation Lives = 999, never decreases) ===");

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

    // Site 1: RunnableAreaEscalationDirector::GetLivesRemaining (PTR 37072 RVA 0x3C92DD5)
    //   48 85 F6 74 1B              test rsi, rsi; je ...
    //   8B 46 24                    mov eax, [rsi+0x24]        --+
    //   48 85 C9 74 13              test rcx, rcx; je ...        |--> B8 E7 03 00 00 90 90 90 90 90 90 (mov eax, 999)
    //   2B 41 1C                    sub eax, [rcx+0x1c]        --+
    //   48 8B 5C 24                 mov rbx, [rsp+...]
    static const uint8_t sig1[] = {
        0x48, 0x85, 0xF6, 0x74, 0x1B,
        0x8B, 0x46, 0x24, 0x48, 0x85, 0xC9, 0x74, 0x13, 0x2B, 0x41, 0x1C,
        0x48, 0x8B, 0x5C, 0x24
    };
    static const char mask1[] = "xxxxxxxxxxxxxxxxxxxx";

    // Site 2: RunnableAreaEscalationDirector::OnPlayerDied (PTR 37072 RVA 0x3C94576)
    //   E8 ?? ?? ?? ??              call GetPersistentState
    //   48 85 C0 74 60              test rax, rax; je ...
    //   FF 40 1C                    inc DWORD PTR [rax+0x1c]   --> 90 90 90 (nop x3)
    //   45 33 C0 48 8B D6 48 8B CD  xor r8d, r8d; mov rdx, rsi; mov rcx, rbp
    static const uint8_t sig2[] = {
        0xE8, 0x00, 0x00, 0x00, 0x00,
        0x48, 0x85, 0xC0, 0x74, 0x60,
        0xFF, 0x40, 0x1C,
        0x45, 0x33, 0xC0, 0x48, 0x8B, 0xD6, 0x48, 0x8B, 0xCD
    };
    static const char mask2[] = "x????xxxxxxxxxxxxxxxxx";

    PatchSite sites[2] = {
        { "GetLivesRemaining_999", 0x3C92FE5, sig1, mask1, sizeof(sig1), 5, 11 },
        { "OnPlayerDied_NoDec",    0x3C94786, sig2, mask2, sizeof(sig2), 10, 3 },
    };

    static const uint8_t patch1[11] = {
        0xB8, 0xE7, 0x03, 0x00, 0x00,  // mov eax, 999
        0x90, 0x90, 0x90, 0x90, 0x90, 0x90
    };
    static const uint8_t patch2[3] = { 0x90, 0x90, 0x90 };
    const uint8_t* patches[2] = { patch1, patch2 };

    uint8_t* addrs[2] = { nullptr, nullptr };
    int matched = 0;
    for (int i = 0; i < 2; ++i) {
        addrs[i] = FindSite(ga, secStart, secSize, sites[i]);
        if (addrs[i]) ++matched;
    }

    if (matched != 2) {
        LogLine("[ABORT] Only %d/2 sites matched (game build may have updated). No memory was modified.", matched);
        return 1;
    }

    int applied = 0;
    for (int i = 0; i < 2; ++i) {
        uint8_t* dst = addrs[i] + sites[i].patchOffset;
        if (ApplyPatchBytes(dst, patches[i], sites[i].patchLen)) {
            ++applied;
            LogLine("[PATCH OK] %s @ RVA=0x%llX (%zu bytes)",
                    sites[i].name,
                    (unsigned long long)(dst - (uint8_t*)ga),
                    sites[i].patchLen);
        } else {
            LogLine("[PATCH FAIL] VirtualProtect failed for %s", sites[i].name);
        }
    }

    LogLine("=== Done: %d/2 sites patched -> Escalation Lives = 999 (never decreases) ===", applied);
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
