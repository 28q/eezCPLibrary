#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NoConsecutiveSkipStatistics.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/NoConsecutiveSkipStatistics.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct NoSkipStatistics {
  long double average;
  int median;
  std::vector<int> average_indices, median_indices;
};
inline NoSkipStatistics no_consecutive_skip_statistics(const std::vector<int> &a) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  if (a.empty()) {
    throw std::invalid_argument("empty sequence");
  }
  int n = (int)a.size();
  auto best = [&](auto weight, bool restore) {
    using T = long double;
    T take = 0, skip = -std::numeric_limits<T>::infinity();
    std::vector<bool> came;
    if (restore) {
      came.resize(n);
    }
    for (int i = 0; i < n; ++i) {
      bool from = take >= skip;
      T next = (from ? take : skip) + weight(a[i]);
      if (restore) {
        came[i] = from;
      }
      skip = take;
      take = next;
    }
    bool yes = n == 1 || take >= skip;
    T value = yes ? take : skip;
    std::vector<int> pick;
    if (restore) {
      for (int i = n; i-- > 0;) {
        if (yes) {
          pick.push_back(i);
          yes = came[i];
        } else {
          yes = true;
        }
      }
      std::reverse(pick.begin(), pick.end());
    }
    return std::pair(value, std::move(pick));
  };
  auto [lo, hi] = std::minmax_element(a.begin(), a.end());
  long double lower = *lo, upper = *hi;
  for (int iter = 0; iter < 70; ++iter) {
    long double m = (lower + upper) / 2;
    if (best([&](int x) { return x - m; }, false).first >= 0) {
      lower = m;
    } else {
      upper = m;
    }
  }
  auto ap = best([&](int x) { return x - lower; }, true).second;
  std::int64_t sum = 0;
  for (int i : ap) {
    sum += a[i];
  }
  auto values = a;
  std::sort(values.begin(), values.end());
  int l = 0, r = n;
  while (r - l > 1) {
    int m = l + (r - l) / 2;
    if (best([&](int x) { return x >= values[m] ? 1 : -1; }, false).first > 0) {
      l = m;
    } else {
      r = m;
    }
  }
  int med = values[l];
  auto mp = best([&](int x) { return x >= med ? 1 : -1; }, true).second;
  return {static_cast<long double>(sum) / ap.size(), med, std::move(ap), std::move(mp)};
}
} // namespace eez::daily
