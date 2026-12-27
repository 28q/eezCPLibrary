// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IndependentExamPrefixDrops.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/IndependentExamPrefixDrops.hpp.html
#pragma once
#include <algorithm>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline std::vector<int> independent_exam_prefix_drops(const std::vector<int> &a,
                                                      std::int64_t budget) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  using I = std::int64_t;
  if (budget < 0) {
    throw std::invalid_argument("negative budget");
  }
  for (int x : a) {
    if (x < 0) {
      throw std::invalid_argument("negative duration");
    }
  }
  auto keys = a;
  std::sort(keys.begin(), keys.end());
  keys.erase(std::unique(keys.begin(), keys.end()), keys.end());
  int n = (int)a.size(), m = (int)keys.size();
  std::vector<int> counts(m + 1), freq(m), out(n);
  std::vector<I> sums(m + 1);
  for (int i = 0; i < n; ++i) {
    I cap = budget - a[i];
    if (cap < 0) {
      out[i] = -1;
    } else {
      int key = 0, kept = 0;
      for (int t = (int)std::bit_floor(static_cast<unsigned>(m)); t; t /= 2) {
        int j = key + t;
        if (j <= m && sums[j] <= cap) {
          key = j;
          cap -= sums[j];
          kept += counts[j];
        }
      }
      if (key < m && keys[key] > 0) {
        kept += static_cast<int>(std::min<I>(freq[key], cap / keys[key]));
      }
      out[i] = i - kept;
    }
    int key = (int)(std::lower_bound(keys.begin(), keys.end(), a[i]) - keys.begin());
    ++freq[key];
    for (int j = key + 1; j <= m; j += j & -j) {
      sums[j] += a[i];
      ++counts[j];
    }
  }
  return out;
}
} // namespace eez::daily
