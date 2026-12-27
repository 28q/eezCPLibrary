// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/StrictPeakExcavationSpectrum.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/StrictPeakExcavationSpectrum.hpp.html
#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline std::vector<std::int64_t> strict_peak_excavation_spectrum(const std::vector<int> &a) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  using I = std::int64_t;
  const int n = (int)a.size();
  const I inf = std::numeric_limits<I>::max();
  std::vector<I> old(n, inf), next(n, inf), out{0};
  auto left = [&](int i) { return i ? std::max<I>(0, static_cast<I>(a[i - 1]) - a[i] + 1) : 0; };
  auto right = [&](int i) {
    return i + 1 < n ? std::max<I>(0, static_cast<I>(a[i + 1]) - a[i] + 1) : 0;
  };
  for (int k = 1; k <= (n + 1) / 2; ++k) {
    std::fill(next.begin(), next.end(), inf);
    I bestfar = inf;
    for (int i = 0; i < n; ++i) {
      if (k == 1) {
        next[i] = left(i) + right(i);
        continue;
      }
      if (i >= 3) {
        bestfar = std::min(bestfar, old[i - 3]);
      }
      if (bestfar != inf) {
        next[i] = bestfar + left(i) + right(i);
      }
      if (i >= 2 && old[i - 2] != inf) {
        I shared = std::min<I>(a[i - 1], static_cast<I>(a[i - 2]) - 1);
        next[i] = std::min(next[i], old[i - 2] + std::max<I>(0, shared - a[i] + 1) + right(i));
      }
    }
    out.push_back(*std::min_element(next.begin(), next.end()));
    old.swap(next);
  }
  return out;
}
} // namespace eez::daily
