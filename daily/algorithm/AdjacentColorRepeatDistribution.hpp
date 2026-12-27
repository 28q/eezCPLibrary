// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AdjacentColorRepeatDistribution.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/AdjacentColorRepeatDistribution.hpp.html
#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline std::vector<int> adjacent_color_repeat_distribution(int n, int colors) {
  using I = std::int64_t;
  constexpr int m = 998244353;
  if (n < 1 || n >= m || colors < 0) {
    throw std::invalid_argument("invalid length or palette");
  }
  std::vector<int> inv(n), power(n, 1), a(n);
  if (n > 1) {
    inv[1] = 1;
  }
  I w = (I(colors) - 1 + m) % m;
  for (int i = 1; i < n; ++i) {
    power[i] = int(power[i - 1] * w % m);
    if (i >= 2) {
      inv[i] = int(m - I(m / i) * inv[m % i] % m);
    }
  }
  I choose = 1;
  for (int j = 0; j < n; ++j) {
    a[j] = int(I(colors) * choose % m * power[n - 1 - j] % m);
    if (j + 1 < n) {
      choose = choose * (n - 1 - j) % m * inv[j + 1] % m;
    }
  }
  return a;
}
} // namespace eez::daily
