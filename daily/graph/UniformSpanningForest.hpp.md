---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_uniform_spanning_forest.cpp
    title: tests/daily_uniform_spanning_forest.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/graph/UniformSpanningForest.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/graph/UniformSpanningForest.hpp
  bundledCode: "#line 2 \"daily/graph/UniformSpanningForest.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/UniformSpanningForest.hpp.html\n\
    #include <cstddef>\n#include <random>\n#include <span>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\nstruct UniformSpanningForest\
    \ {\n    std::vector<int> roots,parent;\n    std::vector<std::size_t> parent_edge,edges;\n\
    };\n\ntemplate<std::uniform_random_bit_generator RNG>\nUniformSpanningForest sample_uniform_spanning_forest(\n\
    \    int n,std::span<const std::pair<int,int>> edges,RNG& rng) {\n    using Id=std::size_t;\n\
    \    if(n<0) throw std::invalid_argument(\"negative spanning forest size\");\n\
    \    const Id nil=edges.size();\n    std::vector<std::vector<Id>> adjacency(n);\n\
    \    for(Id i=0;i<edges.size();++i) {\n        auto [u,v]=edges[i];\n        if(u<0\
    \ || u>=n || v<0 || v>=n) throw std::out_of_range(\"spanning forest edge\");\n\
    \        if(u!=v) {adjacency[u].push_back(i);adjacency[v].push_back(i);}\n   \
    \ }\n    auto other=[&](Id e,int u){return edges[e].first==u?edges[e].second:edges[e].first;};\n\
    \    UniformSpanningForest result{{},std::vector<int>(n,-1),std::vector<Id>(n,nil),{}};\n\
    \    std::vector<bool> seen(n),fixed(n);\n    std::vector<int> queue;\n    for(int\
    \ s=0;s<n;++s) if(!seen[s]) {\n        queue.assign(1,s);seen[s]=fixed[s]=true;result.roots.push_back(s);\n\
    \        Id nonloop_edges=0;\n        for(Id j=0;j<queue.size();++j) {\n     \
    \       const int u=queue[j];\n            for(Id e:adjacency[u]) {\n        \
    \        const int v=other(e,u);\n                if(u<v) ++nonloop_edges;\n \
    \               if(!seen[v]) {seen[v]=true;queue.push_back(v);result.parent_edge[v]=e;}\n\
    \            }\n        }\n        // A tree component has only one possible outcome;\
    \ no walk is needed.\n        if(nonloop_edges==queue.size()-1) for(Id j=1;j<queue.size();++j)\
    \ {\n            const int v=queue[j];\n            const Id e=result.parent_edge[v];\n\
    \            result.parent[v]=other(e,v);result.edges.push_back(e);fixed[v]=true;\n\
    \        }\n    }\n    for(int s=0;s<n;++s) if(!fixed[s]) {\n        int u=s;\n\
    \        while(!fixed[u]) {\n            const auto& choices=adjacency[u];\n \
    \           const Id at=std::uniform_int_distribution<Id>(0,choices.size()-1)(rng);\n\
    \            const Id e=choices[at];\n            result.parent_edge[u]=e;\n \
    \           u=other(e,u);\n        }\n        // Following last departures from\
    \ s gives chronological loop erasure.\n        for(u=s;!fixed[u];u=result.parent[u])\
    \ {\n            const Id e=result.parent_edge[u];\n            result.parent[u]=other(e,u);\n\
    \            result.edges.push_back(e);fixed[u]=true;\n        }\n    }\n    return\
    \ result;\n}\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/UniformSpanningForest.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/graph/UniformSpanningForest.hpp.html\n\
    #include <cstddef>\n#include <random>\n#include <span>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\nstruct UniformSpanningForest\
    \ {\n    std::vector<int> roots,parent;\n    std::vector<std::size_t> parent_edge,edges;\n\
    };\n\ntemplate<std::uniform_random_bit_generator RNG>\nUniformSpanningForest sample_uniform_spanning_forest(\n\
    \    int n,std::span<const std::pair<int,int>> edges,RNG& rng) {\n    using Id=std::size_t;\n\
    \    if(n<0) throw std::invalid_argument(\"negative spanning forest size\");\n\
    \    const Id nil=edges.size();\n    std::vector<std::vector<Id>> adjacency(n);\n\
    \    for(Id i=0;i<edges.size();++i) {\n        auto [u,v]=edges[i];\n        if(u<0\
    \ || u>=n || v<0 || v>=n) throw std::out_of_range(\"spanning forest edge\");\n\
    \        if(u!=v) {adjacency[u].push_back(i);adjacency[v].push_back(i);}\n   \
    \ }\n    auto other=[&](Id e,int u){return edges[e].first==u?edges[e].second:edges[e].first;};\n\
    \    UniformSpanningForest result{{},std::vector<int>(n,-1),std::vector<Id>(n,nil),{}};\n\
    \    std::vector<bool> seen(n),fixed(n);\n    std::vector<int> queue;\n    for(int\
    \ s=0;s<n;++s) if(!seen[s]) {\n        queue.assign(1,s);seen[s]=fixed[s]=true;result.roots.push_back(s);\n\
    \        Id nonloop_edges=0;\n        for(Id j=0;j<queue.size();++j) {\n     \
    \       const int u=queue[j];\n            for(Id e:adjacency[u]) {\n        \
    \        const int v=other(e,u);\n                if(u<v) ++nonloop_edges;\n \
    \               if(!seen[v]) {seen[v]=true;queue.push_back(v);result.parent_edge[v]=e;}\n\
    \            }\n        }\n        // A tree component has only one possible outcome;\
    \ no walk is needed.\n        if(nonloop_edges==queue.size()-1) for(Id j=1;j<queue.size();++j)\
    \ {\n            const int v=queue[j];\n            const Id e=result.parent_edge[v];\n\
    \            result.parent[v]=other(e,v);result.edges.push_back(e);fixed[v]=true;\n\
    \        }\n    }\n    for(int s=0;s<n;++s) if(!fixed[s]) {\n        int u=s;\n\
    \        while(!fixed[u]) {\n            const auto& choices=adjacency[u];\n \
    \           const Id at=std::uniform_int_distribution<Id>(0,choices.size()-1)(rng);\n\
    \            const Id e=choices[at];\n            result.parent_edge[u]=e;\n \
    \           u=other(e,u);\n        }\n        // Following last departures from\
    \ s gives chronological loop erasure.\n        for(u=s;!fixed[u];u=result.parent[u])\
    \ {\n            const Id e=result.parent_edge[u];\n            result.parent[u]=other(e,u);\n\
    \            result.edges.push_back(e);fixed[u]=true;\n        }\n    }\n    return\
    \ result;\n}\n}  // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/graph/UniformSpanningForest.hpp
  requiredBy:
  - tests/daily_uniform_spanning_forest.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/graph/UniformSpanningForest.hpp
