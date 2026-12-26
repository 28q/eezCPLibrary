#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MexOverwriteMaximumSumPlan.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/MexOverwriteMaximumSumPlan.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct MexOverwriteMaximumPlan {
  std::int64_t score = 0;
  std::vector<std::pair<int, int>> operations;
};
inline MexOverwriteMaximumPlan mex_overwrite_maximum_sum_plan(const std::vector<int> &a) {
  using I = std::int64_t;
  if (a.size() > 18) {
    throw std::length_error("at most 18 entries");
  }
  const int n = (int)a.size();
  for (int v : a) {
    if (v < 0) {
      throw std::invalid_argument("negative entry");
    }
  }
  std::vector<I> dp(n + 1);
  std::vector<int> from(n + 1, -1);
  for (int r = 1; r <= n; ++r) {
    dp[r] = dp[r - 1] + a[r - 1];
    for (int l = 0; l < r; ++l) {
      I score = dp[l] + (r - l) * (r - l);
      if (score > dp[r]) {
        dp[r] = score;
        from[r] = l;
      }
    }
  }
  MexOverwriteMaximumPlan out;
  out.score = dp[n];
  auto v = a;
  auto apply = [&](int l, int r) {
    unsigned bits = 0;
    for (int i = l; i < r; ++i) {
      if (v[i] < r - l) {
        bits |= 1U << v[i];
      }
    }
    int mex = 0;
    while ((bits >> mex) & 1U) {
      ++mex;
    }
    std::fill(v.begin() + l, v.begin() + r, mex);
    out.operations.emplace_back(l, r);
  };
  auto prepare = [&](auto &&self, int l, int r) -> void {
    if (r - l == 1) {
      if (v[l] != 0) {
        apply(l, r);
      }
      return;
    }
    self(self, l, r - 1);
    apply(l, r);
    self(self, l, r - 1);
  };
  for (int r = n; r > 0;) {
    int l = from[r];
    if (l < 0) {
      --r;
      continue;
    }
    if (!std::all_of(v.begin() + l, v.begin() + r, [](int x) { return x == 0; })) {
      apply(l, r);
      if (v[l] != 0) {
        apply(l, r);
      }
    }
    prepare(prepare, l, r);
    apply(l, r);
    r = l;
  }
  return out;
}
} // namespace eez::daily
