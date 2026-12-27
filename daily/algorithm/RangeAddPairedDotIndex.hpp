// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RangeAddPairedDotIndex.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/RangeAddPairedDotIndex.hpp.html
#pragma once
#include "../data-structure/LazySegmentTree.hpp"
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
class RangeAddPairedDotIndex {
  using I = std::int64_t;
  using F = std::array<int, 2>;
  struct S {
    int n = 0, a = 0, b = 0, ab = 0;
  };
  struct Op {
    int m;
    S operator()(S x, S y) const {
      return {x.n + y.n, int((I(x.a) + y.a) % m), int((I(x.b) + y.b) % m),
              int((I(x.ab) + y.ab) % m)};
    }
  };
  struct Map {
    int m;
    S operator()(F f, S x) const {
      I u = f[0], v = f[1], cross = (u * v) % m;
      int ab = int((x.ab + (u * x.b) % m + (v * x.a) % m + (cross * x.n) % m) % m);
      return {x.n, int((x.a + u * x.n) % m), int((x.b + v * x.n) % m), ab};
    }
  };
  struct Compose {
    int m;
    F operator()(F f, F g) const { return {int((I(f[0]) + g[0]) % m), int((I(f[1]) + g[1]) % m)}; }
  };
  int mod_;
  LazySegmentTree<S, F, Op, Map, Compose> tree_;
  static int norm(int x, int m) {
    int z = x % m;
    return z < 0 ? z + m : z;
  }
  static std::vector<S> build(const std::vector<int> &a, const std::vector<int> &b, int m) {
    if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
      throw std::length_error("sequence too long");
    }
    if (a.size() != b.size() || m <= 0) {
      throw std::invalid_argument("length or modulus");
    }
    std::vector<S> out(a.size());
    for (std::size_t i = 0; i < a.size(); ++i) {
      int x = norm(a[i], m), y = norm(b[i], m);
      out[i] = {1, x, y, int(I(x) * y % m)};
    }
    return out;
  }

public:
  RangeAddPairedDotIndex(const std::vector<int> &a, const std::vector<int> &b, int mod = 998244353)
      : mod_(mod), tree_(build(a, b, mod), S{}, Op{mod}, Map{mod}, Compose{mod}) {}
  void add(int l, int r, int da, int db) { tree_.apply(l, r, F{norm(da, mod_), norm(db, mod_)}); }
  int dot(int l, int r) { return tree_.fold(l, r).ab; }
};
} // namespace eez::daily
