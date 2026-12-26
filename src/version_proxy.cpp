#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <cstring>

static HMODULE g_realVersion = nullptr;
extern "C" FARPROC g_procs[17] = {0};

static const char* g_names[17] = {
    "GetFileVersionInfoA",
    "GetFileVersionInfoByHandle",
    "GetFileVersionInfoExA",
    "GetFileVersionInfoExW",
    "GetFileVersionInfoSizeA",
    "GetFileVersionInfoSizeExA",
    "GetFileVersionInfoSizeExW",
    "GetFileVersionInfoSizeW",
    "GetFileVersionInfoW",
    "VerFindFileA",
    "VerFindFileW",
    "VerInstallFileA",
    "VerInstallFileW",
    "VerLanguageNameA",
    "VerLanguageNameW",
    "VerQueryValueA",
    "VerQueryValueW"
};

static void EnsureLoaded() {
    if (g_realVersion) return;
    char sysDir[MAX_PATH] = {0};
    GetSystemDirectoryA(sysDir, MAX_PATH);
    strcat(sysDir, "\\version.dll");
    g_realVersion = LoadLibraryA(sysDir);
    if (g_realVersion) {
        for (int i = 0; i < 17; ++i) {
            g_procs[i] = GetProcAddress(g_realVersion, g_names[i]);
        }
    }
}

#define MAKE_PROXY(idx, name) \
extern "C" __attribute__((naked)) void proxy_##name() { \
    __asm__ __volatile__("jmp *%0" : : "m"(g_procs[idx])); \
}

MAKE_PROXY(0,  GetFileVersionInfoA)
MAKE_PROXY(1,  GetFileVersionInfoByHandle)
MAKE_PROXY(2,  GetFileVersionInfoExA)
MAKE_PROXY(3,  GetFileVersionInfoExW)
MAKE_PROXY(4,  GetFileVersionInfoSizeA)
MAKE_PROXY(5,  GetFileVersionInfoSizeExA)
MAKE_PROXY(6,  GetFileVersionInfoSizeExW)
MAKE_PROXY(7,  GetFileVersionInfoSizeW)
MAKE_PROXY(8,  GetFileVersionInfoW)
MAKE_PROXY(9,  VerFindFileA)
MAKE_PROXY(10, VerFindFileW)
MAKE_PROXY(11, VerInstallFileA)
MAKE_PROXY(12, VerInstallFileW)
MAKE_PROXY(13, VerLanguageNameA)
MAKE_PROXY(14, VerLanguageNameW)
MAKE_PROXY(15, VerQueryValueA)
MAKE_PROXY(16, VerQueryValueW)

static void LaunchUpdaterWatchdog(const char* dir) {
    char insightPath[MAX_PATH] = {0};
    strcpy(insightPath, dir);
    strcat(insightPath, "WickedInsightMod.dll");
    if (GetFileAttributesA(insightPath) == INVALID_FILE_ATTRIBUTES) return;

    char updaterPath[MAX_PATH] = {0};
    strcpy(updaterPath, dir);
    strcat(updaterPath, "WickedUpdater.exe");
    if (GetFileAttributesA(updaterPath) == INVALID_FILE_ATTRIBUTES) return;

    char cmdLine[MAX_PATH * 2] = {0};
    wsprintfA(cmdLine, "\"%s\" --watchdog --pid %lu", updaterPath, (unsigned long)GetCurrentProcessId());
    STARTUPINFOA si;
    PROCESS_INFORMATION pi;
    ZeroMemory(&si, sizeof(si));
    ZeroMemory(&pi, sizeof(pi));
    si.cb = sizeof(si);
    if (CreateProcessA(updaterPath, cmdLine, nullptr, nullptr, FALSE,
                       DETACHED_PROCESS | CREATE_NEW_PROCESS_GROUP, nullptr, dir, &si, &pi)) {
        CloseHandle(pi.hThread);
        CloseHandle(pi.hProcess);
    }
}

static DWORD WINAPI LoadModThread(LPVOID) {
    char dir[MAX_PATH] = {0};
    GetModuleFileNameA(nullptr, dir, MAX_PATH);
    char* slash = strrchr(dir, '\\');
    if (slash) *(slash + 1) = '\0';

    // Spawn crash-proof standalone updater watchdog BEFORE loading any game-hooking DLL!
    LaunchUpdaterWatchdog(dir);

    const char* mods[] = {
        "WickedInfiniteLives.dll",
        "WickedDifficultyLock.dll",
        "WickedInsightMod.dll"
    };
    for (int i = 0; i < 3; ++i) {
        char path[MAX_PATH] = {0};
        strcpy(path, dir);
        strcat(path, mods[i]);
        if (GetFileAttributesA(path) != INVALID_FILE_ATTRIBUTES) {
            LoadLibraryA(path);
        }
    }
    return 0;
}

BOOL WINAPI DllMain(HINSTANCE h, DWORD reason, LPVOID) {
    if (reason == DLL_PROCESS_ATTACH) {
        DisableThreadLibraryCalls(h);
        EnsureLoaded();
        CreateThread(nullptr, 0, LoadModThread, nullptr, 0, nullptr);
    }
    return TRUE;
}
