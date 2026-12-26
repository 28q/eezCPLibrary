// https://28q.github.io/eezCPLibrary/daily/algorithm/BlockedRoomLampSight.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BlockedRoomLampSight.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
struct LampSight {
  Bits lit;
  int gain;
  std::optional<Cell> position;
};
inline LampSight blocked_room_lamp_sight(const Bits &g) {
  auto [h, w] = detail::shape(g);
  if (!h || !w) {
    throw std::invalid_argument("empty");
  }
  int n = h * w;
  std::vector<int> row(n, -1), col(n, -1);
  std::vector<char> hr, hc;
  for (int i = 0; i < h; ++i) {
    for (int j = 0; j < w; ++j) {
      char s = g[i][j];
      if (s == '#') {
        continue;
      }
      if (s != 'L' && s != '.') {
        throw std::invalid_argument("cell");
      }
      int v = i * w + j;
      if (!j || row[v - 1] < 0) {
        row[v] = static_cast<int>(hr.size());
        hr.push_back(0);
      } else {
        row[v] = row[v - 1];
      }
      if (!i || col[v - w] < 0) {
        col[v] = static_cast<int>(hc.size());
        hc.push_back(0);
      } else {
        col[v] = col[v - w];
      }
      if (s == 'L') {
        hr[row[v]] = 1;
        hc[col[v]] = 1;
      }
    }
  }
  LampSight out{Bits(h, std::string(w, '0')), 0, std::nullopt};
  std::vector<int> unlit_r(hr.size()), unlit_c(hc.size());
  for (int v = 0; v < n; ++v) {
    if (row[v] >= 0) {
      if (hr[row[v]] || hc[col[v]]) {
        out.lit[v / w][v % w] = '1';
      } else {
        ++unlit_r[row[v]];
        ++unlit_c[col[v]];
      }
    }
  }
  for (int v = 0; v < n; ++v) {
    if (g[v / w][v % w] == '.') {
      int extra = unlit_r[row[v]] + unlit_c[col[v]] - (out.lit[v / w][v % w] == '0');
      if (!out.position || extra > out.gain) {
        out.gain = extra;
        out.position = Cell{v / w, v % w};
      }
    }
  }
  return out;
}
} // namespace eez::daily::board
