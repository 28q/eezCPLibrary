#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SourceAddNondecreasingPlan.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/SourceAddNondecreasingPlan.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <limits>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct SourceAddSortPlan {
  std::vector<std::pair<int, int>> steps;
  std::vector<std::int64_t> values;
};
inline SourceAddSortPlan source_add_nondecreasing_plan(const std::vector<int> &a) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  SourceAddSortPlan out{{}, {a.begin(), a.end()}};
  if (a.empty() || std::is_sorted(a.begin(), a.end())) {
    return out;
  }
  int n = static_cast<int>(a.size()), p = 0;
  for (int i = 1; i < n; ++i) {
    if (std::llabs(std::int64_t(a[i])) > std::llabs(std::int64_t(a[p]))) {
      p = i;
    }
  }
  auto step = [&](int x, int y) {
    out.steps.emplace_back(x, y);
    out.values[y] += out.values[x];
  };
  bool pos = a[p] > 0;
  for (int i = 0; i < n; ++i) {
    if (pos ? a[i] < 0 : a[i] > 0) {
      step(p, i);
    }
  }
  if (pos) {
    for (int i = 1; i < n; ++i) {
      if (out.values[i - 1] > out.values[i]) {
        step(i - 1, i);
      }
    }
  } else {
    for (int i = n - 2; i >= 0; --i) {
      if (out.values[i] > out.values[i + 1]) {
        step(i + 1, i);
      }
    }
  }
  return out;
}
} // namespace eez::daily
