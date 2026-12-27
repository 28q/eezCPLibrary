// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ClosestCappedSumIndex.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ClosestCappedSumIndex.hpp.html
#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
class ClosestCappedSumIndex {
  using I = std::int64_t;
  std::vector<int> v;
  std::vector<I> p;

public:
  struct Choice {
    int cap;
    I sum;
  };
  explicit ClosestCappedSumIndex(std::vector<int> a) : v(std::move(a)) {
    if (v.size() > std::size_t(std::numeric_limits<int>::max() / 2)) {
      throw std::length_error("sequence too long");
    }
    std::sort(v.begin(), v.end());
    if (!v.empty() && v.front() < 0) {
      throw std::invalid_argument("negative element");
    }
    p.resize(v.size() + 1);
    for (std::size_t i = 0; i < v.size(); ++i) {
      p[i + 1] = p[i] + v[i];
    }
  }
  I sum(int cap) const {
    if (cap < 0) {
      throw std::invalid_argument("negative cap");
    }
    auto j = std::lower_bound(v.begin(), v.end(), cap) - v.begin();
    return p[j] + I(cap) * (I(v.size()) - j);
  }
  Choice closest(I target) const {
    if (v.empty() || target <= 0) {
      return {0, 0};
    }
    if (target >= p.back()) {
      return {v.back(), p.back()};
    }
    auto at = [&](std::size_t j) { return p[j] + I(v[j]) * (I(v.size()) - I(j)); };
    std::size_t l = 0, r = v.size() - 1;
    while (l < r) {
      auto m = l + (r - l) / 2;
      if (at(m) >= target) {
        r = m;
      } else {
        l = m + 1;
      }
    }
    I count = I(v.size() - l), floor = (target - p[l]) / count, value = p[l] + floor * count;
    bool up = target - value > count - (target - value);
    return {int(floor + up), value + up * count};
  }
};
} // namespace eez::daily
