#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MajorityDistrictPartition.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/MajorityDistrictPartition.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <set>
#include <stdexcept>
#include <tuple>
#include <vector>

namespace eez::daily {
struct MajorityDistrictPlan {
  int failed;
  std::vector<int> ends;
};
inline MajorityDistrictPlan majority_district_partition(const std::vector<int> &a, int k) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  if (k <= 0) {
    throw std::invalid_argument("positive width required");
  }
  int n = static_cast<int>(a.size());
  std::vector<std::int64_t> pref(n + 1);
  std::vector<int> d(n + 1), parent(n + 1);
  using E = std::tuple<int, std::int64_t, int>;
  std::set<E> set{{0, 0, 0}};
  for (int i = 1; i <= n; ++i) {
    pref[i] = pref[i - 1] + a[i - 1];
    int gone = i - k - 1;
    if (gone >= 0) {
      set.erase({d[gone], pref[gone], gone});
    }
    auto [cost, s, j] = *set.begin();
    d[i] = cost + (pref[i] <= s);
    parent[i] = j;
    set.emplace(d[i], pref[i], i);
  }
  std::vector<int> ends;
  for (int i = n; i; i = parent[i]) {
    ends.push_back(i);
  }
  std::reverse(ends.begin(), ends.end());
  return {d[n], ends};
}
} // namespace eez::daily
