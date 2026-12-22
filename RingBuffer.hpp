#pragma once
#include <array>
#include <cstddef>

template <typename T, std::size_t Capacity>

class RingBuffer{
  private:
    std::array<T, Capacity> data_{};
    std::size_t head_ = 0;
    std::size_t tail_ = 0;
    std::size_t count_ = 0;
  
  public:
    std::size_t size() const { 
      return count_; 
      }
    void push(const T& value) {
      data_[head_] = value;
      head_ = (head_+1)%Capacity;
      if (count_ == Capacity) {
        tail_ = (tail_+1) % Capacity;
      }
      else {
        ++count_;
      }
    }
    bool pop(T& out) {
      if (count_ == 0) {
        return false;
      }
      else {
        out = data_[tail_];
        tail_ = (tail_+1) % Capacity;
        --count_;
        return true;
      }
    }

};