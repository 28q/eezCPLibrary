// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SingleRepairArithmeticRun.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/SingleRepairArithmeticRun.hpp.html
#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>
namespace eez::daily {
struct ArithmeticRunRepair {
  int left = 0, end = 0, index = -1;
  std::int64_t value = 0, delta = 0;
};
inline ArithmeticRunRepair single_repair_arithmetic_run(const std::vector<int> &a) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  using I = std::int64_t;
  int n = int(a.size());
  std::vector<int> L(n, 1), R(n, 1);
  auto d = [&](int i) { return I(a[i + 1]) - a[i]; };
  for (int i = 1; i < n; ++i) {
    L[i] = i >= 2 && d(i - 2) == d(i - 1) ? L[i - 1] + 1 : 2;
  }
  for (int i = n - 2; i >= 0; --i) {
    R[i] = i + 2 < n && d(i + 1) == d(i) ? R[i + 1] + 1 : 2;
  }
  ArithmeticRunRepair best;
  auto take = [&](int l, int r, int i, I v, I dx) {
    if (r - l > best.end - best.left) {
      best = {l, r, i, v, dx};
    }
  };
  for (int i = 0; i < n; ++i) {
    take(i, i + R[i], -1, 0, R[i] >= 2 ? d(i) : 0);
    if (i) {
      I dx = i >= 2 ? d(i - 2) : 0;
      take(i - L[i - 1], i + 1, i, I(a[i - 1]) + dx, dx);
    }
    if (i + 1 < n) {
      I dx = i + 2 < n ? d(i + 1) : 0;
      take(i, i + 1 + R[i + 1], i, I(a[i + 1]) - dx, dx);
    }
    if (i && i + 1 < n) {
      I df = I(a[i + 1]) - a[i - 1];
      if (df % 2) {
        continue;
      }
      I dx = df / 2;
      int l = i >= 2 && d(i - 2) == dx ? i - L[i - 1] : i - 1,
          r = i + 2 < n && d(i + 1) == dx ? i + 1 + R[i + 1] : i + 2;
      take(l, r, i, I(a[i - 1]) + dx, dx);
    }
  }
  return best;
}
} // namespace eez::daily
