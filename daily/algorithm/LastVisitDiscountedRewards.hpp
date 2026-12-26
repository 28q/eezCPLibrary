#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LastVisitDiscountedRewards.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/LastVisitDiscountedRewards.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <limits>
#include <queue>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct DiscountedVisitPlan {
  std::int64_t score;
  std::vector<int> days;
};
inline DiscountedVisitPlan last_visit_discounted_rewards(const std::vector<int> &a, int k, int d) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  if (k < 0 || d < 0) {
    throw std::invalid_argument("negative cap or rate");
  }
  using E = std::pair<int, int>;
  using Q = std::priority_queue<E, std::vector<E>, std::greater<E>>;
  Q q;
  std::int64_t sum = 0, best = 0;
  int end = 0;
  auto push = [&](int i) {
    if (a[i] <= 0) {
      return;
    }
    q.emplace(a[i], i);
    sum += a[i];
    if ((int)q.size() > k) {
      sum -= q.top().first;
      q.pop();
    }
  };
  for (int i = 0; i < (int)a.size(); ++i) {
    push(i);
    auto s = sum - std::int64_t(d) * (i + 1);
    if (s > best) {
      best = s;
      end = i + 1;
    }
  }
  q = Q();
  sum = 0;
  for (int i = 0; i < end; ++i) {
    push(i);
  }
  std::vector<int> ix;
  while (!q.empty()) {
    ix.push_back(q.top().second);
    q.pop();
  }
  std::sort(ix.begin(), ix.end());
  return {best, ix};
}
} // namespace eez::daily
