// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AdjacentProductBoundWordCounts.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/AdjacentProductBoundWordCounts.hpp.html
#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline int adjacent_product_bound_word_counts(std::int64_t n, int k, int mod = 1000000007) {
  using I = std::int64_t;
  if (n < 1 || n > 10000000000LL || k < 0 || mod <= 0) {
    throw std::invalid_argument("invalid adjacent-product parameters");
  }
  if (k == 0) {
    return 1 % mod;
  }
  std::vector<I> right, width;
  for (I l = 1; l <= n;) {
    I r = n / (n / l);
    right.push_back(r);
    width.push_back((r - l + 1) % mod);
    l = r + 1;
  }
  int d = int(right.size());
  std::vector<int> end(d), v(d, 1 % mod), pre(d + 1);
  for (int i = 0; i < d; ++i) {
    end[i] = int(std::lower_bound(right.begin(), right.end(), n / right[i]) - right.begin()) + 1;
  }
  for (int step = 1; step < k; ++step) {
    for (int i = 0; i < d; ++i) {
      pre[i + 1] = int((pre[i] + v[i] * width[i]) % mod);
    }
    for (int i = 0; i < d; ++i) {
      v[i] = pre[end[i]];
    }
  }
  I total = 0;
  for (int i = 0; i < d; ++i) {
    total = (total + v[i] * width[i]) % mod;
  }
  return int(total);
}
} // namespace eez::daily
