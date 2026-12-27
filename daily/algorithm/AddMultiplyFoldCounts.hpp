// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AddMultiplyFoldCounts.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/AddMultiplyFoldCounts.hpp.html
#pragma once
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline std::vector<int> add_multiply_fold_counts(const std::vector<int> &a, int m,
                                                 int count_mod = 998244353) {
  using I = std::int64_t;
  if (a.empty() || m < 1 || count_mod < 1) {
    throw std::invalid_argument("empty values or nonpositive modulus");
  }
  if (a.size() > std::size_t(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("fold too long");
  }
  auto norm = [&](int x) { return int((I(x) % m + m) % m); };
  std::vector<int> v(m);
  v[norm(a[0])] = 1 % count_mod;
  for (std::size_t i = 1; i < a.size(); ++i) {
    int x = norm(a[i]);
    std::vector<int> w(m);
    for (int r = 0; r < m; ++r) {
      for (int t : {int((I(r) + x) % m), int(I(r) * x % m)}) {
        w[t] = int((I(w[t]) + v[r]) % count_mod);
      }
    }
    v.swap(w);
  }
  return v;
}
} // namespace eez::daily
