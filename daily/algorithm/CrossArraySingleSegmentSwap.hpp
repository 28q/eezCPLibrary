// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CrossArraySingleSegmentSwap.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/CrossArraySingleSegmentSwap.hpp.html
#pragma once
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct AlignedSegmentSwap {
  std::int64_t score;
  int row, l, r;
};
inline AlignedSegmentSwap cross_array_single_segment_swap(const std::vector<int> &a,
                                                          const std::vector<int> &b) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  if (a.size() != b.size()) {
    throw std::invalid_argument("different lengths");
  }
  using I = std::int64_t;
  std::array<I, 2> base{}, s{}, best{};
  std::array<int, 2> left{}, sl{}, sr{};
  for (int i = 0; i < (int)a.size(); ++i) {
    base[0] += a[i];
    base[1] += b[i];
    I d = static_cast<I>(b[i]) - a[i];
    for (int j = 0; j < 2; ++j) {
      s[j] += (j ? -d : d);
      if (s[j] > best[j]) {
        best[j] = s[j];
        sl[j] = left[j];
        sr[j] = i + 1;
      }
      if (s[j] < 0) {
        s[j] = 0;
        left[j] = i + 1;
      }
    }
  }
  int win = (base[1] + best[1] > base[0] + best[0]);
  return {base[win] + best[win], win, sl[win], sr[win]};
}
} // namespace eez::daily
