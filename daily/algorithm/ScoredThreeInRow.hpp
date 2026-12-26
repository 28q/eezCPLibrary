// https://28q.github.io/eezCPLibrary/daily/algorithm/ScoredThreeInRow.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ScoredThreeInRow.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include <array>
namespace eez::daily::board {
struct ScoredThreeResult {
  int outcome;
  std::vector<Cell> first;
};
inline ScoredThreeResult scored_three_in_row(const std::array<std::int32_t, 9> &weight) {
  constexpr int lines[] = {7, 56, 448, 73, 146, 292, 273, 84};
  std::array<int, 9> pow3{};
  pow3[0] = 1;
  for (int i = 1; i < 9; ++i) {
    pow3[i] = 3 * pow3[i - 1];
  }
  std::array<std::int8_t, 19683> memo;
  memo.fill(2);
  auto play = [&](auto &&self, int a, int b, int id, int ply) -> int {
    if (memo[id] != 2) {
      return memo[id];
    }
    for (int line : lines) {
      if ((a & line) == line) {
        return memo[id] = 1;
      }
      if ((b & line) == line) {
        return memo[id] = -1;
      }
    }
    if (ply == 9) {
      std::int64_t dif = 0;
      for (int i = 0; i < 9; ++i) {
        dif += (a >> i & 1) ? std::int64_t(weight[i]) : -std::int64_t(weight[i]);
      }
      return memo[id] = (dif > 0) - (dif < 0);
    }
    const bool first = ply % 2 == 0;
    int best = first ? -1 : 1;
    for (int i = 0; i < 9; ++i) {
      if (!((a | b) >> i & 1)) {
        int p = 1 << i;
        int val = self(self, first ? (a | p) : a, first ? b : (b | p),
                       id + (first ? 1 : 2) * pow3[i], ply + 1);
        best = first ? std::max(val, best) : std::min(val, best);
      }
    }
    return memo[id] = static_cast<std::int8_t>(best);
  };
  ScoredThreeResult out{play(play, 0, 0, 0, 0), {}};
  for (int i = 0; i < 9; ++i) {
    if (play(play, 1 << i, 0, pow3[i], 1) == out.outcome) {
      out.first.push_back({i / 3, i % 3});
    }
  }
  return out;
}
} // namespace eez::daily::board
