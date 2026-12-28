// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DynamicAddMultiplyFold.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/DynamicAddMultiplyFold.hpp.html
#pragma once
#include "../data-structure/FenwickTree.hpp"
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <set>
#include <stdexcept>
#include <vector>

namespace eez::daily {
class DynamicAddMultiplyFold {
  using U = std::uint64_t;
  std::vector<int> a, b;
  FenwickTree<std::int64_t> sums;
  std::set<int> nontrivial;
  static U add(U x, U y) {
    if (y > std::numeric_limits<U>::max() - x) {
      throw std::overflow_error("fold exceeds uint64");
    }
    return x + y;
  }

public:
  DynamicAddMultiplyFold(std::vector<int> increments, std::vector<int> factors)
      : a(std::move(increments)), b(std::move(factors)), sums(a.size()) {
    if (a.size() != b.size()) {
      throw std::invalid_argument("unequal lengths");
    }
    if (a.size() > std::size_t(std::numeric_limits<int>::max() / 2)) {
      throw std::length_error("too many entries");
    }
    for (int i = 0; i < int(a.size()); ++i) {
      if (a[i] < 1 || b[i] < 1) {
        throw std::invalid_argument("parameters must be positive");
      }
      sums.add(i, a[i]);
      if (b[i] > 1) {
        nontrivial.insert(i);
      }
    }
  }
  void set_add(int i, int x) {
    if (i < 0 || i >= int(a.size())) {
      throw std::out_of_range("index");
    }
    if (x <= 0) {
      throw std::invalid_argument("nonpositive increment");
    }
    sums.add(i, std::int64_t(x) - a[i]);
    a[i] = x;
  }
  void set_factor(int i, int x) {
    if (i < 0 || i >= int(a.size())) {
      throw std::out_of_range("index");
    }
    if (x <= 0) {
      throw std::invalid_argument("nonpositive factor");
    }
    b[i] = x;
    if (x > 1) {
      nontrivial.insert(i);
    } else {
      nontrivial.erase(i);
    }
  }
  U maximum(int l, int r, U start = 0) const {
    if (l < 0 || r < l || r > int(a.size())) {
      throw std::out_of_range("range");
    }
    U v = start;
    int next = l;
    for (auto it = nontrivial.lower_bound(l); it != nontrivial.end() && *it < r; ++it) {
      int j = *it;
      v = add(v, U(sums.sum(next, j)));
      U up = add(v, U(a[j]));
      if (v > std::numeric_limits<U>::max() / U(b[j])) {
        throw std::overflow_error("fold exceeds uint64");
      }
      v = std::max(up, v * U(b[j]));
      next = j + 1;
    }
    return add(v, U(sums.sum(next, r)));
  }
};
} // namespace eez::daily
