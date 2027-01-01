---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: daily/algorithm/PricedIntervalToggles.hpp
    title: "\u8CBB\u7528\u4ED8\u304D\u6307\u5B9A\u533A\u9593\u306E\u30D3\u30C3\u30C8\
      \u53CD\u8EE2\u306B\u3088\u308B\u6700\u5C0F\u5909\u63DB\u8CBB\u7528"
  - icon: ':warning:'
    path: daily/algorithm/UndirectedStreetInspection.hpp
    title: "\u6307\u5B9A\u59CB\u70B9\u7D42\u70B9\u306E\u5168\u8FBA\u5DE1\u56DE\u6700\
      \u77ED\u8DEF\uFF08\u4E2D\u56FD\u4EBA\u90F5\u4FBF\u914D\u9054\u554F\u984C\uFF09"
  - icon: ':warning:'
    path: tests/daily_small_terminal_t_join.cpp
    title: tests/daily_small_terminal_t_join.cpp
  - icon: ':warning:'
    path: tests/sequence_transforms/range_05.cpp
    title: tests/sequence_transforms/range_05.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/batch05.cpp
    title: tests/sequence_transport/batch05.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/graph/SmallTerminalTJoin.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/graph/SmallTerminalTJoin.hpp
  bundledCode: "#line 2 \"daily/graph/SmallTerminalTJoin.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/SmallTerminalTJoin.hpp.html\n\
    #include <bit>\n#include <cstddef>\n#include <cstdint>\n#include <functional>\n\
    #include <limits>\n#include <optional>\n#include <queue>\n#include <span>\n#include\
    \ <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\
    struct TJoinEdge { int u,v; std::int64_t weight; };\nstruct TJoinResult { std::int64_t\
    \ weight; std::vector<std::size_t> edges; };\n\n// The odd-degree vertices of\
    \ the returned edge subset are exactly terminals.\ninline std::optional<TJoinResult>\
    \ minimum_small_terminal_t_join(\n    int n,std::span<const TJoinEdge> edges,std::span<const\
    \ int> terminals) {\n    using U=std::uint64_t;\n    using Id=std::size_t;\n \
    \   using Mask=std::uint32_t;\n    constexpr U inf=std::numeric_limits<U>::max();\n\
    \    constexpr U max_cost=std::numeric_limits<std::int64_t>::max();\n    if(n<0)\
    \ throw std::invalid_argument(\"negative T-join vertex count\");\n    if(terminals.size()>22)\
    \ throw std::length_error(\"at most 22 T-join terminals\");\n    auto check=[&](int\
    \ v) {\n        if(v<0 || v>=n) throw std::out_of_range(\"T-join vertex\");\n\
    \    };\n    std::vector<bool> marked(n);\n    for(int v:terminals) {\n      \
    \  check(v);\n        if(marked[v]) throw std::invalid_argument(\"duplicate T-join\
    \ terminal\");\n        marked[v]=true;\n    }\n    U total=0;\n    std::vector<std::vector<Id>>\
    \ adj(n);\n    for(Id i=0;i<edges.size();++i) {\n        auto [u,v,w]=edges[i];check(u);check(v);\n\
    \        if(w<0) throw std::invalid_argument(\"negative T-join weight\");\n  \
    \      if(U(w)>max_cost-total) throw std::overflow_error(\"T-join input weight\
    \ sum\");\n        total+=U(w);\n        if(u!=v) {adj[u].push_back(i);adj[v].push_back(i);}\n\
    \    }\n    const auto k=static_cast<unsigned>(terminals.size());\n    if(k&1U)\
    \ return std::nullopt;\n    if(!k) return TJoinResult{0,{}};\n    auto other=[&](Id\
    \ e,int v) {return edges[e].u==v?edges[e].v:edges[e].u;};\n    auto shortest=[&](int\
    \ source,std::vector<Id>* pred) {\n        using Item=std::pair<U,int>;\n    \
    \    std::priority_queue<Item,std::vector<Item>,std::greater<Item>> queue;\n \
    \       std::vector<U> d(n,inf);\n        if(pred) pred->assign(n,edges.size());\n\
    \        d[source]=0;queue.emplace(0,source);\n        while(!queue.empty()) {\n\
    \            auto [dist,u]=queue.top();queue.pop();\n            if(d[u]!=dist)\
    \ continue;\n            for(Id e:adj[u]) {\n                int v=other(e,u);\n\
    \                const U cost=dist+U(edges[e].weight); // at most 2 * INT64_MAX.\n\
    \                if(cost<=total && cost<d[v]) {\n                    d[v]=cost;\n\
    \                    if(pred) (*pred)[v]=e;\n                    queue.emplace(cost,v);\n\
    \                }\n            }\n        }\n        return d;\n    };\n    std::vector<std::vector<U>>\
    \ distance(k,std::vector<U>(k));\n    for(unsigned i=0;i+1<k;++i) {\n        const\
    \ auto d=shortest(terminals[i],nullptr);\n        for(unsigned j=i+1;j<k;++j)\
    \ distance[i][j]=d[terminals[j]];\n    }\n\n    const Mask count=Mask{1}<<k;\n\
    \    std::vector<U> dp(count,inf);\n    std::vector<unsigned char> matched(count);\n\
    \    dp[0]=0;\n    for(Mask mask=1;mask<count;++mask) if(!(std::popcount(mask)&1))\
    \ {\n        const auto i=std::countr_zero(mask);\n        const Mask rest=mask^(Mask{1}<<i);\n\
    \        for(Mask choices=rest;choices;choices&=choices-1) {\n            const\
    \ auto j=std::countr_zero(choices);\n            const U tail=dp[rest^(Mask{1}<<j)],d=distance[i][j];\n\
    \            if(tail!=inf && d<=total-tail && tail+d<dp[mask]) {\n           \
    \     dp[mask]=tail+d;matched[mask]=static_cast<unsigned char>(j);\n         \
    \   }\n        }\n    }\n    if(dp.back()==inf) return std::nullopt;\n    std::vector<bool>\
    \ selected(edges.size());\n    std::vector<Id> predecessor;\n    for(Mask mask=count-1;mask;)\
    \ {\n        const auto i=std::countr_zero(mask);\n        const auto j=matched[mask];\n\
    \        const int s=terminals[i];\n        (void)shortest(s,&predecessor);\n\
    \        for(int v=terminals[j];v!=s;) {\n            const Id e=predecessor[v];\n\
    \            selected[e]=!selected[e];v=other(e,v);\n        }\n        mask^=(Mask{1}<<i)|(Mask{1}<<j);\n\
    \    }\n    TJoinResult ans{static_cast<std::int64_t>(dp.back()),{}};\n    for(Id\
    \ i=0;i<edges.size();++i) if(selected[i]) ans.edges.push_back(i);\n    return\
    \ ans;\n}\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/SmallTerminalTJoin.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/graph/SmallTerminalTJoin.hpp.html\n\
    #include <bit>\n#include <cstddef>\n#include <cstdint>\n#include <functional>\n\
    #include <limits>\n#include <optional>\n#include <queue>\n#include <span>\n#include\
    \ <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\
    struct TJoinEdge { int u,v; std::int64_t weight; };\nstruct TJoinResult { std::int64_t\
    \ weight; std::vector<std::size_t> edges; };\n\n// The odd-degree vertices of\
    \ the returned edge subset are exactly terminals.\ninline std::optional<TJoinResult>\
    \ minimum_small_terminal_t_join(\n    int n,std::span<const TJoinEdge> edges,std::span<const\
    \ int> terminals) {\n    using U=std::uint64_t;\n    using Id=std::size_t;\n \
    \   using Mask=std::uint32_t;\n    constexpr U inf=std::numeric_limits<U>::max();\n\
    \    constexpr U max_cost=std::numeric_limits<std::int64_t>::max();\n    if(n<0)\
    \ throw std::invalid_argument(\"negative T-join vertex count\");\n    if(terminals.size()>22)\
    \ throw std::length_error(\"at most 22 T-join terminals\");\n    auto check=[&](int\
    \ v) {\n        if(v<0 || v>=n) throw std::out_of_range(\"T-join vertex\");\n\
    \    };\n    std::vector<bool> marked(n);\n    for(int v:terminals) {\n      \
    \  check(v);\n        if(marked[v]) throw std::invalid_argument(\"duplicate T-join\
    \ terminal\");\n        marked[v]=true;\n    }\n    U total=0;\n    std::vector<std::vector<Id>>\
    \ adj(n);\n    for(Id i=0;i<edges.size();++i) {\n        auto [u,v,w]=edges[i];check(u);check(v);\n\
    \        if(w<0) throw std::invalid_argument(\"negative T-join weight\");\n  \
    \      if(U(w)>max_cost-total) throw std::overflow_error(\"T-join input weight\
    \ sum\");\n        total+=U(w);\n        if(u!=v) {adj[u].push_back(i);adj[v].push_back(i);}\n\
    \    }\n    const auto k=static_cast<unsigned>(terminals.size());\n    if(k&1U)\
    \ return std::nullopt;\n    if(!k) return TJoinResult{0,{}};\n    auto other=[&](Id\
    \ e,int v) {return edges[e].u==v?edges[e].v:edges[e].u;};\n    auto shortest=[&](int\
    \ source,std::vector<Id>* pred) {\n        using Item=std::pair<U,int>;\n    \
    \    std::priority_queue<Item,std::vector<Item>,std::greater<Item>> queue;\n \
    \       std::vector<U> d(n,inf);\n        if(pred) pred->assign(n,edges.size());\n\
    \        d[source]=0;queue.emplace(0,source);\n        while(!queue.empty()) {\n\
    \            auto [dist,u]=queue.top();queue.pop();\n            if(d[u]!=dist)\
    \ continue;\n            for(Id e:adj[u]) {\n                int v=other(e,u);\n\
    \                const U cost=dist+U(edges[e].weight); // at most 2 * INT64_MAX.\n\
    \                if(cost<=total && cost<d[v]) {\n                    d[v]=cost;\n\
    \                    if(pred) (*pred)[v]=e;\n                    queue.emplace(cost,v);\n\
    \                }\n            }\n        }\n        return d;\n    };\n    std::vector<std::vector<U>>\
    \ distance(k,std::vector<U>(k));\n    for(unsigned i=0;i+1<k;++i) {\n        const\
    \ auto d=shortest(terminals[i],nullptr);\n        for(unsigned j=i+1;j<k;++j)\
    \ distance[i][j]=d[terminals[j]];\n    }\n\n    const Mask count=Mask{1}<<k;\n\
    \    std::vector<U> dp(count,inf);\n    std::vector<unsigned char> matched(count);\n\
    \    dp[0]=0;\n    for(Mask mask=1;mask<count;++mask) if(!(std::popcount(mask)&1))\
    \ {\n        const auto i=std::countr_zero(mask);\n        const Mask rest=mask^(Mask{1}<<i);\n\
    \        for(Mask choices=rest;choices;choices&=choices-1) {\n            const\
    \ auto j=std::countr_zero(choices);\n            const U tail=dp[rest^(Mask{1}<<j)],d=distance[i][j];\n\
    \            if(tail!=inf && d<=total-tail && tail+d<dp[mask]) {\n           \
    \     dp[mask]=tail+d;matched[mask]=static_cast<unsigned char>(j);\n         \
    \   }\n        }\n    }\n    if(dp.back()==inf) return std::nullopt;\n    std::vector<bool>\
    \ selected(edges.size());\n    std::vector<Id> predecessor;\n    for(Mask mask=count-1;mask;)\
    \ {\n        const auto i=std::countr_zero(mask);\n        const auto j=matched[mask];\n\
    \        const int s=terminals[i];\n        (void)shortest(s,&predecessor);\n\
    \        for(int v=terminals[j];v!=s;) {\n            const Id e=predecessor[v];\n\
    \            selected[e]=!selected[e];v=other(e,v);\n        }\n        mask^=(Mask{1}<<i)|(Mask{1}<<j);\n\
    \    }\n    TJoinResult ans{static_cast<std::int64_t>(dp.back()),{}};\n    for(Id\
    \ i=0;i<edges.size();++i) if(selected[i]) ans.edges.push_back(i);\n    return\
    \ ans;\n}\n}  // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/graph/SmallTerminalTJoin.hpp
  requiredBy:
  - tests/sequence_transforms/range_05.cpp
  - tests/sequence_transport/batch05.cpp
  - tests/daily_small_terminal_t_join.cpp
  - daily/algorithm/UndirectedStreetInspection.hpp
  - daily/algorithm/PricedIntervalToggles.hpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/graph/SmallTerminalTJoin.hpp
