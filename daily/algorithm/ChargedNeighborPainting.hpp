#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ChargedNeighborPainting.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ChargedNeighborPainting.hpp.html
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <queue>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct ChargedPaintingPlan {
  std::vector<int> seeds;
  std::vector<std::pair<int, int>> spread;
};
inline ChargedPaintingPlan charged_neighbor_painting(const std::vector<int> &a) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  const int n = static_cast<int>(a.size()), inf = n + 1;
  std::array<int, 3> dp{0, inf, inf};
  std::vector<std::array<int, 3>> parent(n);
  for (int i = 0; i < n; ++i) {
    if (a[i] < 0) {
      throw std::invalid_argument("negative charges");
    }
    std::array<int, 3> nxt{inf, inf, inf};
    for (int z = 0; z < 3; ++z) {
      for (int w = 0; w < (i + 1 == n ? 1 : 3); ++w) {
        int incoming = (z == 1) + (w == 2);
        int outgoing = (z == 2) + (w == 1);
        if (incoming > 1 || outgoing > a[i]) {
          continue;
        }
        int v = dp[z] + (incoming == 0);
        if (v < nxt[w]) {
          nxt[w] = v;
          parent[i][w] = z;
        }
      }
    }
    dp = nxt;
  }
  std::vector<int> edge(n + 1, 0);
  for (int i = n - 1; i >= 0; --i) {
    edge[i] = parent[i][edge[i + 1]];
  }
  ChargedPaintingPlan result;
  std::queue<int> q;
  for (int i = 0; i < n; ++i) {
    if (edge[i] != 1 && edge[i + 1] != 2) {
      q.push(i);
      result.seeds.push_back(i);
    }
  }
  while (!q.empty()) {
    int i = q.front();
    q.pop();
    if (edge[i] == 2) {
      result.spread.emplace_back(i, i - 1);
      q.push(i - 1);
    }
    if (edge[i + 1] == 1) {
      result.spread.emplace_back(i, i + 1);
      q.push(i + 1);
    }
  }
  return result;
}
} // namespace eez::daily
