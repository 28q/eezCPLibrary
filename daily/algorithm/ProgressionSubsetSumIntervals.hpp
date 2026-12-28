// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ProgressionSubsetSumIntervals.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ProgressionSubsetSumIntervals.hpp.html
#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <map>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct ProgressionSumRanges {
  std::int64_t step;
  std::map<std::int64_t, std::vector<std::pair<std::int64_t, std::int64_t>>> quotients;
  std::uint64_t distinct;
};
inline ProgressionSumRanges progression_subset_sum_intervals(int n, int first, int delta) {
  using I = std::int64_t;
  if (n < 0 || n > 1000000) {
    throw std::invalid_argument("length must be 0..1000000");
  }
  if (delta == 0) {
    I s = first < 0 ? -I(first) : I(first);
    if (!s) {
      return {1, {{0, {{0, 0}}}}, 1};
    }
    return {s, {{0, {{first > 0 ? 0 : -I(n), first > 0 ? I(n) : 0}}}}, std::uint64_t(n) + 1};
  }
  I d = delta > 0 ? I(delta) : -I(delta);
  ProgressionSumRanges out{d, {}, 0};
  for (int k = 0; k <= n; ++k) {
    I bias = I(k) * first, rem = bias % d;
    if (rem < 0) {
      rem += d;
    }
    I q = (bias - rem) / d, lo = I(k) * (k - 1) / 2, hi = I(k) * (2 * I(n) - k - 1) / 2;
    if (delta < 0) {
      I z = lo;
      lo = -hi;
      hi = -z;
    }
    out.quotients[rem].emplace_back(q + lo, q + hi);
  }
  for (auto &kv : out.quotients) {
    auto &v = kv.second;
    std::sort(v.begin(), v.end());
    std::size_t s = 0;
    for (auto [l, r] : v) {
      if (s && l <= v[s - 1].second + 1) {
        v[s - 1].second = std::max(r, v[s - 1].second);
      } else {
        v[s++] = {l, r};
      }
    }
    v.resize(s);
    for (auto [l, r] : v) {
      out.distinct += std::uint64_t(r - l + 1);
    }
  }
  return out;
}
} // namespace eez::daily
