// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ThirdPrefixPointIndex.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ThirdPrefixPointIndex.hpp.html
#pragma once
#include "../data-structure/FenwickTree.hpp"
#include <array>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
class ThirdPrefixPointIndex {
  using I = std::int64_t;
  static constexpr int M = 998244353;
  std::vector<int> v;
  std::array<FenwickTree<I>, 3> f;
  static int norm(I x) {
    x %= M;
    return int(x < 0 ? x + M : x);
  }

public:
  explicit ThirdPrefixPointIndex(const std::vector<int> &a)
      : v(a.size()),
        f{FenwickTree<I>(a.size()), FenwickTree<I>(a.size()), FenwickTree<I>(a.size())} {
    if (a.size() > std::size_t(std::numeric_limits<int>::max() / 2)) {
      throw std::length_error("sequence too long");
    }
    for (int i = 0; i < int(v.size()); ++i) {
      set(i, a[i]);
    }
  }
  void set(int i, int x) {
    if (i < 0 || i >= int(v.size())) {
      throw std::out_of_range("point");
    }
    int old = v[i], z = norm(x);
    v[i] = z;
    I p = 1;
    for (auto &t : f) {
      t.add(i, z * p % M - old * p % M);
      p = p * i % M;
    }
  }
  std::array<int, 3> prefix(int r) const {
    if (r < 0 || r > int(v.size())) {
      throw std::out_of_range("prefix length");
    }
    I p = r % M, s0 = f[0].prefix_sum(r) % M, s1 = f[1].prefix_sum(r) % M,
      s2 = f[2].prefix_sum(r) % M;
    return {int(s0), norm(p * s0 - s1),
            norm(I(norm(p * (p + 1) % M * s0 - (2 * p + 1) * s1 + s2)) * ((M + 1) / 2))};
  }
};
} // namespace eez::daily
