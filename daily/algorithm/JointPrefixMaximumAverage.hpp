// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/JointPrefixMaximumAverage.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/JointPrefixMaximumAverage.hpp.html
#pragma once
#include "../math/RationalCompare.hpp"
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct JointPrefixAverage {
  int first, second;
  std::int64_t sum;
};
inline std::optional<JointPrefixAverage> joint_prefix_maximum_average(const std::vector<int> &a,
                                                                      const std::vector<int> &b) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  if (b.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  if (a.empty() || b.empty()) {
    return std::nullopt;
  }
  using I = std::int64_t;
  struct P {
    int j;
    I s;
  };
  std::vector<P> hull;
  I sum = 0;
  for (int j = 1; j <= (int)b.size(); ++j) {
    sum += b[j - 1];
    P q{j, sum};
    while (hull.size() >= 2) {
      auto u = hull[hull.size() - 2], v = hull.back();
      if (rational_compare(v.s - u.s, v.j - u.j, q.s - v.s, q.j - v.j) < 1) {
        hull.pop_back();
      } else {
        break;
      }
    }
    hull.push_back(q);
  }
  std::optional<JointPrefixAverage> best;
  sum = 0;
  for (int i = 1; i <= (int)a.size(); ++i) {
    sum += a[i - 1];
    int lo = 0, hi = int(hull.size()) - 1;
    while (lo < hi) {
      int m = lo + (hi - lo) / 2;
      auto u = hull[m], v = hull[m + 1];
      if (rational_compare(sum + u.s, i + u.j, sum + v.s, i + v.j) < 0) {
        lo = m + 1;
      } else {
        hi = m;
      }
    }
    auto q = hull[lo];
    I cur = sum + q.s;
    if (!best || rational_compare(cur, i + q.j, best->sum, best->first + best->second) > 0) {
      best = JointPrefixAverage{i, q.j, cur};
    }
  }
  return best;
}
} // namespace eez::daily
