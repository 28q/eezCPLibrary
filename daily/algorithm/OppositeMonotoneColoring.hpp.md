---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_18.cpp
    title: tests/sequence_transforms/range2_18.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/OppositeMonotoneColoring.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OppositeMonotoneColoring.hpp
  bundledCode: "#line 2 \"daily/algorithm/OppositeMonotoneColoring.hpp\"\n       \
    \      // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OppositeMonotoneColoring.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/OppositeMonotoneColoring.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <optional>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\ninline std::optional<std::vector<int>> opposite_monotone_coloring(const\
    \ std::vector<int> &a) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  using L\
    \ = std::int64_t;\n  if (a.empty()) {\n    return std::vector<int>{};\n  }\n \
    \ int n = (int)a.size();\n  std::optional<L> right = std::numeric_limits<L>::max(),\
    \ left = std::numeric_limits<L>::min();\n  std::vector<std::array<int, 2>> par(n);\n\
    \  for (int i = 1; i < n; ++i) {\n    std::optional<L> nr, nl;\n    if (right\
    \ && a[i - 1] < a[i]) {\n      nr = *right;\n      par[i][0] = 0;\n    }\n   \
    \ if (left && *left < a[i] && (!nr || a[i - 1] > *nr)) {\n      nr = a[i - 1];\n\
    \      par[i][0] = 1;\n    }\n    if (left && a[i - 1] > a[i]) {\n      nl = *left;\n\
    \      par[i][1] = 1;\n    }\n    if (right && *right > a[i] && (!nl || a[i -\
    \ 1] < *nl)) {\n      nl = a[i - 1];\n      par[i][1] = 0;\n    }\n    right =\
    \ nr;\n    left = nl;\n  }\n  if (!right && !left) {\n    return std::nullopt;\n\
    \  }\n  int state = right ? 0 : 1;\n  std::vector<int> colors(n);\n  for (int\
    \ i = n; i-- > 0;) {\n    colors[i] = state;\n    if (i) {\n      state = par[i][state];\n\
    \    }\n  }\n  return colors;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OppositeMonotoneColoring.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/OppositeMonotoneColoring.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <optional>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\ninline std::optional<std::vector<int>> opposite_monotone_coloring(const\
    \ std::vector<int> &a) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  using L\
    \ = std::int64_t;\n  if (a.empty()) {\n    return std::vector<int>{};\n  }\n \
    \ int n = (int)a.size();\n  std::optional<L> right = std::numeric_limits<L>::max(),\
    \ left = std::numeric_limits<L>::min();\n  std::vector<std::array<int, 2>> par(n);\n\
    \  for (int i = 1; i < n; ++i) {\n    std::optional<L> nr, nl;\n    if (right\
    \ && a[i - 1] < a[i]) {\n      nr = *right;\n      par[i][0] = 0;\n    }\n   \
    \ if (left && *left < a[i] && (!nr || a[i - 1] > *nr)) {\n      nr = a[i - 1];\n\
    \      par[i][0] = 1;\n    }\n    if (left && a[i - 1] > a[i]) {\n      nl = *left;\n\
    \      par[i][1] = 1;\n    }\n    if (right && *right > a[i] && (!nl || a[i -\
    \ 1] < *nl)) {\n      nl = a[i - 1];\n      par[i][1] = 0;\n    }\n    right =\
    \ nr;\n    left = nl;\n  }\n  if (!right && !left) {\n    return std::nullopt;\n\
    \  }\n  int state = right ? 0 : 1;\n  std::vector<int> colors(n);\n  for (int\
    \ i = n; i-- > 0;) {\n    colors[i] = state;\n    if (i) {\n      state = par[i][state];\n\
    \    }\n  }\n  return colors;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/OppositeMonotoneColoring.hpp
  requiredBy:
  - tests/sequence_transforms/range2_18.cpp
  timestamp: '2026-12-27 03:21:48+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/OppositeMonotoneColoring.hpp
layout: document
title: "\u5217\u3092\u53B3\u5BC6\u5897\u52A0\u5217\u3068\u53B3\u5BC6\u6E1B\u5C11\u5217\
  \u3078\u9806\u5E8F\u3092\u4FDD\u3063\u3066\u5206\u3051\u308B"
---

整数列の各位置に二色のどちらかを付ける。第一色の部分列が狭義増加、第二色の部分列が狭義減少になる彩色を求める。

## API

`eez::daily::opposite_monotone_coloring(a)`

0が増加側、1が減少側の彩色。不能なら nullopt。 空の側を許す。等しい値を同じ単調列に続けて置くことはできない。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N)$ 時間・空間。

## 使用例

~~~cpp
#include "daily/algorithm/OppositeMonotoneColoring.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=opposite_monotone_coloring({3,1,4,2}); assert(p && p->size()==4);
}
~~~

## 成立する理由

直前を増加側へ置いた場合、その側の末尾は確定している。減少側の末尾は大きいほど将来有利なので最大のものだけを残す。逆に直前が減少側なら増加側の最小末尾だけを保持する。各遷移の親をたどって彩色できる。

**関連問題：** [CF1144G](https://codeforces.com/contest/1144/problem/G)
