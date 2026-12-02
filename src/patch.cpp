#include "voicemeeter.h"
#include "process.h"
#include <windows.h>
#include <cstdio>

static const wchar_t* kVersion = L"3.1.3.0";
static constexpr int kSites = 4;

static const unsigned char nop2[] = { 0x90, 0x90 };
static const unsigned char nop6[] = { 0x90, 0x90, 0x90, 0x90, 0x90, 0x90 };
static const unsigned char mov1[] = { 0xB8, 0x01, 0x00, 0x00, 0x00 };   // mov eax, 1


// voicemeeter8x64.exe v3.1.3.0 — email empty, serial empty, key invalid, tick mismatch
static const PatchSite s64[] = {
    { 0x229CC, nop2, 2 }, { 0x229D1, nop2, 2 }, { 0x229E0, mov1, 5 }, { 0x229EC, nop2, 2 },
};
// voicemeeter8.exe v3.1.3.0 — same four checks, 32-bit build
static const PatchSite s32[] = {
    { 0x2713E, nop6, 6 }, { 0x27147, nop6, 6 }, { 0x27165, nop2, 2 }, { 0x27173, nop2, 2 },
};

bool launch_patched(const std::wstring& exe)
{
    if (file_version(exe) != kVersion) {
        wprintf(L"Wrong version, not patching.\n");
        return false;
    }

    PROCESS_INFORMATION pi = spawn(exe, CREATE_SUSPENDED);
    if (!pi.hProcess)
        return false;

    HANDLE proc = OpenProcess(PROCESS_ALL_ACCESS, FALSE, pi.dwProcessId);
    unsigned long long base = proc ? image_base(proc) : 0;
    if (!base) {
        TerminateProcess(pi.hProcess, 0);
        return false;
    }

    const PatchSite* sites = exe.find(L"8x64") != std::wstring::npos ? s64 : s32;
    for (int i = 0; i < kSites; ++i) {
        WriteProcessMemory(proc, (LPVOID)(base + sites[i].rva),
            (LPVOID)sites[i].bytes, sites[i].len, nullptr);
        wprintf(L"patched 0x%X\n", sites[i].rva);
    }

    CloseHandle(proc);
    ResumeThread(pi.hThread);
    CloseHandle(pi.hThread);
    CloseHandle(pi.hProcess);
    return true;
}

bool launch_normal(const std::wstring& exe)
{
    PROCESS_INFORMATION pi = spawn(exe, 0);
    if (!pi.hProcess)
        return false;
    CloseHandle(pi.hThread);
    CloseHandle(pi.hProcess);
    return true;
}