layout: document
title: "\u4E00\u69D8\u5168\u57DF\u68EE\u306E\u4E71\u629E\u751F\u6210 (UniformSpanningForest)"
---

無向多重グラフが与えられる。各連結成分の辺 ID 付き全域木を、それぞれ一様に選んで全域森を求める。

## 問題例

平行辺を区別したネットワークから、全域木を偏りなくサンプリングする。連結でなければ各連結成分を別に処理する。

## API

- `sample_uniform_spanning_forest(n,edges,rng)`: `edges[i]` は端点の組。呼び出し側の一様乱数生成器 `rng` を参照で渡す。頂点番号は 0 始まり。負の頂点数は std::invalid_argument、不正な端点は std::out_of_range。
- `roots`: 各連結成分の頂点 ID 最小の根。孤立頂点も根になる。`roots` はその頂点 ID の昇順。
- `parent[v]` と `parent_edge[v]`: 根へ向かう親と辺 ID。根ではそれぞれ `-1` と入力辺数。
- `edges`: 採用された入力辺 ID の列。列の順序は未規定。自己ループはランダムウォークの候補からも除く。平行辺は別の辺 ID として等しく扱う。空グラフなら全配列が空。
- 各頂点で非ループの隣接辺 ID から一様に選ぶ。隣接頂点の集合から一様に選ぶわけではなく、平行辺が多い行き先はその本数だけ選ばれやすい。一様な乱数源を仮定して各全域木が一様になる。乱数シードだけで異なる標準ライブラリ間の出力一致は保証しない。

## 計算量

時間 $O(N+M+S)$、領域 $O(N+M)$。
$N,M$ は入力の頂点数・辺数、$S$ は実行したランダムウォークのステップ数です。枝の一様選択を定数時間とみなす。$S$ は乱数生成器の呼び出し回数ではなく、選んだ非ループ辺を実際に進んだ回数。一回の枝選択で分布変換が乱数生成器を複数回呼ぶ場合がある。$S$ の期待値はグラフに依存し、決定的なステップ上限は設けません。根に達した時点より遅く停止することはないため、ステップ数の期待値は各頂点からその成分の根への期待到達時間の総和以下です。

参考：[Wilson の原論文](https://www.cs.cmu.edu/~15859n/RelatedWork/RandomTrees-Wilson.pdf)。 C++20、AVX2 不要です。

Wilson 法で、すでに張った木に達するまでランダムウォークし、ループを消去した道を木へ加える。非ループ辺だけで既に木になっている成分は一意で、乱数を使わない。ループ付きの孤立点でも同じ。

```cpp
#include "daily/graph/UniformSpanningForest.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
    std::mt19937 rng(17);
    const std::vector<std::pair<int,int>> edges{ {0, 1}, {1, 2}, {2, 0} };
    const auto forest = sample_uniform_spanning_forest(3, edges, rng);
    assert(forest.edges.size() == 2 && forest.roots == std::vector<int>{0});
}
```
