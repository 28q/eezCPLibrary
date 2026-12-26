#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AdjacentSumLuckyLabels.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/AdjacentSumLuckyLabels.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <map>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct LuckyAdjacentSumPlan {
  int count;
  std::vector<std::int64_t> values;
};
inline LuckyAdjacentSumPlan adjacent_sum_lucky_labels(const std::vector<int> &a,
                                                      const std::vector<int> &targets) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  auto t = targets;
  std::sort(t.begin(), t.end());
  t.erase(std::unique(t.begin(), t.end()), t.end());
  std::map<std::int64_t, int> cnt;
  std::int64_t offset = 0, initial = 0;
  int best = 0, n = static_cast<int>(a.size()) + 1;
  for (int i = 0; i < n; ++i) {
    for (int v : t) {
      auto x = (i % 2 ? offset - v : v - offset);
      int c = ++cnt[x];
      if (c > best) {
        best = c;
        initial = x;
      }
    }
    if (i + 1 < n) {
      offset = a[i] - offset;
    }
  }
  std::vector<std::int64_t> values(n);
  values[0] = initial;
  for (int i = 1; i < n; ++i) {
    values[i] = a[i - 1] - values[i - 1];
  }
  return {best, values};
}
} // namespace eez::daily
