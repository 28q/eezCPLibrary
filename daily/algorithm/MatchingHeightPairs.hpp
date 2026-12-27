// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MatchingHeightPairs.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/MatchingHeightPairs.hpp.html
#pragma once
#include "AsymmetricSlopeLowering.hpp"
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct MatchingHeightPairPlan {
  std::int64_t height, removed;
  std::vector<int> upper, lower;
};
inline MatchingHeightPairPlan matching_height_pairs(const std::vector<int> &u,
                                                    const std::vector<int> &d, int x) {
  using I = std::int64_t;
  if (u.size() != d.size() || x < 0) {
    throw std::invalid_argument("invalid caps or slope");
  }
  if (u.size() > std::size_t(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("too many pairs");
  }
  if (u.empty()) {
    return {0, 0, {}, {}};
  }
  for (std::size_t i = 0; i < u.size(); ++i) {
    if (u[i] < 0 || d[i] < 0) {
      throw std::invalid_argument("negative height");
    }
  }
  std::vector<int> edges(u.size() - 1, x);
  auto h = asymmetric_slope_lowering(u, edges, edges)->result;
  I H = I(h[0]) + d[0], removed = 0;
  for (std::size_t i = 1; i < u.size(); ++i) {
    H = std::min(H, I(h[i]) + d[i]);
  }
  MatchingHeightPairPlan answer{H, 0, {}, {}};
  for (std::size_t i = 0; i < u.size(); ++i) {
    int y = int(std::min<I>(h[i], H));
    answer.upper.push_back(y);
    answer.lower.push_back(int(H - y));
    removed += I(u[i]) + d[i] - H;
  }
  answer.removed = removed;
  return answer;
}
} // namespace eez::daily
