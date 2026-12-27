// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ContainedSubarrayTotal.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ContainedSubarrayTotal.hpp.html
#pragma once
#include <array>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
class ContainedSubarrayTotal {
  using U = std::uint64_t;
  using I = std::int64_t;
  std::vector<std::array<U, 3>> p;

public:
  explicit ContainedSubarrayTotal(const std::vector<int> &a) {
    if (a.size() > std::size_t(std::numeric_limits<int>::max() / 2)) {
      throw std::length_error("sequence too long");
    }
    U n = a.size(), absmax = 0;
    for (int x : a) {
      U u = x < 0 ? U(-I(x)) : U(x);
      if (u > absmax) {
        absmax = u;
      }
    }
    if (absmax) {
      U budget = U(std::numeric_limits<I>::max()) / absmax;
      std::array<U, 3> factors{n, n + 1, n + 2};
      for (U div : {2U, 3U}) {
        for (auto &x : factors) {
          if (x % div == 0) {
            x /= div;
            break;
          }
        }
      }
      for (U x : factors) {
        if (x && x > budget) {
          throw std::length_error("exact output may exceed int64");
        }
        if (x) {
          budget /= x;
        }
      }
    }
    p.push_back({});
    for (U i = 0; i < n; ++i) {
      auto z = p.back();
      U w = U(I(a[i]));
      z[0] += w;
      z[1] += i * w;
      z[2] += i * i * w;
      p.push_back(z);
    }
  }
  I total(int l, int r) const {
    if (l < 0 || r < l || std::size_t(r) >= p.size()) {
      throw std::out_of_range("invalid range");
    }
    U a = U(l), b = U(r);
    std::array<U, 3> s;
    for (int j = 0; j < 3; ++j) {
      s[j] = p[r][j] - p[l][j];
    }
    U x = (1 - a) * b * s[0] + (b + a - 1) * s[1] - s[2];
    return std::bit_cast<I>(x);
  }
};
} // namespace eez::daily
