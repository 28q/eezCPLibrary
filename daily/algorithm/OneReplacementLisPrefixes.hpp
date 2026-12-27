// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OneReplacementLisPrefixes.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/OneReplacementLisPrefixes.hpp.html
#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline std::vector<int> one_replacement_lis_prefixes(const std::vector<int> &a) {
  if (a.size() > std::size_t(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  auto xs = a;
  std::sort(xs.begin(), xs.end());
  xs.erase(std::unique(xs.begin(), xs.end()), xs.end());
  int n = int(a.size()), d = int(xs.size());
  auto query = [](const std::vector<int> &t, int i) {
    int res = 0;
    for (; i > 0; i -= i & -i) {
      res = std::max(res, t[i]);
    }
    return res;
  };
  auto put = [&](std::vector<int> &t, int i, int v) {
    for (++i; i <= d; i += i & -i) {
      t[i] = std::max(t[i], v);
    }
  };
  std::vector<int> clean(d + 1), edited(d + 1), lag(d + 1), ending(n), ranks(n), out;
  int best = 0, plain = 0;
  for (int i = 0; i < n; ++i) {
    if (i >= 2) {
      put(lag, ranks[i - 2], ending[i - 2]);
    }
    int x = int(std::lower_bound(xs.begin(), xs.end(), a[i]) - xs.begin());
    int y = int(std::lower_bound(xs.begin(), xs.end(), std::int64_t(a[i]) - 1) - xs.begin());
    int t = 1 + query(clean, x), e = std::max(t, 1 + query(edited, x));
    if (i) {
      e = std::max(e, 2 + query(lag, y));
    }
    best = std::max({best, e, plain + 1});
    out.push_back(best);
    plain = std::max(plain, t);
    ending[i] = t;
    ranks[i] = x;
    put(clean, x, t);
    put(edited, x, e);
  }
  return out;
}
} // namespace eez::daily
