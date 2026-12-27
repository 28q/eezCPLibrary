// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PlaylistTimeOccupancy.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/PlaylistTimeOccupancy.hpp.html
#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <map>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline std::vector<int> playlist_time_occupancy(const std::vector<int> &a, int x) {
  using I = std::int64_t;
  constexpr int m = 998244353;
  if (a.empty() || x < 0) {
    throw std::invalid_argument("invalid playlist");
  }
  if (a.size() >= m || x > std::numeric_limits<int>::max() / 2) {
    throw std::length_error("playlist domain too large");
  }
  std::map<int, int> freq;
  for (int t : a) {
    if (t <= 0) {
      throw std::invalid_argument("nonpositive duration");
    }
    ++freq[t];
  }
  I inv = 1, t = I(a.size());
  for (int e = m - 2; e; e /= 2, t = t * t % m) {
    if (e % 2) {
      inv = inv * t % m;
    }
  }
  std::vector<int> dp(x + 1), p(x + 2);
  dp[0] = 1;
  for (int i = 0; i <= x; ++i) {
    I v = dp[i] * inv % m;
    p[i + 1] = int((I(p[i]) + v) % m);
    for (auto [d, f] : freq) {
      if (d > x - i) {
        break;
      }
      dp[i + d] = int((dp[i + d] + v * f) % m);
    }
  }
  std::vector<int> ans;
  for (int d : a) {
    ans.push_back(int((I(p[x + 1]) - p[std::max(0, x - d + 1)] + m) % m));
  }
  return ans;
}
} // namespace eez::daily
