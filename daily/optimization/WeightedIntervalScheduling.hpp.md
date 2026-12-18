---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_greedy_optimization.cpp
    title: tests/daily_greedy_optimization.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/optimization/WeightedIntervalScheduling.hpp\"\n#include\
    \ <algorithm>\n#include <cstddef>\n#include <limits>\n#include <numeric>\n#include\
    \ <stdexcept>\n#include <tuple>\n#include <vector>\n\nnamespace eez::daily {\n\
    struct WeightedInterval { long long start, end, value; };\nstruct WeightedIntervalSchedule\
    \ { long long value; std::vector<std::size_t> indices; };\n\n// Select pairwise\
    \ disjoint half-open intervals; touching endpoints are allowed.\ninline WeightedIntervalSchedule\
    \ weighted_interval_scheduling(const std::vector<WeightedInterval>& intervals)\
    \ {\n    const auto n = intervals.size();\n    std::vector<std::size_t> order(n);\n\
    \    std::iota(order.begin(), order.end(), std::size_t{0});\n    for (const auto&\
    \ x : intervals)\n        if (x.start >= x.end) throw std::invalid_argument(\"\
    interval must have positive length\");\n    std::sort(order.begin(), order.end(),\
    \ [&](auto i, auto j) {\n        const auto& a = intervals[i];\n        const\
    \ auto& b = intervals[j];\n        return std::tie(a.end, a.start, i) < std::tie(b.end,\
    \ b.start, j);\n    });\n    std::vector<long long> ends, dp(n + 1);\n    std::vector<std::size_t>\
    \ prev(n + 1);\n    ends.reserve(n);\n    for (std::size_t i = 0; i < n; ++i)\
    \ {\n        const auto [l,r,v] = intervals[order[i]];\n        const auto p =\
    \ std::upper_bound(ends.begin(), ends.end(), l) - ends.begin();\n        if (v\
    \ > 0 && dp[p] > std::numeric_limits<long long>::max() - v)\n            throw\
    \ std::overflow_error(\"weighted interval objective\");\n        const auto take\
    \ = v > 0 ? dp[p] + v : 0;\n        dp[i + 1] = dp[i];\n        prev[i + 1] =\
    \ i;\n        if (take > dp[i]) {\n            dp[i + 1] = take;\n           \
    \ prev[i + 1] = static_cast<std::size_t>(p);\n        }\n        ends.push_back(r);\n\
    \    }\n    WeightedIntervalSchedule res{dp[n], {}};\n    for (auto i = n; i;\
    \ i = prev[i])\n        if (dp[i] != dp[i - 1]) res.indices.push_back(order[i\
    \ - 1]);\n    std::reverse(res.indices.begin(), res.indices.end());\n    return\
    \ res;\n}\n} // namespace eez::daily\n"
  code: "#pragma once\n#include <algorithm>\n#include <cstddef>\n#include <limits>\n\
    #include <numeric>\n#include <stdexcept>\n#include <tuple>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct WeightedInterval { long long start, end, value;\
    \ };\nstruct WeightedIntervalSchedule { long long value; std::vector<std::size_t>\
    \ indices; };\n\n// Select pairwise disjoint half-open intervals; touching endpoints\
    \ are allowed.\ninline WeightedIntervalSchedule weighted_interval_scheduling(const\
    \ std::vector<WeightedInterval>& intervals) {\n    const auto n = intervals.size();\n\
    \    std::vector<std::size_t> order(n);\n    std::iota(order.begin(), order.end(),\
    \ std::size_t{0});\n    for (const auto& x : intervals)\n        if (x.start >=\
    \ x.end) throw std::invalid_argument(\"interval must have positive length\");\n\
    \    std::sort(order.begin(), order.end(), [&](auto i, auto j) {\n        const\
    \ auto& a = intervals[i];\n        const auto& b = intervals[j];\n        return\
    \ std::tie(a.end, a.start, i) < std::tie(b.end, b.start, j);\n    });\n    std::vector<long\
    \ long> ends, dp(n + 1);\n    std::vector<std::size_t> prev(n + 1);\n    ends.reserve(n);\n\
    \    for (std::size_t i = 0; i < n; ++i) {\n        const auto [l,r,v] = intervals[order[i]];\n\
    \        const auto p = std::upper_bound(ends.begin(), ends.end(), l) - ends.begin();\n\
    \        if (v > 0 && dp[p] > std::numeric_limits<long long>::max() - v)\n   \
    \         throw std::overflow_error(\"weighted interval objective\");\n      \
    \  const auto take = v > 0 ? dp[p] + v : 0;\n        dp[i + 1] = dp[i];\n    \
    \    prev[i + 1] = i;\n        if (take > dp[i]) {\n            dp[i + 1] = take;\n\
    \            prev[i + 1] = static_cast<std::size_t>(p);\n        }\n        ends.push_back(r);\n\
    \    }\n    WeightedIntervalSchedule res{dp[n], {}};\n    for (auto i = n; i;\
    \ i = prev[i])\n        if (dp[i] != dp[i - 1]) res.indices.push_back(order[i\
    \ - 1]);\n    std::reverse(res.indices.begin(), res.indices.end());\n    return\
    \ res;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/optimization/WeightedIntervalScheduling.hpp
  requiredBy:
  - tests/daily_greedy_optimization.cpp
  timestamp: '2026-12-19 00:43:51+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/optimization/WeightedIntervalScheduling.hpp
layout: document
title: "\u91CD\u307F\u4ED8\u304D\u533A\u9593\u30B9\u30B1\u30B8\u30E5\u30FC\u30EA\u30F3\
  \u30B0"
---

開始時刻・終了時刻・価値を持つ区間列に対して、互いに重ならない区間の合計価値の最大値と、その区間列を求める。

## API

- `weighted_interval_scheduling(intervals)`：各区間を `{start,end,value}` で指定する。
- 結果の `value` は最大価値、`indices` は選んだ元の区間番号を実施順に並べた列。空の選択も可能。
- 区間は半開区間 $[l,r)$。一つの終了時刻と次の開始時刻が一致してもよい。

## 制約（適用条件）

- 各区間は $l<r$。負の価値も指定できる。最適値が符号付き64ビットに収まらなければ `std::overflow_error`。
- $N\geq2$ で時間 $O(N\log N)$、空間 $O(N)$。
