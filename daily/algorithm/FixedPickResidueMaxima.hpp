// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FixedPickResidueMaxima.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/FixedPickResidueMaxima.hpp.html
#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline std::vector<std::optional<std::int64_t>> fixed_pick_residue_maxima(const std::vector<int> &a,
                                                                          int k, int d) {
  using I = std::int64_t;
  using O = std::optional<I>;
  if (a.size() > std::size_t(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  if (k < 0 || k > int(a.size()) || d <= 0) {
    throw std::invalid_argument("invalid count or modulus");
  }
  std::vector<std::vector<O>> v(k + 1, std::vector<O>(d));
  v[0][0] = 0;
  if (k == 0) {
    return v[0];
  }
  int seen = 0;
  for (int x : a) {
    int s = int((I(x) % d + d) % d);
    for (int j = std::min(++seen, k); j >= 1; --j) {
      for (int r = 0; r < d; ++r) {
        if (v[j - 1][r]) {
          auto &z = v[j][int((I(r) + s) % d)];
          I y = *v[j - 1][r] + x;
          if (!z || y > *z) {
            z = y;
          }
        }
      }
    }
  }
  return v[k];
}
} // namespace eez::daily
