// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OneReplacementNondecreasingRun.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/OneReplacementNondecreasingRun.hpp.html
#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>
namespace eez::daily {
struct OneReplacedRun {
  int left = 0, end = 0, index = -1, value = 0;
};
inline OneReplacedRun one_replacement_nondecreasing_run(const std::vector<int> &a) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  int n = int(a.size());
  std::vector<int> L(n), R(n);
  for (int i = 0; i < n; ++i) {
    L[i] = i && a[i - 1] <= a[i] ? L[i - 1] : i;
  }
  for (int i = n - 1; i >= 0; --i) {
    R[i] = i + 1 < n && a[i] <= a[i + 1] ? R[i + 1] : i + 1;
  }
  OneReplacedRun b;
  auto test = [&](int l, int r, int i, int v) {
    if (r - l > b.end - b.left) {
      b = {l, r, i, v};
    }
  };
  for (int i = 0; i < n; ++i) {
    test(L[i], R[i], -1, 0);
    if (i) {
      test(L[i - 1], i + 1, i, a[i - 1]);
    }
    if (i + 1 < n) {
      test(i, R[i + 1], i, a[i + 1]);
    }
    if (i && i + 1 < n && a[i - 1] <= a[i + 1]) {
      test(L[i - 1], R[i + 1], i, a[i - 1]);
    }
  }
  return b;
}
} // namespace eez::daily
