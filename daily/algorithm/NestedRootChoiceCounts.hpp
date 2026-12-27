// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NestedRootChoiceCounts.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/NestedRootChoiceCounts.hpp.html
#pragma once
#include <algorithm>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
class NestedRootChoiceCounts {
  using U = std::uint64_t;
  U limit;
  std::vector<U> pref;
  static U root(U x) {
    if (!x) {
      return 0;
    }
    U r = static_cast<U>(std::sqrt(static_cast<long double>(x)));
    while (r > x / r) {
      --r;
    }
    while (r + 1 <= x / (r + 1)) {
      ++r;
    }
    return r;
  }

public:
  explicit NestedRootChoiceCounts(U bound) : limit(bound) {
    U n = root(root(bound));
    pref.resize(n + 1);
    if (n) {
      pref[1] = 1;
    }
    for (U i = 2; i <= n; ++i) {
      pref[i] = pref[i - 1] + pref[root(i)];
    }
  }
  U count(U x) const {
    if (!x || x > limit) {
      throw std::out_of_range("outside positive precomputed domain");
    }
    U m = root(x), e = root(m), ans = 0;
    for (U t = 1; t <= e; ++t) {
      U hi = std::min(m, (t + 1) * (t + 1) - 1), length = hi - t * t + 1;
      if (pref[t] > (std::numeric_limits<U>::max() - ans) / length) {
        throw std::overflow_error("count too large");
      }
      ans += pref[t] * length;
    }
    return ans;
  }
};
} // namespace eez::daily
