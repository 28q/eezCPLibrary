// https://28q.github.io/eezCPLibrary/daily/algorithm/CascadingFlashRaster.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CascadingFlashRaster.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
struct FlashHistory {
  Matrix energy;
  std::uint64_t total;
  std::optional<int> first_sync;
};
inline FlashHistory cascading_flash_raster(Matrix a, int rounds) {
  auto [h, w] = detail::shape(a);
  if (rounds < 0) {
    throw std::invalid_argument("rounds");
  }
  for (auto &r : a) {
    for (auto v : r) {
      if (v < 0 || v > 9) {
        throw std::invalid_argument("energy");
      }
    }
  }
  FlashHistory result{std::move(a), 0, {}};
  auto &b = result.energy;
  if (!h || !w) {
    return result;
  }
  std::vector<int> q;
  q.reserve(h * w);
  for (int step = 0; step < rounds; ++step) {
    q.clear();
    for (int r = 0; r < h; ++r) {
      for (int c = 0; c < w; ++c) {
        if (++b[r][c] == 10) {
          q.push_back(r * w + c);
        }
      }
    }
    for (std::size_t i = 0; i < q.size(); ++i) {
      int r = q[i] / w, c = q[i] % w;
      for (int y = std::max(0, r - 1); y <= std::min(h - 1, r + 1); ++y) {
        for (int x = std::max(0, c - 1); x <= std::min(w - 1, c + 1); ++x) {
          if ((y != r || x != c) && ++b[y][x] == 10) {
            q.push_back(y * w + x);
          }
        }
      }
    }
    for (int pos : q) {
      b[pos / w][pos % w] = 0;
    }
    result.total += q.size();
    if (!result.first_sync && int(q.size()) == h * w) {
      result.first_sync = step + 1;
    }
  }
  return result;
}
} // namespace eez::daily::board
