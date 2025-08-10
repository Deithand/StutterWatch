#pragma once
#include "../common/RingBuffer.h"
#include <mutex>

class FrameStats {
public:
    explicit FrameStats(size_t capacity = 6000);
    void addSample(double tpf_ms);

    double fpsAvg() const;
    double median() const;
    double percentile(double p) const; // p in [0,100]
    double p95() const { return percentile(95.0); }
    double p99() const { return percentile(99.0); }
    double low1() const;     // 1% low FPS
    double low0_1() const;   // 0.1% low FPS
    bool isSpike(double tpf_ms, double threshold_ms) const;

    RingBuffer<double> const& buffer() const { return buffer_; }
private:
    RingBuffer<double> buffer_;
    mutable std::mutex mtx_;
};
