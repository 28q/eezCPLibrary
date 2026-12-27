// https://28q.github.io/eezCPLibrary/daily/algorithm/AlternatingRowShiftPeriod.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AlternatingRowShiftPeriod.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include <numeric>
namespace eez::daily::board {
struct RowShiftPeriod {
  int period;
  std::vector<int> individual;
  bool returns_after(std::uint64_t k) const { return k % period == 0; }
};
inline RowShiftPeriod alternating_row_shift_period(const Matrix &a) {
  auto [h, w] = detail::shape(a);
  RowShiftPeriod z{1, {}};
  std::vector<int> pi(w);
  for (auto &r : a) {
    int p = 1;
    if (w) {
      pi[0] = 0;
      for (int j = 1; j < w; ++j) {
        int t = pi[j - 1];
        while (t && r[t] != r[j]) {
          t = pi[t - 1];
        }
        if (r[t] == r[j]) {
          ++t;
        }
        pi[j] = t;
      }
      p = w - pi.back();
      if (w % p) {
        p = w;
      }
    }
    z.period = std::lcm(z.period, p);
    z.individual.push_back(p);
  }
  return z;
}
} // namespace eez::daily::board
