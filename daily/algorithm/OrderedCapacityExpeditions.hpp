// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OrderedCapacityExpeditions.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/OrderedCapacityExpeditions.hpp.html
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
struct WorkExpedition {
  int worker, l, r;
};
inline std::optional<std::vector<WorkExpedition>>
ordered_capacity_expeditions(const std::vector<int> &a,
                             const std::vector<std::pair<int, int>> &workers) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  if (workers.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("too many workers");
  }
  int n = (int)a.size();
  std::vector<std::pair<int, int>> best(n + 1, {-1, -1});
  for (int x : a) {
    if (x < 0) {
      throw std::invalid_argument("negative load");
    }
  }
  for (int j = 0; j < (int)workers.size(); ++j) {
    auto [power, c] = workers[j];
    if (power < 0 || c < 1) {
      throw std::invalid_argument("invalid worker");
    }
    int k = std::min(n, c);
    best[k] = std::max(best[k], std::pair<int, int>{power, j});
  }
  for (int k = n - 1; k > 0; --k) {
    best[k] = std::max(best[k], best[k + 1]);
  }
  std::vector<WorkExpedition> out;
  for (int l = 0; l < n;) {
    int r = l, peak = 0;
    while (r < n) {
      int v = std::max(peak, a[r]);
      if (v > best[r - l + 1].first) {
        break;
      }
      peak = v;
      ++r;
    }
    if (r == l) {
      return std::nullopt;
    }
    out.push_back({best[r - l].second, l, r});
    l = r;
  }
  return out;
}
} // namespace eez::daily
