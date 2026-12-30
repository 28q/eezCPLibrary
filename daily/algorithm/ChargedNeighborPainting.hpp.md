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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ChargedNeighborPainting.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ChargedNeighborPainting.hpp
  bundledCode: "#line 2 \"daily/algorithm/ChargedNeighborPainting.hpp\"\n        \
    \     // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ChargedNeighborPainting.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ChargedNeighborPainting.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <queue>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\nstruct ChargedPaintingPlan {\n  std::vector<int>\
    \ seeds;\n  std::vector<std::pair<int, int>> spread;\n};\ninline ChargedPaintingPlan\
    \ charged_neighbor_painting(const std::vector<int> &a) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  const int\
    \ n = static_cast<int>(a.size()), inf = n + 1;\n  std::array<int, 3> dp{0, inf,\
    \ inf};\n  std::vector<std::array<int, 3>> parent(n);\n  for (int i = 0; i < n;\
    \ ++i) {\n    if (a[i] < 0) {\n      throw std::invalid_argument(\"negative charges\"\
    );\n    }\n    std::array<int, 3> nxt{inf, inf, inf};\n    for (int z = 0; z <\
    \ 3; ++z) {\n      for (int w = 0; w < (i + 1 == n ? 1 : 3); ++w) {\n        int\
    \ incoming = (z == 1) + (w == 2);\n        int outgoing = (z == 2) + (w == 1);\n\
    \        if (incoming > 1 || outgoing > a[i]) {\n          continue;\n       \
    \ }\n        int v = dp[z] + (incoming == 0);\n        if (v < nxt[w]) {\n   \
    \       nxt[w] = v;\n          parent[i][w] = z;\n        }\n      }\n    }\n\
    \    dp = nxt;\n  }\n  std::vector<int> edge(n + 1, 0);\n  for (int i = n - 1;\
    \ i >= 0; --i) {\n    edge[i] = parent[i][edge[i + 1]];\n  }\n  ChargedPaintingPlan\
    \ result;\n  std::queue<int> q;\n  for (int i = 0; i < n; ++i) {\n    if (edge[i]\
    \ != 1 && edge[i + 1] != 2) {\n      q.push(i);\n      result.seeds.push_back(i);\n\
    \    }\n  }\n  while (!q.empty()) {\n    int i = q.front();\n    q.pop();\n  \
    \  if (edge[i] == 2) {\n      result.spread.emplace_back(i, i - 1);\n      q.push(i\
    \ - 1);\n    }\n    if (edge[i + 1] == 1) {\n      result.spread.emplace_back(i,\
    \ i + 1);\n      q.push(i + 1);\n    }\n  }\n  return result;\n}\n} // namespace\
    \ eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ChargedNeighborPainting.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ChargedNeighborPainting.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <queue>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\nstruct ChargedPaintingPlan {\n  std::vector<int>\
    \ seeds;\n  std::vector<std::pair<int, int>> spread;\n};\ninline ChargedPaintingPlan\
    \ charged_neighbor_painting(const std::vector<int> &a) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  const int\
    \ n = static_cast<int>(a.size()), inf = n + 1;\n  std::array<int, 3> dp{0, inf,\
    \ inf};\n  std::vector<std::array<int, 3>> parent(n);\n  for (int i = 0; i < n;\
    \ ++i) {\n    if (a[i] < 0) {\n      throw std::invalid_argument(\"negative charges\"\
    );\n    }\n    std::array<int, 3> nxt{inf, inf, inf};\n    for (int z = 0; z <\
    \ 3; ++z) {\n      for (int w = 0; w < (i + 1 == n ? 1 : 3); ++w) {\n        int\
    \ incoming = (z == 1) + (w == 2);\n        int outgoing = (z == 2) + (w == 1);\n\
    \        if (incoming > 1 || outgoing > a[i]) {\n          continue;\n       \
    \ }\n        int v = dp[z] + (incoming == 0);\n        if (v < nxt[w]) {\n   \
    \       nxt[w] = v;\n          parent[i][w] = z;\n        }\n      }\n    }\n\
    \    dp = nxt;\n  }\n  std::vector<int> edge(n + 1, 0);\n  for (int i = n - 1;\
    \ i >= 0; --i) {\n    edge[i] = parent[i][edge[i + 1]];\n  }\n  ChargedPaintingPlan\
    \ result;\n  std::queue<int> q;\n  for (int i = 0; i < n; ++i) {\n    if (edge[i]\
    \ != 1 && edge[i + 1] != 2) {\n      q.push(i);\n      result.seeds.push_back(i);\n\
    \    }\n  }\n  while (!q.empty()) {\n    int i = q.front();\n    q.pop();\n  \
    \  if (edge[i] == 2) {\n      result.spread.emplace_back(i, i - 1);\n      q.push(i\
    \ - 1);\n    }\n    if (edge[i + 1] == 1) {\n      result.spread.emplace_back(i,\
    \ i + 1);\n      q.push(i + 1);\n    }\n  }\n  return result;\n}\n} // namespace\
    \ eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ChargedNeighborPainting.hpp
  requiredBy:
  - tests/sequence_transforms/range2_19.cpp
  timestamp: '2026-12-27 03:21:48+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ChargedNeighborPainting.hpp
layout: document
title: "\u70B9\u3054\u3068\u306E\u96A3\u63A5\u6709\u52B9\u5316\u56DE\u6570\u4E0A\u9650\
  \u4ED8\u304D\u3067\u5168\u70B9\u3092\u6709\u52B9\u5316\u3059\u308B\u6700\u5C0F\u521D\
  \u671F\u70B9"
---

初め全点が無効な列で、一点を有料で有効にするか、有効点の残回数を1消費して隣接無効点を有効にする。全点を有効にする最少初期点と操作順を求める。

## API

`eez::daily::charged_neighbor_painting(charges)`

有料の種点と、そこから実行できる順に並んだ (塗り元,塗り先) の列。 回数は非負。隣は直近左右だけで、塗り直しはしない。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N)$ 時間・空間。

## 使用例

~~~cpp
#include "daily/algorithm/ChargedNeighborPainting.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=charged_neighbor_painting({0,2,0}); assert(p.seeds==std::vector<int>{1} && p.spread.size()==2);
}
~~~

## 成立する理由

使った各隣接辺を塗り元から先へ向ければ、各頂点の入次数は高々一、出次数は予算以下で、入次数零が種点となる。パスには循環がないので逆も実現できる。隣接辺の三状態（不使用・右・左）をDPで選び、種点から順に展開する。

**関連問題：** [CF1849D](https://codeforces.com/contest/1849/problem/D)
