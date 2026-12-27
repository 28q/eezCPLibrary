// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/UniformSingleOverwriteExpectation.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/UniformSingleOverwriteExpectation.hpp.html
#pragma once
#include "../data-structure/DualSegmentTree.hpp"
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline std::vector<int>
uniform_single_overwrite_expectation(const std::vector<int> &a,
                                     const std::vector<std::array<int, 3>> &operations) {
  constexpr int M = 998244353;
  using I = std::int64_t;
  using F = std::array<int, 2>;
  if (a.size() >= M) {
    throw std::length_error("field denominator domain");
  }
  int n = int(a.size());
  std::vector<int> v = a, inv(n + 1);
  auto norm = [](int x) {
    int r = x % M;
    return r < 0 ? r + M : r;
  };
  for (int &x : v) {
    x = norm(x);
  }
  auto map = [](F f, int x) { return int((I(f[0]) * x + f[1]) % M); };
  auto compose = [](F f, F g) {
    return F{int(I(f[0]) * g[0] % M), int((I(f[0]) * g[1] + f[1]) % M)};
  };
  auto tree = make_dual_segment_tree<F>(std::move(v), map, compose);
  if (n) {
    inv[1] = 1;
  }
  for (int i = 2; i <= n; ++i) {
    inv[i] = int(M - I(M / i) * inv[M % i] % M);
  }
  for (auto [l, r, x] : operations) {
    if (l < 0 || l >= r || r > n) {
      throw std::out_of_range("invalid nonempty interval");
    }
    int z = inv[r - l];
    tree.apply(l, r, F{(M + 1 - z) % M, int(I(norm(x)) * z % M)});
  }
  std::vector<int> out(n);
  for (int i = 0; i < n; ++i) {
    out[i] = tree.get(i);
  }
  return out;
}
} // namespace eez::daily
