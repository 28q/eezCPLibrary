#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LinearPromotionSavings.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/LinearPromotionSavings.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct PromotionPlan {
  std::int64_t days;
  int final_grade;
  std::vector<std::int64_t> work;
};
inline PromotionPlan linear_promotion_savings(const std::vector<int> &a,
                                              const std::vector<int> &fees, int target) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  using L = std::int64_t;
  if (a.empty() || a.size() - 1 != fees.size() || target < 0 ||
      !std::is_sorted(a.begin(), a.end()) || a[0] <= 0) {
    throw std::invalid_argument("invalid wage ladder");
  }
  for (int f : fees) {
    if (f < 0) {
      throw std::invalid_argument("negative fee");
    }
  }
  L time = 0, cash = 0, best = std::numeric_limits<L>::max(), last = 0;
  int chosen = 0, n = (int)a.size();
  std::vector<L> work(n);
  auto need = [](L c, int pay, int rate) { return c >= pay ? L(0) : (pay - c + rate - 1) / rate; };
  for (int i = 0; i < n; ++i) {
    L more = need(cash, target, a[i]);
    if (time + more < best) {
      best = time + more;
      chosen = i;
      last = more;
    }
    if (i + 1 < n) {
      L t = need(cash, fees[i], a[i]);
      work[i] = t;
      time += t + 1;
      cash += t * a[i] - fees[i];
    }
  }
  work.resize(chosen + 1);
  work.back() = last;
  return {best, chosen, work};
}
} // namespace eez::daily
