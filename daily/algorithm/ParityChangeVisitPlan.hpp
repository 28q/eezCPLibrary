// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ParityChangeVisitPlan.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ParityChangeVisitPlan.hpp.html
#pragma once
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct ParityVisitPlan {
  std::int64_t score = 0;
  std::vector<int> visits;
};
inline ParityVisitPlan parity_change_visit_plan(const std::vector<int> &a, int toll) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  if (toll < 0) {
    throw std::invalid_argument("negative toll");
  }
  if (a.empty()) {
    return {};
  }
  using I = std::int64_t;
  int n = (int)a.size();
  std::array<int, 2> end{-1, -1};
  std::vector<int> prev(n, -1);
  std::vector<I> score(n);
  score[0] = a[0];
  end[static_cast<unsigned>(a[0]) & 1U] = 0;
  int top = 0;
  for (int i = 1; i < n; ++i) {
    int b = static_cast<unsigned>(a[i]) & 1U;
    int s = end[b], o = end[1 - b];
    int p = s;
    if (s < 0 || (o >= 0 && score[o] - toll > score[s])) {
      p = o;
    }
    score[i] = score[p] + a[i] - (p == o ? toll : 0);
    prev[i] = p;
    if (s < 0 || score[i] > score[s]) {
      end[b] = i;
    }
    if (score[i] > score[top]) {
      top = i;
    }
  }
  ParityVisitPlan plan;
  plan.score = score[top];
  for (int i = top; i >= 0; i = prev[i]) {
    plan.visits.push_back(i);
  }
  std::reverse(plan.visits.begin(), plan.visits.end());
  return plan;
}
} // namespace eez::daily
