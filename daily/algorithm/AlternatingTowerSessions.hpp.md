---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_15.cpp
    title: tests/sequence_transforms/range2_15.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/AlternatingTowerSessions.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AlternatingTowerSessions.hpp
  bundledCode: "#line 2 \"daily/algorithm/AlternatingTowerSessions.hpp\"\n       \
    \      // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AlternatingTowerSessions.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/AlternatingTowerSessions.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nstruct AlternatingTowerPlan {\n  std::int64_t cost;\n  std::vector<int> takes;\n\
    };\ninline AlternatingTowerPlan alternating_tower_sessions(const std::vector<int>\
    \ &a) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  using L\
    \ = std::int64_t;\n  int n = (int)a.size();\n  for (int x : a) {\n    if (x <\
    \ 0) {\n      throw std::invalid_argument(\"negative cost\");\n    }\n  }\n  std::vector<std::array<L,\
    \ 2>> d(n + 1);\n  std::vector<std::array<int, 2>> take(n);\n  for (int i = n;\
    \ i-- > 0;) {\n    for (int p = 0; p < 2; ++p) {\n      d[i][p] = d[i + 1][1 -\
    \ p] + (p ? 0 : a[i]);\n      take[i][p] = 1;\n      if (i + 1 < n) {\n      \
    \  L c = d[i + 2][1 - p] + (p ? 0 : L(a[i]) + a[i + 1]);\n        if (c < d[i][p])\
    \ {\n          d[i][p] = c;\n          take[i][p] = 2;\n        }\n      }\n \
    \   }\n  }\n  std::vector<int> v;\n  for (int i = 0, p = 0; i < n; p ^= 1) {\n\
    \    int k = take[i][p];\n    v.push_back(k);\n    i += k;\n  }\n  return {d[0][0],\
    \ v};\n}\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AlternatingTowerSessions.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/AlternatingTowerSessions.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nstruct AlternatingTowerPlan {\n  std::int64_t cost;\n  std::vector<int> takes;\n\
    };\ninline AlternatingTowerPlan alternating_tower_sessions(const std::vector<int>\
    \ &a) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  using L\
    \ = std::int64_t;\n  int n = (int)a.size();\n  for (int x : a) {\n    if (x <\
    \ 0) {\n      throw std::invalid_argument(\"negative cost\");\n    }\n  }\n  std::vector<std::array<L,\
    \ 2>> d(n + 1);\n  std::vector<std::array<int, 2>> take(n);\n  for (int i = n;\
    \ i-- > 0;) {\n    for (int p = 0; p < 2; ++p) {\n      d[i][p] = d[i + 1][1 -\
    \ p] + (p ? 0 : a[i]);\n      take[i][p] = 1;\n      if (i + 1 < n) {\n      \
    \  L c = d[i + 2][1 - p] + (p ? 0 : L(a[i]) + a[i + 1]);\n        if (c < d[i][p])\
    \ {\n          d[i][p] = c;\n          take[i][p] = 2;\n        }\n      }\n \
    \   }\n  }\n  std::vector<int> v;\n  for (int i = 0, p = 0; i < n; p ^= 1) {\n\
    \    int k = take[i][p];\n    v.push_back(k);\n    i += k;\n  }\n  return {d[0][0],\
    \ v};\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/AlternatingTowerSessions.hpp
  requiredBy:
  - tests/sequence_transforms/range2_15.cpp
  timestamp: '2026-12-27 03:05:41+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/AlternatingTowerSessions.hpp
layout: document
title: "\u4EA4\u4E92\u306B\u5148\u982D1\u30FB2\u9805\u3092\u524A\u9664\u3059\u308B\
  \u5947\u6570\u624B\u306E\u6700\u5C0F\u524A\u9664\u5024\u548C"
---

整数列の先頭から1項または2項を削除する操作を空列まで繰り返す。奇数回目の操作で削除した値の和を費用として、総費用を最小化する。

## API

`eez::daily::alternating_tower_sessions(costs)`

最小費用と各交代時に処理する個数。 費用は非負。先手から開始し、最終回でも残りを超えては取れない。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N)$ 時間・空間。

## 使用例

~~~cpp
#include "daily/algorithm/AlternatingTowerSessions.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=alternating_tower_sessions({1,0,1,1,0,1,1,1}); assert(p.cost==2);
}
~~~

## 成立する理由

未処理の先頭と次の担当者だけで以後の選択肢が決まる。可能な一個・二個について、先手なら費用を加え後手なら無料とし、小さい方を末尾から保存する。

**関連問題：** [CF1418C](https://codeforces.com/contest/1418/problem/C)
