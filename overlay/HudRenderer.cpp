#include "HudRenderer.h"
#include "../core/FrameStats.h"
#ifdef _WIN32
#include <imgui.h>
#endif

void HudRenderer::render(const FrameStats& stats){
#ifdef _WIN32
    ImGui::Begin("StutterWatch", nullptr, ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_AlwaysAutoResize);
    ImGui::Text("FPS: %.1f", stats.fpsAvg());
    ImGui::Text("1%% Low: %.1f", stats.low1());
    ImGui::Text("0.1%% Low: %.1f", stats.low0_1());
    ImGui::Text("99p TPF: %.2f ms", stats.p99());
    ImGui::End();
#else
    (void)stats;
#endif
}
