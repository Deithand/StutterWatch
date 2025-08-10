#pragma once
#include <fstream>
#include <vector>
#include <string>
#include <chrono>

class FrameStats;

class SessionRecorder {
public:
    explicit SessionRecorder(const std::string& csvPath);
    void record(double tpf_ms, bool spike);
    void finish(const FrameStats& stats);
private:
    std::ofstream csv_;
    std::vector<double> samples_;
    std::vector<int> spikes_;
    std::chrono::steady_clock::time_point start_;
    std::string csvPath_;
};
