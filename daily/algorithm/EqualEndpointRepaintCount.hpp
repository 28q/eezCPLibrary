#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EqualEndpointRepaintCount.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/EqualEndpointRepaintCount.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <map>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline int equal_endpoint_repaint_count(const std::vector<int> &a, int mod) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  if (mod <= 0) {
    throw std::invalid_argument("positive modulus required");
  }
  std::map<int, int> last;
  int total = 1 % mod;
  for (std::size_t i = 0; i < a.size(); ++i) {
    if (i && a[i] == a[i - 1]) {
      continue;
    }
    auto &old = last[a[i]];
    total = static_cast<int>((std::int64_t(total) + old) % mod);
    old = total;
  }
  return total;
}
} // namespace eez::daily
