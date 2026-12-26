// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OccurrenceSpanPartition.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/OccurrenceSpanPartition.hpp.html
#pragma once
#include "../data-structure/LazySegmentTree.hpp"
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <map>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline std::int64_t occurrence_span_partition(const std::vector<int> &a, int k) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  using I = std::int64_t;
  const int n = (int)a.size();
  if (k < 0 || k > n || (!k && n)) {
    throw std::invalid_argument("invalid number of blocks");
  }
  if (!n) {
    return 0;
  }
  const I inf = std::numeric_limits<I>::max();
  std::map<int, int> last;
  std::vector<int> prev(n, -1);
  for (int i = 0; i < n; ++i) {
    auto it = last.find(a[i]);
    if (it != last.end()) {
      prev[i] = it->second;
    }
    last[a[i]] = i;
  }
  std::vector<I> old(n + 1, inf), now(n + 1, inf);
  old[0] = 0;
  for (int t = 0; t < k; ++t) {
    auto st = make_lazy_segment_tree<I>(
        std::vector<I>(old.begin(), old.end() - 1), inf, [](I x, I y) { return std::min(x, y); },
        [](I f, I v) { return v == std::numeric_limits<I>::max() ? v : v + f; },
        [](I x, I y) { return x + y; });
    std::fill(now.begin(), now.end(), inf);
    for (int i = 0; i < n; ++i) {
      if (prev[i] >= 0) {
        st.apply(0, prev[i] + 1, i - prev[i]);
      }
      now[i + 1] = st.fold(0, i + 1);
    }
    old.swap(now);
  }
  return old[n];
}
} // namespace eez::daily
