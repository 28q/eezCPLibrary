// https://28q.github.io/eezCPLibrary/daily/algorithm/SandcastleWaveTimes.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SandcastleWaveTimes.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
inline std::pair<int, Matrix> sandcastle_wave_times(const Bits &a) {
  auto [h, w] = detail::shape(a);
  int n = h * w;
  std::vector<int> need(n), q;
  Matrix time(h, std::vector<std::int32_t>(w, -1));
  for (int i = 0; i < n; ++i) {
    char x = a[i / w][i % w];
    if (x == '.') {
      time[i / w][i % w] = 0;
      q.push_back(i);
    } else if (x >= '1' && x <= '9') {
      need[i] = x - '0';
    } else {
      throw std::invalid_argument("strength");
    }
  }
  int last = 0;
  for (std::size_t z = 0; z < q.size(); ++z) {
    int v = q[z];
    for (int dr = -1; dr <= 1; ++dr) {
      for (int dc = -1; dc <= 1; ++dc) {
        int r = v / w + dr, c = v % w + dc;
        if (r >= 0 && r < h && c >= 0 && c < w && time[r][c] < 0 && --need[r * w + c] == 0) {
          time[r][c] = time[v / w][v % w] + 1;
          last = std::max(last, time[r][c]);
          q.push_back(r * w + c);
        }
      }
    }
  }
  return {last, std::move(time)};
}
} // namespace eez::daily::board
