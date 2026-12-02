#include <windows.h>
#include <shellapi.h>
#include "about.h"
#include "voicemeeter.h"

bool IsElevated() {
    HANDLE t; BOOL e = FALSE;
    if (OpenProcessToken(GetCurrentProcess(), TOKEN_QUERY, &t)) {
        TOKEN_ELEVATION v; DWORD s = sizeof(v);
        GetTokenInformation(t, TokenElevation, &v, sizeof(v), &s);
        e = v.TokenIsElevated; CloseHandle(t);
    }
    return e;
}

int main() {
    if (!IsElevated()) {
        ShowWindow(GetConsoleWindow(), SW_HIDE);   // hide the flash
        wchar_t self[MAX_PATH]{}; GetModuleFileNameW(nullptr, self, MAX_PATH);
        SHELLEXECUTEINFO sei = { sizeof(sei) };
        sei.lpVerb = L"runas"; sei.lpFile = self; sei.nShow = SW_NORMAL;
        ShellExecuteEx(&sei);
        return 0;
    }

    auto found = find_installs();
    if (found.empty()) return 0;

    if (MessageBoxA(NULL, "Patch Voicemeeter?", "Confirm", MB_YESNO | MB_ICONQUESTION) == IDYES) {
        kill_voicemeeter(); Sleep(1500);
        for (auto& exe : found) { backup_original(exe); launch_patched(exe); }
        MessageBoxA(NULL, "Welcome! Enjoy free software :)", "Success", MB_OK | MB_ICONINFORMATION);
        show_about_box();          
    }
    system("pause");
    return 0;
}