// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RequiredInsertVariation.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/RequiredInsertVariation.hpp.html
#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline std::int64_t required_insert_variation(const std::vector<int> &a,
                                              const std::vector<int> &extra) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  using I = std::int64_t;
  auto dist = [](I a, I b) { return a < b ? b - a : a - b; };
  I ans = 0;
  for (std::size_t i = 1; i < a.size(); ++i) {
    ans += dist(a[i], a[i - 1]);
  }
  if (extra.empty()) {
    return ans;
  }
  auto [l, h] = std::minmax_element(extra.begin(), extra.end());
  if (a.empty()) {
    return dist(*l, *h);
  }
  auto [u, v] = std::minmax_element(a.begin(), a.end());
  if (*l < *u) {
    ans += std::min({dist(*l, a[0]), dist(*l, a.back()), 2 * dist(*l, *u)});
  }
  if (*h > *v) {
    ans += std::min({dist(*h, a[0]), dist(*h, a.back()), 2 * dist(*h, *v)});
  }
  return ans;
}
} // namespace eez::daily
