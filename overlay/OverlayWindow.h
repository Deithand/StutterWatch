#pragma once
#ifdef _WIN32
#include <Windows.h>

class OverlayWindow {
public:
    explicit OverlayWindow(HWND target);
    ~OverlayWindow();
    void update();
    bool shouldClose() const { return shouldClose_; }
    HWND hwnd() const { return hwnd_; }
private:
    HWND hwnd_{};
    bool shouldClose_ = false;
};
#else
class OverlayWindow {
public:
    explicit OverlayWindow(void*){}
    void update(){}
    bool shouldClose() const { return true; }
    void* hwnd() const { return nullptr; }
};
#endif
