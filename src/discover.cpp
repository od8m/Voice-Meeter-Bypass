#include "voicemeeter.h"
#include <windows.h>
#include <shlwapi.h>
#pragma comment(lib, "shlwapi.lib")

static bool exists(const std::wstring& p) { return PathFileExistsW(p.c_str()) != 0; }

std::vector<std::wstring> find_installs()
{
    std::vector<std::wstring> out;
    DWORD drives = GetLogicalDrives();
    const wchar_t* rel[] = {
        L"Program Files (x86)\\VB\\Voicemeeter\\voicemeeter8x64.exe",
        L"Program Files\\VB\\Voicemeeter\\voicemeeter8x64.exe",
        L"Program Files (x86)\\VB\\Voicemeeter\\voicemeeter8.exe",
        L"Program Files\\VB\\Voicemeeter\\voicemeeter8.exe",
    };

    for (int i = 0; i < 26; ++i) {
        wchar_t root[4] = { (wchar_t)(L'A' + i), L':', L'\\', 0 };
        if (!(drives & (1u << i)) || GetDriveTypeW(root) != DRIVE_FIXED)
            continue;
        for (auto r : rel) {
            std::wstring p = std::wstring(root) + r;
            if (exists(p))
                out.push_back(p);
        }
    }
    return out;
}