#include "SessionRecorder.h"
#include "FrameStats.h"
#include <iomanip>

SessionRecorder::SessionRecorder(const std::string& csvPath)
    : start_(std::chrono::steady_clock::now()), csvPath_(csvPath) {
    if(!csvPath.empty()){
        csv_.open(csvPath);
        csv_ << "timestamp_ms,tpf_ms,is_spike\n";
    }
}

void SessionRecorder::record(double tpf_ms, bool spike){
    auto now = std::chrono::steady_clock::now();
    double ts = std::chrono::duration<double, std::milli>(now-start_).count();
    samples_.push_back(tpf_ms);
    spikes_.push_back(spike?1:0);
    if(csv_) csv_ << std::fixed << std::setprecision(3) << ts << ',' << tpf_ms << ',' << (spike?1:0) << "\n";
}

void SessionRecorder::finish(const FrameStats& stats){
    if(csv_) csv_.close();
    if(csvPath_.empty()) return;
    std::string htmlPath = csvPath_ + ".html";
    std::ofstream html(htmlPath);
    if(!html) return;
    html << "<html><head><meta charset='utf-8'><title>StutterWatch Report</title></head><body>";
    html << "<h1>Session Report</h1>";
    html << "<p>Average FPS: " << stats.fpsAvg() << "</p>";
    html << "<p>1% Low FPS: " << stats.low1() << "</p>";
    html << "<p>0.1% Low FPS: " << stats.low0_1() << "</p>";
    html << "<p>99th Percentile TPF: " << stats.p99() << " ms</p>";
    html << "<canvas id='graph' width='800' height='200'></canvas>";
    html << "<script>const data=";
    html << '[';
    for(size_t i=0;i<samples_.size();++i){
        if(i) html << ',';
        html << samples_[i];
    }
    html << "];const canvas=document.getElementById('graph');const ctx=canvas.getContext('2d');ctx.beginPath();ctx.moveTo(0,200-data[0]);for(let i=1;i<data.length;i++){ctx.lineTo(i*800/data.length,200-data[i]);}ctx.stroke();</script>";
    html << "</body></html>";
}
