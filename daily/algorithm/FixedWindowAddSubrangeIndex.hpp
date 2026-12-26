#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FixedWindowAddSubrangeIndex.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/FixedWindowAddSubrangeIndex.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
// p and q are fixed; a query may only add to width-k windows contained in [l,r).
class FixedWindowAddSubrangeIndex {
  int n_, k_;
  std::vector<std::int64_t> total_;

public:
  FixedWindowAddSubrangeIndex(const std::vector<int> &p, const std::vector<int> &q, int k)
      : n_(0), k_(k) {
    if (p.size() != q.size() || k <= 0) {
      throw std::invalid_argument("invalid window input");
    }
    if (p.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
      throw std::length_error("too many values");
    }
    n_ = static_cast<int>(p.size());
    total_.resize(p.size());
    for (int i = 0; i < n_; ++i) {
      total_[i] = std::int64_t(q[i]) - p[i] + (i >= k ? total_[i - k] : 0);
    }
  }
  bool reachable(int l, int r) const {
    if (l < 0 || r < l || r > n_) {
      throw std::out_of_range("bad subrange");
    }
    if (l == r) {
      return true;
    }
    // Sum each residue inside [l,r); missing residues have sum zero.
    std::int64_t ref = 0;
    for (int j = 0; j < std::min(k_, r - l); ++j) {
      int first = l + j;
      int last = first + (r - 1 - first) / k_ * k_;
      auto sum = total_[last] - (first >= k_ ? total_[first - k_] : 0);
      if (j == 0) {
        ref = sum;
      } else if (sum != ref) {
        return false;
      }
    }
    return r - l >= k_ || ref == 0;
  }
};
} // namespace eez::daily
