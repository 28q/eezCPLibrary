#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CyclicIncreasingDayVacation.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/CyclicIncreasingDayVacation.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct CyclicVacationPlan {
  std::int64_t reward;
  int month, day;
};
inline CyclicVacationPlan cyclic_increasing_day_vacation(const std::vector<int> &a,
                                                         std::int64_t days) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  using L = std::int64_t;
  auto tri = [](L x) { return x * (x + 1) / 2; };
  L total = 0, all = 0;
  for (int x : a) {
    if (x <= 0) {
      throw std::invalid_argument("nonpositive month");
    }
    L add = tri(x);
    if (all > std::numeric_limits<L>::max() - add) {
      throw std::overflow_error("cycle reward overflows");
    }
    all += add;
    total += x;
  }
  if (days < 0 || days > total) {
    throw std::invalid_argument("duration outside one cycle");
  }
  if (!days) {
    return {0, -1, 0};
  }
  int n = (int)a.size(), left = 0;
  L width = 0, value = 0;
  CyclicVacationPlan ans{-1, -1, 0};
  for (int t = 0; t < 2 * n; ++t) {
    int m = t % n;
    while (left < t && width + a[m] - a[left % n] >= days) {
      width -= a[left % n];
      value -= tri(a[left % n]);
      ++left;
    }
    width += a[m];
    value += tri(a[m]);
    if (width >= days) {
      L c = value - tri(width - days);
      if (c > ans.reward) {
        ans = {c, m, a[m]};
      }
    }
  }
  return ans;
}
} // namespace eez::daily
