// https://28q.github.io/eezCPLibrary/daily/algorithm/IcebergSplitYear.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IcebergSplitYear.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
inline std::optional<std::int64_t> iceberg_split_year(Matrix a) {
  auto [h, w] = detail::shape(a);
  int n = h * w;
  for (auto &row : a) {
    for (int x : row) {
      if (x < 0) {
        throw std::invalid_argument("height");
      }
    }
  }
  std::int64_t year = 0;
  for (;;) {
    int start = -1, total = 0;
    for (int v = 0; v < n; ++v) {
      if (a[v / w][v % w]) {
        start = v;
        ++total;
      }
    }
    if (!total) {
      return std::nullopt;
    }
    std::vector<char> seen(n), loss(n);
    std::queue<int> q;
    q.push(start);
    seen[start] = 1;
    int component = 0;
    std::int64_t jump = std::numeric_limits<std::int64_t>::max();
    while (!q.empty()) {
      int u = q.front();
      q.pop();
      ++component;
      int i = u / w, j = u % w;
      for (int d = 0; d < 4; ++d) {
        int r = i + detail::dr[d], c = j + detail::dc[d];
        if (r < 0 || r >= h || c < 0 || c >= w || !a[r][c]) {
          ++loss[u];
          continue;
        }
        int v = r * w + c;
        if (!seen[v]) {
          seen[v] = 1;
          q.push(v);
        }
      }
      if (loss[u]) {
        jump = std::min(jump, (std::int64_t(a[i][j]) + loss[u] - 1) / loss[u]);
      }
    }
    if (component < total) {
      return year;
    }
    year += jump;
    for (int v = 0; v < n; ++v) {
      if (loss[v]) {
        a[v / w][v % w] =
            static_cast<std::int32_t>(std::max<std::int64_t>(0, a[v / w][v % w] - jump * loss[v]));
      }
    }
  }
}
} // namespace eez::daily::board
