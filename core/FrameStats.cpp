#include "FrameStats.h"
#include <algorithm>
#include <numeric>

FrameStats::FrameStats(size_t capacity) : buffer_(capacity) {}

void FrameStats::addSample(double tpf_ms) {
    std::scoped_lock lock(mtx_);
    buffer_.push(tpf_ms);
}

double FrameStats::fpsAvg() const {
    std::scoped_lock lock(mtx_);
    auto data = buffer_.data();
    if(data.empty()) return 0.0;
    double mean = std::accumulate(data.begin(), data.end(), 0.0) / data.size();
    return mean>0 ? 1000.0/mean : 0.0;
}

double FrameStats::median() const {
    std::scoped_lock lock(mtx_);
    auto data = buffer_.data();
    if(data.empty()) return 0.0;
    size_t mid = data.size()/2;
    std::nth_element(data.begin(), data.begin()+mid, data.end());
    return data[mid];
}

double FrameStats::percentile(double p) const {
    std::scoped_lock lock(mtx_);
    auto data = buffer_.data();
    if(data.empty()) return 0.0;
    std::sort(data.begin(), data.end());
    double idx = (p/100.0)*(data.size()-1);
    size_t i = static_cast<size_t>(idx);
    double frac = idx - i;
    double val = data[i];
    if(i+1 < data.size()) val += frac*(data[i+1]-data[i]);
    return val;
}

double FrameStats::low1() const {
    double tpf = percentile(99.0); // 1% low corresponds to 99th percentile TPF
    return tpf>0 ? 1000.0/tpf : 0.0;
}

double FrameStats::low0_1() const {
    double tpf = percentile(99.9);
    return tpf>0 ? 1000.0/tpf : 0.0;
}

bool FrameStats::isSpike(double tpf_ms, double threshold_ms) const {
    return tpf_ms > threshold_ms;
}
