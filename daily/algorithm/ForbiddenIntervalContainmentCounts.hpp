// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ForbiddenIntervalContainmentCounts.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ForbiddenIntervalContainmentCounts.hpp.html
#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct ForbiddenContainmentCounts {
  std::int64_t base = 0, best = 0;
  std::vector<std::int64_t> gain;
};
inline ForbiddenContainmentCounts
forbidden_interval_containment_counts(int n, const std::vector<std::pair<int, int>> &a) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  if (n < 0) {
    throw std::invalid_argument("negative length");
  }
  if (n > std::numeric_limits<int>::max() / 2) {
    throw std::length_error("sequence too long");
  }
  std::vector<std::vector<int>> by(n);
  for (int i = 0; i < (int)a.size(); ++i) {
    auto [l, r] = a[i];
    if (l < 0 || l >= r || r > n) {
      throw std::out_of_range("forbidden interval");
    }
    by[l].push_back(i);
  }
  using P = std::pair<int, int>;
  P first{n + 1, -1}, second = first;
  ForbiddenContainmentCounts out;
  out.gain.resize(a.size());
  for (int l = n - 1; l >= 0; --l) {
    for (int i : by[l]) {
      P v{a[i].second, i};
      if (v < first) {
        second = first;
        first = v;
      } else if (v < second) {
        second = v;
      }
    }
    out.base += first.first - l - 1;
    if (first.second >= 0) {
      out.gain[first.second] += second.first - first.first;
    }
  }
  out.best =
      out.base + (out.gain.empty() ? 0 : *std::max_element(out.gain.begin(), out.gain.end()));
  return out;
}
} // namespace eez::daily
