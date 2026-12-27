// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NearbyPickupOrFabrication.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/NearbyPickupOrFabrication.hpp.html
#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct PickupOrFabrication {
  std::int64_t moves = 0;
  int center = -1, originals = 0;
};
inline std::optional<PickupOrFabrication> nearby_pickup_or_fabrication(const std::vector<int> &a,
                                                                       int k, int changes) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  if (k < 0 || changes < 0) {
    throw std::invalid_argument("negative allowance");
  }
  int n = int(a.size());
  std::vector<int> cnt(n + 1);
  std::vector<std::int64_t> sum(n + 1);
  for (int i = 0; i < n; ++i) {
    if (a[i] != 0 && a[i] != 1) {
      throw std::invalid_argument("not binary");
    }
    cnt[i + 1] = cnt[i] + a[i];
    sum[i + 1] = sum[i] + std::int64_t(i) * a[i];
  }
  if (!k) {
    return PickupOrFabrication{};
  }
  if (!n || std::int64_t(cnt[n]) + (n > 1 ? changes : 0) < k) {
    return std::nullopt;
  }
  std::optional<PickupOrFabrication> best;
  for (int i = 0; i < n; ++i) {
    auto range = [&](int d) { return std::pair{std::max(0, i - d), std::min(n, i + d + 1)}; };
    auto [l1, r1] = range(1);
    int t = std::max(k - (n > 1 ? changes : 0), std::min(k, cnt[r1] - cnt[l1]));
    int lo = 0, hi = n;
    while (lo < hi) {
      int m = (lo + hi) / 2;
      auto [l, r] = range(m);
      if (cnt[r] - cnt[l] >= t) {
        hi = m;
      } else {
        lo = m + 1;
      }
    }
    auto [l, r] = range(lo);
    std::int64_t cost = std::int64_t(i) * (cnt[i] - cnt[l]) - (sum[i] - sum[l]) + sum[r] - sum[i] -
                        std::int64_t(i) * (cnt[r] - cnt[i]) -
                        std::int64_t(cnt[r] - cnt[l] - t) * lo + 2LL * (k - t);
    if (!best || cost < best->moves) {
      best = PickupOrFabrication{cost, i, t};
    }
  }
  return best;
}
} // namespace eez::daily
