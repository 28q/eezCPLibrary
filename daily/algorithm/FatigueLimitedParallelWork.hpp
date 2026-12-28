// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FatigueLimitedParallelWork.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/FatigueLimitedParallelWork.hpp.html
#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct FatigueWorkPlan {
  std::int64_t time = 0;
  std::vector<int> units;
};
inline FatigueWorkPlan fatigue_limited_parallel_work(const std::vector<int> &a, int h) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  if (h < 0 || (h > 0 && a.empty())) {
    throw std::invalid_argument("invalid workload");
  }
  for (int v : a) {
    if (v <= 0) {
      throw std::invalid_argument("nonpositive work rate");
    }
  }
  using I = std::int64_t;
  auto cap = [](I budget, int max) {
    I lo = 0, hi = max;
    while (lo < hi) {
      I m = (lo + hi + 1) / 2;
      I tri = m * (m + 1) / 2;
      if (tri <= budget) {
        lo = m;
      } else {
        hi = m - 1;
      }
    }
    return int(lo);
  };
  FatigueWorkPlan out;
  out.units.resize(a.size());
  auto ok = [&](I t, bool write) {
    int remain = h;
    for (std::size_t i = 0; i < a.size() && remain; ++i) {
      int v = cap(t / a[i], remain);
      if (write) {
        out.units[i] = v;
      }
      remain -= v;
    }
    return !remain;
  };
  I lo = 0, hi = 1;
  while (!ok(hi, false)) {
    if (hi == std::numeric_limits<I>::max()) {
      throw std::overflow_error("finish time too large");
    }
    hi = hi > std::numeric_limits<I>::max() / 2 ? std::numeric_limits<I>::max() : 2 * hi;
  }
  while (lo < hi) {
    I m = lo + (hi - lo) / 2;
    if (ok(m, false)) {
      hi = m;
    } else {
      lo = m + 1;
    }
  }
  ok(lo, true);
  out.time = lo;
  return out;
}
} // namespace eez::daily