layout: document
title: "\u5C11\u6570\u7AEF\u70B9\u306E\u6700\u5C0F\u91CD\u307F T-join (SmallTerminalTJoin)"
---

非負重み付き無向グラフと頂点集合 $T$ が与えられる。次数が奇数になる頂点集合がちょうど $T$ である辺部分集合の最小重みを求める。

## 問題例

奇数次数の頂点を少数だけ指定して、必要な接続辺を最小費用で選ぶ。無向の中国人郵便配達問題で、追加で通る辺を求めるときにも使える。

## API

- `minimum_small_terminal_t_join(n,edges,terminals)`: `TJoinEdge{u,v,weight}` の列と、重複しない端点集合を渡す。
- 最小解があれば `TJoinResult{weight, edges}`。辺 ID は $0$ 始まりの入力添字を昇順に返し、同じ辺を二度返さない。出力辺から作る部分グラフが連結である必要はない。
- いずれかの連結成分で端点数が奇数なら解はなく `nullopt`（全端点数が偶数でも不足）。端点が空なら重み 0 の空集合。端点が空でも奇数でも、入力辺を検査してから答えを返す。
- 端点数は 22 以下、辺重みは非負で総和が `int64_t` に収まること。平行辺は別々の ID。自己ループを許すが、次数偶奇に影響せず最適値に不要なので採用しない。入力費用の総和には含む。重複端点と負の重みは `std::invalid_argument`、無効な頂点は `std::out_of_range`、端点数超過は `std::length_error`、総和超過は `std::overflow_error`。
- 一般の重み付き完全マッチングではなく、端点が少ない入力向けの部分集合 DP。重み付き移動順や重複する辺の経路でなく、対称差を取った辺部分集合を返す。

## 計算量

時間 $O((K+1)(N+M)\log(M+2)+K2^K)$、領域 $O(N+M+2^K)$。
$N$ は頂点数、$M$ は辺数、$K=|T|$ は端点数。最短路の復元では選ばれたペアごとに Dijkstra 法を再実行する。この再計算も上界に含む。端点数が 0 または奇数なら時間・領域は $O(N+M)$。 C++20、AVX2 不要です。

端点間の最短距離で完全ペアリングを最小化し、各最短路に含まれる辺の対称差を取る。任意の T-join は端点ペア間の道と閉路に分解できるため、非負重みではこれで最適になる。

```cpp
#include "daily/graph/SmallTerminalTJoin.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
    const std::vector<TJoinEdge> e{ {0, 1, 1}, {1, 2, 1}, {0, 2, 4} };
    const std::vector<int> t{0, 2};
    const auto result = minimum_small_terminal_t_join(3, e, t);
    assert(result && result->weight == 2 && result->edges.size() == 2);
}
```
