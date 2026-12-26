#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ExactOnceRandomSegmentCover.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ExactOnceRandomSegmentCover.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct RandomPaintSegment {
  int l, r, p, q;
};
inline int exact_once_random_segment_cover(int n, const std::vector<RandomPaintSegment> &segments) {
  using I = std::int64_t;
  constexpr int mod = 998244353;
  if (n < 0) {
    throw std::invalid_argument("negative domain");
  }
  if (n > std::numeric_limits<int>::max() / 2 ||
      segments.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("input too large");
  }
  auto inverse = [](I a) {
    I b = 1;
    int e = mod - 2;
    while (e) {
      if (e & 1) {
        b = b * a % mod;
      }
      a = a * a % mod;
      e /= 2;
    }
    return b;
  };
  std::vector<int> diff(n + 1), occupied(n + 1);
  for (auto [l, r, p, q] : segments) {
    if (l < 0 || r > n || r <= l || p < 0 || p > q || q <= 0 || q >= mod) {
      throw std::invalid_argument("invalid interval probability");
    }
    if (p == q) {
      ++diff[l];
      --diff[r];
    }
  }
  int active = 0;
  for (int i = 0; i < n; ++i) {
    active += diff[i];
    if (active > 1) {
      return 0;
    }
    occupied[i + 1] = occupied[i] + active;
  }
  std::vector<std::vector<std::pair<int, int>>> edges(n + 1);
  I base = 1;
  for (auto [l, r, p, q] : segments) {
    if (p == q) {
      edges[l].emplace_back(r, 1);
      continue;
    }
    base = base * (q - p) % mod * inverse(q) % mod;
    if (p > 0 && occupied[l] == occupied[r]) {
      edges[l].emplace_back(r, static_cast<int>(p * inverse(q - p) % mod));
    }
  }
  std::vector<I> dp(n + 1);
  dp[0] = 1;
  for (int i = 0; i < n; ++i) {
    for (auto [r, w] : edges[i]) {
      dp[r] = (dp[r] + dp[i] * w) % mod;
    }
  }
  return static_cast<int>(base * dp[n] % mod);
}
} // namespace eez::daily
