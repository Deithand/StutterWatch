#include "cli.h"
#include "../core/PresentMonSource.h"
#include "../core/FrameStats.h"
#include "../core/SessionRecorder.h"
#include "../common/WinUtils.h"
#ifdef _WIN32
#include "../overlay/OverlayWindow.h"
#include "../overlay/HudRenderer.h"
#include <imgui.h>
#include <backends/imgui_impl_win32.h>
#include <backends/imgui_impl_dx11.h>
#include <d3d11.h>
#pragma comment(lib, "d3d11.lib")
#endif
#include <csignal>
#include <atomic>
#include <thread>
#include <chrono>
#include <iostream>

static std::atomic<bool> g_running{true};
void signalHandler(int){ g_running=false; }

int main(int argc, char** argv){
    auto opt = parseArgs(argc, argv);
    std::signal(SIGINT, signalHandler);
    if(opt.pid==0 && !opt.target.empty()){
        try{ opt.pid = std::stoi(opt.target); }
        catch(...){
#ifdef _WIN32
            opt.pid = FindProcessIdByWindowTitle(opt.target);
#endif
        }
    }
    FrameStats stats;
    SessionRecorder recorder(opt.recordPath);
    PresentMonSource source(opt.pid);
    source.start([&](double tpf){
        stats.addSample(tpf);
        bool spike = stats.isSpike(tpf, opt.threshold);
        recorder.record(tpf, spike);
    });

#ifdef _WIN32
    HWND targetWnd = FindMainWindow(opt.pid);
    OverlayWindow overlay(targetWnd);
    HudRenderer hud;

    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO(); (void)io;
    ImGui::StyleColorsDark();

    ID3D11Device* device = nullptr; ID3D11DeviceContext* context = nullptr; IDXGISwapChain* swap = nullptr; ID3D11RenderTargetView* rtv = nullptr;
    DXGI_SWAP_CHAIN_DESC sd{}; sd.BufferCount=2; sd.BufferDesc.Format=DXGI_FORMAT_R8G8B8A8_UNORM; sd.BufferUsage=DXGI_USAGE_RENDER_TARGET_OUTPUT; sd.OutputWindow=overlay.hwnd(); sd.SampleDesc.Count=1; sd.Windowed=TRUE; sd.SwapEffect=DXGI_SWAP_EFFECT_DISCARD;
    D3D_FEATURE_LEVEL fl;
    D3D11CreateDeviceAndSwapChain(nullptr,D3D_DRIVER_TYPE_HARDWARE,nullptr,0,nullptr,0,D3D11_SDK_VERSION,&sd,&swap,&device,&fl,&context);
    {
        ID3D11Texture2D* back; swap->GetBuffer(0,IID_PPV_ARGS(&back));
        device->CreateRenderTargetView(back,nullptr,&rtv); back->Release();
    }
    ImGui_ImplWin32_Init(overlay.hwnd());
    ImGui_ImplDX11_Init(device,context);

    while(g_running && !overlay.shouldClose()){
        overlay.update();
        ImGui_ImplDX11_NewFrame();
        ImGui_ImplWin32_NewFrame();
        ImGui::NewFrame();
        hud.render(stats);
        ImGui::Render();
        const float clear[4]={0,0,0,0};
        context->OMSetRenderTargets(1,&rtv,nullptr);
        context->ClearRenderTargetView(rtv,clear);
        ImGui_ImplDX11_RenderDrawData(ImGui::GetDrawData());
        swap->Present(1,0);
        std::this_thread::sleep_for(std::chrono::milliseconds(16));
    }
    ImGui_ImplDX11_Shutdown();
    ImGui_ImplWin32_Shutdown();
    ImGui::DestroyContext();
    if(rtv) rtv->Release();
    if(swap) swap->Release();
    if(context) context->Release();
    if(device) device->Release();
#else
    while(g_running){
        std::this_thread::sleep_for(std::chrono::seconds(1));
        if(stats.buffer().size()>600) g_running=false; // auto-stop after some samples
    }
#endif

    source.stop();
    recorder.finish(stats);
    return 0;
}
