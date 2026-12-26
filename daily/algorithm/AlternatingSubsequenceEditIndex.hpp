#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AlternatingSubsequenceEditIndex.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/AlternatingSubsequenceEditIndex.hpp.html
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
class AlternatingSubsequenceEditIndex {
  using L = std::int64_t;
  using B = std::array<std::array<L, 2>, 2>;
  static constexpr L neg = std::numeric_limits<L>::min();
  int n_;
  std::size_t cap_ = 1;
  std::vector<int> a_;
  std::vector<B> tree_;
  static B identity() { return {std::array<L, 2>{0, neg}, std::array<L, 2>{neg, 0}}; }
  static B leaf(int x) { return {std::array<L, 2>{0, x}, std::array<L, 2>{-L(x), 0}}; }
  static B combine(const B &a, const B &b) {
    B c;
    for (int i = 0; i < 2; ++i) {
      for (int j = 0; j < 2; ++j) {
        c[i][j] = neg;
        for (int k = 0; k < 2; ++k) {
          if (a[i][k] != neg && b[k][j] != neg) {
            c[i][j] = std::max(c[i][j], a[i][k] + b[k][j]);
          }
        }
      }
    }
    return c;
  }
  void point(int i) const {
    if (i < 0 || i >= n_) {
      throw std::out_of_range("invalid point");
    }
  }

public:
  explicit AlternatingSubsequenceEditIndex(const std::vector<int> &a) : a_(a) {
    if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
      throw std::length_error("sequence too long");
    }
    n_ = static_cast<int>(a.size());
    while (cap_ < a.size()) {
      cap_ *= 2;
    }
    tree_.assign(2 * cap_, identity());
    for (int i = 0; i < n_; ++i) {
      tree_[cap_ + i] = leaf(a[i]);
    }
    for (std::size_t i = cap_; i-- > 1;) {
      tree_[i] = combine(tree_[2 * i], tree_[2 * i + 1]);
    }
  }
  void set(int i, int x) {
    point(i);
    a_[i] = x;
    std::size_t p = cap_ + i;
    tree_[p] = leaf(x);
    while (p > 1) {
      p /= 2;
      tree_[p] = combine(tree_[2 * p], tree_[2 * p + 1]);
    }
  }
  void swap_points(int i, int j) {
    point(i);
    point(j);
    int x = a_[i], y = a_[j];
    set(i, y);
    set(j, x);
  }
  L best(int l, int r) const {
    if (l < 0 || l > r || r > n_) {
      throw std::out_of_range("invalid range");
    }
    B left = identity(), right = identity();
    for (std::size_t a = cap_ + l, b = cap_ + r; a < b; a /= 2, b /= 2) {
      if (a & 1) {
        left = combine(left, tree_[a++]);
      }
      if (b & 1) {
        right = combine(tree_[--b], right);
      }
    }
    auto v = combine(left, right);
    return std::max(v[0][0], v[0][1]);
  }
};
} // namespace eez::daily
