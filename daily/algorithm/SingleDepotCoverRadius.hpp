// https://28q.github.io/eezCPLibrary/daily/algorithm/SingleDepotCoverRadius.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SingleDepotCoverRadius.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
struct DepotCover {
  int radius;
  std::optional<Cell> added;
};
inline DepotCover single_depot_cover_radius(const Bits &a) {
  auto [h, w] = detail::bits(a);
  if (!h || !w) {
    return {0, {}};
  }
  using I = std::int64_t;
  std::queue<int> q;
  std::vector<int> dist(h * w, -1);
  for (int i = 0; i < h * w; ++i) {
    if (a[i / w][i % w] == '1') {
      dist[i] = 0;
      q.push(i);
    }
  }
  while (!q.empty()) {
    int i = q.front();
    q.pop();
    for (int d = 0; d < 4; ++d) {
      int r = i / w + detail::dr[d], c = i % w + detail::dc[d];
      if (r >= 0 && c >= 0 && r < h && c < w && dist[r * w + c] < 0) {
        dist[r * w + c] = dist[i] + 1;
        q.push(r * w + c);
      }
    }
  }
  auto test = [&](int k, DepotCover &out) {
    I lo[2] = {INT64_MAX, INT64_MAX}, hi[2] = {INT64_MIN, INT64_MIN};
    for (int i = 0; i < h * w; ++i) {
      if (dist[i] < 0 || dist[i] > k) {
        I r = i / w, c = i % w;
        I x[] = {r + c, r - c};
        for (int t = 0; t < 2; ++t) {
          lo[t] = std::min(lo[t], x[t]);
          hi[t] = std::max(hi[t], x[t]);
        }
      }
    }
    if (lo[0] == INT64_MAX) {
      out = {k, {}};
      return true;
    }
    for (int i = 0; i < h * w; ++i) {
      I r = i / w, c = i % w;
      I x[] = {r + c, r - c};
      if (a[r][c] == '0' && x[0] - lo[0] <= k && hi[0] - x[0] <= k && x[1] - lo[1] <= k &&
          hi[1] - x[1] <= k) {
        out = {k, Cell{int(r), int(c)}};
        return true;
      }
    }
    return false;
  };
  int l = 0, r = (h - 1) + (w - 1);
  DepotCover out{};
  while (l < r) {
    int m = l + (r - l) / 2;
    if (test(m, out)) {
      r = m;
    } else {
      l = m + 1;
    }
  }
  test(l, out);
  return out;
}
} // namespace eez::daily::board
