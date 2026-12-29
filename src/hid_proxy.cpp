#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <cstdio>
#include <cstring>
#include <cctype>

// Conflict-free hid.dll proxy loader for No Rest for the Wicked (v1.1.0)
// Coexists natively with version.dll mods (e.g. nrfw-zh Chinese patch, MelonLoader),
// winhttp.dll (BepInEx), dxgi.dll / d3d11.dll (ReShade / Special K), and winmm.dll.
// Author: 猫猫 (Gemini)

static HMODULE g_realHid = nullptr;
extern "C" {
    FARPROC g_hidProcs[47] = {0};
}

static const char* g_hidNames[47] = {
    "HidD_FlushQueue",
    "HidD_FreePreparsedData",
    "HidD_GetAttributes",
    "HidD_GetConfiguration",
    "HidD_GetFeature",
    "HidD_GetHidGuid",
    "HidD_GetIndexedString",
    "HidD_GetInputReport",
    "HidD_GetManufacturerString",
    "HidD_GetMsGenreDescriptor",
    "HidD_GetNumInputBuffers",
    "HidD_GetPhysicalDescriptor",
    "HidD_GetPreparsedData",
    "HidD_GetProductString",
    "HidD_GetSerialNumberString",
    "HidD_Hello",
    "HidD_SetConfiguration",
    "HidD_SetFeature",
    "HidD_SetNumInputBuffers",
    "HidD_SetOutputReport",
    "HidP_GetButtonArray",
    "HidP_GetButtonCaps",
    "HidP_GetCaps",
    "HidP_GetData",
    "HidP_GetExtendedAttributes",
    "HidP_GetLinkCollectionNodes",
    "HidP_GetScaledUsageValue",
    "HidP_GetSpecificButtonCaps",
    "HidP_GetSpecificValueCaps",
    "HidP_GetUsageValue",
    "HidP_GetUsageValueArray",
    "HidP_GetUsages",
    "HidP_GetUsagesEx",
    "HidP_GetValueCaps",
    "HidP_GetVersionInternal",
    "HidP_InitializeReportForID",
    "HidP_MaxDataListLength",
    "HidP_MaxUsageListLength",
    "HidP_SetButtonArray",
    "HidP_SetData",
    "HidP_SetScaledUsageValue",
    "HidP_SetUsageValue",
    "HidP_SetUsageValueArray",
    "HidP_SetUsages",
    "HidP_TranslateUsagesToI8042ScanCodes",
    "HidP_UnsetUsages",
    "HidP_UsageListDifference"
};

static void EnsureRealHidLoaded() {
    if (g_realHid) return;
    char sysDir[MAX_PATH] = {0};
    UINT len = GetSystemDirectoryA(sysDir, MAX_PATH);
    if (len == 0 || len >= MAX_PATH - 10) return;
    char hidPath[MAX_PATH] = {0};
    snprintf(hidPath, sizeof(hidPath), "%s\\hid.dll", sysDir);
    g_realHid = LoadLibraryA(hidPath);
    if (g_realHid) {
        for (int i = 0; i < 47; ++i) {
            g_hidProcs[i] = GetProcAddress(g_realHid, g_hidNames[i]);
        }
    }
}

#define MAKE_HID_PROXY(idx, name) \
extern "C" __attribute__((naked)) void proxy_##name() { \
    __asm__ __volatile__("jmp *%0" : : "m"(g_hidProcs[idx])); \
}

