// https://28q.github.io/eezCPLibrary/daily/algorithm/OneWayPipeTilts.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OneWayPipeTilts.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include <array>
namespace eez::daily::board {
inline std::uint64_t one_way_pipe_tilts(const Bits &wall) {
  auto [h, w] = detail::bits(wall);
  if (h == 0 || w < 2 || wall[0][0] == '1' || wall[0][1] == '1') {
    return 0;
  }
  using U = std::uint64_t;
  std::vector<std::array<U, 3>> dp(h * w);
  dp[1][0] = 1;
  auto add = [](U &x, U y) {
    if (std::numeric_limits<U>::max() - x < y) {
      throw std::overflow_error("pipe count");
    }
    x += y;
  };
  for (int r = 0; r < h; ++r) {
    for (int c = 1; c < w; ++c) {
      int i = r * w + c;
      bool right = c + 1 < w && wall[r][c + 1] == '0', down = r + 1 < h && wall[r + 1][c] == '0';
      for (int g = 0; g < 3; ++g) {
        if (right && g != 1) {
          add(dp[i + 1][0], dp[i][g]);
        }
        if (down && g != 0) {
          add(dp[i + w][1], dp[i][g]);
        }
        if (right && down && wall[r + 1][c + 1] == '0') {
          add(dp[i + w + 1][2], dp[i][g]);
        }
      }
    }
  }
  U ans = 0;
  for (U v : dp.back()) {
    add(ans, v);
  }
  return ans;
}
} // namespace eez::daily::board
