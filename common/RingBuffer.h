#pragma once
#include <vector>
#include <cstddef>

// Simple ring buffer storing up to Capacity samples
// Not thread safe by itself.
template <typename T>
class RingBuffer {
public:
    explicit RingBuffer(size_t capacity) : buf_(capacity) {}

    void push(const T& v) {
        if(buf_.empty()) return;
        buf_[pos_] = v;
        pos_ = (pos_ + 1) % buf_.size();
        if(size_ < buf_.size()) ++size_;
    }

    std::vector<T> data() const {
        std::vector<T> out;
        out.reserve(size_);
        for(size_t i=0;i<size_;++i){
            size_t idx = (pos_ + buf_.size() - size_ + i) % buf_.size();
            out.push_back(buf_[idx]);
        }
        return out;
    }

    size_t size() const { return size_; }
    bool empty() const { return size_==0; }
    void clear(){ pos_=0; size_=0; }

private:
    std::vector<T> buf_;
    size_t pos_ = 0;
    size_t size_ = 0;
};
