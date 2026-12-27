// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SubsequenceEndpointOrderCounts.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/SubsequenceEndpointOrderCounts.hpp.html
#pragma once
#include "../data-structure/FenwickTree.hpp"
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline std::array<int, 3> subsequence_endpoint_order_counts(const std::vector<int> &a) {
  using I = std::int64_t;
  constexpr int M = 998244353;
  if (a.size() > std::size_t(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  std::vector<int> xs = a;
  std::sort(xs.begin(), xs.end());
  xs.erase(std::unique(xs.begin(), xs.end()), xs.end());
  FenwickTree<I> f(xs.size());
  std::array<int, 3> ans{};
  I inv = 1, pow = 1, total = 0;
  for (int x : a) {
    auto r = std::lower_bound(xs.begin(), xs.end(), x) - xs.begin();
    I less = f.prefix_sum(r), upto = f.prefix_sum(r + 1);
    std::array<I, 3> w{less, upto - less, total - upto};
    for (int t = 0; t < 3; ++t) {
      ans[t] = int((ans[t] + w[t] % M * pow) % M);
    }
    inv = inv * ((M + 1) / 2) % M;
    f.add(r, inv);
    total += inv;
    pow = 2 * pow % M;
  }
  return ans;
}
} // namespace eez::daily
