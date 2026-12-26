#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MaximumMinimumMexPartition.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/MaximumMinimumMexPartition.hpp.html
#include <algorithm>
#include <cstddef>
#include <limits>
#include <optional>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct MinimumMexPlan {
  int mex;
  std::vector<int> ends;
};
inline std::optional<MinimumMexPlan> maximum_minimum_mex_partition(const std::vector<int> &a,
                                                                   int k) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  if (k <= 0) {
    throw std::invalid_argument("nonpositive segment count");
  }
  int n = (int)a.size();
  if (k > n) {
    return std::nullopt;
  }
  auto blocks = [&](int x, std::vector<int> *record) {
    std::vector<int> seen(x, -1);
    int s = 0, distinct = 0;
    for (int i = 0; i < n; ++i) {
      int v = a[i];
      if (v >= 0 && v < x && seen[v] != s) {
        seen[v] = s;
        ++distinct;
      }
      if (distinct == x) {
        if (record && s < k - 1) {
          record->push_back(i + 1);
        }
        ++s;
        distinct = 0;
        if (s == k) {
          break;
        }
      }
    }
    return s;
  };
  int l = 0, r = n / k + 1;
  while (r - l > 1) {
    int mid = l + (r - l) / 2;
    if (blocks(mid, nullptr) >= k) {
      l = mid;
    } else {
      r = mid;
    }
  }
  MinimumMexPlan ans{l, {}};
  blocks(l, &ans.ends);
  ans.ends.push_back(n);
  return ans;
}
} // namespace eez::daily
