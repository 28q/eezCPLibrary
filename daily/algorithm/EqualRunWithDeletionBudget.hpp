// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EqualRunWithDeletionBudget.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/EqualRunWithDeletionBudget.hpp.html
#pragma once
#include <algorithm>
#include <cstddef>
#include <limits>
#include <map>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct EqualRunDeletionPlan {
  int kept, l, r, value;
  std::vector<int> removed;
};
inline EqualRunDeletionPlan equal_run_with_deletion_budget(const std::vector<int> &a, int k) {
  if (k < 0) {
    throw std::invalid_argument("negative deletion budget");
  }
  if (a.size() > std::size_t(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  std::map<int, std::vector<int>> p;
  for (int i = 0; i < int(a.size()); ++i) {
    p[a[i]].push_back(i);
  }
  EqualRunDeletionPlan q{0, 0, 0, 0, {}};
  for (const auto &[val, ids] : p) {
    int l = 0;
    for (int j = 0; j < int(ids.size()); ++j) {
      while (ids[j] - ids[l] - (j - l) > k) {
        ++l;
      }
      int size = j - l + 1;
      auto edge = std::pair{ids[l], ids[j] + 1};
      if (size > q.kept || (size == q.kept && edge < std::pair{q.l, q.r})) {
        q.kept = size;
        q.l = edge.first;
        q.r = edge.second;
        q.value = val;
      }
    }
  }
  for (int i = q.l; i < q.r; ++i) {
    if (a[i] != q.value) {
      q.removed.push_back(i);
    }
  }
  return q;
}
} // namespace eez::daily
