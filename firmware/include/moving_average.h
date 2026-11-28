// Fixed-size moving average. Memory is one array, lag is about half the window.
#pragma once

template <int N>
class MovingAverage {
public:
  void add(float x) {
    sum_ += x - buf_[idx_];
    buf_[idx_] = x;
    idx_ = (idx_ + 1) % N;
    if (count_ < N) count_++;
  }
  // Average of the samples seen so far (fewer than N right after start).
  float value() const { return count_ ? sum_ / count_ : 0.0f; }
  bool full() const { return count_ == N; }

private:
  float buf_[N] = {};
  float sum_ = 0.0f;
  int idx_ = 0;
  int count_ = 0;
};
