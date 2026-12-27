// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/UniformFillOrderExpectation.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/UniformFillOrderExpectation.hpp.html
#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline int uniform_fill_order_expectation(const std::vector<int> &a, int m, int k) {
  using I = std::int64_t;
  constexpr int mod = 998244353;
  if (m <= 0 || m >= mod || k < 1 || std::size_t(k) > a.size()) {
    throw std::invalid_argument("invalid range or rank");
  }
  if (a.size() >= std::size_t(mod)) {
    throw std::length_error("length reaches modulus");
  }
  std::vector<int> f(m + 1);
  for (int x : a) {
    if (x < 0 || x > m) {
      throw std::invalid_argument("value outside range");
    }
    ++f[x];
  }
  int z = f[0];
  std::vector<I> choose(z + 1, 1), inv(z + 1), p(z + 1, 1), q(z + 1, 1);
  if (z) {
    inv[1] = 1;
  }
  for (int i = 2; i <= z; ++i) {
    inv[i] = (mod - I(mod / i) * inv[mod % i] % mod) % mod;
  }
  for (int i = 1; i <= z; ++i) {
    choose[i] = choose[i - 1] * (z - i + 1) % mod * inv[i] % mod;
  }
  auto power = [&](I x, int e) {
    I v = 1;
    for (; e; e >>= 1) {
      if (e & 1) {
        v = v * x % mod;
      }
      x = x * x % mod;
    }
    return v;
  };
  I scale = power(power(m, mod - 2), z), answer = 0;
  int lower = 0;
  for (int v = 1; v <= m; ++v) {
    int bound = k - 1 - lower;
    if (bound < 0) {
      break;
    }
    for (int i = 1; i <= z; ++i) {
      p[i] = p[i - 1] * (v - 1) % mod;
      q[i] = q[i - 1] * (m - v + 1) % mod;
    }
    I s = 0;
    for (int i = 0; i <= std::min(z, bound); ++i) {
      s = (s + choose[i] * p[i] % mod * q[z - i]) % mod;
    }
    answer = (answer + s * scale) % mod;
    lower += f[v];
  }
  return int(answer);
}
} // namespace eez::daily
