// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OrderedNumeralConcatenationTotals.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/OrderedNumeralConcatenationTotals.hpp.html
#pragma once
#include <cstddef>
#include <cstdint>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline std::vector<int> ordered_numeral_concatenation_totals(const std::vector<int> &a,
                                                             int radix = 10, int mod = 998244353) {
  if (radix < 2 || mod < 1) {
    throw std::invalid_argument("invalid radix or modulus");
  }
  using I = std::int64_t;
  I sum = 0, count = 0;
  std::vector<int> ans;
  for (int x : a) {
    if (x < 0) {
      throw std::invalid_argument("negative numeral");
    }
    I scale = radix % mod;
    for (int v = x; v >= radix; v /= radix) {
      scale = scale * radix % mod;
    }
    ans.push_back(int((sum * scale % mod + count * x) % mod));
    sum = (sum + x) % mod;
    count = (count + 1) % mod;
  }
  return ans;
}
} // namespace eez::daily
