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
    links:
    - https://28q.github.io/eezCPLibrary/daily/optimization/WeightedIntervalScheduling.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/optimization/WeightedIntervalScheduling.hpp
  bundledCode: "#line 2 \"daily/optimization/WeightedIntervalScheduling.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/daily/optimization/WeightedIntervalScheduling.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <limits>\n#include <numeric>\n\
    #include <stdexcept>\n#include <tuple>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nstruct WeightedInterval { long long start, end, value; };\nstruct WeightedIntervalSchedule\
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
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/optimization/WeightedIntervalScheduling.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/optimization/WeightedIntervalScheduling.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <limits>\n#include <numeric>\n\
    #include <stdexcept>\n#include <tuple>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nstruct WeightedInterval { long long start, end, value; };\nstruct WeightedIntervalSchedule\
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
  dependsOn: []
  isVerificationFile: false
  path: daily/optimization/WeightedIntervalScheduling.hpp
  requiredBy:
  - tests/daily_greedy_optimization.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/optimization/WeightedIntervalScheduling.hpp
layout: document
title: "\u91CD\u307F\u4ED8\u304D\u533A\u9593\u30B9\u30B1\u30B8\u30E5\u30FC\u30EA\u30F3\
  \u30B0"
---

開始時刻・終了時刻・価値を持つ半開区間の列に対して、互いに重ならない区間の合計価値の最大値と、その選び方を求める。

## API

- `eez::daily::weighted_interval_scheduling(intervals)`：`WeightedInterval{start,end,value}` の `std::vector` を渡す。
- 結果の `value` は最大価値、`indices` は選んだ元の0始まり添字を実施順に並べた列。
- 端点は負でもよい。一つの終了時刻と次の開始時刻が一致しても重ならない。$l\ge r$ の区間には `invalid_argument`。
- 価値は負でもよい。値が0以下の区間は選ばないため、空の選択では価値0になる。最適値が `long long` に収まらなければ `overflow_error`。

## 計算量

区間数 $N\ge2$ で時間 $O(N\log N)$、空間 $O(N)$。$N\le1$ は定数時間・空間。
終了時刻順に、各区間と両立する直前の区間を二分探索する。

~~~cpp
#include "daily/optimization/WeightedIntervalScheduling.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    const auto schedule = weighted_interval_scheduling({ {-5, 0, 4}, {0, 3, 6}, {-1, 4, 9}});
    assert(schedule.value == 10);
    assert((schedule.indices == std::vector<std::size_t>{0, 1}));
}
~~~
