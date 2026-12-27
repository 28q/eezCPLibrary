// https://28q.github.io/eezCPLibrary/daily/algorithm/SpacedTurnPathCount.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SpacedTurnPathCount.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include <array>
namespace eez::daily::board {
inline std::uint32_t spaced_turn_path_count(const Bits &a, std::uint32_t mod) {
  auto [h, w] = detail::bits(a);
  if (!mod) {
    throw std::invalid_argument("modulus");
  }
  if (!h || !w || a[0][0] == '1') {
    return 0;
  }
  if (h == 1 && w == 1) {
    return 1 % mod;
  }
  using U = std::uint64_t;
  using P = std::array<std::uint32_t, 4>;
  std::vector<P> prev(w);
  for (int r = 0; r < h; ++r) {
    P left{};
    for (int c = 0; c < w; ++c) {
      P p{};
      if (a[r][c] == '0') {
        p[0] = (U(left[0]) + left[1]) % mod;
        p[1] = left[2];
        p[2] = (U(prev[c][2]) + prev[c][3]) % mod;
        p[3] = prev[c][0];
        if (r == 0 && c == 1) {
          p[0] = 1 % mod;
        }
        if (r == 1 && c == 0) {
          p[2] = 1 % mod;
        }
      }
      left = prev[c] = p;
    }
  }
  U ans = 0;
  for (auto x : prev.back()) {
    ans += x;
  }
  return ans % mod;
}
} // namespace eez::daily::board
