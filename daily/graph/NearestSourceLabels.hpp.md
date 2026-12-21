---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/nearest_source_labels.cpp
    title: tests/nearest_source_labels.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/graph/NearestSourceLabels.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/graph/NearestSourceLabels.hpp
  bundledCode: "#line 2 \"daily/graph/NearestSourceLabels.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/NearestSourceLabels.hpp.html\n\
    \n#include <cassert>\n#include <functional>\n#include <limits>\n#include <queue>\n\
    #include <set>\n#include <span>\n#include <tuple>\n#include <utility>\n#include\
    \ <vector>\n\nnamespace eez::daily {\n\nstruct LabelledSource {\n    int vertex,\
    \ label;\n    long long distance = 0;\n};\n\n// graph[u] contains (destination,\
    \ nonnegative weight).\n// Return up to k distinct labels per vertex, sorted by\
    \ (distance, label).\n// Distances above LLONG_MAX are omitted. Initial distances\
    \ are nonnegative.\ninline std::vector<std::vector<std::pair<long long,int>>>\
    \ nearest_source_labels(\n    const std::vector<std::vector<std::pair<int,long\
    \ long>>>& graph,\n    std::span<const LabelledSource> sources, int k) {\n   \
    \ assert(k >= 0);\n    const int n = int(graph.size());\n    std::vector<std::vector<std::pair<long\
    \ long,int>>> result(n);\n    if (k <= 0) return result;\n    using Item = std::tuple<long\
    \ long,int,int>; // distance, label, vertex\n    std::vector<Item> initial;\n\
    \    initial.reserve(sources.size());\n    for (auto [v, label, d] : sources)\
    \ {\n        assert(0 <= v && v < n && d >= 0);\n        initial.emplace_back(d,\
    \ label, v);\n    }\n    std::priority_queue<Item, std::vector<Item>, std::greater<Item>>\n\
    \        heap(std::greater<Item>{}, std::move(initial));\n    std::set<std::pair<int,int>>\
    \ accepted;\n    while (!heap.empty()) {\n        auto [d, label, v] = heap.top();\n\
    \        heap.pop();\n        if (int(result[v].size()) >= k || !accepted.emplace(v,\
    \ label).second)\n            continue;\n        result[v].emplace_back(d, label);\n\
    \        for (auto [u,w] : graph[v]) {\n            assert(0 <= u && u < n &&\
    \ w >= 0);\n            if (w <= std::numeric_limits<long long>::max() - d &&\n\
    \                int(result[u].size()) < k)\n                heap.emplace(d+w,\
    \ label, u);\n        }\n    }\n    return result;\n}\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/NearestSourceLabels.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/graph/NearestSourceLabels.hpp.html\n\
    \n#include <cassert>\n#include <functional>\n#include <limits>\n#include <queue>\n\
    #include <set>\n#include <span>\n#include <tuple>\n#include <utility>\n#include\
    \ <vector>\n\nnamespace eez::daily {\n\nstruct LabelledSource {\n    int vertex,\
    \ label;\n    long long distance = 0;\n};\n\n// graph[u] contains (destination,\
    \ nonnegative weight).\n// Return up to k distinct labels per vertex, sorted by\
    \ (distance, label).\n// Distances above LLONG_MAX are omitted. Initial distances\
    \ are nonnegative.\ninline std::vector<std::vector<std::pair<long long,int>>>\
    \ nearest_source_labels(\n    const std::vector<std::vector<std::pair<int,long\
    \ long>>>& graph,\n    std::span<const LabelledSource> sources, int k) {\n   \
    \ assert(k >= 0);\n    const int n = int(graph.size());\n    std::vector<std::vector<std::pair<long\
    \ long,int>>> result(n);\n    if (k <= 0) return result;\n    using Item = std::tuple<long\
    \ long,int,int>; // distance, label, vertex\n    std::vector<Item> initial;\n\
    \    initial.reserve(sources.size());\n    for (auto [v, label, d] : sources)\
    \ {\n        assert(0 <= v && v < n && d >= 0);\n        initial.emplace_back(d,\
    \ label, v);\n    }\n    std::priority_queue<Item, std::vector<Item>, std::greater<Item>>\n\
    \        heap(std::greater<Item>{}, std::move(initial));\n    std::set<std::pair<int,int>>\
    \ accepted;\n    while (!heap.empty()) {\n        auto [d, label, v] = heap.top();\n\
    \        heap.pop();\n        if (int(result[v].size()) >= k || !accepted.emplace(v,\
    \ label).second)\n            continue;\n        result[v].emplace_back(d, label);\n\
    \        for (auto [u,w] : graph[v]) {\n            assert(0 <= u && u < n &&\
    \ w >= 0);\n            if (w <= std::numeric_limits<long long>::max() - d &&\n\
    \                int(result[u].size()) < k)\n                heap.emplace(d+w,\
    \ label, u);\n        }\n    }\n    return result;\n}\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/graph/NearestSourceLabels.hpp
  requiredBy:
  - tests/nearest_source_labels.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/graph/NearestSourceLabels.hpp
