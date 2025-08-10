#include "OverlayWindow.h"
#ifdef _WIN32
static LRESULT CALLBACK WndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam){
    if(msg==WM_DESTROY) PostQuitMessage(0);
    return DefWindowProc(hWnd,msg,wParam,lParam);
}

OverlayWindow::OverlayWindow(HWND target){
    WNDCLASS wc{}; wc.lpfnWndProc=WndProc; wc.hInstance=GetModuleHandle(nullptr); wc.lpszClassName=L"StutterWatchOverlay";
    RegisterClass(&wc);
    RECT rc; GetClientRect(target,&rc);
    hwnd_=CreateWindowExW(WS_EX_TOPMOST|WS_EX_LAYERED|WS_EX_TRANSPARENT,L"StutterWatchOverlay",L"StutterWatch",WS_POPUP,rc.left,rc.top,rc.right-rc.left,rc.bottom-rc.top,nullptr,nullptr,wc.hInstance,nullptr);
    SetLayeredWindowAttributes(hwnd_,0,255,LWA_ALPHA);
    ShowWindow(hwnd_,SW_SHOW);
}
OverlayWindow::~OverlayWindow(){ if(hwnd_) DestroyWindow(hwnd_); }
void OverlayWindow::update(){ MSG msg; while(PeekMessage(&msg,nullptr,0,0,PM_REMOVE)){ if(msg.message==WM_QUIT) shouldClose_=true; TranslateMessage(&msg); DispatchMessage(&msg);} }
#endif
