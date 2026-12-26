// https://28q.github.io/eezCPLibrary/daily/algorithm/LongestThinIceTrail.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LongestThinIceTrail.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
inline int longest_thin_ice_trail(const Bits &a, std::uint64_t max_prefixes = 2000000) {
  auto [h, w] = detail::bits(a);
  int n = h * w;
  std::vector<unsigned char> seen(n);
  std::vector<std::pair<int, int>> st;
  std::uint64_t count = 0;
  int best = 0;
  auto push = [&](int x) {
    if (count == max_prefixes) {
      throw std::length_error("ice path prefix budget");
    }
    ++count;
    st.emplace_back(x, 0);
    seen[x] = 1;
    best = std::max(best, int(st.size()));
  };
  for (int s = 0; s < n; ++s) {
    if (a[s / w][s % w] == '1') {
      push(s);
      while (!st.empty()) {
        auto [i, k] = st.back();
        if (k == 4) {
          seen[i] = 0;
          st.pop_back();
          continue;
        }
        ++st.back().second;
        int r = i / w + detail::dr[k], c = i % w + detail::dc[k];
        if (r >= 0 && r < h && c >= 0 && c < w && !seen[r * w + c] && a[r][c] == '1') {
          push(r * w + c);
        }
      }
    }
  }
  return best;
}
} // namespace eez::daily::board
