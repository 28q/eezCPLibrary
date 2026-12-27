// https://28q.github.io/eezCPLibrary/daily/algorithm/AxisStrokeOverlapCount.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AxisStrokeOverlapCount.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include <array>
namespace eez::daily::board {
inline std::int64_t axis_stroke_overlap_count(const std::vector<std::array<int, 4>> &segments) {
  using I = std::int64_t;
  if (segments.size() > 200000) {
    throw std::length_error("stroke count");
  }
  using Span = std::array<I, 3>;
  std::array<std::map<int, std::vector<std::pair<I, int>>>, 2> events;
  for (auto [x, y, X, Y] : segments) {
    if (x != X && y != Y) {
      throw std::invalid_argument("diagonal stroke");
    }
    int d = (y != Y);
    int line = d ? x : y;
    I a = d ? y : x, b = d ? Y : X;
    if (a > b) {
      std::swap(a, b);
    }
    auto &v = events[d][line];
    v.emplace_back(a, 1);
    v.emplace_back(b + 1, -1);
  }
  std::array<std::array<std::vector<Span>, 2>, 2> groups;
  I total = 0;
  for (int d = 0; d < 2; ++d) {
    for (auto &[line, ev] : events[d]) {
      std::sort(ev.begin(), ev.end());
      int cov = 0;
      I last = ev[0].first;
      for (std::size_t i = 0; i < ev.size();) {
        I x = ev[i].first;
        if (cov && last < x) {
          groups[d][cov >= 2].push_back({line, last, x - 1});
          if (cov >= 2) {
            total += x - last;
          }
        }
        while (i < ev.size() && ev[i].first == x) {
          cov += ev[i++].second;
        }
        last = x;
      }
    }
  }
  auto crossings = [](const std::vector<Span> &hs, const std::vector<Span> &vs) {
    std::vector<I> ys;
    std::vector<std::array<I, 4>> jobs;
    for (auto [y, l, r] : hs) {
      ys.push_back(y);
      jobs.push_back({l, 0, y, 1});
      jobs.push_back({r + 1, 0, y, -1});
    }
    for (auto [x, l, r] : vs) {
      jobs.push_back({x, 1, l, r});
    }
    std::sort(ys.begin(), ys.end());
    ys.erase(std::unique(ys.begin(), ys.end()), ys.end());
    std::sort(jobs.begin(), jobs.end());
    std::vector<int> bit(ys.size() + 1);
    auto prefix = [&](int i) {
      int s = 0;
      for (; i; i -= i & -i) {
        s += bit[i];
      }
      return s;
    };
    I ans = 0;
    for (auto [x, t, l, r] : jobs) {
      (void)x;
      int a = std::lower_bound(ys.begin(), ys.end(), l) - ys.begin();
      if (!t) {
        for (int i = a + 1; i < int(bit.size()); i += i & -i) {
          bit[i] += int(r);
        }
      } else {
        int b = std::upper_bound(ys.begin(), ys.end(), r) - ys.begin();
        ans += prefix(b) - prefix(a);
      }
    }
    return ans;
  };
  return total - crossings(groups[0][1], groups[1][1]) + crossings(groups[0][0], groups[1][0]);
}
} // namespace eez::daily::board
