// https://28q.github.io/eezCPLibrary/daily/algorithm/FireShelterDeparture.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FireShelterDeparture.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
struct FireDeparture {
  bool possible;
  std::optional<int> latest;
};
inline FireDeparture fire_shelter_departure(const Bits &b, Cell s, Cell t) {
  auto [h, w] = detail::shape(b);
  for (auto [r, c] : {s, t}) {
    if (r < 0 || r >= h || c < 0 || c >= w || b[r][c] != '.') {
      throw std::invalid_argument("endpoint");
    }
  }
  int n = h * w, source = s.r * w + s.c, goal = t.r * w + t.c;
  std::vector<int> fire(n, -1), q;
  for (int i = 0; i < n; ++i) {
    char x = b[i / w][i % w];
    if (x == 'F') {
      fire[i] = 0;
      q.push_back(i);
    } else if (x != '.' && x != '#') {
      throw std::invalid_argument("map");
    }
  }
  auto adj = [&](int i, auto &&fn) {
    for (int d = 0; d < 4; ++d) {
      int r = i / w + detail::dr[d], c = i % w + detail::dc[d];
      if (r >= 0 && r < h && c >= 0 && c < w && b[r][c] != '#') {
        fn(r * w + c);
      }
    }
  };
  for (std::size_t z = 0; z < q.size(); ++z) {
    int i = q[z];
    adj(i, [&](int j) {
      if (fire[j] < 0) {
        fire[j] = fire[i] + 1;
        q.push_back(j);
      }
    });
  }
  auto can = [&](int wait) {
    auto allowed = [&](int i, std::int64_t at) {
      return fire[i] < 0 || (i == goal ? at <= fire[i] : at < fire[i]);
    };
    if (!allowed(source, wait)) {
      return false;
    }
    std::vector<int> d(n, -1);
    d[source] = 0;
    q.assign(1, source);
    for (std::size_t z = 0; z < q.size(); ++z) {
      int i = q[z];
      if (i == goal) {
        return true;
      }
      adj(i, [&](int j) {
        if (d[j] < 0 && allowed(j, std::int64_t(wait) + d[i] + 1)) {
          d[j] = d[i] + 1;
          q.push_back(j);
        }
      });
    }
    return false;
  };
  if (!can(0)) {
    return {false, {}};
  }
  if (can(n)) {
    return {true, {}};
  }
  int l = 0, r = n;
  while (r - l > 1) {
    int m = l + (r - l) / 2;
    if (can(m)) {
      l = m;
    } else {
      r = m;
    }
  }
  return {true, l};
}
} // namespace eez::daily::board
