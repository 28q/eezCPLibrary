// https://28q.github.io/eezCPLibrary/daily/algorithm/RotatingDiscErasure.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RotatingDiscErasure.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
inline Matrix rotating_disc_erasure(Matrix a,
                                    const std::vector<std::pair<int, std::int64_t>> &commands) {
  auto [h, w] = detail::shape(a);
  if (!h || !w) {
    throw std::invalid_argument("empty");
  }
  for (auto &row : a) {
    for (int v : row) {
      if (v <= 0) {
        throw std::invalid_argument("positive entries");
      }
    }
  }
  for (auto [every, dist] : commands) {
    if (every <= 0) {
      throw std::invalid_argument("disc multiple");
    }
    int k = static_cast<int>((dist % w + w) % w);
    for (std::int64_t j = every; j <= h; j += every) {
      std::rotate(a[j - 1].begin(), a[j - 1].end() - k, a[j - 1].end());
    }
    std::vector<char> gone(h * w);
    bool any = false;
    std::int64_t sum = 0;
    int count = 0;
    for (int i = 0; i < h; ++i) {
      for (int j = 0; j < w; ++j) {
        if (a[i][j]) {
          sum += a[i][j];
          ++count;
          auto match = [&](int r, int c) {
            if (a[r][c] == a[i][j]) {
              gone[i * w + j] = gone[r * w + c] = 1;
              any = true;
            }
          };
          if (w > 1) {
            match(i, (j + 1) % w);
          }
          if (i + 1 < h) {
            match(i + 1, j);
          }
        }
      }
    }
    for (int i = 0; i < h; ++i) {
      for (int j = 0; j < w; ++j) {
        if (a[i][j]) {
          if (any) {
            if (gone[i * w + j]) {
              a[i][j] = 0;
            }
          } else {
            auto v = std::int64_t(a[i][j]) * count;
            a[i][j] += (v < sum) - (v > sum);
          }
        }
      }
    }
  }
  return a;
}
} // namespace eez::daily::board
