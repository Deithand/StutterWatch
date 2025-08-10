#include "WinUtils.h"
#ifdef _WIN32
#include <Psapi.h>
#include <vector>

struct HandleData { DWORD pid; HWND best; };

BOOL CALLBACK EnumWindowsProc(HWND hwnd, LPARAM lParam) {
    HandleData& data = *(HandleData*)lParam;
    DWORD pid = 0;
    GetWindowThreadProcessId(hwnd, &pid);
    if(pid != data.pid) return TRUE;
    if(!GetWindow(hwnd, GW_OWNER) && IsWindowVisible(hwnd)) {
        data.best = hwnd;
        return FALSE;
    }
    return TRUE;
}

DWORD FindProcessIdByWindowTitle(const std::string& title) {
    HWND hwnd = FindWindowA(nullptr, title.c_str());
    if(!hwnd) return 0;
    DWORD pid = 0;
    GetWindowThreadProcessId(hwnd, &pid);
    return pid;
}

HWND FindMainWindow(DWORD pid){
    HandleData data{pid, nullptr};
    EnumWindows(EnumWindowsProc, (LPARAM)&data);
    return data.best;
}
#endif
