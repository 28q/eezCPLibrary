// https://28q.github.io/eezCPLibrary/daily/algorithm/ExpandingRobotFootprint.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ExpandingRobotFootprint.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
inline Bits expanding_robot_footprint(const Bits &a, int period) {
  auto [h, w] = detail::shape(a);
  if (!h || !w || period < 1) {
    throw std::invalid_argument("board or period");
  }
  int n = h * w;
  std::vector<int> wall(n, -1), time(n, -1), power(n, -1);
  std::queue<int> rocks, centers;
  for (int r = 0; r < h; ++r) {
    for (int c = 0; c < w; ++c) {
      int i = r * w + c;
      char x = a[r][c];
      if (x == '#') {
        wall[i] = 0;
        rocks.push(i);
      } else {
        if ((x != 'S' && x != '.') || !r || r == h - 1 || !c || c == w - 1) {
          throw std::invalid_argument("board boundary or character");
        }
        if (x == 'S') {
          time[i] = 0;
          centers.push(i);
        }
      }
    }
  }
  auto neighbors = [&](int i, auto f) {
    for (int k = 0; k < 4; ++k) {
      int r = i / w + detail::dr[k], c = i % w + detail::dc[k];
      if (0 <= r && r < h && 0 <= c && c < w) {
        f(r * w + c);
      }
    }
  };
  while (!rocks.empty()) {
    int i = rocks.front();
    rocks.pop();
    neighbors(i, [&](int j) {
      if (wall[j] < 0) {
        wall[j] = wall[i] + 1;
        rocks.push(j);
      }
    });
  }
  std::priority_queue<std::pair<int, int>> fill;
  while (!centers.empty()) {
    int i = centers.front();
    centers.pop();
    power[i] = wall[i] - 1;
    fill.emplace(power[i], i);
    if (time[i] / period >= wall[i]) {
      continue;
    }
    neighbors(i, [&](int j) {
      if (time[j] < 0 && time[i] / period < wall[j]) {
        time[j] = time[i] + 1;
        centers.push(j);
      }
    });
  }
  while (!fill.empty()) {
    auto [p, i] = fill.top();
    fill.pop();
    if (power[i] != p || p == 0) {
      continue;
    }
    neighbors(i, [&](int j) {
      if (power[j] < p - 1) {
        power[j] = p - 1;
        fill.emplace(p - 1, j);
      }
    });
  }
  Bits out(h, std::string(w, '0'));
  for (int i = 0; i < n; ++i) {
    if (power[i] >= 0) {
      out[i / w][i % w] = '1';
    }
  }
  return out;
}
} // namespace eez::daily::board
