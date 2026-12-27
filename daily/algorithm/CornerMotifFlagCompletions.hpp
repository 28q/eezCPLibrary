// https://28q.github.io/eezCPLibrary/daily/algorithm/CornerMotifFlagCompletions.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CornerMotifFlagCompletions.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include <unordered_map>
namespace eez::daily::board {
inline std::uint32_t corner_motif_flag_completions(Bits a, std::uint32_t mod) {
  auto [h, w] = detail::shape(a);
  if (!mod) {
    throw std::invalid_argument("mod");
  }
  if (w > h) {
    Bits b(w, std::string(h, '?'));
    for (int r = 0; r < h; ++r) {
      for (int c = 0; c < w; ++c) {
        b[c][r] = a[r][c] == 'O' ? 'I' : a[r][c] == 'I' ? 'O' : a[r][c];
      }
    }
    a.swap(b);
    std::swap(h, w);
  }
  if (w > 20) {
    throw std::length_error("short side");
  }
  using U = std::uint32_t;
  using L = std::uint64_t;
  L all = 1 % mod;
  std::unordered_map<U, U> dp{{0, static_cast<U>(all)}}, next;
  for (int r = 0; r < h; ++r) {
    for (int c = 0; c < w; ++c) {
      char input = a[r][c];
      if (input == '?') {
        all = all * 3 % mod;
      } else if (input != 'J' && input != 'O' && input != 'I') {
        throw std::invalid_argument("flag");
      }
      next.clear();
      for (auto [state, ways] : dp) {
        U mask = state >> 1;
        bool last = state & 1;
        for (char x : {'J', 'O', 'I'}) {
          if (input != '?' && input != x) {
            continue;
          }
          if (x == 'I' && (mask >> c & 1)) {
            continue;
          }
          U m = mask & ~(1u << c);
          if (c && last && x == 'O') {
            m |= 1u << (c - 1);
          }
          U key = (m << 1) | (c + 1 < w && x == 'J');
          U &z = next[key];
          z = (L(z) + ways) % mod;
        }
      }
      dp.swap(next);
    }
  }
  L no = 0;
  for (auto [s, v] : dp) {
    (void)s;
    no = (no + v) % mod;
  }
  return (all + mod - no) % mod;
}
} // namespace eez::daily::board
