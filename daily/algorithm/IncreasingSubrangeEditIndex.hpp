#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IncreasingSubrangeEditIndex.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/IncreasingSubrangeEditIndex.hpp.html
#include <algorithm>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
class IncreasingSubrangeEditIndex {
  std::vector<int> a_;
  std::vector<std::int64_t> pref_;
  std::vector<std::vector<int>> go_;
  std::vector<std::vector<std::int64_t>> sums_;

public:
  explicit IncreasingSubrangeEditIndex(const std::vector<int> &a) : a_(a) {
    if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
      throw std::length_error("sequence too long");
    }
    int n = static_cast<int>(a.size()),
        levels = std::max(1, static_cast<int>(std::bit_width(static_cast<unsigned>(n))));
    pref_.assign(n + 1, 0);
    go_.assign(levels, std::vector<int>(n + 1, n));
    sums_.assign(levels, std::vector<std::int64_t>(n + 1));
    std::vector<int> st;
    for (int i = 0; i < n; ++i) {
      pref_[i + 1] = pref_[i] + a[i];
    }
    for (int i = n - 1; i >= 0; --i) {
      while (!st.empty() && a[st.back()] <= a[i]) {
        st.pop_back();
      }
      int j = st.empty() ? n : st.back();
      go_[0][i] = j;
      sums_[0][i] = std::int64_t(a[i]) * (j - i);
      st.push_back(i);
    }
    for (int j = 1; j < levels; ++j) {
      for (int i = 0; i < n; ++i) {
        int m = go_[j - 1][i];
        go_[j][i] = go_[j - 1][m];
        sums_[j][i] = sums_[j - 1][i] + sums_[j - 1][m];
      }
    }
  }
  std::int64_t cost(int l, int r) const {
    if (l < 0 || l > r || static_cast<std::size_t>(r) > a_.size()) {
      throw std::out_of_range("bad interval");
    }
    if (l == r) {
      return 0;
    }
    std::int64_t total = 0;
    int p = l;
    for (int j = static_cast<int>(go_.size()) - 1; j >= 0; --j) {
      int q = go_[j][p];
      if (q <= r) {
        total += sums_[j][p];
        p = q;
      }
    }
    if (p < r) {
      total += std::int64_t(a_[p]) * (r - p);
    }
    return total - (pref_[r] - pref_[l]);
  }
};
} // namespace eez::daily
