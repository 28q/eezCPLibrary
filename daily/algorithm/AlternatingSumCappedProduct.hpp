// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AlternatingSumCappedProduct.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/AlternatingSumCappedProduct.hpp.html
#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>
#include <optional>
namespace eez::daily {
inline std::optional<int> alternating_sum_capped_product(const std::vector<int> &a, std::int64_t k,
                                                         int limit) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  if (limit < 0) {
    throw std::invalid_argument("negative limit");
  }
  if (limit > std::numeric_limits<int>::max() - 2) {
    throw std::length_error("limit too large");
  }
  std::int64_t S = 0;
  for (int v : a) {
    if (v < 0) {
      throw std::invalid_argument("negative entry");
    }
    S += v;
  }
  if (a.empty() || k < -S || k > S) {
    return std::nullopt;
  }
  if (2 * S + 1 > std::numeric_limits<int>::max()) {
    throw std::length_error("sum too large");
  }
  int P = limit + 2;
  std::size_t w = (2 * S + 64) / 64;
  using W = std::uint64_t;
  std::vector<W> dp;
  if (std::size_t(P) > dp.max_size() / 2 / w) {
    throw std::length_error("table too large");
  }
  dp.resize(2 * std::size_t(P) * w);
  auto off = [&](int p, int par) { return (std::size_t(2) * p + par) * w; };
  for (int v : a) {
    auto nx = dp;
    std::size_t x = std::size_t(S + v);
    nx[off(std::min(v, P - 1), 1) + x / 64] |= W(1) << (x % 64);
    std::size_t whole = v / 64;
    int b = v % 64;
    for (int p = 0; p < P; ++p) {
      for (int par = 0; par < 2; ++par) {
        int q = int(std::min<std::int64_t>(P - 1, std::int64_t(p) * v));
        auto src = off(p, par), dst = off(q, 1 - par);
        for (std::size_t i = 0; i < w; ++i) {
          W z = dp[src + i];
          if (!z) {
            continue;
          }
          if (!par && i + whole < w) {
            auto j = i + whole;
            nx[dst + j] |= z << b;
            if (b && j + 1 < w) {
              nx[dst + j + 1] |= z >> (64 - b);
            }
          } else if (par && i >= whole) {
            auto j = i - whole;
            nx[dst + j] |= z >> b;
            if (b && j) {
              nx[dst + j - 1] |= z << (64 - b);
            }
          }
        }
      }
    }
    dp.swap(nx);
  }
  std::size_t x = std::size_t(S + k);
  for (int p = limit; p >= 0; --p) {
    if (((dp[off(p, 0) + x / 64] | dp[off(p, 1) + x / 64]) >> (x % 64)) & 1u) {
      return p;
    }
  }
  return std::nullopt;
}
} // namespace eez::daily
