// https://28q.github.io/eezCPLibrary/daily/algorithm/DoubleArmElbowPlots.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DoubleArmElbowPlots.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include <array>
namespace eez::daily::board {
inline std::int64_t double_arm_elbow_plots(const Bits &a) {
  auto [h, w] = detail::bits(a);
  std::vector<std::array<int, 4>> len(h * w);
  for (int i = 0; i < h * w; ++i) {
    if (a[i / w][i % w] == '1') {
      len[i][0] = (i >= w ? len[i - w][0] : 0) + 1;
      len[i][3] = (i % w ? len[i - 1][3] : 0) + 1;
    }
  }
  for (int i = h * w - 1; i >= 0; --i) {
    if (a[i / w][i % w] == '1') {
      len[i][2] = (i / w + 1 < h ? len[i + w][2] : 0) + 1;
      len[i][1] = (i % w + 1 < w ? len[i + 1][1] : 0) + 1;
    }
  }
  std::int64_t ans = 0;
  for (auto &v : len) {
    for (int d = 0; d < 4; ++d) {
      for (int e : {(d + 1) % 4, (d + 3) % 4}) {
        ans += std::max(0, std::min(v[d], v[e] / 2) - 1);
      }
    }
  }
  return ans;
}
} // namespace eez::daily::board
