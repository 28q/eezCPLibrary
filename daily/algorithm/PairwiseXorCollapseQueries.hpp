// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PairwiseXorCollapseQueries.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/PairwiseXorCollapseQueries.hpp.html
#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <tuple>
#include <utility>
#include <vector>

namespace eez::daily {
struct XorCollapseWindow {
  std::uint32_t value;
  int l, r;
};
inline std::vector<XorCollapseWindow>
pairwise_xor_collapse_queries(const std::vector<std::uint32_t> &a,
                              const std::vector<std::pair<int, int>> &qs) {
  if (std::max(a.size(), qs.size()) > std::size_t(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("table too large");
  }
  int n = int(a.size());
  std::vector<std::vector<std::pair<int, int>>> bucket(n);
  for (int t = 0; t < int(qs.size()); ++t) {
    auto [l, r] = qs[t];
    if (l < 0 || r <= l || r > n) {
      throw std::out_of_range("nonempty range required");
    }
    bucket[l].emplace_back(r - 1, t);
  }
  std::vector<XorCollapseWindow> ans(qs.size()), best(n);
  if (qs.empty()) {
    return ans;
  }
  std::vector<std::uint32_t> v(n);
  auto better = [](XorCollapseWindow x, XorCollapseWindow y) {
    if (x.value != y.value) {
      return x.value > y.value ? x : y;
    }
    return std::pair{x.l, x.r} < std::pair{y.l, y.r} ? x : y;
  };
  for (int l = n - 1; l >= 0; --l) {
    v[l] = a[l];
    best[l] = {v[l], l, l + 1};
    for (int r = l + 1; r < n; ++r) {
      v[r] ^= v[r - 1];
      best[r] = better(better(best[r], best[r - 1]), {v[r], l, r + 1});
    }
    for (auto [r, i] : bucket[l]) {
      ans[i] = best[r];
    }
  }
  return ans;
}
} // namespace eez::daily
