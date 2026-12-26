#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ImmutableRangeCopyView.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ImmutableRangeCopyView.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct RangeCopyValue {
  int value;
  std::optional<int> source;
};
class ImmutableRangeCopyView {
  std::vector<int> from_, initial_;
  std::size_t size_ = 1;
  std::vector<std::pair<std::uint64_t, int>> stamp_;
  std::uint64_t time_ = 0;

public:
  ImmutableRangeCopyView(const std::vector<int> &a, const std::vector<int> &b)
      : from_(a), initial_(b) {
    if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
      throw std::length_error("sequence too long");
    }
    if (b.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
      throw std::length_error("target too long");
    }
    while (size_ < b.size()) {
      size_ *= 2;
    }
    stamp_.resize(2 * size_);
  }
  void copy(int src, int dst, int len) {
    if (src < 0 || dst < 0 || len < 0 ||
        std::int64_t(src) + len > static_cast<std::int64_t>(from_.size()) ||
        std::int64_t(dst) + len > static_cast<std::int64_t>(initial_.size())) {
      throw std::out_of_range("invalid copy");
    }
    if (!len) {
      return;
    }
    if (time_ == std::numeric_limits<std::uint64_t>::max()) {
      throw std::overflow_error("exhausted timestamps");
    }
    auto mark = std::pair(++time_, src - dst);
    for (std::size_t l = size_ + dst, r = l + len; l < r; l /= 2, r /= 2) {
      if (l & 1) {
        stamp_[l++] = mark;
      }
      if (r & 1) {
        stamp_[--r] = mark;
      }
    }
  }
  RangeCopyValue at(int i) const {
    if (i < 0 || static_cast<std::size_t>(i) >= initial_.size()) {
      throw std::out_of_range("invalid point");
    }
    std::pair<std::uint64_t, int> best{};
    for (auto p = size_ + i; p; p /= 2) {
      best = std::max(best, stamp_[p]);
    }
    if (!best.first) {
      return {initial_[i], std::nullopt};
    }
    int j = i + best.second;
    return {from_[j], j};
  }
};
} // namespace eez::daily
