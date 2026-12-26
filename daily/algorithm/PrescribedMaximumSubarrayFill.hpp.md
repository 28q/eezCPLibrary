---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_17.cpp
    title: tests/sequence_transforms/range2_17.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/PrescribedMaximumSubarrayFill.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PrescribedMaximumSubarrayFill.hpp
  bundledCode: "#line 2 \"daily/algorithm/PrescribedMaximumSubarrayFill.hpp\"\n  \
    \           // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PrescribedMaximumSubarrayFill.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/PrescribedMaximumSubarrayFill.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\ninline std::optional<std::vector<std::int64_t>>\nprescribed_maximum_subarray_fill(const\
    \ std::vector<std::optional<int>> &a, std::int64_t target) {\n  if (a.size() >\
    \ static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {\n    throw\
    \ std::length_error(\"sequence too long\");\n  }\n  using L = std::int64_t;\n\
    \  if (target < -1000000000000000000LL || target > 1000000000000000000LL) {\n\
    \    throw std::invalid_argument(\"target exceeds supported domain\");\n  }\n\
    \  if (a.empty()) {\n    return std::nullopt;\n  }\n  int n = (int)a.size(), free\
    \ = -1;\n  L plus = 0, carry = 0, top = std::numeric_limits<L>::min();\n  for\
    \ (int i = 0; i < n; ++i) {\n    if (!a[i]) {\n      free = i;\n      carry =\
    \ 0;\n      continue;\n    }\n    plus += std::max(0, *a[i]);\n    carry = std::max<L>(0,\
    \ carry) + *a[i];\n    top = std::max(top, carry);\n  }\n  if (top > target ||\
    \ (free < 0 && top != target)) {\n    return std::nullopt;\n  }\n  L barrier =\
    \ -(plus + (target < 0 ? -target : target) + 1);\n  std::vector<L> v;\n  for (auto\
    \ x : a) {\n    v.push_back(x ? L(*x) : barrier);\n  }\n  if (top < target) {\n\
    \    L s = 0, l = 0, r = 0;\n    for (int i = free - 1; i >= 0 && a[i]; --i) {\n\
    \      s += *a[i];\n      l = std::max(l, s);\n    }\n    s = 0;\n    for (int\
    \ i = free + 1; i < n && a[i]; ++i) {\n      s += *a[i];\n      r = std::max(r,\
    \ s);\n    }\n    v[free] = target - l - r;\n  }\n  return v;\n}\n} // namespace\
    \ eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PrescribedMaximumSubarrayFill.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/PrescribedMaximumSubarrayFill.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\ninline std::optional<std::vector<std::int64_t>>\nprescribed_maximum_subarray_fill(const\
    \ std::vector<std::optional<int>> &a, std::int64_t target) {\n  if (a.size() >\
    \ static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {\n    throw\
    \ std::length_error(\"sequence too long\");\n  }\n  using L = std::int64_t;\n\
    \  if (target < -1000000000000000000LL || target > 1000000000000000000LL) {\n\
    \    throw std::invalid_argument(\"target exceeds supported domain\");\n  }\n\
    \  if (a.empty()) {\n    return std::nullopt;\n  }\n  int n = (int)a.size(), free\
    \ = -1;\n  L plus = 0, carry = 0, top = std::numeric_limits<L>::min();\n  for\
    \ (int i = 0; i < n; ++i) {\n    if (!a[i]) {\n      free = i;\n      carry =\
    \ 0;\n      continue;\n    }\n    plus += std::max(0, *a[i]);\n    carry = std::max<L>(0,\
    \ carry) + *a[i];\n    top = std::max(top, carry);\n  }\n  if (top > target ||\
    \ (free < 0 && top != target)) {\n    return std::nullopt;\n  }\n  L barrier =\
    \ -(plus + (target < 0 ? -target : target) + 1);\n  std::vector<L> v;\n  for (auto\
    \ x : a) {\n    v.push_back(x ? L(*x) : barrier);\n  }\n  if (top < target) {\n\
    \    L s = 0, l = 0, r = 0;\n    for (int i = free - 1; i >= 0 && a[i]; --i) {\n\
    \      s += *a[i];\n      l = std::max(l, s);\n    }\n    s = 0;\n    for (int\
    \ i = free + 1; i < n && a[i]; ++i) {\n      s += *a[i];\n      r = std::max(r,\
    \ s);\n    }\n    v[free] = target - l - r;\n  }\n  return v;\n}\n} // namespace\
    \ eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/PrescribedMaximumSubarrayFill.hpp
  requiredBy:
  - tests/sequence_transforms/range2_17.cpp
  timestamp: '2026-12-27 03:21:48+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/PrescribedMaximumSubarrayFill.hpp
layout: document
title: "\u81EA\u7531\u306A\u70B9\u3092\u57CB\u3081\u3066\u975E\u7A7A\u533A\u9593\u548C\
  \u306E\u6700\u5927\u3092\u6307\u5B9A\u5024\u306B\u3059\u308B"
---

一部の値を自由に決められる整数列が与えられる。既定の値は変えず、最大の非空区間和が指定値 $K$ とちょうど等しくなる完成列を求める。

## API

`eez::daily::prescribed_maximum_subarray_fill(a,target)`

条件を満たす完成列。存在しない場合は nullopt。 自由点は optional の空値。$-10^{18}\le K\le10^{18}$、既定値は int、出力は int64_t。空列は不能。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N)$ 時間・空間。

## 使用例

~~~cpp
#include "daily/algorithm/PrescribedMaximumSubarrayFill.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=prescribed_maximum_subarray_fill({2,std::nullopt,3},9); assert(p && (*p)[1]==4);
}
~~~

## 成立する理由

固定値だけの区間が既に目標超過なら不能。それ以外では自由点一つの直前で取る最大接尾和と直後の最大接頭和を引いて、その点で最大和をちょうど目標にする。他の自由点は十分低い障壁とする。

**関連問題：** [CF2107C](https://codeforces.com/contest/2107/problem/C)
