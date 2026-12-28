// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EqualEndpointsInteriorSums.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/EqualEndpointsInteriorSums.hpp.html
#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>
#include <map>
#include <utility>
namespace eez::daily {
inline std::vector<int> equal_endpoints_interior_sums(const std::vector<int> &a) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  int n = int(a.size());
  std::vector<std::int64_t> p(n + 1);
  std::vector<int> out(n);
  std::map<std::pair<int, std::int64_t>, int> cnt;
  for (int r = 0; r < n; ++r) {
    p[r + 1] = p[r] + a[r];
    if (r >= 2) {
      ++cnt[{a[r - 2], p[r - 1]}];
    }
    auto it = cnt.find({a[r], p[r] - a[r]});
    if (it != cnt.end()) {
      out[r] = it->second;
    }
  }
  return out;
}
} // namespace eez::daily
