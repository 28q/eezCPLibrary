// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RepeatedPrefixThresholdIndex.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/RepeatedPrefixThresholdIndex.hpp.html
#pragma once
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct PeriodicThresholdHit {
  std::int64_t cycles;
  int offset;
};
class RepeatedPrefixThresholdIndex {
  using I = std::int64_t;
  std::array<std::vector<std::pair<I, int>>, 2> records_;
  I drift_ = 0;
  std::optional<PeriodicThresholdHit> find(int side, I goal) const {
    if (goal <= 0) {
      throw std::invalid_argument("positive threshold required");
    }
    const auto &v = records_[side];
    if (v.empty()) {
      return std::nullopt;
    }
    I peak = v.back().first, d = side ? -drift_ : drift_, cycles = 0;
    if (goal > peak) {
      if (d <= 0) {
        return std::nullopt;
      }
      cycles = 1 + (goal - peak - 1) / d;
      goal -= cycles * d;
    }
    auto it = std::lower_bound(v.begin(), v.end(), std::pair<I, int>{goal, -1});
    return PeriodicThresholdHit{cycles, it->second};
  }

public:
  explicit RepeatedPrefixThresholdIndex(const std::vector<int> &a) {
    if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
      throw std::length_error("sequence too long");
    }
    std::array<I, 2> max{};
    for (int i = 0; i < (int)a.size(); ++i) {
      drift_ += a[i];
      for (int side = 0; side < 2; ++side) {
        I v = side ? -drift_ : drift_;
        if (v > max[side]) {
          max[side] = v;
          records_[side].emplace_back(v, i);
        }
      }
    }
  }
  std::optional<PeriodicThresholdHit> gain(I goal) const { return find(0, goal); }
  std::optional<PeriodicThresholdHit> loss(I goal) const { return find(1, goal); }
};
} // namespace eez::daily
