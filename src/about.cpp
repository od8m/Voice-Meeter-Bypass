#include "about.h"
#include <windows.h>


static const wchar_t* kMainClass  = L"VBCABLE0Voicemeeter0MainWindow0";
static const wchar_t* kAboutClass = L"#32770";
static const wchar_t* kAboutTitle = L"About / Registration info...";


static const int kClickX[] = { 30, 110, 205 };
static const int kClickY = 19;

static HWND wait_for(const wchar_t* cls, const wchar_t* title, int ms)
{
    for (int waited = 0; waited < ms; waited += 100) {
        if (HWND wnd = FindWindowW(cls, title))
            return wnd;
        Sleep(100);
    }
    return nullptr;
}

static void click(HWND wnd, int x, int y)
{
    RECT rect{};
    GetWindowRect(wnd, &rect);

    POINT cursor{};
    GetCursorPos(&cursor);

    SetForegroundWindow(wnd);
    SetCursorPos(rect.left + x, rect.top + y);
    mouse_event(MOUSEEVENTF_LEFTDOWN, 0, 0, 0, 0);
    mouse_event(MOUSEEVENTF_LEFTUP, 0, 0, 0, 0);
    SetCursorPos(cursor.x, cursor.y);      
}

bool show_about_box()
{
    HWND main = wait_for(kMainClass, nullptr, 30000);
    if (!main)
        return false;

    ShowWindow(main, SW_RESTORE);
    SetForegroundWindow(main);
    Sleep(500);

    HWND about = nullptr;
    for (int x : kClickX) {
        click(main, x, kClickY);
        about = wait_for(kAboutClass, kAboutTitle, 1500);
        if (about)
            break;
    }
    if (!about)
        return false;

    SetForegroundWindow(about);            

    while (IsWindow(about))
        Sleep(150);

    SetForegroundWindow(main);            
    return true;
}
