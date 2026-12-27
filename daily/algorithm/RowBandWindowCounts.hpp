// https://28q.github.io/eezCPLibrary/daily/algorithm/RowBandWindowCounts.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RowBandWindowCounts.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include <array>
namespace eez::daily::board {
inline std::vector<std::int64_t>
row_band_window_counts(int w, const std::vector<std::pair<int, int>> &bands,
                       const std::vector<std::array<int, 4>> &windows) {
  using I = std::int64_t;
  if (w < 0 || bands.size() > 2000000 || windows.size() > 2000000) {
    throw std::length_error("size");
  }
  int h = bands.size();
  std::vector<int> xs;
  for (auto [l, r] : bands) {
    if (l < 0 || r < l || r > w) {
      throw std::invalid_argument("band");
    }
    xs.push_back(l);
    xs.push_back(r);
  }
  std::sort(xs.begin(), xs.end());
  xs.erase(std::unique(xs.begin(), xs.end()), xs.end());
  std::vector<int> count(xs.size() + 1);
  std::vector<I> sum(xs.size() + 1), out(windows.size());
  std::vector<std::vector<std::pair<int, int>>> ev(h + 1);
  for (int i = 0; i < int(windows.size()); ++i) {
    auto [a, b, c, d] = windows[i];
    if (a < 0 || a > b || b > h || c < 0 || c > d || d > w) {
      throw std::invalid_argument("window");
    }
    ev[a].push_back({i, -1});
    ev[b].push_back({i, 1});
  }
  auto prefix = [&](int x) {
    int t = std::lower_bound(xs.begin(), xs.end(), x) - xs.begin();
    I v = 0;
    for (; t; t -= t & -t) {
      v += I(count[t]) * x - sum[t];
    }
    return v;
  };
  auto add = [&](int x, int sign) {
    for (int t = 1 + int(std::lower_bound(xs.begin(), xs.end(), x) - xs.begin());
         t < int(count.size()); t += t & -t) {
      count[t] += sign;
      sum[t] += I(sign) * x;
    }
  };
  for (int r = 0; r <= h; ++r) {
    for (auto [i, s] : ev[r]) {
      auto v = windows[i];
      out[i] += s * (prefix(v[3]) - prefix(v[2]));
    }
    if (r < h) {
      add(bands[r].first, 1);
      add(bands[r].second, -1);
    }
  }
  return out;
}
} // namespace eez::daily::board