layout: document
title: "\u6700\u8FD1\u508D\u306E\u7570\u306A\u308B\u30E9\u30D9\u30EB\u3092 k \u500B\
  \u6C42\u3081\u308B (NearestSourceLabels)"
---

各始点にラベルが付いている有向グラフで、頂点ごとに、
始点からその頂点への有向距離が近い異なるラベルを最大 $k$ 個求める。逆向きの距離ではない。
同じラベルに複数の始点があるときは、そのうち最も近い始点の距離を使います。
例えば頂点ごとに禁止ラベルが 1 個なら、上位 2 個から禁止されていないものを選べます。

```cpp
#include "daily/graph/NearestSourceLabels.hpp"

int main() {
    using namespace eez::daily;
    std::vector<std::vector<std::pair<int, long long>>> g(3);
    g[0].emplace_back(2, 3);
    g[1].emplace_back(2, 1);
    std::vector<LabelledSource> sources;
    sources.push_back({0, 7, 0});
    sources.push_back({1, 4, 2});
    auto best = nearest_source_labels(g, sources, 2);
    // 頂点 2 は両ラベルまで距離 3。同着はラベル 4 が先。
    return best[2] != std::vector<std::pair<long long, int>>{ {3, 4}, {3, 7} };
}
```

## API

名前空間は `eez::daily` です。

- `LabelledSource{int vertex, int label, long long distance = 0}`:
  始点、ラベル、初期距離。ラベルは負の整数でも構いません。
- `nearest_source_labels(graph, sources, k)`:
  `graph` は `std::vector<std::vector<std::pair<int, long long>>>`。
  各辺を「終点、重み」の順で渡します。
  `sources` は `std::span<const LabelledSource>` です。
  戻り値は、頂点ごとに「距離、ラベル」を昇順に並べた配列です。

頂点は 0 始まりで、頂点数は `int` の範囲内、`k >= 0` とします。
辺の重みと初期距離は 0 以上です。多重辺、自己ループ、重み 0 の辺を許します。
候補が足りなければ実際に届くラベルだけを返す。`k = 0` なら始点列も辺も走査せず、各頂点の結果は空。
返すのは始点 ID や経路ではなく、初期距離を加えた距離とラベル。端点・重み・$k$ の正当性は前提です。一部は `assert` で確認しますが、到達しない辺まで実行時に検査するわけではありません。
`LLONG_MAX` までの距離は返し、それを超える経路は候補に含めません。

## 仕組みと計算量

多始点 Dijkstra を使い、距離が同じ候補はラベル順に処理します。
頂点に同じラベルが確定済みなら、その候補の探索を止めます。
異なる k 個のラベルが確定済みの場合も、探索を続ける必要はありません。
どの辺列を続けても、先に到着した k 個のラベルも同じ辺列を進めば
距離・ラベル順で元の候補以下になり、その候補は上位 k 個に入りません。

頂点数 $N$、辺数 $M$、初期候補数 $S$、$H=S+kM$ とする。
時間は $O(N+H\log H)$、結果を含む追加領域は $O(N+H)$。優先度付きキューへの登録数が $1$ 以下なら時間 $O(N)$。
$k=0$ では時間・領域とも $O(N)$（$N=0$ なら定数）。
C++20 で動作し、AVX2 は不要です。