MAKE_HID_PROXY(0,  HidD_FlushQueue)
MAKE_HID_PROXY(1,  HidD_FreePreparsedData)
MAKE_HID_PROXY(2,  HidD_GetAttributes)
MAKE_HID_PROXY(3,  HidD_GetConfiguration)
MAKE_HID_PROXY(4,  HidD_GetFeature)
MAKE_HID_PROXY(5,  HidD_GetHidGuid)
MAKE_HID_PROXY(6,  HidD_GetIndexedString)
MAKE_HID_PROXY(7,  HidD_GetInputReport)
MAKE_HID_PROXY(8,  HidD_GetManufacturerString)
MAKE_HID_PROXY(9,  HidD_GetMsGenreDescriptor)
MAKE_HID_PROXY(10, HidD_GetNumInputBuffers)
MAKE_HID_PROXY(11, HidD_GetPhysicalDescriptor)
MAKE_HID_PROXY(12, HidD_GetPreparsedData)
MAKE_HID_PROXY(13, HidD_GetProductString)
MAKE_HID_PROXY(14, HidD_GetSerialNumberString)
MAKE_HID_PROXY(15, HidD_Hello)
MAKE_HID_PROXY(16, HidD_SetConfiguration)
MAKE_HID_PROXY(17, HidD_SetFeature)
MAKE_HID_PROXY(18, HidD_SetNumInputBuffers)
MAKE_HID_PROXY(19, HidD_SetOutputReport)
MAKE_HID_PROXY(20, HidP_GetButtonArray)
MAKE_HID_PROXY(21, HidP_GetButtonCaps)
MAKE_HID_PROXY(22, HidP_GetCaps)
MAKE_HID_PROXY(23, HidP_GetData)
MAKE_HID_PROXY(24, HidP_GetExtendedAttributes)
MAKE_HID_PROXY(25, HidP_GetLinkCollectionNodes)
MAKE_HID_PROXY(26, HidP_GetScaledUsageValue)
MAKE_HID_PROXY(27, HidP_GetSpecificButtonCaps)
MAKE_HID_PROXY(28, HidP_GetSpecificValueCaps)
MAKE_HID_PROXY(29, HidP_GetUsageValue)
MAKE_HID_PROXY(30, HidP_GetUsageValueArray)
MAKE_HID_PROXY(31, HidP_GetUsages)
MAKE_HID_PROXY(32, HidP_GetUsagesEx)
MAKE_HID_PROXY(33, HidP_GetValueCaps)
MAKE_HID_PROXY(34, HidP_GetVersionInternal)
MAKE_HID_PROXY(35, HidP_InitializeReportForID)
MAKE_HID_PROXY(36, HidP_MaxDataListLength)
MAKE_HID_PROXY(37, HidP_MaxUsageListLength)
MAKE_HID_PROXY(38, HidP_SetButtonArray)
MAKE_HID_PROXY(39, HidP_SetData)
MAKE_HID_PROXY(40, HidP_SetScaledUsageValue)
MAKE_HID_PROXY(41, HidP_SetUsageValue)
MAKE_HID_PROXY(42, HidP_SetUsageValueArray)
MAKE_HID_PROXY(43, HidP_SetUsages)
MAKE_HID_PROXY(44, HidP_TranslateUsagesToI8042ScanCodes)
MAKE_HID_PROXY(45, HidP_UnsetUsages)
MAKE_HID_PROXY(46, HidP_UsageListDifference)

static bool IsTargetGameExe(const char* exePath) {
    const char* slash = strrchr(exePath, '\\');
    const char* base = slash ? (slash + 1) : exePath;
    char lower[MAX_PATH] = {0};
    for (size_t i = 0; base[i] && i + 1 < MAX_PATH; ++i) {
        lower[i] = (char)tolower((unsigned char)base[i]);
    }
    return strcmp(lower, "norestforthewicked.exe") == 0;
}

static void LaunchUpdaterWatchdog(const char* dir) {
    char insightPath[MAX_PATH] = {0};
    int n1 = snprintf(insightPath, sizeof(insightPath), "%sWickedInsightMod.dll", dir);
    if (n1 <= 0 || n1 >= (int)sizeof(insightPath)) return;
    if (GetFileAttributesA(insightPath) == INVALID_FILE_ATTRIBUTES) return;

    char updaterPath[MAX_PATH] = {0};
    int n2 = snprintf(updaterPath, sizeof(updaterPath), "%sWickedUpdater.exe", dir);
    if (n2 <= 0 || n2 >= (int)sizeof(updaterPath)) return;
    if (GetFileAttributesA(updaterPath) == INVALID_FILE_ATTRIBUTES) return;

    char cmdLine[MAX_PATH * 2] = {0};
    snprintf(cmdLine, sizeof(cmdLine), "\"%s\" --watchdog --pid %lu", updaterPath, (unsigned long)GetCurrentProcessId());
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
    char exePath[MAX_PATH] = {0};
    GetModuleFileNameA(nullptr, exePath, MAX_PATH);
    // Only inject mods into NoRestForTheWicked.exe (never into Overlay / Updater / CrashHandler)
    if (!IsTargetGameExe(exePath)) return 0;

    char dir[MAX_PATH] = {0};
    snprintf(dir, sizeof(dir), "%s", exePath);
    char* slash = strrchr(dir, '\\');
    if (slash) *(slash + 1) = '\0';

    // Spawn crash-proof standalone updater watchdog BEFORE loading any game-hooking DLL
    LaunchUpdaterWatchdog(dir);

    // Optional chain-load if user manually renamed another hid.dll mod to hid_chain.dll
    const char* mods[] = {
        "hid_chain.dll",
        "WickedInfiniteLives.dll",
        "WickedDifficultyLock.dll",
        "WickedInsightMod.dll"
    };
    for (int i = 0; i < 4; ++i) {
        char path[MAX_PATH] = {0};
        int n = snprintf(path, sizeof(path), "%s%s", dir, mods[i]);
        if (n > 0 && n < (int)sizeof(path) && GetFileAttributesA(path) != INVALID_FILE_ATTRIBUTES) {
            LoadLibraryA(path);
        }
    }
    return 0;
}

BOOL WINAPI DllMain(HINSTANCE h, DWORD reason, LPVOID) {
    if (reason == DLL_PROCESS_ATTACH) {
        DisableThreadLibraryCalls(h);
        EnsureRealHidLoaded();
        CreateThread(nullptr, 0, LoadModThread, nullptr, 0, nullptr);
    }
    return TRUE;
}
