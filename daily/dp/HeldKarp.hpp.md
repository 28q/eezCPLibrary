---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_dp_toolkit.cpp
    title: tests/daily_dp_toolkit.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/dp/HeldKarp.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/dp/HeldKarp.hpp
  bundledCode: "#line 2 \"daily/dp/HeldKarp.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/dp/HeldKarp.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <limits>\n#include <optional>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nstruct HeldKarpResult {\n    long long cost;\n    std::vector<int> path;\n\
    };\n\n// Dense directed nonnegative cost matrix; inf means absent. Cycle includes\
    \ its repeated start.\ninline std::optional<HeldKarpResult> held_karp(const std::vector<std::vector<long\
    \ long>>& cost,\n                                               int start, int\
    \ finish = -1, bool cycle = false) {\n    if (cost.empty() || cost.size() > 22)\
    \ throw std::invalid_argument(\"held_karp vertex count\");\n    const int n =\
    \ static_cast<int>(cost.size());\n    constexpr auto inf = std::numeric_limits<long\
    \ long>::max();\n    if (start < 0 || start >= n || finish < -1 || finish >= n\
    \ || (cycle && finish != -1))\n        throw std::invalid_argument(\"held_karp\
    \ terminals\");\n    for (const auto& row : cost) {\n        if (row.size() !=\
    \ cost.size() ||\n            !std::all_of(row.begin(), row.end(), [](long long\
    \ x) { return x >= 0; }))\n            throw std::invalid_argument(\"held_karp\
    \ costs\");\n    }\n    if (n == 1) return HeldKarpResult{0, cycle ? std::vector<int>{start,\
    \ start} : std::vector<int>{start}};\n    if (n >= std::numeric_limits<std::size_t>::digits)\
    \ throw std::length_error(\"held_karp states\");\n    const auto states = std::size_t{1}\
    \ << n, first = std::size_t{1} << start;\n    if (!cycle && finish == start) return\
    \ std::nullopt;\n    if (states > std::vector<long long>{}.max_size() / n) throw\
    \ std::length_error(\"held_karp table\");\n    std::vector<long long> dp(states\
    \ * n, inf);\n    std::vector<signed char> parent(states * n, -1);\n    auto id\
    \ = [n](std::size_t mask, int v) { return mask * n + v; };\n    dp[id(first, start)]\
    \ = 0;\n    for (std::size_t mask = first; mask < states; ++mask) if (mask & first)\n\
    \        for (int v = 0; v < n; ++v) {\n            const auto d = dp[id(mask,\
    \ v)];\n            if (d == inf) continue;\n            for (int w = 0; w < n;\
    \ ++w) {\n                const auto bit = std::size_t{1} << w;\n            \
    \    if ((mask & bit) || cost[v][w] >= inf - d) continue;\n                const\
    \ auto at = id(mask | bit, w);\n                if (d + cost[v][w] < dp[at]) {\n\
    \                    dp[at] = d + cost[v][w];\n                    parent[at]\
    \ = static_cast<signed char>(v);\n                }\n            }\n        }\n\
    \    int last = -1;\n    long long best = inf;\n    for (int v = 0; v < n; ++v)\
    \ {\n        if (finish != -1 && finish != v) continue;\n        auto d = dp[id(states\
    \ - 1, v)];\n        if (d == inf) continue;\n        if (cycle) {\n         \
    \   if (cost[v][start] >= inf - d) continue;\n            d += cost[v][start];\n\
    \        }\n        if (d < best) best = d, last = v;\n    }\n    if (last ==\
    \ -1) return std::nullopt;\n    std::vector<int> path;\n    if (cycle) path.push_back(start);\n\
    \    for (auto mask = states - 1; last != -1;) {\n        path.push_back(last);\n\
    \        const int prev = parent[id(mask, last)];\n        mask ^= std::size_t{1}\
    \ << last;\n        last = prev;\n    }\n    std::reverse(path.begin(), path.end());\n\
    \    return HeldKarpResult{best, std::move(path)};\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/dp/HeldKarp.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/dp/HeldKarp.hpp.html\n#include <algorithm>\n\
    #include <cstddef>\n#include <limits>\n#include <optional>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\nstruct HeldKarpResult\
    \ {\n    long long cost;\n    std::vector<int> path;\n};\n\n// Dense directed\
    \ nonnegative cost matrix; inf means absent. Cycle includes its repeated start.\n\
    inline std::optional<HeldKarpResult> held_karp(const std::vector<std::vector<long\
    \ long>>& cost,\n                                               int start, int\
    \ finish = -1, bool cycle = false) {\n    if (cost.empty() || cost.size() > 22)\
    \ throw std::invalid_argument(\"held_karp vertex count\");\n    const int n =\
    \ static_cast<int>(cost.size());\n    constexpr auto inf = std::numeric_limits<long\
    \ long>::max();\n    if (start < 0 || start >= n || finish < -1 || finish >= n\
    \ || (cycle && finish != -1))\n        throw std::invalid_argument(\"held_karp\
    \ terminals\");\n    for (const auto& row : cost) {\n        if (row.size() !=\
    \ cost.size() ||\n            !std::all_of(row.begin(), row.end(), [](long long\
    \ x) { return x >= 0; }))\n            throw std::invalid_argument(\"held_karp\
    \ costs\");\n    }\n    if (n == 1) return HeldKarpResult{0, cycle ? std::vector<int>{start,\
    \ start} : std::vector<int>{start}};\n    if (n >= std::numeric_limits<std::size_t>::digits)\
    \ throw std::length_error(\"held_karp states\");\n    const auto states = std::size_t{1}\
    \ << n, first = std::size_t{1} << start;\n    if (!cycle && finish == start) return\
    \ std::nullopt;\n    if (states > std::vector<long long>{}.max_size() / n) throw\
    \ std::length_error(\"held_karp table\");\n    std::vector<long long> dp(states\
    \ * n, inf);\n    std::vector<signed char> parent(states * n, -1);\n    auto id\
    \ = [n](std::size_t mask, int v) { return mask * n + v; };\n    dp[id(first, start)]\
    \ = 0;\n    for (std::size_t mask = first; mask < states; ++mask) if (mask & first)\n\
    \        for (int v = 0; v < n; ++v) {\n            const auto d = dp[id(mask,\
    \ v)];\n            if (d == inf) continue;\n            for (int w = 0; w < n;\
    \ ++w) {\n                const auto bit = std::size_t{1} << w;\n            \
    \    if ((mask & bit) || cost[v][w] >= inf - d) continue;\n                const\
    \ auto at = id(mask | bit, w);\n                if (d + cost[v][w] < dp[at]) {\n\
    \                    dp[at] = d + cost[v][w];\n                    parent[at]\
    \ = static_cast<signed char>(v);\n                }\n            }\n        }\n\
    \    int last = -1;\n    long long best = inf;\n    for (int v = 0; v < n; ++v)\
    \ {\n        if (finish != -1 && finish != v) continue;\n        auto d = dp[id(states\
    \ - 1, v)];\n        if (d == inf) continue;\n        if (cycle) {\n         \
    \   if (cost[v][start] >= inf - d) continue;\n            d += cost[v][start];\n\
    \        }\n        if (d < best) best = d, last = v;\n    }\n    if (last ==\
    \ -1) return std::nullopt;\n    std::vector<int> path;\n    if (cycle) path.push_back(start);\n\
    \    for (auto mask = states - 1; last != -1;) {\n        path.push_back(last);\n\
    \        const int prev = parent[id(mask, last)];\n        mask ^= std::size_t{1}\
    \ << last;\n        last = prev;\n    }\n    std::reverse(path.begin(), path.end());\n\
    \    return HeldKarpResult{best, std::move(path)};\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/dp/HeldKarp.hpp
  requiredBy:
  - tests/daily_dp_toolkit.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/dp/HeldKarp.hpp
