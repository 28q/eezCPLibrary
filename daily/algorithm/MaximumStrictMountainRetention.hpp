#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MaximumStrictMountainRetention.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/MaximumStrictMountainRetention.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline std::optional<std::vector<int>>
maximum_strict_mountain_retention(const std::vector<int> &a) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  int n = static_cast<int>(a.size());
  std::vector<int> len(n), dec(n), prev(n, -1), next(n, -1);
  auto pass = [&](bool reverse, std::vector<int> &size, std::vector<int> &parent) {
    std::vector<int> vals, where;
    for (int t = 0; t < n; ++t) {
      int i = reverse ? n - 1 - t : t;
      auto p = static_cast<int>(std::lower_bound(vals.begin(), vals.end(), a[i]) - vals.begin());
      size[i] = p + 1;
      if (p) {
        parent[i] = where[p - 1];
      }
      if (p == static_cast<int>(vals.size())) {
        vals.push_back(a[i]);
        where.push_back(i);
      } else {
        vals[p] = a[i];
        where[p] = i;
      }
    }
  };
  pass(false, len, prev);
  pass(true, dec, next);
  int peak = -1;
  for (int i = 0; i < n; ++i) {
    if (len[i] > 1 && dec[i] > 1 && (peak == -1 || len[i] + dec[i] > len[peak] + dec[peak])) {
      peak = i;
    }
  }
  if (peak < 0) {
    return std::nullopt;
  }
  std::vector<int> out;
  for (int i = peak; i >= 0; i = prev[i]) {
    out.push_back(i);
  }
  std::reverse(out.begin(), out.end());
  for (int i = next[peak]; i >= 0; i = next[i]) {
    out.push_back(i);
  }
  return out;
}
} // namespace eez::daily
