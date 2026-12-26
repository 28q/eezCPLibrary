#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LexicographicPrefixPurchase.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/LexicographicPrefixPurchase.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline std::vector<std::uint64_t> lexicographic_prefix_purchase(const std::vector<int> &a,
                                                                std::uint64_t budget) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  int n = static_cast<int>(a.size());
  std::vector<int> last;
  for (int i = n - 1; i >= 0; --i) {
    if (a[i] <= 0) {
      throw std::invalid_argument("positive prices required");
    }
    if (last.empty() || a[i] < a[last.back()]) {
      last.push_back(i);
    }
  }
  std::reverse(last.begin(), last.end());
  std::vector<std::uint64_t> out(n);
  int l = 0, prev = 0;
  std::uint64_t count = std::numeric_limits<std::uint64_t>::max();
  for (int r : last) {
    auto delta = static_cast<unsigned>(a[r] - prev);
    count = std::min(count, budget / delta);
    budget -= count * delta;
    std::fill(out.begin() + l, out.begin() + r + 1, count);
    l = r + 1;
    prev = a[r];
  }
  return out;
}
} // namespace eez::daily
