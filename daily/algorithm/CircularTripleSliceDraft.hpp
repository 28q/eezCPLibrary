#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CircularTripleSliceDraft.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/CircularTripleSliceDraft.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline std::int64_t circular_triple_slice_draft(const std::vector<int> &a) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  int n = static_cast<int>(a.size());
  if (n % 3) {
    throw std::invalid_argument("length not divisible by 3");
  }
  if (!n) {
    return 0;
  }
  int k = n / 3;
  auto line = [&](int l, int r) {
    constexpr auto neg = std::numeric_limits<std::int64_t>::min();
    std::vector<std::int64_t> prev(k + 1, neg), old = prev, now = prev;
    prev[0] = old[0] = 0;
    for (int i = l; i < r; ++i) {
      now = prev;
      for (int j = 1; j <= k; ++j) {
        if (old[j - 1] != neg) {
          now[j] = std::max(now[j], old[j - 1] + a[i]);
        }
      }
      old.swap(prev);
      prev.swap(now);
    }
    return prev[k];
  };
  return std::max(line(0, n - 1), line(1, n));
}
} // namespace eez::daily
