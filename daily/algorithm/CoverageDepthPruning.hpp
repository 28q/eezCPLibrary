#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CoverageDepthPruning.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/CoverageDepthPruning.hpp.html
#include <algorithm>
#include <cstddef>
#include <iterator>
#include <limits>
#include <set>
#include <stdexcept>
#include <tuple>
#include <utility>
#include <vector>

namespace eez::daily {
inline std::vector<int> coverage_depth_pruning(const std::vector<std::pair<int, int>> &a, int k) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  if (k < 0) {
    throw std::invalid_argument("negative capacity");
  }
  using E = std::pair<int, int>;
  std::vector<std::tuple<int, int, int>> ord;
  for (int i = 0; i < (int)a.size(); ++i) {
    auto [l, r] = a[i];
    if (l > r) {
      throw std::invalid_argument("reversed interval");
    }
    ord.emplace_back(l, r, i);
  }
  std::sort(ord.begin(), ord.end());
  std::set<E> active;
  std::vector<int> removed;
  for (auto [l, r, i] : ord) {
    while (!active.empty() && active.begin()->first < l) {
      active.erase(active.begin());
    }
    active.emplace(r, i);
    if ((int)active.size() > k) {
      auto last = std::prev(active.end());
      removed.push_back(last->second);
      active.erase(last);
    }
  }
  std::sort(removed.begin(), removed.end());
  return removed;
}
} // namespace eez::daily
