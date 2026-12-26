---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_01.cpp
    title: tests/sequence_transforms/range2_01.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/CyclicWindowSumPreimage.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CyclicWindowSumPreimage.hpp
  bundledCode: "#line 2 \"daily/algorithm/CyclicWindowSumPreimage.hpp\"\n        \
    \     // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CyclicWindowSumPreimage.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/CyclicWindowSumPreimage.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <numeric>\n#include <optional>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\n// Bounds are closed. sums[i] observes k entries beginning\
    \ at i (wrapping).\ninline std::optional<std::vector<int>>\ncyclic_window_sum_preimage(const\
    \ std::vector<std::int64_t> &sums, int k,\n                           const std::vector<int>\
    \ &lower, const std::vector<int> &upper) {\n  if (sums.size() != lower.size()\
    \ || sums.size() != upper.size()) {\n    throw std::invalid_argument(\"window\
    \ bound size mismatch\");\n  }\n  if (sums.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"window array too long\");\n  }\n  const\
    \ int n = static_cast<int>(sums.size());\n  if (k < 1 || k > n) {\n    throw std::invalid_argument(\"\
    expected 1 <= k <= n\");\n  }\n  for (int i = 0; i < n; ++i) {\n    if (lower[i]\
    \ > upper[i]) {\n      return std::nullopt;\n    }\n    if (sums[i] < std::int64_t(k)\
    \ * std::numeric_limits<int>::min() ||\n        sums[i] > std::int64_t(k) * std::numeric_limits<int>::max())\
    \ {\n      return std::nullopt;\n    }\n  }\n  const int g = std::gcd(n, k);\n\
    \  std::vector<std::int64_t> offset(n), lo(g), hi(g);\n  for (int r = 0; r < g;\
    \ ++r) {\n    lo[r] = lower[r];\n    hi[r] = upper[r];\n    for (int i = r;;)\
    \ {\n      const int j = (i + k) % n;\n      const std::int64_t diff = sums[(i\
    \ + 1) % n] - sums[i];\n      // Feasible offsets are differences of two int values.\n\
    \      constexpr std::int64_t span =\n          std::int64_t(std::numeric_limits<int>::max())\
    \ - std::numeric_limits<int>::min();\n      if (diff < -span || diff > span) {\n\
    \        return std::nullopt;\n      }\n      const std::int64_t v = offset[i]\
    \ + diff;\n      if (j == r) {\n        if (v != 0) {\n          return std::nullopt;\n\
    \        }\n        break;\n      }\n      if (v < -span || v > span) {\n    \
    \    return std::nullopt;\n      }\n      offset[j] = v;\n      lo[r] = std::max(lo[r],\
    \ lower[j] - v);\n      hi[r] = std::min(hi[r], upper[j] - v);\n      if (lo[r]\
    \ > hi[r]) {\n        return std::nullopt;\n      }\n      i = j;\n    }\n  }\n\
    \  std::int64_t first = 0;\n  for (int i = 0; i < k; ++i) {\n    first += offset[i]\
    \ + lo[i % g];\n  }\n  std::int64_t extra = sums[0] - first;\n  if (extra < 0\
    \ || extra % (k / g) != 0) {\n    return std::nullopt;\n  }\n  extra /= k / g;\n\
    \  for (int r = 0; r < g; ++r) {\n    const auto take = std::min(extra, hi[r]\
    \ - lo[r]);\n    lo[r] += take;\n    extra -= take;\n  }\n  if (extra) {\n   \
    \ return std::nullopt;\n  }\n  std::vector<int> x(n);\n  for (int i = 0; i < n;\
    \ ++i) {\n    x[i] = static_cast<int>(lo[i % g] + offset[i]);\n  }\n  return x;\n\
    }\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CyclicWindowSumPreimage.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/CyclicWindowSumPreimage.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <numeric>\n#include <optional>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\n// Bounds are closed. sums[i] observes k entries beginning\
    \ at i (wrapping).\ninline std::optional<std::vector<int>>\ncyclic_window_sum_preimage(const\
    \ std::vector<std::int64_t> &sums, int k,\n                           const std::vector<int>\
    \ &lower, const std::vector<int> &upper) {\n  if (sums.size() != lower.size()\
    \ || sums.size() != upper.size()) {\n    throw std::invalid_argument(\"window\
    \ bound size mismatch\");\n  }\n  if (sums.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"window array too long\");\n  }\n  const\
    \ int n = static_cast<int>(sums.size());\n  if (k < 1 || k > n) {\n    throw std::invalid_argument(\"\
    expected 1 <= k <= n\");\n  }\n  for (int i = 0; i < n; ++i) {\n    if (lower[i]\
    \ > upper[i]) {\n      return std::nullopt;\n    }\n    if (sums[i] < std::int64_t(k)\
    \ * std::numeric_limits<int>::min() ||\n        sums[i] > std::int64_t(k) * std::numeric_limits<int>::max())\
    \ {\n      return std::nullopt;\n    }\n  }\n  const int g = std::gcd(n, k);\n\
    \  std::vector<std::int64_t> offset(n), lo(g), hi(g);\n  for (int r = 0; r < g;\
    \ ++r) {\n    lo[r] = lower[r];\n    hi[r] = upper[r];\n    for (int i = r;;)\
    \ {\n      const int j = (i + k) % n;\n      const std::int64_t diff = sums[(i\
    \ + 1) % n] - sums[i];\n      // Feasible offsets are differences of two int values.\n\
    \      constexpr std::int64_t span =\n          std::int64_t(std::numeric_limits<int>::max())\
    \ - std::numeric_limits<int>::min();\n      if (diff < -span || diff > span) {\n\
    \        return std::nullopt;\n      }\n      const std::int64_t v = offset[i]\
    \ + diff;\n      if (j == r) {\n        if (v != 0) {\n          return std::nullopt;\n\
    \        }\n        break;\n      }\n      if (v < -span || v > span) {\n    \
    \    return std::nullopt;\n      }\n      offset[j] = v;\n      lo[r] = std::max(lo[r],\
    \ lower[j] - v);\n      hi[r] = std::min(hi[r], upper[j] - v);\n      if (lo[r]\
    \ > hi[r]) {\n        return std::nullopt;\n      }\n      i = j;\n    }\n  }\n\
    \  std::int64_t first = 0;\n  for (int i = 0; i < k; ++i) {\n    first += offset[i]\
    \ + lo[i % g];\n  }\n  std::int64_t extra = sums[0] - first;\n  if (extra < 0\
    \ || extra % (k / g) != 0) {\n    return std::nullopt;\n  }\n  extra /= k / g;\n\
    \  for (int r = 0; r < g; ++r) {\n    const auto take = std::min(extra, hi[r]\
    \ - lo[r]);\n    lo[r] += take;\n    extra -= take;\n  }\n  if (extra) {\n   \
    \ return std::nullopt;\n  }\n  std::vector<int> x(n);\n  for (int i = 0; i < n;\
    \ ++i) {\n    x[i] = static_cast<int>(lo[i % g] + offset[i]);\n  }\n  return x;\n\
    }\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/CyclicWindowSumPreimage.hpp
  requiredBy:
  - tests/sequence_transforms/range2_01.cpp
  timestamp: '2026-12-27 02:00:25+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/CyclicWindowSumPreimage.hpp
