---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_13.cpp
    title: tests/sequence_transforms/range2_13.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/DualResourceEnemyPrefix.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DualResourceEnemyPrefix.hpp
  bundledCode: "#line 2 \"daily/algorithm/DualResourceEnemyPrefix.hpp\"\n        \
    \     // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DualResourceEnemyPrefix.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/DualResourceEnemyPrefix.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <limits>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\nstruct DualResourcePrefix\
    \ {\n  int defeated, health, magic;\n};\ninline DualResourcePrefix dual_resource_enemy_prefix(const\
    \ std::vector<std::pair<int, int>> &a,\n                                     \
    \                int health, int magic) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (health\
    \ < 0 || magic < 0) {\n    throw std::invalid_argument(\"negative resource\");\n\
    \  }\n  for (auto [x, y] : a) {\n    if (x < 0 || y < 0) {\n      throw std::invalid_argument(\"\
    negative cost\");\n    }\n  }\n  bool swap = health > magic;\n  int b = std::min(health,\
    \ magic), other = std::max(health, magic);\n  if (b > 2000000) {\n    throw std::length_error(\"\
    smaller capacity exceeds supported domain\");\n  }\n  std::vector<int> d(b + 1,\
    \ -1), next(b + 1);\n  d[0] = other;\n  DualResourcePrefix best{0, health, magic};\n\
    \  for (int i = 0; i < (int)a.size(); ++i) {\n    auto [small, big] = a[i];\n\
    \    if (swap) {\n      std::swap(small, big);\n    }\n    std::fill(next.begin(),\
    \ next.end(), -1);\n    for (int j = 0; j <= b; ++j) {\n      if (d[j] >= 0) {\n\
    \        if (small <= b - j) {\n          next[j + small] = std::max(next[j +\
    \ small], d[j]);\n        }\n        if (big <= d[j]) {\n          next[j] = std::max(next[j],\
    \ d[j] - big);\n        }\n      }\n    }\n    int k = 0;\n    while (k <= b &&\
    \ next[k] < 0) {\n      ++k;\n    }\n    if (k > b) {\n      break;\n    }\n \
    \   best = {i + 1, swap ? next[k] : b - k, swap ? b - k : next[k]};\n    d.swap(next);\n\
    \  }\n  return best;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DualResourceEnemyPrefix.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/DualResourceEnemyPrefix.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <limits>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\nstruct DualResourcePrefix\
    \ {\n  int defeated, health, magic;\n};\ninline DualResourcePrefix dual_resource_enemy_prefix(const\
    \ std::vector<std::pair<int, int>> &a,\n                                     \
    \                int health, int magic) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (health\
    \ < 0 || magic < 0) {\n    throw std::invalid_argument(\"negative resource\");\n\
    \  }\n  for (auto [x, y] : a) {\n    if (x < 0 || y < 0) {\n      throw std::invalid_argument(\"\
    negative cost\");\n    }\n  }\n  bool swap = health > magic;\n  int b = std::min(health,\
    \ magic), other = std::max(health, magic);\n  if (b > 2000000) {\n    throw std::length_error(\"\
    smaller capacity exceeds supported domain\");\n  }\n  std::vector<int> d(b + 1,\
    \ -1), next(b + 1);\n  d[0] = other;\n  DualResourcePrefix best{0, health, magic};\n\
    \  for (int i = 0; i < (int)a.size(); ++i) {\n    auto [small, big] = a[i];\n\
    \    if (swap) {\n      std::swap(small, big);\n    }\n    std::fill(next.begin(),\
    \ next.end(), -1);\n    for (int j = 0; j <= b; ++j) {\n      if (d[j] >= 0) {\n\
    \        if (small <= b - j) {\n          next[j + small] = std::max(next[j +\
    \ small], d[j]);\n        }\n        if (big <= d[j]) {\n          next[j] = std::max(next[j],\
    \ d[j] - big);\n        }\n      }\n    }\n    int k = 0;\n    while (k <= b &&\
    \ next[k] < 0) {\n      ++k;\n    }\n    if (k > b) {\n      break;\n    }\n \
    \   best = {i + 1, swap ? next[k] : b - k, swap ? b - k : next[k]};\n    d.swap(next);\n\
    \  }\n  return best;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/DualResourceEnemyPrefix.hpp
  requiredBy:
  - tests/sequence_transforms/range2_13.cpp
  timestamp: '2026-12-27 03:05:41+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/DualResourceEnemyPrefix.hpp
layout: document
title: "\u4E8C\u7A2E\u306E\u8CC7\u6E90\u6D88\u8CBB\u306E\u3044\u305A\u308C\u304B\u3092\
  \u9078\u3093\u3067\u6E80\u305F\u305B\u308B\u6700\u5927\u63A5\u982D\u8F9E\u9577"
---

各項に2種類の非負消費量が与えられる。項を先頭から順に処理し、それぞれ対応する2資源のどちらか一方を指定量消費する。各資源の総消費が上限内となる最長接頭辞長を求める。

## API

`eez::daily::dual_resource_enemy_prefix(costs,health,magic)`

最大討伐数と、その時点で実現できる体力・魔力の残量の一例。 費用は `pair<int,int>`（体力、魔力）。費用と資源は非負。小さい方の初期資源 $B$ は200万以下（超過は `length_error`）。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N(B+1))$ 時間、$O(B+1)$ 空間。$B=0$ でも各敵の判定が必要。

## 使用例

~~~cpp
#include "daily/algorithm/DualResourceEnemyPrefix.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=dual_resource_enemy_prefix({ {5,8},{5,7},{7,5},{99,99} },10,14); assert(p.defeated==3);
}
~~~

## 成立する理由

小さい方の資源をちょうど $j$ 使って到達できる状態のうち、もう一方が最多のものだけを残す。二つの選択肢を次段へ移すだけで、以後不利にならない全状態を保持する。

**関連問題：** [ABC410E](https://atcoder.jp/contests/abc410/tasks/abc410_e)
