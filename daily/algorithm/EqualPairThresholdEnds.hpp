// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EqualPairThresholdEnds.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/EqualPairThresholdEnds.hpp.html
#pragma once
#include <cstddef>
#include <cstdint>
#include <limits>
#include <map>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct EqualPairWindows {
  std::vector<int> first_end;
  std::int64_t count = 0;
};
inline EqualPairWindows equal_pair_threshold_ends(const std::vector<int> &a, std::int64_t k) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  if (k < 0) {
    throw std::invalid_argument("negative pair quota");
  }
  const int n = int(a.size());
  EqualPairWindows out{std::vector<int>(n, -1), 0};
  int r = 0;
  std::int64_t pairs = 0;
  std::map<int, int> freq;
  for (int l = 0; l < n; ++l) {
    while (r < n && (r == l || pairs < k)) {
      pairs += freq[a[r]]++;
      ++r;
    }
    if (pairs >= k) {
      out.first_end[l] = r;
      out.count += n - r + 1;
    }
    pairs -= --freq[a[l]];
  }
  return out;
}
} // namespace eez::daily
