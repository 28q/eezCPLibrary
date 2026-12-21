---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_minimum_parity_odd_cycle.cpp
    title: tests/daily_minimum_parity_odd_cycle.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/graph/MinimumParityOddCycle.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/graph/MinimumParityOddCycle.hpp
  bundledCode: "#line 2 \"daily/graph/MinimumParityOddCycle.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/MinimumParityOddCycle.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <functional>\n\
    #include <limits>\n#include <optional>\n#include <queue>\n#include <span>\n#include\
    \ <stdexcept>\n#include <tuple>\n#include <utility>\n#include <vector>\n\nnamespace\
    \ eez::daily {\n\nstruct ParityCycleEdge { int u,v; std::uint64_t weight; bool\
    \ bit = true; };\nstruct ParityOddCycle {\n    std::uint64_t weight;\n    std::vector<int>\
    \ vertices; // Repeats the initial vertex at the end.\n    std::vector<std::size_t>\
    \ edge_ids;\n};\n\n// Minimum lexicographic (weight, length) undirected cycle\
    \ of edge XOR 1.\ninline std::optional<ParityOddCycle> minimum_parity_odd_cycle(\n\
    \    int n,std::span<const ParityCycleEdge> edges) {\n    using W = std::uint64_t;\n\
    \    using Id = std::size_t;\n    using Metric = std::pair<W,int>;\n    if (n\
    \ < 0 || n > std::numeric_limits<int>::max()/2)\n        throw std::invalid_argument(\"\
    invalid parity cycle graph size\");\n    std::vector<std::vector<std::pair<int,Id>>>\
    \ graph(n);\n    for (Id e = 0; e < edges.size(); ++e) {\n        const auto [u,v,w,b]\
    \ = edges[e];\n        if (u < 0 || u >= n || v < 0 || v >= n) throw std::out_of_range(\"\
    parity cycle endpoint\");\n        graph[u].emplace_back(v,e); graph[v].emplace_back(u,e);\n\
    \    }\n\n    std::vector<int> color(n,-1),local(n), component;\n    std::optional<Metric>\
    \ best;\n    std::optional<ParityOddCycle> answer;\n    for (int r = 0; r < n;\
    \ ++r) if (color[r] < 0) {\n        component.assign(1,r);\n        color[r] =\
    \ 0; local[r] = 0;\n        bool conflict = false;\n        for (Id i = 0; i <\
    \ component.size(); ++i) {\n            const int u = component[i];\n        \
    \    for (auto [v,e] : graph[u]) {\n                const int c = color[u]^edges[e].bit;\n\
    \                if (color[v] < 0) {\n                    color[v] = c;\n    \
    \                local[v] = static_cast<int>(component.size()); component.push_back(v);\n\
    \                } else if (color[v] != c) conflict = true;\n            }\n \
    \       }\n        if (!conflict) continue;\n\n        std::vector<std::optional<Metric>>\
    \ dist(2*component.size());\n        std::vector<std::pair<int,Id>> prev(dist.size());\n\
    \        using Item = std::tuple<W,int,int>;\n        for (Id s = 0; s < component.size();\
    \ ++s) {\n            if (best && *best == Metric{0,1}) return answer;\n     \
    \       const int source = static_cast<int>(2*s), target = source+1;\n       \
    \     std::fill(dist.begin(),dist.end(),std::nullopt);\n            std::priority_queue<Item,std::vector<Item>,std::greater<Item>>\
    \ q;\n            dist[source] = Metric{0,0}; q.emplace(0,0,source);\n       \
    \     while (!q.empty()) {\n                const auto [d,h,x] = q.top(); q.pop();\n\
    \                const Metric position{d,h};\n                if (best && position\
    \ >= *best) break;\n                if (position != *dist[x]) continue;\n    \
    \            if (x == target) {\n                    best = position;\n      \
    \              ParityOddCycle cycle{d,{component[x/2]},{}};\n                \
    \    for (int p = x; p != source;) {\n                        const auto [before,edge]\
    \ = prev[p];\n                        cycle.edge_ids.push_back(edge);\n      \
    \                  cycle.vertices.push_back(component[before/2]);\n          \
    \              p = before;\n                    }\n                    std::reverse(cycle.vertices.begin(),cycle.vertices.end());\n\
    \                    std::reverse(cycle.edge_ids.begin(),cycle.edge_ids.end());\n\
    \                    answer = std::move(cycle);\n                    break;\n\
    \                }\n                const int u = component[x/2];\n          \
    \      for (auto [v,e] : graph[u]) {\n                    const auto w = edges[e].weight;\n\
    \                    if (w > std::numeric_limits<W>::max()-d) continue;\n    \
    \                const int y = 2*local[v]+((x&1)^edges[e].bit);\n            \
    \        const Metric next{d+w,h+1};\n                    if ((!best || next <\
    \ *best) && (!dist[y] || next < *dist[y])) {\n                        dist[y]\
    \ = next; prev[y] = {x,e}; q.emplace(next.first,next.second,y);\n            \
    \        }\n                }\n            }\n        }\n    }\n    return answer;\n\
    }\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/MinimumParityOddCycle.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/graph/MinimumParityOddCycle.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <functional>\n\
    #include <limits>\n#include <optional>\n#include <queue>\n#include <span>\n#include\
    \ <stdexcept>\n#include <tuple>\n#include <utility>\n#include <vector>\n\nnamespace\
    \ eez::daily {\n\nstruct ParityCycleEdge { int u,v; std::uint64_t weight; bool\
    \ bit = true; };\nstruct ParityOddCycle {\n    std::uint64_t weight;\n    std::vector<int>\
    \ vertices; // Repeats the initial vertex at the end.\n    std::vector<std::size_t>\
    \ edge_ids;\n};\n\n// Minimum lexicographic (weight, length) undirected cycle\
    \ of edge XOR 1.\ninline std::optional<ParityOddCycle> minimum_parity_odd_cycle(\n\
    \    int n,std::span<const ParityCycleEdge> edges) {\n    using W = std::uint64_t;\n\
    \    using Id = std::size_t;\n    using Metric = std::pair<W,int>;\n    if (n\
    \ < 0 || n > std::numeric_limits<int>::max()/2)\n        throw std::invalid_argument(\"\
    invalid parity cycle graph size\");\n    std::vector<std::vector<std::pair<int,Id>>>\
    \ graph(n);\n    for (Id e = 0; e < edges.size(); ++e) {\n        const auto [u,v,w,b]\
    \ = edges[e];\n        if (u < 0 || u >= n || v < 0 || v >= n) throw std::out_of_range(\"\
    parity cycle endpoint\");\n        graph[u].emplace_back(v,e); graph[v].emplace_back(u,e);\n\
    \    }\n\n    std::vector<int> color(n,-1),local(n), component;\n    std::optional<Metric>\
    \ best;\n    std::optional<ParityOddCycle> answer;\n    for (int r = 0; r < n;\
    \ ++r) if (color[r] < 0) {\n        component.assign(1,r);\n        color[r] =\
    \ 0; local[r] = 0;\n        bool conflict = false;\n        for (Id i = 0; i <\
    \ component.size(); ++i) {\n            const int u = component[i];\n        \
    \    for (auto [v,e] : graph[u]) {\n                const int c = color[u]^edges[e].bit;\n\
    \                if (color[v] < 0) {\n                    color[v] = c;\n    \
    \                local[v] = static_cast<int>(component.size()); component.push_back(v);\n\
    \                } else if (color[v] != c) conflict = true;\n            }\n \
    \       }\n        if (!conflict) continue;\n\n        std::vector<std::optional<Metric>>\
    \ dist(2*component.size());\n        std::vector<std::pair<int,Id>> prev(dist.size());\n\
    \        using Item = std::tuple<W,int,int>;\n        for (Id s = 0; s < component.size();\
    \ ++s) {\n            if (best && *best == Metric{0,1}) return answer;\n     \
    \       const int source = static_cast<int>(2*s), target = source+1;\n       \
    \     std::fill(dist.begin(),dist.end(),std::nullopt);\n            std::priority_queue<Item,std::vector<Item>,std::greater<Item>>\
    \ q;\n            dist[source] = Metric{0,0}; q.emplace(0,0,source);\n       \
    \     while (!q.empty()) {\n                const auto [d,h,x] = q.top(); q.pop();\n\
    \                const Metric position{d,h};\n                if (best && position\
    \ >= *best) break;\n                if (position != *dist[x]) continue;\n    \
    \            if (x == target) {\n                    best = position;\n      \
    \              ParityOddCycle cycle{d,{component[x/2]},{}};\n                \
    \    for (int p = x; p != source;) {\n                        const auto [before,edge]\
    \ = prev[p];\n                        cycle.edge_ids.push_back(edge);\n      \
    \                  cycle.vertices.push_back(component[before/2]);\n          \
    \              p = before;\n                    }\n                    std::reverse(cycle.vertices.begin(),cycle.vertices.end());\n\
    \                    std::reverse(cycle.edge_ids.begin(),cycle.edge_ids.end());\n\
    \                    answer = std::move(cycle);\n                    break;\n\
    \                }\n                const int u = component[x/2];\n          \
    \      for (auto [v,e] : graph[u]) {\n                    const auto w = edges[e].weight;\n\
    \                    if (w > std::numeric_limits<W>::max()-d) continue;\n    \
    \                const int y = 2*local[v]+((x&1)^edges[e].bit);\n            \
    \        const Metric next{d+w,h+1};\n                    if ((!best || next <\
    \ *best) && (!dist[y] || next < *dist[y])) {\n                        dist[y]\
    \ = next; prev[y] = {x,e}; q.emplace(next.first,next.second,y);\n            \
    \        }\n                }\n            }\n        }\n    }\n    return answer;\n\
    }\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/graph/MinimumParityOddCycle.hpp
  requiredBy:
  - tests/daily_minimum_parity_odd_cycle.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/graph/MinimumParityOddCycle.hpp
