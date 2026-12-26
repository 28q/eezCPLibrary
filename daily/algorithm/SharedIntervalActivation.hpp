#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SharedIntervalActivation.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/SharedIntervalActivation.hpp.html
#include <algorithm>
#include <cstddef>
#include <iterator>
#include <limits>
#include <optional>
#include <set>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct ActivationQuota {
  int left, right, count;
};
inline std::optional<std::vector<int>> shared_interval_activation(int n,
                                                                  std::vector<ActivationQuota> a) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  if (n < 0) {
    throw std::invalid_argument("negative horizon");
  }
  if (n > std::numeric_limits<int>::max() / 2) {
    throw std::length_error("horizon too long");
  }
  bool ok = true;
  for (auto [l, r, q] : a) {
    if (l < 0 || l > r || r > n || q < 0) {
      throw std::invalid_argument("invalid quota");
    }
    ok &= q <= r - l;
  }
  if (!ok) {
    return std::nullopt;
  }
  std::sort(a.begin(), a.end(), [](auto x, auto y) { return x.right < y.right; });
  std::vector<int> bit(n + 1), chosen;
  std::set<int> free;
  for (int i = 0; i < n; ++i) {
    free.emplace_hint(free.end(), i);
  }
  auto pref = [&](int r) {
    int s = 0;
    for (; r; r -= r & -r) {
      s += bit[r];
    }
    return s;
  };
  for (auto [l, r, q] : a) {
    int missing = q - (pref(r) - pref(l));
    while (missing-- > 0) {
      auto it = std::prev(free.lower_bound(r));
      int t = *it;
      free.erase(it);
      chosen.push_back(t);
      for (int j = t + 1; j <= n; j += j & -j) {
        ++bit[j];
      }
    }
  }
  std::sort(chosen.begin(), chosen.end());
  return chosen;
}
} // namespace eez::daily
