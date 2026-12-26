#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RampedAdditionMexTimeline.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/RampedAdditionMexTimeline.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline std::vector<int> ramped_addition_mex_timeline(const std::vector<int> &a, int rounds) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  if (rounds < 0) {
    throw std::invalid_argument("negative rounds");
  }
  if (rounds > std::numeric_limits<int>::max() / 2) {
    throw std::length_error("too many rounds");
  }
  int n = static_cast<int>(a.size());
  std::vector<std::vector<int>> seen(rounds + 1);
  for (int i = 1; i <= n; ++i) {
    auto x = std::int64_t(a[i - 1]);
    auto l = std::max<std::int64_t>(1, x < 0 ? (-x + i - 1) / i : 1);
    for (auto j = l; j <= rounds && x + j * i < n; ++j) {
      seen[j].push_back(static_cast<int>(x + j * i));
    }
  }
  std::vector<int> last(n, -1), out;
  for (int j = 1; j <= rounds; ++j) {
    for (int v : seen[j]) {
      last[v] = j;
    }
    int m = 0;
    while (m < n && last[m] == j) {
      ++m;
    }
    out.push_back(m);
  }
  return out;
}
} // namespace eez::daily
