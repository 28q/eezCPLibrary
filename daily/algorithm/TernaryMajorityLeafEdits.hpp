#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TernaryMajorityLeafEdits.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/TernaryMajorityLeafEdits.hpp.html
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <numeric>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct MajorityLeafPlan {
  std::int64_t cost;
  std::vector<int> indices;
};
inline MajorityLeafPlan ternary_majority_leaf_edits(const std::vector<int> &a,
                                                    const std::vector<int> &price, int target) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  if (a.empty() || a.size() != price.size() || (target != 0 && target != 1)) {
    throw std::invalid_argument("invalid leaves or target");
  }
  struct Node {
    int val;
    std::array<std::int64_t, 2> cost;
  };
  std::vector<std::vector<Node>> layers(1);
  for (int i = 0; i < (int)a.size(); ++i) {
    if ((a[i] != 0 && a[i] != 1) || price[i] < 0) {
      throw std::invalid_argument("invalid bit or cost");
    }
    layers[0].push_back({a[i], {a[i] ? price[i] : 0, a[i] ? 0 : price[i]}});
  }
  while (layers.back().size() > 1) {
    const auto &row = layers.back();
    if (row.size() % 3) {
      throw std::invalid_argument("length not a power of three");
    }
    std::vector<Node> next;
    for (std::size_t i = 0; i < row.size(); i += 3) {
      Node v{};
      v.val = (row[i].val + row[i + 1].val + row[i + 2].val >= 2);
      for (int b = 0; b < 2; ++b) {
        auto u = row[i].cost[b], w = row[i + 1].cost[b], z = row[i + 2].cost[b];
        v.cost[b] = u + w + z - std::max({u, w, z});
      }
      next.push_back(v);
    }
    layers.push_back(std::move(next));
  }
  MajorityLeafPlan ans{layers.back()[0].cost[target], {}};
  auto rec = [&](auto &&self, int t, int j) -> void {
    const auto &v = layers[t][j];
    if (v.val == target) {
      return;
    }
    if (!t) {
      ans.indices.push_back(j);
      return;
    }
    std::array<int, 3> ix = {3 * j, 3 * j + 1, 3 * j + 2};
    std::sort(ix.begin(), ix.end(), [&](int x, int y) {
      return std::pair(layers[t - 1][x].cost[target], x) <
             std::pair(layers[t - 1][y].cost[target], y);
    });
    self(self, t - 1, ix[0]);
    self(self, t - 1, ix[1]);
  };
  rec(rec, (int)layers.size() - 1, 0);
  return ans;
}
} // namespace eez::daily
