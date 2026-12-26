---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_04.cpp
    title: tests/sequence_transforms/range2_04.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/EqualOrRunTiling.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EqualOrRunTiling.hpp
  bundledCode: "#line 2 \"daily/algorithm/EqualOrRunTiling.hpp\"\n             //\
    \ https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EqualOrRunTiling.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/EqualOrRunTiling.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\ninline std::optional<std::vector<int>> equal_or_run_tiling(const std::vector<int>\
    \ &a) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  int n =\
    \ static_cast<int>(a.size());\n  std::vector<int> prev(n + 1, -1);\n  prev[0]\
    \ = 0;\n  for (int k = 2; k <= n; ++k) {\n    if (prev[k - 2] != -1 && a[k - 2]\
    \ == a[k - 1]) {\n      prev[k] = k - 2;\n    }\n    if (k < 3 || prev[k - 3]\
    \ == -1) {\n      continue;\n    }\n    auto x = std::int64_t(a[k - 3]), y = std::int64_t(a[k\
    \ - 2]), z = std::int64_t(a[k - 1]);\n    if ((x == y && y == z) || (x + 1 ==\
    \ y && y + 1 == z)) {\n      prev[k] = k - 3;\n    }\n  }\n  if (prev[n] == -1)\
    \ {\n    return std::nullopt;\n  }\n  std::vector<int> out;\n  for (int i = n;\
    \ i; i = prev[i]) {\n    out.push_back(i);\n  }\n  std::reverse(out.begin(), out.end());\n\
    \  return out;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EqualOrRunTiling.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/EqualOrRunTiling.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\ninline std::optional<std::vector<int>> equal_or_run_tiling(const std::vector<int>\
    \ &a) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  int n =\
    \ static_cast<int>(a.size());\n  std::vector<int> prev(n + 1, -1);\n  prev[0]\
    \ = 0;\n  for (int k = 2; k <= n; ++k) {\n    if (prev[k - 2] != -1 && a[k - 2]\
    \ == a[k - 1]) {\n      prev[k] = k - 2;\n    }\n    if (k < 3 || prev[k - 3]\
    \ == -1) {\n      continue;\n    }\n    auto x = std::int64_t(a[k - 3]), y = std::int64_t(a[k\
    \ - 2]), z = std::int64_t(a[k - 1]);\n    if ((x == y && y == z) || (x + 1 ==\
    \ y && y + 1 == z)) {\n      prev[k] = k - 3;\n    }\n  }\n  if (prev[n] == -1)\
    \ {\n    return std::nullopt;\n  }\n  std::vector<int> out;\n  for (int i = n;\
    \ i; i = prev[i]) {\n    out.push_back(i);\n  }\n  std::reverse(out.begin(), out.end());\n\
    \  return out;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/EqualOrRunTiling.hpp
  requiredBy:
  - tests/sequence_transforms/range2_04.cpp
  timestamp: '2026-12-27 02:11:50+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/EqualOrRunTiling.hpp
layout: document
title: "\u540C\u5024\u306E\u4E8C\u30FB\u4E09\u8981\u7D20\u307E\u305F\u306F\u4E09\u9023\
  \u756A\u3067\u5217\u3092\u6577\u304D\u8A70\u3081\u308B"
---

整数列を、同じ値の 2 個、同じ値の 3 個、または公差 1 の増加する 3 個のブロックに分割できるか判定する。

## API

`eez::daily::equal_or_run_tiling(a)`

分割可能なら各ブロックの右端（0 始まり、右端を含まない）。 空列には空分割を返す。分割不能な場合は `nullopt`。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 時間・領域 $O(N)$。

## 使用例

~~~cpp
#include "daily/algorithm/EqualOrRunTiling.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(equal_or_run_tiling({4,4,4,5,6}).has_value()); assert(!equal_or_run_tiling({1,1,1,2}));
}
~~~

## 成立する理由

左から各接頭辞の末尾に置ける長さ 2 または 3 の全タイルを試す。タイルを剥いだ接頭辞が分割可能であることが必要十分である。遷移元をたどって分割を復元する。

**関連問題：** [LC2369](https://leetcode.com/problems/check-if-there-is-a-valid-partition-for-the-array/)
