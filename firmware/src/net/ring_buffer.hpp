#pragma once

#include <cstddef>
#include <cstdint>

namespace sem {

template <typename T, std::size_t Capacity>
class RingBuffer {
public:
    bool push(const T& item) {
        bool overwrote = (count_ == Capacity);
        buf_[head_] = item;
        head_ = (head_ + 1) % Capacity;
        if (overwrote) {
            tail_ = (tail_ + 1) % Capacity;
        } else {
            ++count_;
        }
        return !overwrote;
    }

    bool pop(T& out) {
        if (count_ == 0) {
            return false;
        }
        out = buf_[tail_];
        tail_ = (tail_ + 1) % Capacity;
        --count_;
        return true;
    }

    std::size_t size() const { return count_; }
    constexpr std::size_t capacity() const { return Capacity; }
    bool empty() const { return count_ == 0; }
    bool full() const { return count_ == Capacity; }
    void clear() { head_ = 0; tail_ = 0; count_ = 0; }

private:
    T buf_[Capacity]{};
    std::size_t head_ = 0;
    std::size_t tail_ = 0;
    std::size_t count_ = 0;
};

}  // namespace sem
