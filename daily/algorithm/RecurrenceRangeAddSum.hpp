#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RecurrenceRangeAddSum.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/RecurrenceRangeAddSum.hpp.html
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
class RecurrenceRangeAddSum {
  using B = std::array<int, 2>;
  int n_, m_;
  std::vector<B> basis_, prefix_, lazy_;
  std::vector<int> tree_;
  int norm(std::int64_t v) const {
    v %= m_;
    return static_cast<int>(v < 0 ? v + m_ : v);
  }
  int dot(B a, B b) const {
    return static_cast<int>((std::int64_t(a[0]) * b[0] + std::int64_t(a[1]) * b[1]) % m_);
  }
  void plus(B &a, B b) {
    for (int s = 0; s < 2; ++s) {
      a[s] = norm(std::int64_t(a[s]) + b[s]);
    }
  }
  B shift(B e, int d) const { return {dot(e, basis_[d]), dot(e, basis_[d + 1])}; }
  void apply(std::size_t p, int l, int r, B v) {
    tree_[p] = norm(std::int64_t(tree_[p]) + dot(v, prefix_[r - l]));
    plus(lazy_[p], v);
  }
  void push(std::size_t p, int l, int r) {
    if (r - l <= 1 || (!lazy_[p][0] && !lazy_[p][1])) {
      return;
    }
    int m = l + (r - l) / 2;
    apply(2 * p, l, m, lazy_[p]);
    apply(2 * p + 1, m, r, shift(lazy_[p], m - l));
    lazy_[p] = {0, 0};
  }
  void pull(std::size_t p) { tree_[p] = norm(std::int64_t(tree_[2 * p]) + tree_[2 * p + 1]); }
  void build(std::size_t p, int l, int r, const std::vector<int> &a) {
    if (r - l == 1) {
      tree_[p] = norm(a[l]);
      return;
    }
    int m = l + (r - l) / 2;
    build(2 * p, l, m, a);
    build(2 * p + 1, m, r, a);
    pull(p);
  }
  void update(std::size_t p, int l, int r, int ql, int qr, B v) {
    if (qr <= l || r <= ql) {
      return;
    }
    if (ql <= l && r <= qr) {
      apply(p, l, r, shift(v, l - ql));
      return;
    }
    push(p, l, r);
    int m = l + (r - l) / 2;
    update(2 * p, l, m, ql, qr, v);
    update(2 * p + 1, m, r, ql, qr, v);
    pull(p);
  }
  int query(std::size_t p, int l, int r, int ql, int qr) {
    if (qr <= l || r <= ql) {
      return 0;
    }
    if (ql <= l && r <= qr) {
      return tree_[p];
    }
    push(p, l, r);
    int m = l + (r - l) / 2;
    return norm(std::int64_t(query(2 * p, l, m, ql, qr)) + query(2 * p + 1, m, r, ql, qr));
  }
  void check(int l, int r) const {
    if (l < 0 || l > r || r > n_) {
      throw std::out_of_range("invalid interval");
    }
  }

public:
  RecurrenceRangeAddSum(const std::vector<int> &a, int u, int v, int mod) : m_(mod) {
    if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
      throw std::length_error("sequence too long");
    }
    if (m_ <= 0) {
      throw std::invalid_argument("nonpositive modulus");
    }
    n_ = static_cast<int>(a.size());
    basis_.resize(a.size() + 2);
    prefix_.resize(a.size() + 1);
    basis_[0] = {1 % m_, 0};
    basis_[1] = {0, 1 % m_};
    int cu = norm(u), cv = norm(v);
    for (int i = 0; i < n_; ++i) {
      for (int s = 0; s < 2; ++s) {
        basis_[i + 2][s] = dot({cu, cv}, {basis_[i][s], basis_[i + 1][s]});
      }
      prefix_[i + 1] = prefix_[i];
      plus(prefix_[i + 1], basis_[i]);
    }
    if (n_) {
      tree_.resize(4 * a.size());
      lazy_.resize(4 * a.size());
      build(1, 0, n_, a);
    }
  }
  void add(int l, int r, int first, int second) {
    check(l, r);
    if (l < r) {
      update(1, 0, n_, l, r, {norm(first), norm(second)});
    }
  }
  int sum(int l, int r) {
    check(l, r);
    return l == r ? 0 : query(1, 0, n_, l, r);
  }
};
} // namespace eez::daily
