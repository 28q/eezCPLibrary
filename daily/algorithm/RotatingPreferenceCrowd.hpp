// https://28q.github.io/eezCPLibrary/daily/algorithm/RotatingPreferenceCrowd.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RotatingPreferenceCrowd.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include <set>
namespace eez::daily::board {
struct CrowdDiffusion {
  std::set<std::pair<std::int64_t, std::int64_t>> points;
  std::uint64_t empty_ground = 0;
  std::optional<int> first_rest;
};
inline CrowdDiffusion rotating_preference_crowd(const std::vector<Cell> &start, int rounds) {
  using I = std::int64_t;
  using P = std::pair<I, I>;
  if (rounds < 0) {
    throw std::invalid_argument("round count");
  }
  CrowdDiffusion res;
  auto &a = res.points;
  for (auto p : start) {
    if (!a.emplace(p.r, p.c).second) {
      throw std::invalid_argument("duplicate crowd cell");
    }
  }
  for (int k = 0; k < rounds; ++k) {
    std::map<P, P> target;
    std::map<P, int> cnt;
    for (auto p : a) {
      auto [r, c] = p;
      bool neighbor = false;
      for (int y = -1; y <= 1; ++y) {
        for (int x = -1; x <= 1; ++x) {
          if ((x || y) && a.count({r + y, c + x})) {
            neighbor = true;
          }
        }
      }
      if (!neighbor) {
        continue;
      }
      for (int i = 0; i < 4; ++i) {
        int d = (k % 4 + i) % 4;
        int dr = (d == 1) - (d == 0), dc = (d == 3) - (d == 2);
        I y = r + dr, x = c + dc;
        if (a.count({y, x}) || a.count({y + dc, x + dr}) || a.count({y - dc, x - dr})) {
          continue;
        }
        P q{y, x};
        target.emplace(p, q);
        ++cnt[q];
        break;
      }
    }
    std::set<P> b;
    bool moved = false;
    for (auto p : a) {
      auto it = target.find(p);
      if (it != target.end() && cnt[it->second] == 1) {
        b.insert(it->second);
        moved = true;
      } else {
        b.insert(p);
      }
    }
    a.swap(b);
    if (!moved && !res.first_rest) {
      res.first_rest = k + 1;
    }
    if (target.empty()) {
      break;
    }
  }
  if (!a.empty()) {
    auto [r, c] = *a.begin();
    I y = r, x = c, Y = r, X = c;
    for (auto [p, q] : a) {
      x = std::min(x, q);
      X = std::max(X, q);
      y = std::min(y, p);
      Y = std::max(Y, p);
    }
    auto h = std::uint64_t(Y - y + 1), w = std::uint64_t(X - x + 1);
    if (h > UINT64_MAX / w) {
      throw std::overflow_error("crowd area");
    }
    res.empty_ground = h * w - a.size();
  }
  return res;
}
} // namespace eez::daily::board
