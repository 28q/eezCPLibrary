#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/StableSortTailQueue.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/StableSortTailQueue.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <deque>
#include <functional>
#include <limits>
#include <optional>
#include <queue>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct StableQueueItem {
  int value, added;
};
class StableSortTailQueue {
  using P = std::pair<int, int>;
  std::priority_queue<P, std::vector<P>, std::greater<P>> sorted_;
  std::deque<P> fresh_;
  int serial_ = 0;

public:
  void push(int x) {
    if (serial_ >= std::numeric_limits<int>::max() / 2) {
      throw std::length_error("too many insertions");
    }
    fresh_.emplace_back(x, serial_++);
  }
  void sort_all() {
    for (auto p : fresh_) {
      sorted_.push(p);
    }
    fresh_.clear();
  }
  std::optional<StableQueueItem> pop() {
    P p;
    if (!sorted_.empty()) {
      p = sorted_.top();
      sorted_.pop();
    } else if (!fresh_.empty()) {
      p = fresh_.front();
      fresh_.pop_front();
    } else {
      return std::nullopt;
    }
    return StableQueueItem{p.first, p.second};
  }
};
} // namespace eez::daily
