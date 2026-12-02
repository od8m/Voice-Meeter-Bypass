#pragma once
#include <string>
#include <vector>

struct PatchSite { unsigned int rva; const unsigned char* bytes; unsigned int len; };

std::vector<std::wstring> find_installs();
void kill_voicemeeter();
bool backup_original(const std::wstring& exe);
bool restore_original(const std::wstring& exe);
bool launch_patched(const std::wstring& exe);
bool launch_normal(const std::wstring& exe);