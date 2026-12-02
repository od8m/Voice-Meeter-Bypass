#include "process.h"
#include <tlhelp32.h>
#include <vector>
#pragma comment(lib, "version.lib")

void kill_voicemeeter()
{
    wchar_t self[MAX_PATH]{};
    GetModuleFileNameW(nullptr, self, MAX_PATH);
    const wchar_t* selfName = wcsrchr(self, L'\\');
    selfName = selfName ? selfName + 1 : self;

    HANDLE snap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    PROCESSENTRY32W e{};
    e.dwSize = sizeof(e);

    if (Process32FirstW(snap, &e)) do {
        if (_wcsicmp(e.szExeFile, selfName) == 0)
            continue;
        if (_wcsnicmp(e.szExeFile, L"voicemeeter", 11) != 0)
            continue;
        if (HANDLE p = OpenProcess(PROCESS_TERMINATE, FALSE, e.th32ProcessID)) {
            TerminateProcess(p, 0);
            CloseHandle(p);
        }
    } while (Process32NextW(snap, &e));

    CloseHandle(snap);
}

std::wstring file_version(const std::wstring& path)
{
    DWORD dummy = 0;
    DWORD size = GetFileVersionInfoSizeW(path.c_str(), &dummy);
    if (!size)
        return L"";

    std::vector<BYTE> buf(size);
    if (!GetFileVersionInfoW(path.c_str(), 0, size, buf.data()))
        return L"";

    VS_FIXEDFILEINFO* info = nullptr;
    UINT len = 0;
    if (!VerQueryValueW(buf.data(), L"\\", (LPVOID*)&info, &len) || !info)
        return L"";

    wchar_t out[64];
    swprintf_s(out, L"%u.%u.%u.%u",
        HIWORD(info->dwFileVersionMS), LOWORD(info->dwFileVersionMS),
        HIWORD(info->dwFileVersionLS), LOWORD(info->dwFileVersionLS));
    return out;
}

unsigned long long image_base(HANDLE proc)
{
    struct ProcessBasicInfo {
        PVOID reserved1;
        PVOID peb;
        PVOID reserved2[2];
        ULONG_PTR pid;
        PVOID reserved3;
    };

    auto query = (LONG (NTAPI*)(HANDLE, ULONG, PVOID, ULONG, PULONG))
        GetProcAddress(GetModuleHandleW(L"ntdll.dll"), "NtQueryInformationProcess");
    if (!query)
        return 0;

    ProcessBasicInfo info{};
    if (query(proc, 0, &info, sizeof(info), nullptr) != 0)
        return 0;

    unsigned long long base = 0;
    ReadProcessMemory(proc, (LPCVOID)((ULONG_PTR)info.peb + 0x10), &base, sizeof(base), nullptr);
    return base;
}

PROCESS_INFORMATION spawn(const std::wstring& exe, DWORD flags)
{
    std::wstring cmd = L"\"" + exe + L"\"";
    std::wstring dir = exe.substr(0, exe.find_last_of(L'\\'));

    STARTUPINFOW si{};
    si.cb = sizeof(si);
    PROCESS_INFORMATION pi{};
    CreateProcessW(exe.c_str(), &cmd[0], nullptr, nullptr, FALSE, flags,
                   nullptr, dir.c_str(), &si, &pi);
    return pi;
}