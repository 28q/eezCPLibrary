// https://28q.github.io/eezCPLibrary/daily/algorithm/AllLampSubsetIllumination.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AllLampSubsetIllumination.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
inline std::uint32_t all_lamp_subset_illumination(const Bits &a, std::uint32_t mod) {
  auto [h, w] = detail::bits(a);
  if (!mod) {
    throw std::invalid_argument("modulus");
  }
  std::vector<int> vis(h * w);
  int K = 0;
  for (int r = 0; r < h; ++r) {
    for (int c = 0; c < w;) {
      if (a[r][c] == '1') {
        ++c;
        continue;
      }
      int start = c;
      while (c < w && a[r][c] == '0') {
        ++c;
      }
      K += c - start;
      for (int j = start; j < c; ++j) {
        vis[r * w + j] = c - start;
      }
    }
  }
  for (int c = 0; c < w; ++c) {
    for (int r = 0; r < h;) {
      if (a[r][c] == '1') {
        ++r;
        continue;
      }
      int start = r;
      while (r < h && a[r][c] == '0') {
        ++r;
      }
      for (int j = start; j < r; ++j) {
        vis[j * w + c] += r - start - 1;
      }
    }
  }
  using U = std::uint64_t;
  std::vector<std::uint32_t> pow(K + 1, 1 % mod);
  for (int i = 1; i <= K; ++i) {
    pow[i] = U(2) * pow[i - 1] % mod;
  }
  U ans = 0;
  for (int v : vis) {
    if (v) {
      ans = (ans + pow[K] + U(mod) - pow[K - v]) % mod;
    }
  }
  return ans;
}
} // namespace eez::daily::board
