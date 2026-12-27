// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/WeightedDrawDistinctTypes.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/WeightedDrawDistinctTypes.hpp.html
#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline std::vector<int> weighted_draw_distinct_types(const std::vector<int> &a, int k, int cap) {
  using I = std::int64_t;
  constexpr int M = 998244353;
  if (a.size() > std::size_t(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("too many weights");
  }
  if (k < 0 || k > 300 || cap < 0 || cap > std::min(k, int(a.size()))) {
    throw std::invalid_argument("invalid draws or support cap");
  }
  I total = 0;
  for (int x : a) {
    if (x < 0) {
      throw std::invalid_argument("negative weight");
    }
    total = (total + x) % M;
  }
  if (!total) {
    throw std::invalid_argument("zero or noninvertible weight sum");
  }
  auto pow = [](I a, int e) {
    I z = 1;
    for (; e; e /= 2, a = a * a % M) {
      if (e % 2) {
        z = z * a % M;
      }
    }
    return z;
  };
  std::vector<int> inv(k + 1), f(k + 1, 1);
  if (k) {
    inv[1] = 1;
  }
  for (int i = 1; i <= k; ++i) {
    if (i > 1) {
      inv[i] = int(M - I(M / i) * inv[M % i] % M);
    }
    f[i] = int(I(f[i - 1]) * i % M);
  }
  std::vector<std::vector<int>> v(cap + 1, std::vector<int>(k + 1));
  v[0][0] = 1;
  int done = 0;
  for (int x : a) {
    if (!x) {
      continue;
    }
    std::vector<I> contrib(k + 1, 1);
    for (int t = 1; t <= k; ++t) {
      contrib[t] = contrib[t - 1] * x % M * inv[t] % M;
    }
    for (int j = std::min(++done, cap); j >= 1; --j) {
      for (int t = 1; t <= k; ++t) {
        for (int r = 0; r <= k - t; ++r) {
          if (v[j - 1][r]) {
            v[j][r + t] = int((v[j][r + t] + v[j - 1][r] * contrib[t]) % M);
          }
        }
      }
    }
  }
  I norm = I(f[k]) * pow(pow(total, M - 2), k) % M;
  std::vector<int> out(cap + 1);
  for (int j = 0; j <= cap; ++j) {
    out[j] = int(v[j][k] * norm % M);
  }
  return out;
}
} // namespace eez::daily
