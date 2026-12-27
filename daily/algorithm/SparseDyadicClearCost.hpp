// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SparseDyadicClearCost.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/SparseDyadicClearCost.hpp.html
#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline std::int64_t sparse_dyadic_clear_cost(int height, const std::vector<std::uint64_t> &a,
                                             std::int64_t empty_cost, std::int64_t unit_cost) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  using U = std::uint64_t;
  using I = std::int64_t;
  if (height < 0 || height > 32 || empty_cost < 0 || unit_cost < 0) {
    throw std::invalid_argument("invalid height or costs");
  }
  U length = U(1) << height;
  auto p = a;
  for (U x : p) {
    if (x >= length) {
      throw std::invalid_argument("position outside domain");
    }
  }
  std::sort(p.begin(), p.end());
  const U cap = static_cast<U>(std::numeric_limits<I>::max()) + 1;
  auto mul = [&](U x, U y) {
    if (!x || !y) {
      return U(0);
    }
    return x > cap / y ? cap : x * y;
  };
  auto rec = [&](auto &&self, U start, U len, int l, int r) -> U {
    if (l == r) {
      return static_cast<U>(empty_cost);
    }
    U whole = mul(mul((U)unit_cost, len), static_cast<U>(r - l));
    if (len == 1 || !whole) {
      return whole;
    }
    U half = len / 2, middle = start + half;
    int m = static_cast<int>(std::lower_bound(p.begin() + l, p.begin() + r, middle) - p.begin());
    U x = self(self, start, half, l, m), y = self(self, middle, half, m, r);
    return std::min(whole, x >= cap - y ? cap : x + y);
  };
  U ans = rec(rec, 0, length, 0, (int)p.size());
  if (ans == cap) {
    throw std::overflow_error("minimum clearing cost");
  }
  return static_cast<I>(ans);
}
} // namespace eez::daily
