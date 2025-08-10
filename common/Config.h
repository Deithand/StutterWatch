#pragma once
#include <string>

struct Config {
    double threshold_ms = 25.0;
    bool overlay = false;
    static Config Load(const std::string& path);
};
