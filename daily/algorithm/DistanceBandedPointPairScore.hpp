// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DistanceBandedPointPairScore.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/DistanceBandedPointPairScore.hpp.html
#pragma once
#include <cstddef>
#include <cstdint>
#include <deque>
#include <limits>
#include <optional>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct BandedPointPairScore {
  std::int64_t score;
  int i, j;
};
inline std::optional<BandedPointPairScore>
distance_banded_point_pair_score(const std::vector<std::pair<int, int>> &p, std::int64_t lo,
                                 std::int64_t hi) {
  using I = std::int64_t;
  if (lo < 0 || hi < lo) {
    throw std::invalid_argument("invalid distance band");
  }
  if (p.size() > std::size_t(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("too many points");
  }
  for (std::size_t i = 1; i < p.size(); ++i) {
    if (p[i - 1].first > p[i].first) {
      throw std::invalid_argument("points not ordered");
    }
  }
  std::deque<int> q;
  int next = 0;
  std::optional<BandedPointPairScore> best;
  auto key = [&](int j) { return I(p[j].second) - p[j].first; };
  for (int j = 0; j < int(p.size()); ++j) {
    auto dist = [&](int i) { return I(p[j].first) - p[i].first; };
    while (next < j && dist(next) >= lo) {
      while (!q.empty() && key(q.back()) < key(next)) {
        q.pop_back();
      }
      q.push_back(next++);
    }
    while (!q.empty() && dist(q.front()) > hi) {
      q.pop_front();
    }
    if (!q.empty()) {
      int i = q.front();
      I value = key(i) + p[j].first + p[j].second;
      if (!best || value > best->score ||
          (value == best->score && std::pair{i, j} < std::pair{best->i, best->j})) {
        best = BandedPointPairScore{value, i, j};
      }
    }
  }
  return best;
}
} // namespace eez::daily
