// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CircularNeighborConsensus.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/CircularNeighborConsensus.hpp.html
#pragma once
#include <algorithm>
#include <cstddef>
#include <limits>
#include <map>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct CircularConsensusTime {
  int value, rounds;
};
inline std::vector<CircularConsensusTime> circular_neighbor_consensus(const std::vector<int> &a) {
  if (a.size() > std::size_t(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("ring too long");
  }
  int n = int(a.size());
  std::map<int, std::vector<int>> positions;
  for (int i = 0; i < n; ++i) {
    positions[a[i]].push_back(i);
  }
  std::vector<CircularConsensusTime> out;
  for (const auto &[v, p] : positions) {
    int gap = n + p.front() - p.back();
    for (int j = 1; j < int(p.size()); ++j) {
      gap = std::max(gap, p[j] - p[j - 1]);
    }
    out.push_back({v, gap / 2});
  }
  return out;
}
} // namespace eez::daily
