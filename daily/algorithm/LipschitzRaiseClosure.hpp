// https://28q.github.io/eezCPLibrary/daily/algorithm/LipschitzRaiseClosure.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LipschitzRaiseClosure.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
struct RaisedTerrain {
  Matrix heights;
  std::int64_t added;
};
inline RaisedTerrain lipschitz_raise_closure(const Matrix &a) {
  auto [h, w] = detail::shape(a);
  RaisedTerrain p{a, 0};
  auto &b = p.heights;
  auto pass = [](auto &x, auto y) {
    if (std::int64_t(x) + 1 < y) {
      x = y - 1;
    }
  };
  for (int r = 0; r < h; ++r) {
    for (int c = 1; c < w; ++c) {
      pass(b[r][c], b[r][c - 1]);
    }
    for (int c = w - 2; c >= 0; --c) {
      pass(b[r][c], b[r][c + 1]);
    }
  }
  for (int c = 0; c < w; ++c) {
    for (int r = 1; r < h; ++r) {
      pass(b[r][c], b[r - 1][c]);
    }
    for (int r = h - 2; r >= 0; --r) {
      pass(b[r][c], b[r + 1][c]);
    }
  }
  for (int r = 0; r < h; ++r) {
    for (int c = 0; c < w; ++c) {
      p.added += std::int64_t(b[r][c]) - a[r][c];
    }
  }
  return p;
}
} // namespace eez::daily::board