layout: document
title: "\u30CF\u30DF\u30EB\u30C8\u30F3\u8DEF\u30FB\u5DE1\u56DE\u8DEF\u306E\u6700\u5C0F\
  \u8CBB\u7528"
---

非負の辺費用を持つ有向グラフと始点に対して、全頂点を1回ずつ通る最小費用の路、または始点に戻る最小費用の巡回路を求める。

## API

- `eez::daily::held_karp(cost,start,finish=-1,cycle=false)`：`cost[u][v]` が有向辺 $u\to v$ の費用。始点・終点は0始まり。`finish=-1` は終点自由。巡回路の場合は `cycle=true` とし、`finish=-1` を指定する。
- 戻り値の `cost` は最小費用、`path` は頂点列。巡回路では末尾にも始点を含む。扱える費用範囲内の該当経路がなければ `nullopt`。$N>1$ の路で終点に始点を指定しても `nullopt`。
- 頂点1個の場合、辺を使わず費用0とする。巡回路でも自己ループの有無や費用は見ず、頂点列には始点を2回並べる。

## 制約（適用条件）

- $1\leq N\leq22$。行列は正方、費用は非負。辺がなければ `LLONG_MAX`。`N=0`、$N>22$、負の費用、不正な行列寸法や端点には `invalid_argument`。
- 費用の合計が `LLONG_MAX` 以上の経路は候補外。経路なしの場合と、全候補の費用がこの上限以上の場合は区別しない。
- 時間 $O(N^2 2^N)$、空間 $O(N2^N)$。各状態に `long long` の費用と `signed char` の復元情報を持つ。通常の型サイズでは $N=22$ の表だけで約792 MiB となるため、頂点数上限まで使えるとは限らない。

## 使用例

~~~cpp
#include "daily/dp/HeldKarp.hpp"
#include <cassert>
int main() {
    const auto result = eez::daily::held_karp({ {0, 1, 9}, {9, 0, 2}, {4, 9, 0}}, 0, -1, true);
    assert(result && result->cost == 7);
    assert((result->path == std::vector<int>{0, 1, 2, 0}));
}
~~~
