// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ChangingCrossPairMaximumSums.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ChangingCrossPairMaximumSums.hpp.html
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
struct CrossMaxUpdate {
  int side, index, value;
};
inline std::vector<std::int64_t>
changing_cross_pair_maximum_sums(int n, int m, const std::vector<CrossMaxUpdate> &q) {
  using I = std::int64_t;
  if (n < 0 || m < 0) {
    throw std::invalid_argument("negative size");
  }
  if (std::max<std::size_t>(std::max(n, m), q.size()) >
      std::size_t(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("dimension too large");
  }
  std::vector<int> v{0};
  for (auto [s, j, y] : q) {
    if (s < 0 || s > 1 || j < 0 || j >= (s ? m : n) || y < 0) {
      throw std::invalid_argument("invalid update");
    }
    v.push_back(y);
  }
  std::sort(v.begin(), v.end());
  v.erase(std::unique(v.begin(), v.end()), v.end());
  std::array<FenwickTree<int>, 2> f{FenwickTree<int>(v.size()), FenwickTree<int>(v.size())};
  std::array<FenwickTree<I>, 2> u{FenwickTree<I>(v.size()), FenwickTree<I>(v.size())};
  f[0].add(0, n);
  f[1].add(0, m);
  std::array<std::vector<int>, 2> ranks{std::vector<int>(n), std::vector<int>(m)};
  std::array<I, 2> sums{};
  I ans = 0;
  std::vector<I> out;
  for (auto [s, j, y] : q) {
    int z = int(std::lower_bound(v.begin(), v.end(), y) - v.begin());
    int other = 1 - s;
    auto cross = [&](int r) {
      return sums[other] - u[other].prefix_sum(r) + I(v[r]) * f[other].prefix_sum(r);
    };
    int old = ranks[s][j];
    I change = cross(z) - cross(old);
    if (change > std::numeric_limits<I>::max() - ans) {
      throw std::overflow_error("pair total too large");
    }
    ans += change;
    sums[s] += I(y) - v[old];
    f[s].add(old, -1);
    f[s].add(z, 1);
    u[s].add(old, -I(v[old]));
    u[s].add(z, y);
    ranks[s][j] = z;
    out.push_back(ans);
  }
  return out;
}
} // namespace eez::daily
