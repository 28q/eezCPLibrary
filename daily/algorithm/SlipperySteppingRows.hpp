// https://28q.github.io/eezCPLibrary/daily/algorithm/SlipperySteppingRows.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SlipperySteppingRows.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include <array>
namespace eez::daily::board {
inline std::optional<std::int64_t>
slippery_stepping_rows(const std::vector<std::vector<std::pair<int, int>>> &rows, int k) {
  if (k < 0 || rows.size() > 100000) {
    throw std::invalid_argument("bounds");
  }
  int n = rows.size();
  for (const auto &row : rows) {
    for (auto [x, s] : row) {
      if (x < -100000 || x > 100000 || s < 0 || s > 100000) {
        throw std::invalid_argument("stone");
      }
    }
  }
  k = std::min(k, (n + 1) / 2);
  const std::vector<std::pair<int, int>> bank{{0, 0}};
  auto rocks = [&](int i) -> const auto & { return i == 0 || i == n + 1 ? bank : rows[i - 1]; };
  using I = std::int64_t;
  I inf = std::numeric_limits<I>::max();
  std::array<std::vector<I>, 3> dp;
  for (int i = 0; i <= n + 1; ++i) {
    const auto &to = rocks(i);
    if (to.size() > std::size_t(20000000 / (k + 1))) {
      throw std::length_error("states per row");
    }
    auto &layer = dp[i % 3];
    layer.assign(to.size() * std::size_t(k + 1), inf);
    if (!i) {
      layer[0] = 0;
      continue;
    }
    for (int step = 1; step <= 2 && step <= i; ++step) {
      int j = i - step;
      const auto &from = rocks(j);
      const auto &old = dp[j % 3];
      for (std::size_t s = 0; s < from.size(); ++s) {
        for (std::size_t t = 0; t < to.size(); ++t) {
          const auto [x, a] = from[s];
          const auto [y, b] = to[t];
          I cost = j == 0 || i == n + 1 ? 0 : I(a + b) * std::abs(x - y);
          for (int c = 0; c + step - 1 <= k; ++c) {
            I d = old[s * (k + 1) + c];
            if (d == inf) {
              continue;
            }
            auto &e = layer[t * (k + 1) + c + step - 1];
            e = std::min(e, d + cost);
          }
        }
      }
    }
  }
  const auto &end = dp[(n + 1) % 3];
  I v = *std::min_element(end.begin(), end.end());
  if (v == inf) {
    return std::nullopt;
  }
  return v;
}
} // namespace eez::daily::board
