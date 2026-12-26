#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FlattenedSubarraySumRows.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/FlattenedSubarraySumRows.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
class FlattenedSubarraySumRows {
  using I = std::int64_t;
  int n_;
  std::vector<I> s_, h_, full_;
  I start(I l) const { return l * n_ - l * (l - 1) / 2; }
  I prefix(I k) const {
    int lo = 0, hi = n_ + 1;
    while (hi - lo > 1) {
      int m = lo + (hi - lo) / 2;
      if (start(m) <= k) {
        lo = m;
      } else {
        hi = m;
      }
    }
    if (lo == n_) {
      return full_.back();
    }
    int q = static_cast<int>(k - start(lo));
    return full_[lo] + h_[lo + q] - h_[lo] - static_cast<I>(q) * s_[lo];
  }

public:
  explicit FlattenedSubarraySumRows(const std::vector<int> &a) {
    if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
      throw std::length_error("sequence too long");
    }
    n_ = static_cast<int>(a.size());
    I abs_bound = 0, limit = std::numeric_limits<I>::max() / 4;
    s_.assign(n_ + 1, 0);
    h_ = full_ = s_;
    for (int i = 0; i < n_; ++i) {
      I v = a[i], c = static_cast<I>(i + 1) * (n_ - i), mag = v < 0 ? -v : v;
      if (mag && c > (limit - abs_bound) / mag) {
        throw std::overflow_error("absolute contribution bound");
      }
      abs_bound += c * mag;
      s_[i + 1] = s_[i] + v;
      h_[i + 1] = h_[i] + s_[i + 1];
    }
    I row = 0;
    for (int i = n_ - 1; i >= 0; --i) {
      row += static_cast<I>(n_ - i) * a[i];
      full_[i + 1] = row;
    }
    for (int i = 0; i < n_; ++i) {
      full_[i + 1] += full_[i];
    }
  }
  I size() const { return start(n_); }
  I sum(I l, I r) const {
    if (l < 0 || r < l || r > size()) {
      throw std::out_of_range("flattened range");
    }
    return prefix(r) - prefix(l);
  }
};
} // namespace eez::daily
