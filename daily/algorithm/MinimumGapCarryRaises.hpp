#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MinimumGapCarryRaises.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/MinimumGapCarryRaises.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
class MinimumGapCarryRaises {
  using L = std::int64_t;
  static constexpr L nil = std::numeric_limits<L>::min();
  int n_;
  L bound_;
  std::vector<L> offset_, pref_, sum_, high_, lazy_;
  void setnode(std::size_t p, int l, int r, L x) {
    sum_[p] = x * (r - l);
    high_[p] = x;
    lazy_[p] = x;
  }
  void push(std::size_t p, int l, int r) {
    if (lazy_[p] == nil || r - l <= 1) {
      return;
    }
    int m = l + (r - l) / 2;
    setnode(2 * p, l, m, lazy_[p]);
    setnode(2 * p + 1, m, r, lazy_[p]);
    lazy_[p] = nil;
  }
  void pull(std::size_t p) {
    sum_[p] = sum_[2 * p] + sum_[2 * p + 1];
    high_[p] = std::max(high_[2 * p], high_[2 * p + 1]);
  }
  void build(std::size_t p, int l, int r, const std::vector<int> &a) {
    if (r - l == 1) {
      setnode(p, l, r, L(a[l]) - offset_[l]);
      return;
    }
    int m = l + (r - l) / 2;
    build(2 * p, l, m, a);
    build(2 * p + 1, m, r, a);
    pull(p);
  }
  void assign(std::size_t p, int l, int r, int ql, int qr, L x) {
    if (qr <= l || r <= ql) {
      return;
    }
    if (ql <= l && r <= qr) {
      setnode(p, l, r, x);
      return;
    }
    push(p, l, r);
    int m = l + (r - l) / 2;
    assign(2 * p, l, m, ql, qr, x);
    assign(2 * p + 1, m, r, ql, qr, x);
    pull(p);
  }
  L query(std::size_t p, int l, int r, int ql, int qr) {
    if (qr <= l || r <= ql) {
      return 0;
    }
    if (ql <= l && r <= qr) {
      return sum_[p];
    }
    push(p, l, r);
    int m = l + (r - l) / 2;
    return query(2 * p, l, m, ql, qr) + query(2 * p + 1, m, r, ql, qr);
  }
  int first(std::size_t p, int l, int r, L x) {
    if (high_[p] < x) {
      return n_;
    }
    if (r - l == 1) {
      return l;
    }
    push(p, l, r);
    int m = l + (r - l) / 2;
    return high_[2 * p] >= x ? first(2 * p, l, m, x) : first(2 * p + 1, m, r, x);
  }
  void index(int i) const {
    if (i < 0 || i >= n_) {
      throw std::out_of_range("invalid point");
    }
  }

public:
  MinimumGapCarryRaises(const std::vector<int> &a, const std::vector<int> &gaps) {
    if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
      throw std::length_error("sequence too long");
    }
    n_ = (int)a.size();
    if (gaps.size() != (a.empty() ? 0 : a.size() - 1)) {
      throw std::invalid_argument("invalid gap count");
    }
    bound_ = std::numeric_limits<L>::max() / (4 * L(std::max(1, n_)));
    offset_.resize(n_);
    pref_.resize(a.size() + 1);
    for (int i = 0; i < n_; ++i) {
      if (i) {
        if (L(a[i - 1]) + gaps[i - 1] > a[i]) {
          throw std::invalid_argument("initial gaps violated");
        }
        offset_[i] = offset_[i - 1] + gaps[i - 1];
      }
      L t = L(a[i]) - offset_[i];
      if (offset_[i] < -bound_ || offset_[i] > bound_ || t < -bound_ || t > bound_) {
        throw std::overflow_error("safe sum domain exceeded");
      }
      pref_[i + 1] = pref_[i] + offset_[i];
    }
    if (n_) {
      sum_.resize(4 * a.size());
      high_.resize(4 * a.size());
      lazy_.assign(4 * a.size(), nil);
      build(1, 0, n_, a);
    }
  }
  void increment(int i, L d) {
    index(i);
    if (d < 0) {
      throw std::invalid_argument("negative increment");
    }
    if (!d) {
      return;
    }
    L old = query(1, 0, n_, i, i + 1);
    if (d > bound_ - old) {
      throw std::overflow_error("safe sum domain exceeded");
    }
    L x = old + d;
    int r = first(1, 0, n_, x);
    assign(1, 0, n_, i, r, x);
  }
  L sum(int l, int r) {
    if (l < 0 || l > r || r > n_) {
      throw std::out_of_range("invalid range");
    }
    return l == r ? 0 : query(1, 0, n_, l, r) + pref_[r] - pref_[l];
  }
  L at(int i) {
    index(i);
    return sum(i, i + 1);
  }
};
} // namespace eez::daily
