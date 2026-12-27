#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/GcdChainSingleErasure.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/GcdChainSingleErasure.hpp.html
#include <algorithm>
#include <cstddef>
#include <limits>
#include <numeric>
#include <optional>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline std::optional<int> gcd_chain_single_erasure(const std::vector<int> &a) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  for (int x : a) {
    if (x <= 0) {
      throw std::invalid_argument("nonpositive value");
    }
  }
  int n = (int)a.size(), last = 0, first = -1;
  for (int i = 0; i + 1 < n; ++i) {
    int h = std::gcd(a[i], a[i + 1]);
    if (last > h) {
      first = i - 1;
      break;
    }
    last = h;
  }
  if (first < 0) {
    return -1;
  }
  for (int d = first; d <= first + 2; ++d) {
    int prior = -1, g = 0;
    bool ok = true;
    for (int i = 0; i < n; ++i) {
      if (i != d) {
        if (prior >= 0) {
          int h = std::gcd(a[prior], a[i]);
          if (g > h) {
            ok = false;
            break;
          }
          g = h;
        }
        prior = i;
      }
    }
    if (ok) {
      return d;
    }
  }
  return std::nullopt;
}
} // namespace eez::daily
