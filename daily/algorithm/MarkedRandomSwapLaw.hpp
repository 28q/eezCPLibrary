// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MarkedRandomSwapLaw.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/MarkedRandomSwapLaw.hpp.html
#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct MarkedRandomSwapLaw {
  int same, other, mean;
};
inline MarkedRandomSwapLaw marked_random_swap_law(int n, int start, std::uint64_t steps) {
  using I = std::int64_t;
  constexpr int M = 998244353;
  if (n <= 0 || n % M == 0 || start < 0 || start >= n) {
    throw std::invalid_argument("invalid marker domain");
  }
  if (n == 1) {
    return {1, 0, 0};
  }
  auto power = [](I x, std::uint64_t e) {
    I v = 1;
    for (; e; e /= 2, x = x * x % M) {
      if (e % 2) {
        v = v * x % M;
      }
    }
    return v;
  };
  I inv = power(n % M, M - 2), h = power((1 + I(2) * M - 2 * inv) % M, steps);
  I tail = (1 + M - h) % M, other = tail * inv % M,
    mean = (h * start % M + tail * (n - 1) % M * ((M + 1) / 2)) % M;
  return {int((h + other) % M), int(other), int(mean)};
}
} // namespace eez::daily
