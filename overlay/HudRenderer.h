#pragma once
#include <string>
class FrameStats;

class HudRenderer {
public:
    void render(const FrameStats& stats);
};
