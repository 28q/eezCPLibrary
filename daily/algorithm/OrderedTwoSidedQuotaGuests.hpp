// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OrderedTwoSidedQuotaGuests.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/OrderedTwoSidedQuotaGuests.hpp.html
#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
inline std::vector<int> ordered_two_sided_quota_guests(const std::vector<std::pair<int, int>> &a) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  for (auto [l, r] : a) {
    if (l < 0 || r < 0) {
      throw std::invalid_argument("negative quota");
    }
  }
  int n = (int)a.size();
  auto scan = [&](int k, std::vector<int> *out) {
    int used = 0;
    for (int i = 0; i < n && used < k; ++i) {
      auto [l, r] = a[i];
      if (used <= l && k - used - 1 <= r) {
        ++used;
        if (out) {
          out->push_back(i);
        }
      }
    }
    return used == k;
  };
  int lo = 0, hi = n + 1;
  while (hi - lo > 1) {
    int m = lo + (hi - lo) / 2;
    if (scan(m, nullptr)) {
      lo = m;
    } else {
      hi = m;
    }
  }
  std::vector<int> out;
  scan(lo, &out);
  return out;
}
} // namespace eez::daily
