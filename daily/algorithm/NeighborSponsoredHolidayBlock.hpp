// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NeighborSponsoredHolidayBlock.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/NeighborSponsoredHolidayBlock.hpp.html
#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>
#include <array>
namespace eez::daily {
struct SponsoredHolidayPlan {
  std::int64_t cost = 0;
  int left = 0, end = 0;
  std::vector<int> paid;
};
inline SponsoredHolidayPlan neighbor_sponsored_holiday_block(const std::vector<int> &a, int k) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  using I = std::int64_t;
  const I inf = std::numeric_limits<I>::max() / 3;
  int n = int(a.size());
  if (k < 0 || k > n) {
    throw std::invalid_argument("invalid K");
  }
  for (int x : a) {
    if (x < 0) {
      throw std::invalid_argument("negative cost");
    }
  }
  if (!k) {
    return {};
  }
  using M = std::array<std::array<I, 2>, 2>;
  M id = {{{0, inf}, {inf, 0}}};
  auto op = [&](M l, M r) {
    M t{};
    for (int i = 0; i < 2; ++i) {
      for (int j = 0; j < 2; ++j) {
        t[i][j] = std::min({inf, r[i][0] + l[0][j], r[i][1] + l[1][j]});
      }
    }
    return t;
  };
  std::vector<M> seg(2 * n, id);
  for (int i = 0; i < n; ++i) {
    seg[n + i] = {{{a[i], a[i]}, {0, inf}}};
  }
  for (int i = n - 1; i > 0; --i) {
    seg[i] = op(seg[2 * i], seg[2 * i + 1]);
  }
  auto fold = [&](int l, int r) {
    M x = id, y = id;
    for (l += n, r += n; l < r; l /= 2, r /= 2) {
      if (l & 1) {
        x = op(x, seg[l++]);
      }
      if (r & 1) {
        y = op(seg[--r], y);
      }
    }
    return op(x, y);
  };
  SponsoredHolidayPlan res;
  res.cost = inf;
  for (int t = k; t <= std::min(k + 1, n); ++t) {
    for (int i = 0; i + t <= n; ++i) {
      I v = a[i] + fold(i + 1, i + t)[0][0];
      if (v < res.cost) {
        res.cost = v;
        res.left = i;
        res.end = i + t;
      }
    }
  }
  int len = res.end - res.left;
  std::vector<I> dp(len);
  std::vector<int> parent(len, -1);
  for (int i = 0; i < len; ++i) {
    int j = i - 1;
    if (i >= 2 && dp[i - 2] < dp[j]) {
      --j;
    }
    dp[i] = a[res.left + i] + (j < 0 ? 0 : dp[j]);
    parent[i] = j;
  }
  for (int i = len - 1; i >= 0; i = parent[i]) {
    res.paid.push_back(res.left + i);
  }
  std::reverse(res.paid.begin(), res.paid.end());
  return res;
}
} // namespace eez::daily
