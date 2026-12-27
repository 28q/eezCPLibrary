// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RightSupportPeakRaises.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/RightSupportPeakRaises.hpp.html
#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct SupportedRaisePlan {
  std::int64_t height;
  int index;
  std::vector<std::pair<int, std::int64_t>> increases;
};
inline SupportedRaisePlan right_support_peak_raises(const std::vector<int> &a,
                                                    std::int64_t budget) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  using I = std::int64_t;
  if (a.empty() || budget < 0) {
    throw std::invalid_argument("empty input or negative budget");
  }
  int n = (int)a.size();
  std::vector<I> pref(n + 1);
  for (int i = 0; i < n; ++i) {
    pref[i + 1] = pref[i] + static_cast<I>(a[i]) + i;
  }
  auto check = [&](I h) {
    int r = 0;
    for (int l = 0; l < n; ++l) {
      r = std::max(r, l);
      while (r < n && static_cast<I>(a[r]) + r < h + l) {
        ++r;
      }
      if (r == n) {
        break;
      }
      I cost = static_cast<I>(r - l) * (h + l) - (pref[r] - pref[l]);
      if (cost <= budget) {
        return std::pair<int, int>{l, r};
      }
    }
    return std::pair<int, int>{-1, -1};
  };
  I lo = *std::max_element(a.begin(), a.end()), hi = lo + n;
  while (hi - lo > 1) {
    I m = lo + (hi - lo) / 2;
    if (check(m).first >= 0) {
      lo = m;
    } else {
      hi = m;
    }
  }
  auto [l, r] = check(lo);
  SupportedRaisePlan out{lo, l, {}};
  for (int j = r - 1; j >= l; --j) {
    out.increases.emplace_back(j, lo + l - j - a[j]);
  }
  return out;
}
} // namespace eez::daily
