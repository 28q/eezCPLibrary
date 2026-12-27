// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TouchingSiteReaches.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/TouchingSiteReaches.hpp.html
#pragma once
#include <array>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <map>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct TouchingSiteCounts {
  std::int64_t total;
  std::vector<int> ending;
};
inline TouchingSiteCounts touching_site_reaches(const std::vector<std::array<int, 3>> &sites) {
  using I = std::int64_t;
  if (sites.size() > std::size_t(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("too many sites");
  }
  TouchingSiteCounts z{0, {}};
  std::map<I, int> f;
  int prev = std::numeric_limits<int>::min();
  for (auto [x, l, r] : sites) {
    if (l < 0 || r < 0 || x < prev) {
      throw std::invalid_argument("invalid sorted reaches");
    }
    prev = x;
    auto it = f.find(I(x) - l);
    int count = it == f.end() ? 0 : it->second;
    z.total += count;
    z.ending.push_back(count);
    ++f[I(x) + r];
  }
  return z;
}
} // namespace eez::daily
