// https://28q.github.io/eezCPLibrary/daily/algorithm/ColumnMinimumRowAssignment.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ColumnMinimumRowAssignment.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
struct ColumnMinimumPlan {
  std::int64_t minimum_sum;
  Matrix board;
};
inline ColumnMinimumPlan column_minimum_row_assignment(const Matrix &a) {
  auto [h, w] = detail::shape(a);
  if (!h || !w) {
    throw std::invalid_argument("empty");
  }
  int n = h * w;
  std::vector<int> order(n);
  for (int v = 0; v < n; ++v) {
    order[v] = v;
  }
  std::sort(order.begin(), order.end(), [&](int u, int v) {
    return std::pair{a[u / w][u % w], u} < std::pair{a[v / w][v % w], v};
  });
  std::vector<bool> used(n), filled(n);
  Matrix out(h, std::vector<std::int32_t>(w));
  std::int64_t ans = 0;
  for (int j = 0; j < w; ++j) {
    int v = order[j], i = v / w;
    used[v] = true;
    filled[i * w + j] = true;
    out[i][j] = a[i][v % w];
    ans += out[i][j];
  }
  for (int i = 0; i < h; ++i) {
    int c = 0;
    for (int j = 0; j < w; ++j) {
      if (!used[i * w + j]) {
        while (filled[i * w + c]) {
          ++c;
        }
        out[i][c++] = a[i][j];
      }
    }
  }
  return {ans, std::move(out)};
}
} // namespace eez::daily::board
