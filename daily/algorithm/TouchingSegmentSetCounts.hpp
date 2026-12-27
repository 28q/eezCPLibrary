// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TouchingSegmentSetCounts.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/TouchingSegmentSetCounts.hpp.html
#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline std::vector<int> touching_segment_set_counts(int n, int kmax) {
  using I = std::int64_t;
  constexpr int mod = 1000000007;
  if (n < 0 || kmax < 0) {
    throw std::invalid_argument("negative size");
  }
  if (kmax > std::numeric_limits<int>::max() / 2) {
    throw std::length_error("too many output values");
  }
  int k = std::min(kmax, std::max(0, n - 1));
  std::vector<int> ans(kmax + 1);
  ans[0] = 1;
  if (k == 0) {
    return ans;
  }
  if (I(n) + k - 1 >= mod) {
    throw std::length_error("factorials exceed modulus");
  }
  int m = n + k - 1;
  std::vector<I> f(m + 1, 1), iv(m + 1);
  for (int i = 1; i <= m; ++i) {
    f[i] = f[i - 1] * i % mod;
  }
  I x = f[m], z = 1;
  for (int p = mod - 2; p; p >>= 1) {
    if (p & 1) {
      z = z * x % mod;
    }
    x = x * x % mod;
  }
  iv[m] = z;
  for (int i = m; i >= 1; --i) {
    iv[i - 1] = iv[i] * i % mod;
  }
  for (int j = 1; j <= k; ++j) {
    ans[j] = int(f[n + j - 1] * iv[2 * j] % mod * iv[n - j - 1] % mod);
  }
  return ans;
}
} // namespace eez::daily
