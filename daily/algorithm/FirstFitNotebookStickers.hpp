// https://28q.github.io/eezCPLibrary/daily/algorithm/FirstFitNotebookStickers.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FirstFitNotebookStickers.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
struct NotebookPlacement {
  Cell corner;
  int quarter_turns;
};
struct NotebookStickers {
  Bits board;
  std::vector<std::optional<NotebookPlacement>> placement;
};
inline NotebookStickers first_fit_notebook_stickers(int h, int w,
                                                    const std::vector<Bits> &stickers) {
  if (h < 0 || w < 0 || std::int64_t(h) * w > std::numeric_limits<int>::max() - 1) {
    throw std::invalid_argument("notebook size");
  }
  NotebookStickers out{Bits(h, std::string(w, '0')), {}};
  for (auto s : stickers) {
    auto [a, b] = detail::bits(s);
    bool ink = false;
    for (auto const &row : s) {
      ink |= row.find('1') != std::string::npos;
    }
    if (!ink) {
      throw std::invalid_argument("blank sticker");
    }
    std::optional<NotebookPlacement> placed;
    for (int rot = 0; rot < 4 && !placed; ++rot) {
      for (int r = 0; r <= h - a && !placed; ++r) {
        for (int c = 0; c <= w - b && !placed; ++c) {
          bool ok = true;
          for (int y = 0; y < a && ok; ++y) {
            for (int x = 0; x < b; ++x) {
              if (s[y][x] == '1' && out.board[r + y][c + x] == '1') {
                ok = false;
                break;
              }
            }
          }
          if (ok) {
            placed = NotebookPlacement{{r, c}, rot};
            for (int y = 0; y < a; ++y) {
              for (int x = 0; x < b; ++x) {
                if (s[y][x] == '1') {
                  out.board[r + y][c + x] = '1';
                }
              }
            }
          }
        }
      }
      if (!placed && rot < 3) {
        Bits next(b, std::string(a, '0'));
        for (int y = 0; y < a; ++y) {
          for (int x = 0; x < b; ++x) {
            next[x][a - y - 1] = s[y][x];
          }
        }
        s = std::move(next);
        std::swap(a, b);
      }
    }
    out.placement.push_back(placed);
  }
  return out;
}
} // namespace eez::daily::board
