// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NoRepeatCyclicScoreLaw.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/NoRepeatCyclicScoreLaw.hpp.html
#pragma once
#include <array>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct CyclicScoreLaw {
  int offset;
  std::vector<int> count;
};
inline CyclicScoreLaw no_repeat_cyclic_score_law(const std::vector<int> &opponent,
                                                 int mod = 1000000007) {
  if (mod <= 0) {
    throw std::invalid_argument("positive modulus required");
  }
  if (opponent.size() > std::size_t(std::numeric_limits<int>::max() / 4)) {
    throw std::length_error("sequence too long");
  }
  int n = int(opponent.size());
  for (int x : opponent) {
    if (x < 0 || x > 2) {
      throw std::invalid_argument("invalid cyclic move");
    }
  }
  if (!n) {
    return {0, {1 % mod}};
  }
  using Row = std::array<int, 3>;
  std::vector<Row> dp(2 * n + 1);
  auto points = [](int me, int you) {
    int d = (me - you + 3) % 3;
    return int(d == 1) - int(d == 2);
  };
  for (int s = 0; s < 3; ++s) {
    dp[n + points(s, opponent[0])][s] = 1 % mod;
  }
  for (int i = 1; i < n; ++i) {
    std::vector<Row> next(2 * n + 1);
    for (int t = -i; t <= i; ++t) {
      for (int s = 0; s < 3; ++s) {
        next[n + t + points(s, opponent[i])][s] =
            int((std::int64_t(dp[n + t][(s + 1) % 3]) + dp[n + t][(s + 2) % 3]) % mod);
      }
    }
    dp.swap(next);
  }
  CyclicScoreLaw res{n, std::vector<int>(2 * n + 1)};
  for (int i = 0; i <= 2 * n; ++i) {
    res.count[i] = int((std::int64_t(dp[i][0]) + dp[i][1] + dp[i][2]) % mod);
  }
  return res;
}
} // namespace eez::daily
