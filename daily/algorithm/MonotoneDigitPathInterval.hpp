// https://28q.github.io/eezCPLibrary/daily/algorithm/MonotoneDigitPathInterval.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MonotoneDigitPathInterval.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include <array>
namespace eez::daily::board {
inline std::uint64_t monotone_digit_path_interval(std::uint64_t lo, std::uint64_t hi,
                                                  const std::string &moves) {
  if (hi >= 10000000000000000ULL || lo > hi || moves.size() != 6 ||
      std::count(moves.begin(), moves.end(), 'D') != 3 ||
      std::count(moves.begin(), moves.end(), 'R') != 3) {
    throw std::invalid_argument("digit path");
  }
  std::array<bool, 16> on{};
  int pos = 0;
  on[0] = true;
  for (char c : moves) {
    pos += c == 'D' ? 4 : 1;
    on[pos] = true;
  }
  auto upto = [&](std::uint64_t x) {
    std::array<int, 16> a{};
    for (int j = 15; j >= 0; --j) {
      a[j] = x % 10;
      x /= 10;
    }
    using Row = std::array<std::array<std::uint64_t, 10>, 2>;
    Row dp{};
    dp[1][0] = 1;
    for (int j = 0; j < 16; ++j) {
      Row next{};
      for (int eq = 0; eq < 2; ++eq) {
        for (int p = 0; p < 10; ++p) {
          for (int d = on[j] ? p : 0; d <= (eq ? a[j] : 9); ++d) {
            next[eq && d == a[j]][on[j] ? d : p] += dp[eq][p];
          }
        }
      }
      dp = next;
    }
    std::uint64_t n = 0;
    for (auto &row : dp) {
      for (auto v : row) {
        n += v;
      }
    }
    return n;
  };
  return upto(hi) - (lo ? upto(lo - 1) : 0);
}
} // namespace eez::daily::board