layout: document
title: "\u8FBA\u30E9\u30D9\u30EB\u306E XOR \u304C 1 \u3068\u306A\u308B\u6700\u77ED\
  \u9589\u8DEF (MinimumParityOddCycle)"
---

非負重みと 0/1 ラベルが辺に付いた無向グラフが与えられる。辺ラベルの XOR が 1 となる単純閉路のうち、重みの総和が最小のものを求める。

## 問題例

辺ごとに「状態を反転するか」が指定されている。出発状態を反転させて戻る最短の閉路を求める。全てのラベルを 1 にすると最短奇閉路になる。

## API

- `minimum_parity_odd_cycle(n,edges)`: 辺は `ParityCycleEdge{u,v,weight,bit=true}`。頂点数は $0$ 以上 `INT_MAX / 2` 以下。自己ループと多重辺を許す。ビット1の自己ループは1辺の閉路、ラベルの異なる平行辺2本は2辺の閉路になる。全ラベルが 1 の場合は通常の奇閉路。
- 可能なら最小 `weight`、巡回順の `edge_ids` と `vertices` を返す。頂点列は始点を末尾にも置く。重みが同じなら辺数を最小化。
- XOR が 1 の閉路がないか、全ての該当閉路の重みが `uint64_t` に収まらない場合は `nullopt`。上限ちょうどの重みは有効。同じ重み・辺数の解の間で選び方は未規定。

## 計算量

時間 $O(N+M+\sum_C N_C(N_C+M_C)\log(M_C+2))$、領域 $O(N+M)$。
$N,M$ は頂点・辺数。和は XOR が 1 となる閉路を含む連結成分 $C$ のみで取り、$N_C,M_C$ はその成分の頂点・辺数。 C++20、AVX2 不要です。

矛盾しない連結成分を色付けで除外する。残りの成分では XOR の累積値で頂点を二層に分け、同じ頂点の異なる層を結ぶ最短歩道を比較する。重みの後に辺数を最小化すると、全体の最適解は単純閉路になる。

```cpp
#include "daily/graph/MinimumParityOddCycle.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
        const std::vector<ParityCycleEdge> edges{ {0,1,3,true}, {0,1,4,false}, {1,2,1,true} };
        const auto a = minimum_parity_odd_cycle(3,edges);
        assert(a && a->weight == 7 && a->edge_ids.size() == 2);
}
```
