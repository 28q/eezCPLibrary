---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_offline_toolkit.cpp
    title: tests/daily_offline_toolkit.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ParallelBinarySearch.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ParallelBinarySearch.hpp
  bundledCode: "#line 2 \"daily/algorithm/ParallelBinarySearch.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/ParallelBinarySearch.hpp.html\n\
    #include <algorithm>\n#include <limits>\n#include <numeric>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\n// Prefix t\
    \ has exactly t applied updates; first true is in [0, updates], or updates+1.\n\
    template<class Reset, class Apply, class Pred>\nstd::vector<int> parallel_binary_search(int\
    \ updates, int queries, Reset reset, Apply apply, Pred pred) {\n    if (updates\
    \ < 0 || updates == std::numeric_limits<int>::max() || queries < 0)\n        throw\
    \ std::invalid_argument(\"parallel binary search dimensions\");\n    std::vector<int>\
    \ lo(queries, -1), hi(queries, updates + 1);\n    std::vector<std::pair<int, int>>\
    \ order;\n    order.reserve(queries);\n    for (;;) {\n        order.clear();\n\
    \        for (int q = 0; q < queries; ++q) {\n            if (lo[q] + 1 >= hi[q])\
    \ continue;\n            const int t = std::midpoint(lo[q], hi[q]);\n        \
    \    order.emplace_back(t, q);\n        }\n        if (order.empty()) return hi;\n\
    \        std::sort(order.begin(), order.end());\n        reset();\n        int\
    \ done = 0;\n        for (auto [t, q] : order) {\n            while (done < t)\
    \ apply(done++);\n            (pred(q) ? hi[q] : lo[q]) = t;\n        }\n    }\n\
    }\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ParallelBinarySearch.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ParallelBinarySearch.hpp.html\n\
    #include <algorithm>\n#include <limits>\n#include <numeric>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\n// Prefix t\
    \ has exactly t applied updates; first true is in [0, updates], or updates+1.\n\
    template<class Reset, class Apply, class Pred>\nstd::vector<int> parallel_binary_search(int\
    \ updates, int queries, Reset reset, Apply apply, Pred pred) {\n    if (updates\
    \ < 0 || updates == std::numeric_limits<int>::max() || queries < 0)\n        throw\
    \ std::invalid_argument(\"parallel binary search dimensions\");\n    std::vector<int>\
    \ lo(queries, -1), hi(queries, updates + 1);\n    std::vector<std::pair<int, int>>\
    \ order;\n    order.reserve(queries);\n    for (;;) {\n        order.clear();\n\
    \        for (int q = 0; q < queries; ++q) {\n            if (lo[q] + 1 >= hi[q])\
    \ continue;\n            const int t = std::midpoint(lo[q], hi[q]);\n        \
    \    order.emplace_back(t, q);\n        }\n        if (order.empty()) return hi;\n\
    \        std::sort(order.begin(), order.end());\n        reset();\n        int\
    \ done = 0;\n        for (auto [t, q] : order) {\n            while (done < t)\
    \ apply(done++);\n            (pred(q) ? hi[q] : lo[q]) = t;\n        }\n    }\n\
    }\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ParallelBinarySearch.hpp
  requiredBy:
  - tests/daily_offline_toolkit.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ParallelBinarySearch.hpp
layout: document
title: "\u4E26\u5217\u4E8C\u5206\u63A2\u7D22\uFF08\u5404\u5358\u8ABF\u6761\u4EF6\u304C\
  \u521D\u3081\u3066\u771F\u306B\u306A\u308B\u6642\u523B\uFF09"
---

更新列と、更新の接頭辞に対する単調な条件列が与えられる。各条件が初めて真になるまでに必要な更新数を求める。

## API

- `parallel_binary_search(updates,queries,reset,apply,pred)`：更新数 $U$、条件数 $Q$、コールバックを指定する。
- `reset()` は更新を1件も適用していない状態に戻す。`apply(i)` は $0$ 始まりの番号 $i$ の更新を適用する。`pred(q)` は現在の状態を変更せずに条件 $q$ の真偽を返す。
- 結果は条件番号順の接頭辞長。`0` は更新前から真、$U+1$ は最後まで偽を表します。
  $U+1$ 件の更新を実行することはなく、結果の番兵としてのみ使います。

## 制約（適用条件）

- 各条件は同じ接頭辞長に対して常に同じ値を返し、一度真になったら以後も真であること。
- $$0\leq U<\mathrm{INT\_MAX}$$、$Q\ge0$。$Q=0$ では空の結果を返しコールバックを呼ばない。範囲外の $U,Q$ は `std::invalid_argument`。
- 終了時に状態を初期化したり、答えの接頭辞に合わせ直したりはしません。

## 計算量

反復回数 $O(\log(U+2))$。各回は 1 回のリセット、最大 $U$ 回の更新、最大 $Q$ 回の判定。
コールバックを除く計算は各回 $O(Q\log Q)$（中点の収集・整列）、追加領域は $O(Q)$。$Q=1$ なら各回のコールバック外は定数時間。$Q=0$ なら定数時間・領域で終了。
