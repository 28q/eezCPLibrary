#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DeferredTrapSkippedCosts.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/DeferredTrapSkippedCosts.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <limits>
#include <numeric>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct TrapSkipPlan {
  std::int64_t cost;
  std::vector<int> skipped;
};
inline TrapSkipPlan deferred_trap_skipped_costs(const std::vector<int> &a, int k) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  if (k < 0) {
    throw std::invalid_argument("negative skip budget");
  }
  using L = std::int64_t;
  int n = (int)a.size();
  k = std::min(k, n);
  using E = std::pair<L, int>;
  std::vector<E> v;
  for (int i = 0; i < n; ++i) {
    v.emplace_back(L(a[i]) - (n - i - 1), i);
  }
  std::sort(v.begin(), v.end(), std::greater<E>());
  L base = std::accumulate(a.begin(), a.end(), L(0)), saved = 0, best = base;
  int used = 0;
  for (int s = 1; s <= k; ++s) {
    saved += v[s - 1].first;
    L c = base - saved - L(s) * (s - 1) / 2;
    if (c < best) {
      best = c;
      used = s;
    }
  }
  std::vector<int> ids;
  for (int i = 0; i < used; ++i) {
    ids.push_back(v[i].second);
  }
  std::sort(ids.begin(), ids.end());
  return {best, ids};
}
} // namespace eez::daily
