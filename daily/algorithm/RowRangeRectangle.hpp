// https://28q.github.io/eezCPLibrary/daily/algorithm/RowRangeRectangle.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RowRangeRectangle.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include <deque>
namespace eez::daily::board {
inline int row_range_rectangle(const Matrix &a, std::int64_t k) {
  auto [h, w] = detail::shape(a);
  if (k < 0) {
    throw std::invalid_argument("negative span");
  }
  std::vector<int> width(h * w);
  for (int r = 0; r < h; ++r) {
    std::deque<int> mn, mx;
    int l = 0;
    for (int c = 0; c < w; ++c) {
      while (!mn.empty() && a[r][mn.back()] >= a[r][c]) {
        mn.pop_back();
      }
      while (!mx.empty() && a[r][mx.back()] <= a[r][c]) {
        mx.pop_back();
      }
      mn.push_back(c);
      mx.push_back(c);
      while (std::int64_t(a[r][mx.front()]) - a[r][mn.front()] > k) {
        if (mn.front() == l) {
          mn.pop_front();
        }
        if (mx.front() == l) {
          mx.pop_front();
        }
        ++l;
      }
      width[r * w + c] = c - l + 1;
    }
  }
  int ans = 0;
  for (int c = 0; c < w; ++c) {
    std::vector<std::pair<int, int>> st;
    for (int r = 0; r <= h; ++r) {
      int x = r == h ? 0 : width[r * w + c], l = r;
      while (!st.empty() && st.back().second >= x) {
        auto [p, v] = st.back();
        st.pop_back();
        ans = std::max(ans, v * (r - p));
        l = p;
      }
      st.emplace_back(l, x);
    }
  }
  return ans;
}
} // namespace eez::daily::board
