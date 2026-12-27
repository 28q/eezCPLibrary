// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SelfLoopDieBoardExpectations.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/SelfLoopDieBoardExpectations.hpp.html
#pragma once
#include <cstddef>
#include <cstdint>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline std::vector<int> self_loop_die_board_expectations(const std::vector<int> &a) {
  using I = std::int64_t;
  constexpr int m = 998244353;
  if (a.size() >= std::size_t(m - 1)) {
    throw std::length_error("board size too large");
  }
  int n = int(a.size()) + 1;
  std::vector<int> v(n), sum(n + 1), inv(n);
  if (n >= 2) {
    inv[1] = 1;
  }
  for (int i = 2; i < n; ++i) {
    inv[i] = int(m - I(m / i) * inv[m % i] % m);
  }
  for (int i = n - 2; i >= 0; --i) {
    int d = a[i];
    if (d < 1 || d > n - i - 1) {
      throw std::invalid_argument("invalid die");
    }
    v[i] = int((I(d) + 1 + sum[i + 1] - sum[i + d + 1] + m) % m * inv[d] % m);
    sum[i] = int((I(v[i]) + sum[i + 1]) % m);
  }
  return v;
}
} // namespace eez::daily
