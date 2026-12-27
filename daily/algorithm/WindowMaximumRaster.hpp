// https://28q.github.io/eezCPLibrary/daily/algorithm/WindowMaximumRaster.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/WindowMaximumRaster.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include <deque>
namespace eez::daily::board {
struct WindowMaxRaster {
  Matrix values;
  std::int64_t sum;
};
inline WindowMaxRaster window_maximum_raster(const Matrix &a, int rh, int cw) {
  auto [h, w] = detail::shape(a);
  if (rh <= 0 || cw <= 0) {
    throw std::invalid_argument("window");
  }
  if (rh > h || cw > w) {
    return {{}, 0};
  }
  int z = w - cw + 1;
  Matrix horizontal(h, std::vector<int>(z)), out(h - rh + 1, std::vector<int>(z));
  for (int r = 0; r < h; ++r) {
    std::deque<int> q;
    for (int c = 0; c < w; ++c) {
      while (!q.empty() && q.front() <= c - cw) {
        q.pop_front();
      }
      while (!q.empty() && a[r][q.back()] <= a[r][c]) {
        q.pop_back();
      }
      q.push_back(c);
      if (c + 1 >= cw) {
        horizontal[r][c + 1 - cw] = a[r][q.front()];
      }
    }
  }
  std::int64_t sum = 0;
  for (int c = 0; c < z; ++c) {
    std::deque<int> q;
    for (int r = 0; r < h; ++r) {
      while (!q.empty() && q.front() <= r - rh) {
        q.pop_front();
      }
      while (!q.empty() && horizontal[q.back()][c] <= horizontal[r][c]) {
        q.pop_back();
      }
      q.push_back(r);
      if (r + 1 >= rh) {
        out[r + 1 - rh][c] = horizontal[q.front()][c];
        sum += out[r + 1 - rh][c];
      }
    }
  }
  return {std::move(out), sum};
}
} // namespace eez::daily::board
