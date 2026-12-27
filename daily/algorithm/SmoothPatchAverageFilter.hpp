// https://28q.github.io/eezCPLibrary/daily/algorithm/SmoothPatchAverageFilter.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SmoothPatchAverageFilter.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
inline Matrix smooth_patch_average_filter(const Matrix &a, std::int64_t threshold) {
  auto [h, w] = detail::shape(a);
  if (threshold < 0) {
    throw std::invalid_argument("negative threshold");
  }
  for (auto &r : a) {
    for (int x : r) {
      if (x < 0) {
        throw std::invalid_argument("negative pixel");
      }
    }
  }
  std::vector<std::int64_t> sum(h * w);
  std::vector<int> cnt(h * w);
  for (int r = 0; r + 2 < h; ++r) {
    for (int c = 0; c + 2 < w; ++c) {
      std::int64_t total = 0;
      bool ok = true;
      for (int i = r; i < r + 3; ++i) {
        for (int j = c; j < c + 3; ++j) {
          std::int64_t x = a[i][j];
          total += x;
          if (i != r && std::abs(x - a[i - 1][j]) > threshold) {
            ok = false;
          }
          if (j != c && std::abs(x - a[i][j - 1]) > threshold) {
            ok = false;
          }
        }
      }
      if (ok) {
        for (int i = r; i < r + 3; ++i) {
          for (int j = c; j < c + 3; ++j) {
            sum[i * w + j] += total / 9;
            ++cnt[i * w + j];
          }
        }
      }
    }
  }
  auto out = a;
  for (int i = 0; i < h * w; ++i) {
    if (cnt[i]) {
      out[i / w][i % w] = int(sum[i] / cnt[i]);
    }
  }
  return out;
}
} // namespace eez::daily::board
