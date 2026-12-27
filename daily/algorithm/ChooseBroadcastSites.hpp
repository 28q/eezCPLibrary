// https://28q.github.io/eezCPLibrary/daily/algorithm/ChooseBroadcastSites.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ChooseBroadcastSites.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
struct BroadcastSites {
  int time;
  std::vector<Cell> active;
};
inline std::optional<BroadcastSites> choose_broadcast_sites(const Matrix &a, int m) {
  auto [h, w] = detail::shape(a);
  int n = h * w;
  std::vector<int> sites, targets;
  for (int v = 0; v < n; ++v) {
    int x = a[v / w][v % w];
    if (x == 0) {
      targets.push_back(v);
    } else if (x == 2) {
      sites.push_back(v);
    } else if (x != 1) {
      throw std::invalid_argument("cell");
    }
  }
  int C = static_cast<int>(sites.size());
  if (C > 10 || m < 0 || m > C) {
    throw std::invalid_argument("site count");
  }
  if (targets.empty()) {
    BroadcastSites result{0, {}};
    for (int j = 0; j < m; ++j) {
      result.active.push_back({sites[j] / w, sites[j] % w});
    }
    return result;
  }
  if (m == 0) {
    return std::nullopt;
  }
  std::vector<std::vector<int>> dist;
  for (int s : sites) {
    std::vector<int> d(n, n), q{s};
    d[s] = 0;
    for (std::size_t i = 0; i < q.size(); ++i) {
      int v = q[i];
      for (int j = 0; j < 4; ++j) {
        int r = v / w + detail::dr[j], c = v % w + detail::dc[j];
        if (r >= 0 && r < h && c >= 0 && c < w && a[r][c] != 1 && d[r * w + c] == n) {
          d[r * w + c] = d[v] + 1;
          q.push_back(r * w + c);
        }
      }
    }
    dist.emplace_back();
    for (int t : targets) {
      dist.back().push_back(d[t]);
    }
  }
  std::optional<BroadcastSites> out;
  for (unsigned mask = 0; mask < (1u << C); ++mask) {
    if (std::popcount(mask) != m) {
      continue;
    }
    int worst = 0;
    for (std::size_t t = 0; t < targets.size(); ++t) {
      int near = n;
      for (unsigned p = mask; p; p &= p - 1) {
        near = std::min(near, dist[std::countr_zero(p)][t]);
      }
      worst = std::max(worst, near);
    }
    if ((targets.empty() || worst < n) && (!out || worst < out->time)) {
      out = BroadcastSites{worst, {}};
      for (unsigned p = mask; p; p &= p - 1) {
        int v = sites[std::countr_zero(p)];
        out->active.push_back({v / w, v % w});
      }
    }
  }
  return out;
}
} // namespace eez::daily::board
