// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RangeAddMonotoneSplitPeak.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/RangeAddMonotoneSplitPeak.hpp.html
#pragma once
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
class RangeAddMonotoneSplitPeak {
  using I = std::int64_t;
  I initial_ = 0, rise_ = 0;
  std::vector<I> d_;
  static I plus(I x, I y) {
    if ((y > 0 && x > std::numeric_limits<I>::max() - y) ||
        (y < 0 && x < std::numeric_limits<I>::min() - y)) {
      throw std::overflow_error("monotone split accumulator");
    }
    return x + y;
  }

public:
  explicit RangeAddMonotoneSplitPeak(const std::vector<int> &a) {
    if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
      throw std::length_error("sequence too long");
    }
    if (a.empty()) {
      throw std::invalid_argument("empty array");
    }
    d_.resize(a.size());
    initial_ = a[0];
    for (int i = 1; i < (int)a.size(); ++i) {
      d_[i] = static_cast<I>(a[i]) - a[i - 1];
      rise_ += std::max<I>(0, d_[i]);
    }
  }
  void add(int l, int r, int delta) {
    if (l < 0 || r < l || r > (int)d_.size()) {
      throw std::out_of_range("invalid range");
    }
    if (l == r) {
      return;
    }
    I a0 = l ? initial_ : plus(initial_, delta), rise = rise_;
    std::array<std::pair<int, I>, 2> uv{};
    int cnt = 0;
    if (l) {
      uv[cnt++] = {l, plus(d_[l], delta)};
    }
    if (r < (int)d_.size()) {
      uv[cnt++] = {r, plus(d_[r], -static_cast<I>(delta))};
    }
    for (int i = 0; i < cnt; ++i) {
      rise -= std::max<I>(0, d_[uv[i].first]);
    }
    for (int i = 0; i < cnt; ++i) {
      rise = plus(rise, std::max<I>(0, uv[i].second));
    }
    (void)plus(a0, rise);
    for (int i = 0; i < cnt; ++i) {
      d_[uv[i].first] = uv[i].second;
    }
    initial_ = a0;
    rise_ = rise;
  }
  I minimum_peak() const {
    I sum = plus(initial_, rise_);
    return sum / 2 + (sum % 2 > 0);
  }
};
} // namespace eez::daily
