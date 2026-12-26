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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/UnequalNeighborRaiseCosts.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/UnequalNeighborRaiseCosts.hpp
  bundledCode: "#line 2 \"daily/algorithm/UnequalNeighborRaiseCosts.hpp\"\n      \
    \       // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/UnequalNeighborRaiseCosts.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/UnequalNeighborRaiseCosts.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nstruct UnequalRaisePlan {\n  std::int64_t cost;\n  std::vector<int> add;\n\
    };\ninline UnequalRaisePlan unequal_neighbor_raise_costs(const std::vector<int>\
    \ &a,\n                                                     const std::vector<int>\
    \ &price) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (a.size()\
    \ != price.size()) {\n    throw std::invalid_argument(\"length mismatch\");\n\
    \  }\n  for (int x : price) {\n    if (x < 0) {\n      throw std::invalid_argument(\"\
    negative raise price\");\n    }\n  }\n  using L = std::int64_t;\n  int n = (int)a.size();\n\
    \  if (!n) {\n    return {0, {}};\n  }\n  std::array<L, 3> d = {0, price[0], 2\
    \ * L(price[0])};\n  std::vector<std::array<int, 3>> from(n);\n  for (int i =\
    \ 1; i < n; ++i) {\n    std::array<L, 3> next{};\n    for (int x = 0; x < 3; ++x)\
    \ {\n      L best = std::numeric_limits<L>::max();\n      for (int y = 0; y <\
    \ 3; ++y) {\n        if (L(a[i]) + x != L(a[i - 1]) + y && d[y] < best) {\n  \
    \        best = d[y];\n          from[i][x] = y;\n        }\n      }\n      next[x]\
    \ = best + L(x) * price[i];\n    }\n    d = next;\n  }\n  int x = (int)(std::min_element(d.begin(),\
    \ d.end()) - d.begin());\n  L cost = d[x];\n  std::vector<int> additions(n);\n\
    \  for (int i = n; i-- > 0;) {\n    additions[i] = x;\n    if (i) {\n      x =\
    \ from[i][x];\n    }\n  }\n  return {cost, additions};\n}\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/UnequalNeighborRaiseCosts.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/UnequalNeighborRaiseCosts.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nstruct UnequalRaisePlan {\n  std::int64_t cost;\n  std::vector<int> add;\n\
    };\ninline UnequalRaisePlan unequal_neighbor_raise_costs(const std::vector<int>\
    \ &a,\n                                                     const std::vector<int>\
    \ &price) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (a.size()\
    \ != price.size()) {\n    throw std::invalid_argument(\"length mismatch\");\n\
    \  }\n  for (int x : price) {\n    if (x < 0) {\n      throw std::invalid_argument(\"\
    negative raise price\");\n    }\n  }\n  using L = std::int64_t;\n  int n = (int)a.size();\n\
    \  if (!n) {\n    return {0, {}};\n  }\n  std::array<L, 3> d = {0, price[0], 2\
    \ * L(price[0])};\n  std::vector<std::array<int, 3>> from(n);\n  for (int i =\
    \ 1; i < n; ++i) {\n    std::array<L, 3> next{};\n    for (int x = 0; x < 3; ++x)\
    \ {\n      L best = std::numeric_limits<L>::max();\n      for (int y = 0; y <\
    \ 3; ++y) {\n        if (L(a[i]) + x != L(a[i - 1]) + y && d[y] < best) {\n  \
    \        best = d[y];\n          from[i][x] = y;\n        }\n      }\n      next[x]\
    \ = best + L(x) * price[i];\n    }\n    d = next;\n  }\n  int x = (int)(std::min_element(d.begin(),\
    \ d.end()) - d.begin());\n  L cost = d[x];\n  std::vector<int> additions(n);\n\
    \  for (int i = n; i-- > 0;) {\n    additions[i] = x;\n    if (i) {\n      x =\
    \ from[i][x];\n    }\n  }\n  return {cost, additions};\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/UnequalNeighborRaiseCosts.hpp
  requiredBy:
  - tests/sequence_transforms/range2_18.cpp
  timestamp: '2026-12-27 03:21:48+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/UnequalNeighborRaiseCosts.hpp
layout: document
title: "\u96A3\u63A5\u3057\u305F\u9AD8\u3055\u3092\u5168\u3066\u7570\u306A\u3089\u305B\
  \u308B\u6700\u5C0F\u52A0\u7B97\u8CBB\u7528"
---

高さの列があり、位置ごとの単価でその高さを一ずつ増やせる。すべての隣接高さが異なるようにする最小費用を求める。

## API

`eez::daily::unequal_neighbor_raise_costs(height,price)`

最小費用と各点の加算量。 高さは任意の int、単価は非負。返す加算量は0,1,2のどれか。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N)$ 時間・空間。

## 使用例

~~~cpp
#include "daily/algorithm/UnequalNeighborRaiseCosts.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=unequal_neighbor_raise_costs({5,5,5},{2,8,3}); assert(p.cost==5);
}
~~~

## 成立する理由

一地点の両隣は高々二つの高さしか禁じない。加算量三以上の解があれば、その点だけ0,1,2のどれかに下げても制約を保ち費用は増えない。三状態の列DPで最小値と手順を得る。

**関連問題：** [CF1221D](https://codeforces.com/contest/1221/problem/D)
