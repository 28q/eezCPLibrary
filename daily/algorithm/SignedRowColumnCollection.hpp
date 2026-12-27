// https://28q.github.io/eezCPLibrary/daily/algorithm/SignedRowColumnCollection.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SignedRowColumnCollection.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include "../graph/MaxFlow.hpp"
namespace eez::daily::board {
struct SignedLineCollection {
  std::int64_t score;
  std::vector<int> rows, columns;
};
inline SignedLineCollection signed_row_column_collection(const Matrix &a) {
  auto [h, w] = detail::shape(a);
  if (std::int64_t(h) + w + 2 >= std::numeric_limits<int>::max()) {
    throw std::length_error("vertices");
  }
  using L = std::int64_t;
  L positive = 0;
  for (auto &row : a) {
    for (int x : row) {
      if (x > 0) {
        positive += x;
      }
    }
  }
  int src = h + w, dst = src + 1;
  eez::daily::MaxFlow f(dst + 1);
  for (int r = 0; r < h; ++r) {
    for (int c = 0; c < w; ++c) {
      int v = a[r][c];
      if (v >= 0) {
        f.add_edge(h + c, r, v);
      } else {
        f.add_edge(r, dst, -L(v));
        f.add_edge(src, h + c, -L(v));
        f.add_edge(r, h + c, positive + 1);
      }
    }
  }
  L flow = f.flow(src, dst);
  auto side = f.min_cut(src);
  SignedLineCollection ans{positive - flow, {}, {}};
  for (int r = 0; r < h; ++r) {
    if (side[r]) {
      ans.rows.push_back(r);
    }
  }
  for (int c = 0; c < w; ++c) {
    if (!side[h + c]) {
      ans.columns.push_back(c);
    }
  }
  return ans;
}
} // namespace eez::daily::board
