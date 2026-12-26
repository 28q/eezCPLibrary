// https://28q.github.io/eezCPLibrary/daily/algorithm/StockedSquareCover.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/StockedSquareCover.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include <array>
namespace eez::daily::board {
struct SquarePaper {
  Cell at;
  int side;
};
inline std::optional<std::vector<SquarePaper>> stocked_square_cover(Bits g,
                                                                    std::array<int, 5> stock) {
  auto [h, w] = detail::bits(g);
  if (h > 10 || w > 10) {
    throw std::invalid_argument("board bound");
  }
  for (int v : stock) {
    if (v < 0 || v > 5) {
      throw std::invalid_argument("stock");
    }
  }
  int left = 0;
  for (auto const &row : g) {
    left += std::count(row.begin(), row.end(), '1');
  }
  std::optional<std::vector<SquarePaper>> best;
  std::vector<SquarePaper> path;
  auto rec = [&](auto &&self, int start, int remain) -> void {
    if (!remain) {
      if (!best || path.size() < best->size()) {
        best = path;
      }
      return;
    }
    if (best && path.size() + static_cast<std::size_t>((remain + 24) / 25) >= best->size()) {
      return;
    }
    int supply = 0;
    for (int i = 0; i < 5; ++i) {
      supply += (i + 1) * (i + 1) * stock[i];
    }
    if (supply < remain) {
      return;
    }
    while (g[start / w][start % w] == '0') {
      ++start;
    }
    int r = start / w, c = start % w;
    for (int z = 5; z; --z) {
      if (!stock[z - 1] || r + z > h || c + z > w) {
        continue;
      }
      bool fits = true;
      for (int i = r; i < r + z && fits; ++i) {
        for (int j = c; j < c + z; ++j) {
          if (g[i][j] == '0') {
            fits = false;
            break;
          }
        }
      }
      if (!fits) {
        continue;
      }
      auto fill = [&](char ch) {
        for (int i = r; i < r + z; ++i) {
          std::fill_n(g[i].begin() + c, z, ch);
        }
      };
      fill('0');
      --stock[z - 1];
      path.push_back({{r, c}, z});
      self(self, start + 1, remain - z * z);
      path.pop_back();
      ++stock[z - 1];
      fill('1');
    }
  };
  rec(rec, 0, left);
  return best;
}
} // namespace eez::daily::board
