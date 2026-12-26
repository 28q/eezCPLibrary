#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MonochromeComponentRepaint.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/MonochromeComponentRepaint.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <map>
#include <numeric>
#include <stdexcept>
#include <vector>

namespace eez::daily {
class MonochromeComponentRepaint {
  std::vector<int> par_, sz_, lo_, hi_, color_;
  std::map<int, int> counts_;
  int root(int i) {
    while (par_[i] != i) {
      par_[i] = par_[par_[i]];
      i = par_[i];
    }
    return i;
  }
  void join(int a, int b) {
    a = root(a);
    b = root(b);
    if (a == b || color_[a] != color_[b]) {
      return;
    }
    if (sz_[a] < sz_[b]) {
      std::swap(a, b);
    }
    par_[b] = a;
    sz_[a] += sz_[b];
    lo_[a] = std::min(lo_[a], lo_[b]);
    hi_[a] = std::max(hi_[a], hi_[b]);
  }
  int checked(int i) {
    if (i < 0 || static_cast<std::size_t>(i) >= par_.size()) {
      throw std::out_of_range("bad position");
    }
    return root(i);
  }

public:
  explicit MonochromeComponentRepaint(const std::vector<int> &a) {
    if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
      throw std::length_error("sequence too long");
    }
    int n = static_cast<int>(a.size());
    par_.resize(n);
    std::iota(par_.begin(), par_.end(), 0);
    lo_ = hi_ = par_;
    sz_.assign(n, 1);
    color_ = a;
    for (int i = 0; i < n; ++i) {
      ++counts_[a[i]];
      if (i) {
        join(i - 1, i);
      }
    }
  }
  int count(int c) const {
    auto it = counts_.find(c);
    return it == counts_.end() ? 0 : it->second;
  }
  int color_at(int i) { return color_[checked(i)]; }
  void paint(int i, int c) {
    int r = checked(i), old = color_[r];
    if (old == c) {
      return;
    }
    auto it = counts_.find(old);
    it->second -= sz_[r];
    if (it->second == 0) {
      counts_.erase(it);
    }
    counts_[c] += sz_[r];
    color_[r] = c;
    int l = lo_[r], h = hi_[r];
    if (l) {
      join(r, l - 1);
    }
    if (h + 1 < static_cast<int>(par_.size())) {
      join(r, h + 1);
    }
  }
};
} // namespace eez::daily
