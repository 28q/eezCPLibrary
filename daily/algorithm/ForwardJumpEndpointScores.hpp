// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ForwardJumpEndpointScores.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ForwardJumpEndpointScores.hpp.html
#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct EndpointScoreRoute {
  std::int64_t score = 0;
  std::vector<int> positions;
};
inline EndpointScoreRoute forward_jump_endpoint_scores(const std::vector<int> &a,
                                                       bool charge_landing = false) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  EndpointScoreRoute out;
  if (a.empty()) {
    return out;
  }
  const int n = int(a.size());
  auto orig = [&](int i) { return charge_landing ? n - 1 - i : i; };
  int best = 0;
  out.positions.push_back(orig(0));
  for (int i = 1; i < n; ++i) {
    out.score += a[orig(best)];
    if (i == n - 1 || a[orig(i)] > a[orig(best)]) {
      out.positions.push_back(orig(i));
      best = i;
    }
  }
  if (charge_landing) {
    std::reverse(out.positions.begin(), out.positions.end());
  }
  return out;
}
} // namespace eez::daily
