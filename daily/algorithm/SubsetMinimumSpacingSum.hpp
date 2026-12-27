// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SubsetMinimumSpacingSum.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/SubsetMinimumSpacingSum.hpp.html
#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline int subset_minimum_spacing_sum(std::vector<int> a, int k) {
  using I = std::int64_t;
  constexpr I mod = 1000000007;
  if (a.size() > std::size_t(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  int n = int(a.size());
  if (k < 2 || k > n) {
    throw std::invalid_argument("choose between 2 and n");
  }
  std::sort(a.begin(), a.end());
  std::vector<I> gaps;
  for (int i = 0; i < n; ++i) {
    for (int j = 0; j < i; ++j) {
      if (a[j] < a[i]) {
        gaps.push_back(I(a[i]) - a[j]);
      }
    }
  }
  std::sort(gaps.begin(), gaps.end());
  gaps.erase(std::unique(gaps.begin(), gaps.end()), gaps.end());
  I prev = 0, ans = 0;
  for (I g : gaps) {
    std::vector<int> len(n);
    for (int i = 0, j = 0; i < n; ++i) {
      while (j < i && I(a[i]) - a[j] >= g) {
        ++j;
      }
      len[i] = j;
    }
    std::vector<I> ways(n, 1), s(n + 1);
    for (int z = 2; z <= k; ++z) {
      for (int i = 0; i < n; ++i) {
        s[i + 1] = (s[i] + ways[i]) % mod;
      }
      for (int i = 0; i < n; ++i) {
        ways[i] = s[len[i]];
      }
    }
    I cnt = 0;
    for (I w : ways) {
      cnt = (cnt + w) % mod;
    }
    ans = (ans + (g - prev) % mod * cnt) % mod;
    prev = g;
  }
  return int(ans);
}
} // namespace eez::daily
