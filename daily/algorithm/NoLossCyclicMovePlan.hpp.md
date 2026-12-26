---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_16.cpp
    title: tests/sequence_transforms/range2_16.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/NoLossCyclicMovePlan.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NoLossCyclicMovePlan.hpp
  bundledCode: "#line 2 \"daily/algorithm/NoLossCyclicMovePlan.hpp\"\n           \
    \  // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NoLossCyclicMovePlan.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/NoLossCyclicMovePlan.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <limits>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\nstruct CyclicDuelPlan\
    \ {\n  int wins;\n  std::vector<int> moves;\n};\ninline CyclicDuelPlan no_loss_cyclic_move_plan(const\
    \ std::vector<int> &a) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  for (int\
    \ x : a) {\n    if (x < 0 || x > 2) {\n      throw std::invalid_argument(\"invalid\
    \ hand\");\n    }\n  }\n  int n = (int)a.size();\n  std::vector<std::array<int,\
    \ 4>> choice(n);\n  std::array<int, 4> next{}, curr{};\n  for (int i = n; i--\
    \ > 0;) {\n    int tie = a[i], win = (tie + 1) % 3;\n    for (int p = 0; p < 4;\
    \ ++p) {\n      int s = p == win ? tie : (p == tie || next[win] + 1 >= next[tie]\
    \ ? win : tie);\n      choice[i][p] = s;\n      curr[p] = next[s] + (s == win);\n\
    \    }\n    next = curr;\n  }\n  std::vector<int> moves;\n  int last = 3;\n  for\
    \ (int i = 0; i < n; ++i) {\n    last = choice[i][last];\n    moves.push_back(last);\n\
    \  }\n  return {next[3], moves};\n}\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NoLossCyclicMovePlan.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/NoLossCyclicMovePlan.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <limits>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\nstruct CyclicDuelPlan\
    \ {\n  int wins;\n  std::vector<int> moves;\n};\ninline CyclicDuelPlan no_loss_cyclic_move_plan(const\
    \ std::vector<int> &a) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  for (int\
    \ x : a) {\n    if (x < 0 || x > 2) {\n      throw std::invalid_argument(\"invalid\
    \ hand\");\n    }\n  }\n  int n = (int)a.size();\n  std::vector<std::array<int,\
    \ 4>> choice(n);\n  std::array<int, 4> next{}, curr{};\n  for (int i = n; i--\
    \ > 0;) {\n    int tie = a[i], win = (tie + 1) % 3;\n    for (int p = 0; p < 4;\
    \ ++p) {\n      int s = p == win ? tie : (p == tie || next[win] + 1 >= next[tie]\
    \ ? win : tie);\n      choice[i][p] = s;\n      curr[p] = next[s] + (s == win);\n\
    \    }\n    next = curr;\n  }\n  std::vector<int> moves;\n  int last = 3;\n  for\
    \ (int i = 0; i < n; ++i) {\n    last = choice[i][last];\n    moves.push_back(last);\n\
    \  }\n  return {next[3], moves};\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/NoLossCyclicMovePlan.hpp
  requiredBy:
  - tests/sequence_transforms/range2_16.cpp
  timestamp: '2026-12-27 03:05:41+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/NoLossCyclicMovePlan.hpp
layout: document
title: "\u52DD\u3064\u304B\u3042\u3044\u3053\u3092\u4FDD\u3061\u540C\u3058\u624B\u3092\
  \u9023\u7D9A\u3055\u305B\u305A\u52DD\u6570\u3092\u6700\u5927\u5316\u3059\u308B"
---

相手の三すくみの手が順に与えられる。全ての対戦で負けず、かつ自分は同じ手を続けて出さずに、勝てる回数を最大化する。

## API

`eez::daily::no_loss_cyclic_move_plan(opponent)`

最大勝数と、自分が出す手の整数列。 各手は 0,1,2。相手 $x$ に対して $(x+1)\bmod3$ が勝ち、同じ手があいこ。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N)$ 時間・空間。

## 使用例

~~~cpp
#include "daily/algorithm/NoLossCyclicMovePlan.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=no_loss_cyclic_move_plan({0,0,0}); assert(p.wins==2 && p.moves==std::vector<int>({1,0,1}));
}
~~~

## 成立する理由

各日で使えるのは、あいこの手か勝ち手のちょうど二つだけ。直前の手と違うものについて一勝分と残り日程の最適値を比較する。常に少なくとも一方が選べる。

**関連問題：** [ABC365D](https://atcoder.jp/contests/abc365/tasks/abc365_d)
