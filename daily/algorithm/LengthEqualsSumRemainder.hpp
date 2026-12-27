// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LengthEqualsSumRemainder.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/LengthEqualsSumRemainder.hpp.html
#pragma once
#include <cstddef>
#include <cstdint>
#include <limits>
#include <map>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct LengthRemainderCounts {
  std::int64_t total;
  std::vector<int> ending;
};
inline LengthRemainderCounts length_equals_sum_remainder(const std::vector<int> &a, int k) {
  using I = std::int64_t;
  if (k <= 0) {
    throw std::invalid_argument("nonpositive modulus");
  }
  if (a.size() > std::size_t(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  int n = int(a.size());
  std::vector<int> pre(n + 1);
  std::map<int, int> f;
  LengthRemainderCounts q{0, {}};
  for (int j = 1; j <= n; ++j) {
    ++f[pre[j - 1]];
    if (j >= k) {
      auto it = f.find(pre[j - k]);
      if (!--it->second) {
        f.erase(it);
      }
    }
    I r = (I(pre[j - 1]) + a[j - 1] - 1) % k;
    pre[j] = int(r < 0 ? r + k : r);
    auto it = f.find(pre[j]);
    int c = it == f.end() ? 0 : it->second;
    q.ending.push_back(c);
    q.total += c;
  }
  return q;
}
} // namespace eez::daily
