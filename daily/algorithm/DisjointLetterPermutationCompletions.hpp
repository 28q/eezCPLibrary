// https://28q.github.io/eezCPLibrary/daily/algorithm/DisjointLetterPermutationCompletions.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DisjointLetterPermutationCompletions.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include <array>
namespace eez::daily::board {
inline int disjoint_letter_permutation_completions(const Bits &g) {
  constexpr int mod = 1000000007;
  auto [n, w] = detail::shape(g);
  if (n != w || n > 2000) {
    throw std::invalid_argument("square size");
  }
  std::array<std::vector<int>, 2> row, col;
  for (int t = 0; t < 2; ++t) {
    row[t].assign(n, -1);
    col[t].assign(n, -1);
  }
  bool invalid = false;
  for (int r = 0; r < n; ++r) {
    for (int c = 0; c < n; ++c) {
      if (g[r][c] == '.') {
        continue;
      }
      int t = g[r][c] - 'A';
      if (t < 0 || t > 1) {
        throw std::invalid_argument("symbol");
      }
      invalid |= row[t][r] != -1 || col[t][c] != -1;
      row[t][r] = c;
      col[t][c] = r;
    }
  }
  if (invalid) {
    return 0;
  }
  int bothr = 0, bothc = 0;
  std::array<int, 2> left{}, ban{};
  for (int i = 0; i < n; ++i) {
    bothr += row[0][i] < 0 && row[1][i] < 0;
    bothc += col[0][i] < 0 && col[1][i] < 0;
    for (int t = 0; t < 2; ++t) {
      int opposite = row[1 - t][i];
      left[t] += row[t][i] < 0;
      if (opposite >= 0 && row[t][i] < 0 && col[t][opposite] < 0) {
        ++ban[t];
      }
    }
  }
  std::vector<std::int64_t> f(n + 1, 1), inv(n + 1, 1);
  for (int i = 1; i <= n; ++i) {
    f[i] = f[i - 1] * i % mod;
  }
  std::int64_t p = f[n];
  for (int e = mod - 2; e; e >>= 1) {
    if (e & 1) {
      inv[n] = inv[n] * p % mod;
    }
    p = p * p % mod;
  }
  for (int i = n; i > 0; --i) {
    inv[i - 1] = inv[i] * i % mod;
  }
  auto C = [&](int a, int b) { return f[a] * inv[b] % mod * inv[a - b] % mod; };
  auto avoid = [&](int total, int banned) {
    std::int64_t v = 0;
    for (int j = 0; j <= banned; ++j) {
      auto p = C(banned, j) * f[total - j] % mod;
      v += j % 2 ? -p : p;
    }
    return (v % mod + mod) % mod;
  };
  std::int64_t out = 0;
  for (int k = 0; k <= std::min(bothr, bothc); ++k) {
    auto ways = C(bothr, k) * C(bothc, k) % mod * f[k] % mod;
    for (int t = 0; t < 2; ++t) {
      ways = ways * avoid(left[t] - k, ban[t]) % mod;
    }
    out += k % 2 ? -ways : ways;
  }
  return static_cast<int>((out % mod + mod) % mod);
}
} // namespace eez::daily::board
