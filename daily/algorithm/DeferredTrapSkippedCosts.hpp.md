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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/DeferredTrapSkippedCosts.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DeferredTrapSkippedCosts.hpp
  bundledCode: "#line 2 \"daily/algorithm/DeferredTrapSkippedCosts.hpp\"\n       \
    \      // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DeferredTrapSkippedCosts.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/DeferredTrapSkippedCosts.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <functional>\n\
    #include <limits>\n#include <numeric>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\nstruct TrapSkipPlan {\n  std::int64_t\
    \ cost;\n  std::vector<int> skipped;\n};\ninline TrapSkipPlan deferred_trap_skipped_costs(const\
    \ std::vector<int> &a, int k) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (k <\
    \ 0) {\n    throw std::invalid_argument(\"negative skip budget\");\n  }\n  using\
    \ L = std::int64_t;\n  int n = (int)a.size();\n  k = std::min(k, n);\n  using\
    \ E = std::pair<L, int>;\n  std::vector<E> v;\n  for (int i = 0; i < n; ++i) {\n\
    \    v.emplace_back(L(a[i]) - (n - i - 1), i);\n  }\n  std::sort(v.begin(), v.end(),\
    \ std::greater<E>());\n  L base = std::accumulate(a.begin(), a.end(), L(0)), saved\
    \ = 0, best = base;\n  int used = 0;\n  for (int s = 1; s <= k; ++s) {\n    saved\
    \ += v[s - 1].first;\n    L c = base - saved - L(s) * (s - 1) / 2;\n    if (c\
    \ < best) {\n      best = c;\n      used = s;\n    }\n  }\n  std::vector<int>\
    \ ids;\n  for (int i = 0; i < used; ++i) {\n    ids.push_back(v[i].second);\n\
    \  }\n  std::sort(ids.begin(), ids.end());\n  return {best, ids};\n}\n} // namespace\
    \ eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DeferredTrapSkippedCosts.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/DeferredTrapSkippedCosts.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <functional>\n\
    #include <limits>\n#include <numeric>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\nstruct TrapSkipPlan {\n  std::int64_t\
    \ cost;\n  std::vector<int> skipped;\n};\ninline TrapSkipPlan deferred_trap_skipped_costs(const\
    \ std::vector<int> &a, int k) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (k <\
    \ 0) {\n    throw std::invalid_argument(\"negative skip budget\");\n  }\n  using\
    \ L = std::int64_t;\n  int n = (int)a.size();\n  k = std::min(k, n);\n  using\
    \ E = std::pair<L, int>;\n  std::vector<E> v;\n  for (int i = 0; i < n; ++i) {\n\
    \    v.emplace_back(L(a[i]) - (n - i - 1), i);\n  }\n  std::sort(v.begin(), v.end(),\
    \ std::greater<E>());\n  L base = std::accumulate(a.begin(), a.end(), L(0)), saved\
    \ = 0, best = base;\n  int used = 0;\n  for (int s = 1; s <= k; ++s) {\n    saved\
    \ += v[s - 1].first;\n    L c = base - saved - L(s) * (s - 1) / 2;\n    if (c\
    \ < best) {\n      best = c;\n      used = s;\n    }\n  }\n  std::vector<int>\
    \ ids;\n  for (int i = 0; i < used; ++i) {\n    ids.push_back(v[i].second);\n\
    \  }\n  std::sort(ids.begin(), ids.end());\n  return {best, ids};\n}\n} // namespace\
    \ eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/DeferredTrapSkippedCosts.hpp
  requiredBy:
  - tests/sequence_transforms/range2_15.cpp
  timestamp: '2026-12-27 03:05:41+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/DeferredTrapSkippedCosts.hpp
layout: document
title: "\u9AD8\u3005 K \u9805\u3092\u98DB\u3070\u3059\u3068\u4EE5\u964D\u306E\u52A0\
  \u7B97\u8CBB\u7528\u304C\u5897\u3048\u308B\u6700\u5C0F\u53D6\u5F97\u8CBB\u7528"
---

列の各位置を通って基礎額に過去のスキップ数を加えた額を払うか、その位置を無料で飛ばす。高々 $K$ 回飛ばせるとき、総支払額を最小化する。

## API

`eez::daily::deferred_trap_skipped_costs(a,k)`

最小額と飛ばす位置の昇順列。同額なら少ないスキップを選ぶ。 $K\ge0$。基礎額は負でもよい。割増は飛ばした位置自身には課されない。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N\log N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/DeferredTrapSkippedCosts.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=deferred_trap_skipped_costs({3,1,8},1); assert(p.cost==4 && p.skipped==std::vector<int>{2});
}
~~~

## 成立する理由

$s$ 箇所を飛ばすとき各スキップによる純節約は $a_i-(N-1-i)$。飛ばした組同士の割増が課されない補正 $s(s-1)/2$ は位置によらない。純節約の大きい順に取り、各 $s\le K$ を比較する。

**関連問題：** [CF1684D](https://codeforces.com/contest/1684/problem/D)
