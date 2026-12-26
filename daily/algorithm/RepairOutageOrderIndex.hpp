// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RepairOutageOrderIndex.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/RepairOutageOrderIndex.hpp.html
#pragma once
#include "../data-structure/FenwickTree.hpp"
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
class RepairOutageOrderIndex {
  using I = std::int64_t;
  int n_, a_, b_;
  std::vector<int> demand_;
  FenwickTree<I> pre_, post_;
  static int size(int n) {
    if (n < 0) {
      throw std::invalid_argument("negative length");
    }
    if (n > std::numeric_limits<int>::max() / 2) {
      throw std::length_error("too long");
    }
    return n;
  }
  void check(int i) const {
    if (i < 0 || i >= n_) {
      throw std::out_of_range("invalid day");
    }
  }

public:
  RepairOutageOrderIndex(int n, int before, int after)
      : n_(size(n)), a_(before), b_(after), demand_(n_), pre_(n_), post_(n_) {
    if (before < 0 || after < 0) {
      throw std::invalid_argument("negative capacity");
    }
  }
  void set(int i, I x) {
    check(i);
    if (x < 0) {
      throw std::invalid_argument("negative demand");
    }
    int v = static_cast<int>(std::min<I>(x, std::max(a_, b_)));
    pre_.add(i, std::min(v, a_) - std::min(demand_[i], a_));
    post_.add(i, std::min(v, b_) - std::min(demand_[i], b_));
    demand_[i] = v;
  }
  void add(int i, I x) {
    check(i);
    if (x < 0) {
      throw std::invalid_argument("negative increment");
    }
    int remaining = std::max(a_, b_) - demand_[i];
    set(i, demand_[i] + std::min<I>(x, remaining));
  }
  I fulfilled(int l, int r) const {
    if (l < 0 || r < l || r > n_) {
      throw std::out_of_range("outage range");
    }
    return pre_.prefix_sum(l) + post_.sum(r, n_);
  }
};
} // namespace eez::daily
