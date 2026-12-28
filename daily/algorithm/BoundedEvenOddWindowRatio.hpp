// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BoundedEvenOddWindowRatio.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/BoundedEvenOddWindowRatio.hpp.html
#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>
namespace eez::daily {
inline std::vector<int> bounded_even_odd_window_ratio(const std::vector<int> &a, int numer,
                                                      int denom) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  if (numer < 0 || denom <= 0) {
    throw std::invalid_argument("invalid ratio");
  }
  int n = int(a.size());
  std::vector<std::int64_t> p(n + 1);
  for (int i = 0; i < n; ++i) {
    p[i + 1] = p[i] + (a[i] % 2 ? -std::int64_t(numer) : denom);
  }
  auto x = p;
  std::sort(x.begin(), x.end());
  x.erase(std::unique(x.begin(), x.end()), x.end());
  std::vector<int> f(x.size() + 1), out(n);
  for (int i = 0; i <= n; ++i) {
    int r = int(std::lower_bound(x.begin(), x.end(), p[i]) - x.begin()) + 1;
    int less = 0;
    for (int j = r - 1; j; j -= j & -j) {
      less += f[j];
    }
    if (i) {
      out[i - 1] = i - less;
    }
    for (std::size_t j = r; j < f.size(); j += j & -j) {
      ++f[j];
    }
  }
  return out;
}
} // namespace eez::daily
