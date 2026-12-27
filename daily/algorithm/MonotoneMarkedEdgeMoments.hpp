// https://28q.github.io/eezCPLibrary/daily/algorithm/MonotoneMarkedEdgeMoments.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MonotoneMarkedEdgeMoments.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include <array>
namespace eez::daily::board {
inline std::array<std::uint32_t, 3> monotone_marked_edge_moments(const Bits &a, std::uint32_t mod) {
  auto [h, w] = detail::bits(a);
  if (!mod) {
    throw std::invalid_argument("modulus");
  }
  using R = std::array<std::uint32_t, 3>;
  using U = std::uint64_t;
  if (!h || !w) {
    return {};
  }
  std::vector<R> dp(w);
  for (int r = 0; r < h; ++r) {
    for (int c = 0; c < w; ++c) {
      if (!r && !c) {
        dp[0] = {1 % mod, 0, 0};
        continue;
      }
      R out{};
      auto add = [&](R v, bool d) {
        out[0] = (U(out[0]) + v[0]) % mod;
        out[1] = (U(out[1]) + v[1] + (d ? v[0] : 0)) % mod;
        out[2] = (U(out[2]) + v[2] + (d ? 2ULL * v[1] + v[0] : 0)) % mod;
      };
      if (r) {
        add(dp[c], a[r][c] == '1' && a[r - 1][c] == '1');
      }
      if (c) {
        add(dp[c - 1], a[r][c] == '1' && a[r][c - 1] == '1');
      }
      dp[c] = out;
    }
  }
  return dp.back();
}
} // namespace eez::daily::board
