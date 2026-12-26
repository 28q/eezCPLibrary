#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BoundedStepSubsequence.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/BoundedStepSubsequence.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
inline std::vector<int> bounded_step_subsequence(const std::vector<int> &a, int lo, int hi) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  if (lo > hi) {
    throw std::invalid_argument("reversed difference band");
  }
  auto xs = a;
  std::sort(xs.begin(), xs.end());
  xs.erase(std::unique(xs.begin(), xs.end()), xs.end());
  std::size_t cap = 1;
  while (cap < xs.size()) {
    cap *= 2;
  }
  using E = std::pair<int, int>;
  std::vector<E> tr(2 * cap, {0, -1});
  std::vector<int> parent(a.size(), -1);
  for (int i = 0; i < static_cast<int>(a.size()); ++i) {
    auto v = std::int64_t(a[i]);
    auto left = std::lower_bound(xs.begin(), xs.end(), v - hi) - xs.begin(),
         right = std::upper_bound(xs.begin(), xs.end(), v - lo) - xs.begin();
    E best{0, -1};
    for (std::size_t l = left + cap, r = right + cap; l < r; l /= 2, r /= 2) {
      if (l & 1) {
        best = std::max(best, tr[l++]);
      }
      if (r & 1) {
        best = std::max(best, tr[--r]);
      }
    }
    parent[i] = best.second;
    std::size_t j =
        cap + static_cast<std::size_t>(std::lower_bound(xs.begin(), xs.end(), a[i]) - xs.begin());
    tr[j] = std::max(tr[j], E{best.first + 1, i});
    while (j > 1) {
      j /= 2;
      tr[j] = std::max(tr[2 * j], tr[2 * j + 1]);
    }
  }
  std::vector<int> out;
  for (int j = tr[1].second; j >= 0; j = parent[j]) {
    out.push_back(j);
  }
  std::reverse(out.begin(), out.end());
  return out;
}
} // namespace eez::daily
