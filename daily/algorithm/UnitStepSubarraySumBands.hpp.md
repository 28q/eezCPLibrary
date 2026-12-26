---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_19.cpp
    title: tests/sequence_transforms/range2_19.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/UnitStepSubarraySumBands.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/UnitStepSubarraySumBands.hpp
  bundledCode: "#line 2 \"daily/algorithm/UnitStepSubarraySumBands.hpp\"\n       \
    \      // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/UnitStepSubarraySumBands.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/UnitStepSubarraySumBands.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\ninline std::vector<std::pair<std::int64_t, std::int64_t>>\nunit_step_subarray_sum_bands(const\
    \ std::vector<int> &a) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  using I\
    \ = std::int64_t;\n  using P = std::pair<I, I>;\n  const int n = static_cast<int>(a.size());\n\
    \  int k = n;\n  for (int i = 0; i < n; ++i) {\n    if (a[i] != 1 && a[i] != -1)\
    \ {\n      if (k != n) {\n        throw std::invalid_argument(\"multiple non-unit\
    \ steps\");\n      }\n      k = i;\n    }\n  }\n  I mn = 0, mx = 0;\n  auto block\
    \ = [&](int l, int r) {\n    I lo = 0, hi = 0;\n    for (int i = l; i < r; ++i)\
    \ {\n      lo = std::min<I>(0, lo + a[i]);\n      hi = std::max<I>(0, hi + a[i]);\n\
    \      mn = std::min(mn, lo);\n      mx = std::max(mx, hi);\n    }\n    return\
    \ P{lo, hi};\n  };\n  auto left = block(0, k);\n  if (k == n) {\n    return {{mn,\
    \ mx}};\n  }\n  block(k + 1, n);\n  I p = 0, lo = 0, hi = 0;\n  for (int i = k\
    \ + 1; i < n; ++i) {\n    p += a[i];\n    lo = std::min(lo, p);\n    hi = std::max(hi,\
    \ p);\n  }\n  P x{mn, mx}, y{left.first + a[k] + lo, left.second + a[k] + hi};\n\
    \  if (x.first > y.first) {\n    std::swap(x, y);\n  }\n  if (y.first <= x.second\
    \ + 1) {\n    return {{x.first, std::max(x.second, y.second)}};\n  }\n  return\
    \ {x, y};\n}\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/UnitStepSubarraySumBands.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/UnitStepSubarraySumBands.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\ninline std::vector<std::pair<std::int64_t, std::int64_t>>\nunit_step_subarray_sum_bands(const\
    \ std::vector<int> &a) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  using I\
    \ = std::int64_t;\n  using P = std::pair<I, I>;\n  const int n = static_cast<int>(a.size());\n\
    \  int k = n;\n  for (int i = 0; i < n; ++i) {\n    if (a[i] != 1 && a[i] != -1)\
    \ {\n      if (k != n) {\n        throw std::invalid_argument(\"multiple non-unit\
    \ steps\");\n      }\n      k = i;\n    }\n  }\n  I mn = 0, mx = 0;\n  auto block\
    \ = [&](int l, int r) {\n    I lo = 0, hi = 0;\n    for (int i = l; i < r; ++i)\
    \ {\n      lo = std::min<I>(0, lo + a[i]);\n      hi = std::max<I>(0, hi + a[i]);\n\
    \      mn = std::min(mn, lo);\n      mx = std::max(mx, hi);\n    }\n    return\
    \ P{lo, hi};\n  };\n  auto left = block(0, k);\n  if (k == n) {\n    return {{mn,\
    \ mx}};\n  }\n  block(k + 1, n);\n  I p = 0, lo = 0, hi = 0;\n  for (int i = k\
    \ + 1; i < n; ++i) {\n    p += a[i];\n    lo = std::min(lo, p);\n    hi = std::max(hi,\
    \ p);\n  }\n  P x{mn, mx}, y{left.first + a[k] + lo, left.second + a[k] + hi};\n\
    \  if (x.first > y.first) {\n    std::swap(x, y);\n  }\n  if (y.first <= x.second\
    \ + 1) {\n    return {{x.first, std::max(x.second, y.second)}};\n  }\n  return\
    \ {x, y};\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/UnitStepSubarraySumBands.hpp
  requiredBy:
  - tests/sequence_transforms/range2_19.cpp
  timestamp: '2026-12-27 03:21:48+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/UnitStepSubarraySumBands.hpp
layout: document
title: "\u4E00\u4F8B\u5916\u3092\u9664\u304D\u6B63\u8CA0\u4E00\u306E\u5217\u3067\u53D6\
  \u308A\u5F97\u308B\u533A\u9593\u548C\u3092\u5727\u7E2E\u3059\u308B"
---

高々一点だけ例外を含み、それ以外は $-1$ または $1$ の整数列から、両端を削って連続区間を残す。その和として得られる全整数を列挙せず整理する。

## API

`eez::daily::unit_step_subarray_sum_bands(a)`

空区間の和零を含む、互いに素な高々二つの閉整数区間。 例外は任意の int。二点以上が正負一でなければ無効。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N)$ 時間、$O(1)$ 作業空間。

## 使用例

~~~cpp
#include "daily/algorithm/UnitStepSubarraySumBands.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=unit_step_subarray_sum_bands({1,10,-1}); assert(p.size()==2 && p[0]==std::make_pair(std::int64_t(-1),std::int64_t(1)));
}
~~~

## 成立する理由

正負一の側だけで得られる和は、接頭和が一刻みで動くため最小値と最大値の間をすべて埋める。例外を含む場合は左の接尾和帯・例外値・右の接頭和帯の和で別の一帯になる。最後に二帯を合わせる。

**関連問題：** [CF2043C](https://codeforces.com/contest/2043/problem/C)
