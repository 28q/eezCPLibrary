// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoGlobalHoleReplacements.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/TwoGlobalHoleReplacements.hpp.html
#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct TwoHoleFill {
  std::int64_t difference = 0;
  int low = 1, high = 1;
  std::vector<int> values;
};
inline TwoHoleFill two_global_hole_replacements(const std::vector<int> &a) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  using I = std::int64_t;
  const int n = int(a.size());
  I m = std::numeric_limits<int>::max(), M = 0, fixed = 0;
  for (int i = 0; i < n; ++i) {
    if (a[i] == -1) {
      continue;
    }
    if (a[i] <= 0) {
      throw std::invalid_argument("nonpositive known value");
    }
    if (i && a[i - 1] != -1) {
      fixed = std::max<I>(fixed, std::llabs(I(a[i]) - a[i - 1]));
    }
    if ((i && a[i - 1] == -1) || (i + 1 < n && a[i + 1] == -1)) {
      m = std::min<I>(m, a[i]);
      M = std::max<I>(M, a[i]);
    }
  }
  TwoHoleFill out;
  out.values = a;
  if (!M) {
    for (auto &v : out.values) {
      if (v == -1) {
        v = 1;
      }
    }
    out.difference = fixed;
    return out;
  }
  auto solve = [&](I D, bool save) {
    I x = std::min(M, m + D), y = std::max(x, M - D);
    if (save) {
      out.low = int(x);
      out.high = int(y);
    }
    for (int l = 0; l < n;) {
      if (a[l] != -1) {
        ++l;
        continue;
      }
      int r = l + 1;
      while (r < n && a[r] == -1) {
        ++r;
      }
      auto fit = [&](int pos, I v) {
        return pos < 0 || pos == n || std::llabs(I(a[pos]) - v) <= D;
      };
      I first = x, last = x;
      if (fit(l - 1, x) && fit(r, x)) {
      } else if (fit(l - 1, y) && fit(r, y)) {
        first = last = y;
      } else if (r - l >= 2 && y - x <= D && fit(l - 1, x) && fit(r, y)) {
        last = y;
      } else if (r - l >= 2 && y - x <= D && fit(l - 1, y) && fit(r, x)) {
        first = y;
      } else {
        return false;
      }
      if (save) {
        std::fill(out.values.begin() + l, out.values.begin() + r, int(first));
        out.values[r - 1] = int(last);
      }
      l = r;
    }
    return true;
  };
  I lo = fixed, hi = std::max(fixed, M - m);
  while (lo < hi) {
    I mid = lo + (hi - lo) / 2;
    if (solve(mid, false)) {
      hi = mid;
    } else {
      lo = mid + 1;
    }
  }
  solve(lo, true);
  out.difference = lo;
  return out;
}
} // namespace eez::daily
