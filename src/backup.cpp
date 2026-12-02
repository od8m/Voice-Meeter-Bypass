#include "voicemeeter.h"
#include <windows.h>
#include <shlwapi.h>
#pragma comment(lib, "shlwapi.lib")

static bool exists(const std::wstring& p) { return PathFileExistsW(p.c_str()) != 0; }

static std::wstring backup_path(const std::wstring& exe)
{
    wchar_t appdata[MAX_PATH]{};
    GetEnvironmentVariableW(L"LOCALAPPDATA", appdata, MAX_PATH);

    std::wstring dir = std::wstring(appdata) + L"\\VoiceMeeterActivator";
    CreateDirectoryW(dir.c_str(), nullptr);
    return dir + L"\\" + exe.substr(exe.find_last_of(L'\\') + 1) + L".orig";
}

bool backup_original(const std::wstring& exe)
{
    std::wstring copy = backup_path(exe);
    if (exists(copy))
        return true;
    return CopyFileW(exe.c_str(), copy.c_str(), TRUE) != 0;
}

bool restore_original(const std::wstring& exe)
{
    std::wstring copy = backup_path(exe);
    if (!exists(copy))
        return false;
    return CopyFileW(copy.c_str(), exe.c_str(), FALSE) != 0;
}