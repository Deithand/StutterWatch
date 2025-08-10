#pragma once
#include <string>

#ifdef _WIN32
#include <Windows.h>
DWORD FindProcessIdByWindowTitle(const std::string& title);
HWND FindMainWindow(DWORD pid);
#else
using DWORD = unsigned long;
inline DWORD FindProcessIdByWindowTitle(const std::string&) { return 0; }
inline void* FindMainWindow(DWORD) { return nullptr; }
#endif
