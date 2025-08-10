#pragma once
#include <functional>

class ISampleSource {
public:
    using Callback = std::function<void(double)>; // tpf in ms
    virtual ~ISampleSource() = default;
    virtual void start(Callback cb) = 0;
    virtual void stop() = 0;
};
