#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OneEditBalancedCuts.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/OneEditBalancedCuts.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <map>
#include <numeric>
#include <optional>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct OneEditBalancedCutsResult {
  int cuts;
  std::optional<int> position;
};
// Counts nontrivial cuts of the full array into two parts of equal sum.
inline OneEditBalancedCutsResult one_edit_balanced_cuts(const std::vector<int> &a,
                                                        int replacement) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("too many values");
  }
  const int n = static_cast<int>(a.size());
  const auto total = std::accumulate(a.begin(), a.end(), std::int64_t{0});
  std::vector<std::int64_t> balance;
  std::map<std::int64_t, int> left, right;
  std::int64_t pref = 0;
  for (int i = 0; i + 1 < n; ++i) {
    pref += a[i];
    balance.push_back(pref - (total - pref));
    ++right[balance.back()];
  }
  const auto count = [](const auto &m, std::int64_t x) {
    auto it = m.find(x);
    return it == m.end() ? 0 : it->second;
  };
  OneEditBalancedCutsResult ans{count(right, 0), std::nullopt};
  for (int i = 0; i < n; ++i) {
    const auto d = std::int64_t(replacement) - a[i];
    const int v = count(left, d) + count(right, -d);
    if (v > ans.cuts) {
      ans = {v, i};
    }
    if (i + 1 < n) {
      ++left[balance[i]];
      --right[balance[i]];
    }
  }
  return ans;
}
} // namespace eez::daily
