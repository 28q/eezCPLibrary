#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PuncturedMaximumSubarray.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/PuncturedMaximumSubarray.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <queue>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct PuncturedSubarrayPlan {
  std::int64_t sum;
  int left, right;
  std::vector<int> erased;
};
inline std::optional<PuncturedSubarrayPlan> punctured_maximum_subarray(const std::vector<int> &a,
                                                                       int k) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  if (k < 0) {
    throw std::invalid_argument("negative budget");
  }
  int n = (int)a.size();
  if (!n) {
    return std::nullopt;
  }
  k = std::min(k, n - 1);
  using L = std::int64_t;
  struct S {
    L val;
    int l;
  };
  constexpr L neg = std::numeric_limits<L>::min();
  std::vector<S> d(k + 1, {neg, 0}), nxt(k + 1);
  L best = neg;
  int holes = k, ll = 0, rr = 0;
  for (int i = 0; i < n; ++i) {
    for (int j = 0; j <= k; ++j) {
      S take = d[j];
      if (take.val != neg) {
        take.val += a[i];
      }
      if (!j && a[i] > take.val) {
        take = {a[i], i};
      }
      if (take.val != neg && (take.val > best || (take.val == best && j < holes))) {
        best = take.val;
        holes = j;
        ll = take.l;
        rr = i + 1;
      }
      nxt[j] = take;
      if (j && d[j - 1].val > nxt[j].val) {
        nxt[j] = d[j - 1];
      }
    }
    d.swap(nxt);
  }
  std::priority_queue<std::pair<int, int>> q;
  if (holes) {
    for (int i = ll; i < rr; ++i) {
      q.emplace(a[i], i);
      if ((int)q.size() > holes) {
        q.pop();
      }
    }
  }
  std::vector<int> erased;
  while (!q.empty()) {
    erased.push_back(q.top().second);
    q.pop();
  }
  std::sort(erased.begin(), erased.end());
  return PuncturedSubarrayPlan{best, ll, rr, erased};
}
} // namespace eez::daily
