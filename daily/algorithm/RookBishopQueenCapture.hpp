// https://28q.github.io/eezCPLibrary/daily/algorithm/RookBishopQueenCapture.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RookBishopQueenCapture.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
struct AlliedChessMove {
  bool rook;
  Cell to;
};
inline std::vector<AlliedChessMove> rook_bishop_queen_capture(Cell r, Cell b, Cell q) {
  for (Cell v : {r, b, q}) {
    if (v.r < 0 || v.r > 7 || v.c < 0 || v.c > 7) {
      throw std::out_of_range("board");
    }
  }
  if (r == b || r == q || b == q) {
    throw std::invalid_argument("occupied");
  }
  auto legal = [](Cell a, Cell p, Cell obstacle, bool rook) {
    int dr = p.r - a.r, dc = p.c - a.c;
    if ((!dr && !dc) || p == obstacle) {
      return false;
    }
    if (rook ? (dr != 0 && dc != 0) : (std::abs(dr) != std::abs(dc))) {
      return false;
    }
    int nr = (dr > 0) - (dr < 0), nc = (dc > 0) - (dc < 0);
    for (Cell v{a.r + nr, a.c + nc}; v != p; v = {v.r + nr, v.c + nc}) {
      if (v == obstacle) {
        return false;
      }
    }
    return true;
  };
  auto final = [&](Cell x, Cell y) -> std::optional<AlliedChessMove> {
    if (legal(x, q, y, true)) {
      return AlliedChessMove{true, q};
    }
    if (legal(y, q, x, false)) {
      return AlliedChessMove{false, q};
    }
    return {};
  };
  if (auto v = final(r, b)) {
    return {*v};
  }
  for (bool rook : {true, false}) {
    for (int i = 0; i < 8; ++i) {
      for (int j = 0; j < 8; ++j) {
        Cell t{i, j};
        if (legal(rook ? r : b, t, rook ? b : r, rook)) {
          auto v = final(rook ? t : r, rook ? b : t);
          if (v) {
            return {{rook, t}, *v};
          }
        }
      }
    }
  }
  throw std::logic_error("capture within two");
}
} // namespace eez::daily::board
