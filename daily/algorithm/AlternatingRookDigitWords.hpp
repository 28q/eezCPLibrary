// https://28q.github.io/eezCPLibrary/daily/algorithm/AlternatingRookDigitWords.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AlternatingRookDigitWords.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include <array>
namespace eez::daily::board {
inline std::uint32_t alternating_rook_digit_words(const Bits &a, int rounds, std::uint32_t mod) {
  auto [h, w] = detail::shape(a);
  if (!h || !w || h > 12 || w > 12 || rounds < 0 || !mod) {
    throw std::invalid_argument("board bounds");
  }
  using T = std::array<int, 10>;
  std::vector<T> row(1 << h), col(1 << w);
  for (int r = 0; r < h; ++r) {
    for (int c = 0; c < w; ++c) {
      int x = a[r][c] - '0';
      if (x < 0 || x > 9) {
        throw std::invalid_argument("digit");
      }
      row[1 << r][x] |= 1 << c;
      col[1 << c][x] |= 1 << r;
    }
  }
  for (auto *p : {&row, &col}) {
    for (int m = 1; m < int(p->size()); ++m) {
      if (m & (m - 1)) {
        for (int d = 0; d < 10; ++d) {
          (*p)[m][d] = (*p)[m & -m][d] | (*p)[m & (m - 1)][d];
        }
      }
    }
  }
  std::vector<std::uint32_t> q(row.size());
  q.back() = 1 % mod;
  auto advance = [&](const auto &table, int size) {
    std::vector<std::uint32_t> next(size);
    for (int m = 1; m < int(q.size()); ++m) {
      if (q[m]) {
        for (int t : table[m]) {
          if (t) {
            next[t] = (std::uint64_t(next[t]) + q[m]) % mod;
          }
        }
      }
    }
    q.swap(next);
  };
  for (int k = 0; k < rounds; ++k) {
    advance(row, col.size());
    advance(col, row.size());
  }
  std::uint64_t out = 0;
  for (auto x : q) {
    out += x;
  }
  return out % mod;
}
} // namespace eez::daily::board
