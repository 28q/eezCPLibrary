// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ConcatenatedProgressionResidue.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ConcatenatedProgressionResidue.hpp.html
#pragma once
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>

namespace eez::daily {
inline std::uint32_t concatenated_progression_residue(std::uint64_t count, std::uint64_t first,
                                                      std::uint64_t step, std::uint32_t mod,
                                                      int radix = 10) {
  using U = std::uint64_t;
  using Mat = std::array<std::array<U, 3>, 3>;
  if (!mod || radix < 2) {
    throw std::invalid_argument("invalid radix or modulus");
  }
  if (!count) {
    return 0;
  }
  if (step && (count - 1) > (std::numeric_limits<U>::max() - first) / step) {
    throw std::overflow_error("term exceeds uint64");
  }
  auto mul = [&](const Mat &a, const Mat &b) {
    Mat c{};
    for (int i = 0; i < 3; ++i) {
      for (int k = 0; k < 3; ++k) {
        for (int j = 0; j < 3; ++j) {
          c[i][j] = (c[i][j] + (a[i][k] * b[k][j]) % mod) % mod;
        }
      }
    }
    return c;
  };
  U ans = 0, cur = first, base = U(radix), bound = U(radix) - 1, scale = base % mod;
  while (count) {
    while (cur > bound) {
      bound = bound > (std::numeric_limits<U>::max() - (base - 1)) / base
                  ? std::numeric_limits<U>::max()
                  : bound * base + base - 1;
      scale = scale * base % mod;
    }
    U skip = count;
    if (step) {
      U k = (bound - cur) / step;
      if (k < count - 1) {
        skip = k + 1;
      }
    }
    Mat m{{{scale, 1 % mod, 0}, {0, 1 % mod, step % mod}, {0, 0, 1 % mod}}},
        acc{{{1 % mod, 0, 0}, {0, 1 % mod, 0}, {0, 0, 1 % mod}}};
    for (U e = skip; e; e >>= 1) {
      if (e & 1) {
        acc = mul(acc, m);
      }
      m = mul(m, m);
    }
    ans = ((acc[0][0] * ans % mod + acc[0][1] * (cur % mod) % mod) % mod + acc[0][2]) % mod;
    count -= skip;
    if (count) {
      cur += step * skip;
    }
  }
  return std::uint32_t(ans);
}
} // namespace eez::daily
