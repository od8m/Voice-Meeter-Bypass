#pragma once
#include <windows.h>
#include <string>

std::wstring file_version(const std::wstring& path);
unsigned long long image_base(HANDLE proc);
PROCESS_INFORMATION spawn(const std::wstring& exe, DWORD flags);