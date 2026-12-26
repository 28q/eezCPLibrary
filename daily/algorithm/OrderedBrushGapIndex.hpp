#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OrderedBrushGapIndex.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/OrderedBrushGapIndex.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
class OrderedBrushGapIndex {
  std::vector<int> prefix_, suffix_;

public:
  explicit OrderedBrushGapIndex(const std::vector<int> &a) {
    if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
      throw std::length_error("sequence too long");
    }
    int n = static_cast<int>(a.size());
    prefix_.assign(n + 1, 0);
    suffix_.assign(n + 1, 0);
    auto scan = [&](bool back, std::vector<int> &cost) {
      std::vector<int> st;
      int count = 0;
      for (int j = 0; j < n; ++j) {
        int i = back ? n - 1 - j : j;
        while (!st.empty() && st.back() > a[i]) {
          st.pop_back();
        }
        if (st.empty() || st.back() != a[i]) {
          st.push_back(a[i]);
          ++count;
        }
        cost[back ? i : i + 1] = count;
      }
    };
    scan(false, prefix_);
    scan(true, suffix_);
  }
  int strokes(int l, int r) const {
    if (l < 0 || l > r || static_cast<std::size_t>(r) >= prefix_.size()) {
      throw std::out_of_range("bad gap");
    }
    return l == r ? prefix_.back() : prefix_[l] + suffix_[r];
  }
};
} // namespace eez::daily
