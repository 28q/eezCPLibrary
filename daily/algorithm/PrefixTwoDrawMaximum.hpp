// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PrefixTwoDrawMaximum.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/PrefixTwoDrawMaximum.hpp.html
#pragma once
#include "../data-structure/FenwickTree.hpp"
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline std::vector<int> prefix_two_draw_maximum(const std::vector<int> &a) {
  using I = std::int64_t;
  constexpr int m = 998244353;
  if (a.size() >= m) {
    throw std::length_error("noninvertible prefix");
  }
  std::vector<int> xs = a, inv(a.size() + 1), out;
  std::sort(xs.begin(), xs.end());
  xs.erase(std::unique(xs.begin(), xs.end()), xs.end());
  FenwickTree<I> count(xs.size()), sum(xs.size());
  I total = 0, ordered = 0;
  int n = 0;
  for (int x : a) {
    ++n;
    inv[n] = n == 1 ? 1 : int(m - I(m / n) * inv[m % n] % m);
    auto p = std::lower_bound(xs.begin(), xs.end(), x) - xs.begin();
    I less = count.prefix_sum(p + 1), weight = sum.prefix_sum(p + 1);
    I partners = I(x) * less + (total - weight);
    ordered = (ordered + 2 * (partners % m) + x) % m;
    if (ordered < 0) {
      ordered += m;
    }
    out.push_back(int(ordered * inv[n] % m * inv[n] % m));
    count.add(p, 1);
    sum.add(p, x);
    total += x;
  }
  return out;
}
} // namespace eez::daily