layout: document
title: "\u5186\u74B0\u306E\u5404\u7A93\u306E\u548C\u3068\u4E0A\u4E0B\u9650\u304B\u3089\
  \u5143\u5217\u3092\u69CB\u6210\u3059\u308B"
---

幅 $K$ の円環窓の和と各点の許容閉区間が与えられる。すべての条件を満たす整数列を一つ求める。

## API

`eez::daily::cyclic_window_sum_preimage(sums,k,lower,upper)`

実現列。解がなければ `nullopt`。 `sums` は `vector<int64_t>`、上下限は `vector<int>`。$1\le K\le N$。長さ・窓幅不正は `invalid_argument`。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N)$ 時間・空間。

## 使用例

~~~cpp
#include "daily/algorithm/CyclicWindowSumPreimage.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto x=cyclic_window_sum_preimage({3,5,4},2,{0,0,0},{5,5,5});
    assert(x && *x==std::vector<int>({1,2,3}));
}
~~~

## 成立する理由

隣り合う窓の差から $x_{i+K}-x_i=S_{i+1}-S_i$（添字は円環）が得られる。$g=\gcd(N,K)$ 個の巡回ごとに基準値を一つ選べば残りは決まる。閉路の整合と各点の上下限を調べ、基準値をその下限に置く。一つの窓には各巡回から $K/g$ 点が現れるため、足りない和が $K/g$ の倍数かつ基準値の余裕で埋まれば構成できる。残る窓は差の式からすべて一致する。
