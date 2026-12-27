#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FibonacciArgumentRangeShifts.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/FibonacciArgumentRangeShifts.hpp.html
#include "../data-structure/LazySegmentTree.hpp"
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
class FibonacciArgumentRangeShifts {
  using U = std::uint64_t;
  using L = std::int64_t;
  using B = std::array<int, 2>;
  using M = std::array<B, 2>;
  static int dot(B x, B y, int m) { return (int)((L(x[0]) * y[0] + L(x[1]) * y[1]) % m); }
  struct Merge {
    int m;
    B operator()(B x, B y) const {
      return {(int)((L(x[0]) + y[0]) % m), (int)((L(x[1]) + y[1]) % m)};
    }
  };
  struct Apply {
    int m;
    B operator()(const M &f, B x) const { return {dot(f[0], x, m), dot(f[1], x, m)}; }
  };
  struct Compose {
    int m;
    M operator()(const M &a, const M &b) const {
      M ans{};
      for (int i = 0; i < 2; ++i) {
        for (int j = 0; j < 2; ++j) {
          ans[i][j] = dot(a[i], {b[0][j], b[1][j]}, m);
        }
      }
      return ans;
    }
  };
  using Tree = LazySegmentTree<B, M, Merge, Apply, Compose>;
  int mod_;
  Tree tree_;
  static M power(U d, int mod) {
    M ret = {B{1 % mod, 0}, B{0, 1 % mod}}, f = {B{0, 1 % mod}, B{1 % mod, 1 % mod}};
    Compose mul{mod};
    while (d) {
      if (d & 1) {
        ret = mul(ret, f);
      }
      d >>= 1;
      if (d) {
        f = mul(f, f);
      }
    }
    return ret;
  }
  static Tree build(const std::vector<U> &a, int m) {
    if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
      throw std::length_error("sequence too long");
    }
    if (m <= 0) {
      throw std::invalid_argument("nonpositive modulus");
    }
    std::vector<B> leaves;
    leaves.reserve(a.size());
    for (U e : a) {
      auto f = power(e, m);
      leaves.push_back({f[0][1], f[1][1]});
    }
    return Tree(std::move(leaves), B{0, 0}, Merge{m}, Apply{m}, Compose{m});
  }

public:
  FibonacciArgumentRangeShifts(const std::vector<U> &a, int m) : mod_(m), tree_(build(a, m)) {}
  void shift(std::size_t l, std::size_t r, U d) { tree_.apply(l, r, power(d, mod_)); }
  int sum(std::size_t l, std::size_t r) { return tree_.fold(l, r)[0]; }
};
} // namespace eez::daily
