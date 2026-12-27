// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DequeTakeAndReturnBudget.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/DequeTakeAndReturnBudget.hpp.html
#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct DequeTakeReturnPlan {
  std::int64_t value;
  int left, right;
  std::vector<int> returned;
};
inline DequeTakeReturnPlan deque_take_and_return_budget(const std::vector<int> &a, int k) {
  using P = std::pair<int, int>;
  if (k < 0) {
    throw std::invalid_argument("negative budget");
  }
  if (a.size() > std::size_t(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("deque too long");
  }
  int n = int(a.size()), B = std::min(k, n);
  DequeTakeReturnPlan best{0, 0, 0, {}};
  for (int l = 0; l <= B; ++l) {
    for (int r = 0; r <= B - l; ++r) {
      std::int64_t s = 0;
      std::vector<P> neg;
      auto add = [&](int j) {
        s += a[j];
        if (a[j] < 0) {
          neg.emplace_back(a[j], j);
        }
      };
      for (int j = 0; j < l; ++j) {
        add(j);
      }
      for (int j = n - r; j < n; ++j) {
        add(j);
      }
      std::sort(neg.begin(), neg.end());
      std::vector<int> removed;
      int room = k - l - r;
      for (auto [v, j] : neg) {
        if (!room) {
          break;
        }
        --room;
        s -= v;
        removed.push_back(j);
      }
      if (s > best.value) {
        best = {s, l, r, removed};
      }
    }
  }
  return best;
}
} // namespace eez::daily
