// https://28q.github.io/eezCPLibrary/daily/algorithm/PostmanAltitudeBand.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PostmanAltitudeBand.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
struct AltitudeBand {
  std::int64_t width;
  int low, high;
};
inline AltitudeBand postman_altitude_band(const Matrix &a, Cell s,
                                          const std::vector<Cell> &houses) {
  auto [h, w] = detail::shape(a);
  auto ok = [&](Cell p) { return p.r >= 0 && p.r < h && p.c >= 0 && p.c < w; };
  if (!ok(s)) {
    throw std::invalid_argument("start");
  }
  std::vector<bool> marked(h * w);
  int remain = 0;
  int lo = a[s.r][s.c], hi = lo;
  for (auto p : houses) {
    if (!ok(p)) {
      throw std::invalid_argument("house");
    }
    int id = p.r * w + p.c;
    if (!marked[id]) {
      marked[id] = true;
      ++remain;
    }
    lo = std::min(lo, int(a[p.r][p.c]));
    hi = std::max(hi, int(a[p.r][p.c]));
  }
  std::vector<int> v;
  for (auto const &row : a) {
    v.insert(v.end(), row.begin(), row.end());
  }
  std::sort(v.begin(), v.end());
  v.erase(std::unique(v.begin(), v.end()), v.end());
  auto reaches = [&](int L, int U) {
    std::vector<char> seen(h * w);
    std::vector<int> q{s.r * w + s.c};
    seen[q[0]] = true;
    int need = remain;
    for (std::size_t i = 0; i < q.size(); ++i) {
      int p = q[i];
      need -= marked[p];
      if (need == 0) {
        return true;
      }
      for (int d = -1; d <= 1; ++d) {
        for (int e = -1; e <= 1; ++e) {
          int r = p / w + d, c = p % w + e;
          if (r >= 0 && c >= 0 && r < h && c < w && !seen[r * w + c] && a[r][c] >= L &&
              a[r][c] <= U) {
            q.push_back(r * w + c);
            seen[r * w + c] = true;
          }
        }
      }
    }
    return false;
  };
  AltitudeBand best{std::int64_t(v.back()) - v.front(), v.front(), v.back()};
  auto t = std::lower_bound(v.begin(), v.end(), hi);
  for (int L : v) {
    if (L > lo) {
      break;
    }
    while (t != v.end() && !reaches(L, *t)) {
      ++t;
    }
    if (t == v.end()) {
      break;
    }
    auto width = std::int64_t(*t) - L;
    if (width < best.width) {
      best = {width, L, *t};
    }
  }
  return best;
}
} // namespace eez::daily::board
