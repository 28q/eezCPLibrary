// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SubarrayMinimumSumProductTotal.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/SubarrayMinimumSumProductTotal.hpp.html
#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline int subarray_minimum_sum_product_total(const std::vector<int> &a, int mod = 1000000007) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  if (mod <= 0) {
    throw std::invalid_argument("nonpositive modulus");
  }
  using I = std::int64_t;
  int n = (int)a.size();
  auto norm = [&](I z) {
    z %= mod;
    return z < 0 ? z + mod : z;
  };
  std::vector<I> pre(n + 2);
  I s = 0;
  for (int i = 0; i < n; ++i) {
    s = norm(s + a[i]);
    pre[i + 2] = norm(pre[i + 1] + s);
  }
  std::vector<int> st;
  I ans = 0;
  for (int i = 0; i <= n; ++i) {
    while (!st.empty() && (i == n || a[st.back()] >= a[i])) {
      int k = st.back();
      st.pop_back();
      int p = st.empty() ? -1 : st.back();
      I right = norm(pre[i + 1] - pre[k + 1]), left = norm(pre[k + 1] - pre[p + 1]);
      I all = norm(I(k - p) * right - I(i - k) * left);
      ans = norm(ans + all * norm(a[k]));
    }
    if (i < n) {
      st.push_back(i);
    }
  }
  return int(ans);
}
} // namespace eez::daily
