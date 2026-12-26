#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoEndReplacementSum.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/TwoEndReplacementSum.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <numeric>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct EndReplacementPlan {
  std::int64_t sum;
  int prefix_length, suffix_begin;
};
namespace two_end_replacement_detail {
template <class Left, class Right>
inline EndReplacementPlan optimize(const std::vector<int> &a, Left left, Right right) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  using L = std::int64_t;
  int n = (int)a.size();
  L base = std::accumulate(a.begin(), a.end(), L(0)), suffix = 0;
  for (int i = 0; i < n; ++i) {
    suffix += L(right(i)) - a[i];
  }
  L pre = 0, best_pre = 0;
  int anchor = 0;
  EndReplacementPlan ans{base + suffix, 0, 0};
  for (int r = 1; r <= n; ++r) {
    int i = r - 1;
    pre += L(left(i)) - a[i];
    suffix -= L(right(i)) - a[i];
    if (pre < best_pre) {
      best_pre = pre;
      anchor = r;
    }
    L c = base + best_pre + suffix;
    if (c < ans.sum) {
      ans = {c, anchor, r};
    }
  }
  return ans;
}
} // namespace two_end_replacement_detail
inline EndReplacementPlan two_end_replacement_sum(const std::vector<int> &a,
                                                  const std::vector<int> &l,
                                                  const std::vector<int> &r) {
  if (l.size() != a.size() || r.size() != a.size()) {
    throw std::invalid_argument("length mismatch");
  }
  return two_end_replacement_detail::optimize(
      a, [&](int i) { return l[i]; }, [&](int i) { return r[i]; });
}
inline EndReplacementPlan two_end_replacement_sum(const std::vector<int> &a, int l, int r) {
  return two_end_replacement_detail::optimize(a, [&](int) { return l; }, [&](int) { return r; });
}
} // namespace eez::daily
