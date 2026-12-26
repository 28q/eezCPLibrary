#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SingleMealIntervalSchedule.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/SingleMealIntervalSchedule.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct MealVisit {
  int left, right, reward;
};
struct SingleMealPlan {
  std::int64_t reward;
  std::vector<int> days;
};
inline SingleMealPlan single_meal_interval_schedule(int days, const std::vector<MealVisit> &a) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  if (days < 0) {
    throw std::invalid_argument("negative days");
  }
  if (days > std::numeric_limits<int>::max() / 2) {
    throw std::length_error("too many days");
  }
  std::vector<std::int64_t> money(days + 1), d(days + 1);
  std::vector<int> ends(days);
  for (auto [l, r, v] : a) {
    if (l < 0 || r > days || l >= r || v < 0) {
      throw std::invalid_argument("invalid visit");
    }
    money[l] += v;
    money[r] -= v;
    ends[l] = std::max(ends[l], r);
  }
  for (int i = 0; i < days; ++i) {
    if (i) {
      money[i] += money[i - 1];
      ends[i] = std::max(ends[i], ends[i - 1]);
    }
    ends[i] = std::max(ends[i], i + 1);
  }
  std::vector<bool> take(days);
  for (int i = days - 1; i >= 0; --i) {
    auto yes = money[i] + d[ends[i]];
    take[i] = yes > d[i + 1];
    d[i] = std::max(yes, d[i + 1]);
  }
  SingleMealPlan out{d[0], {}};
  for (int i = 0; i < days;) {
    if (take[i]) {
      out.days.push_back(i);
      i = ends[i];
    } else {
      ++i;
    }
  }
  return out;
}
} // namespace eez::daily
