// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MinimumLengthSegmentsMaxSum.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/MinimumLengthSegmentsMaxSum.hpp.html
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
struct LengthFloorSelection {
  std::int64_t sum;
  std::vector<std::pair<int, int>> ranges;
};
inline std::optional<LengthFloorSelection>
minimum_length_segments_max_sum(const std::vector<int> &a, int k, int width) {
  using I = std::int64_t;
  if (k < 0 || width < 1) {
    throw std::invalid_argument("bad segment count or width");
  }
  if (a.size() > std::size_t(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  int n = int(a.size());
  if (k > n / width) {
    return std::nullopt;
  }
  if (!k) {
    return LengthFloorSelection{0, {}};
  }
  std::vector<I> pref(n + 1), dp(n + 1);
  for (int i = 0; i < n; ++i) {
    pref[i + 1] = pref[i] + a[i];
  }
  constexpr I neg = std::numeric_limits<I>::min();
  std::vector<std::vector<int>> begin(k, std::vector<int>(n + 1, -1));
  for (int z = 0; z < k; ++z) {
    std::vector<I> next(n + 1, neg);
    I best = neg;
    int pos = -1;
    for (int r = 1; r <= n; ++r) {
      next[r] = next[r - 1];
      if (r >= width && dp[r - width] != neg) {
        I v = dp[r - width] - pref[r - width];
        if (v > best) {
          best = v;
          pos = r - width;
        }
      }
      if (pos >= 0 && best + pref[r] > next[r]) {
        next[r] = best + pref[r];
        begin[z][r] = pos;
      }
    }
    dp.swap(next);
  }
  LengthFloorSelection out{dp[n], {}};
  for (int z = k - 1, r = n; z >= 0;) {
    int l = begin[z][r];
    if (l < 0) {
      --r;
    } else {
      out.ranges.emplace_back(l, r);
      r = l;
      --z;
    }
  }
  std::reverse(out.ranges.begin(), out.ranges.end());
  return out;
}
} // namespace eez::daily
