#pragma once
#include "ISampleSource.h"
#include <string>
#include <atomic>
#include <thread>
#include <memory>

class PresentMonSource : public ISampleSource {
public:
    PresentMonSource(int pid, std::string presentmonPath="presentmon.exe");
    ~PresentMonSource();
    void start(Callback cb) override;
    void stop() override;
private:
    int pid_;
    std::string path_;
    std::jthread worker_;
    std::atomic<bool> running_{false};
};
