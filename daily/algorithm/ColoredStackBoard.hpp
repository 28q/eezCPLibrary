// https://28q.github.io/eezCPLibrary/daily/algorithm/ColoredStackBoard.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ColoredStackBoard.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
struct StackPawn {
  Cell at;
  int direction;
};
inline std::optional<std::pair<int, int>>
colored_stack_board(const Matrix &colors, std::vector<StackPawn> pieces, int round_limit) {
  auto [h, w] = detail::shape(colors);
  if (round_limit < 0 || pieces.size() > static_cast<std::size_t>(h * w)) {
    throw std::invalid_argument("piece/round count");
  }
  std::vector<std::vector<int>> stacks(h * w);
  for (auto const &row : colors) {
    for (int v : row) {
      if (v < 0 || v > 2) {
        throw std::invalid_argument("floor");
      }
    }
  }
  auto inside = [&](Cell c) { return c.r >= 0 && c.r < h && c.c >= 0 && c.c < w; };
  for (int p = 0; p < static_cast<int>(pieces.size()); ++p) {
    auto s = pieces[p];
    if (!inside(s.at) || s.direction < 0 || s.direction > 3) {
      throw std::invalid_argument("piece");
    }
    auto &t = stacks[s.at.r * w + s.at.c];
    if (!t.empty()) {
      throw std::invalid_argument("duplicate start");
    }
    t.push_back(p);
  }
  if (pieces.size() < 4) {
    return std::nullopt;
  }
  for (int tick = 0; tick < round_limit; ++tick) {
    for (int p = 0; p < static_cast<int>(pieces.size()); ++p) {
      auto &s = pieces[p];
      auto target = [&]() {
        return Cell{s.at.r + detail::dr[s.direction], s.at.c + detail::dc[s.direction]};
      };
      auto bad = [&](Cell x) { return !inside(x) || colors[x.r][x.c] == 2; };
      auto t = target();
      if (bad(t)) {
        s.direction ^= 2;
        t = target();
        if (bad(t)) {
          continue;
        }
      }
      auto &src = stacks[s.at.r * w + s.at.c];
      auto &dst = stacks[t.r * w + t.c];
      auto it = std::find(src.begin(), src.end(), p);
      if (colors[t.r][t.c] == 1) {
        std::reverse(it, src.end());
      }
      for (auto j = it; j != src.end(); ++j) {
        pieces[*j].at = t;
        dst.push_back(*j);
      }
      src.erase(it, src.end());
      if (dst.size() >= 4) {
        return std::pair{tick + 1, p};
      }
    }
  }
  return std::nullopt;
}
} // namespace eez::daily::board
