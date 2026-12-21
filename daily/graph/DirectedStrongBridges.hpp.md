---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/graph/DominatorTree.hpp
    title: "\u652F\u914D\u6728 (DominatorTree)"
  - icon: ':heavy_check_mark:'
    path: daily/graph/StronglyConnectedComponents.hpp
    title: "\u5F37\u9023\u7D50\u6210\u5206\u5206\u89E3\u3068\u7E2E\u7D04 DAG"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_directed_strong_bridges.cpp
    title: tests/daily_directed_strong_bridges.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/graph/DirectedStrongBridges.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/graph/DirectedStrongBridges.hpp
  bundledCode: "#line 2 \"daily/graph/DirectedStrongBridges.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/DirectedStrongBridges.hpp.html\n\
    #line 2 \"daily/graph/DominatorTree.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/DominatorTree.hpp.html\n\
    \n#include <algorithm>\n#include <cassert>\n#include <cstddef>\n#include <limits>\n\
    #include <numeric>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\n// Immediate dominators in a directed graph. Root maps to itself;\n// unreachable\
    \ vertices map to -1. Vertices are indexed from zero.\ninline std::vector<int>\
    \ dominator_tree(const std::vector<std::vector<int>>& graph,\n               \
    \                       int root) {\n    assert(graph.size() < std::size_t(std::numeric_limits<int>::max()));\n\
    \    const int n=int(graph.size());\n    assert(0<=root && root<n);\n    std::vector<int>\
    \ number(n,0), vertex{0,root}, parent{0,0};\n    number[root]=1;\n    {\n    \
    \    std::vector<std::pair<int,std::size_t>> stack;\n        stack.emplace_back(root,0);\n\
    \        while (!stack.empty()) {\n            auto& [v,i]=stack.back();\n   \
    \         if (i==graph[v].size()) { stack.pop_back(); continue; }\n          \
    \  const int u=graph[v][i++];\n            assert(0<=u && u<n);\n            if\
    \ (number[u]) continue;\n            number[u]=int(vertex.size());\n         \
    \   vertex.push_back(u);\n            parent.push_back(number[v]);\n         \
    \   stack.emplace_back(u,0);\n        }\n    }\n    const int size=int(vertex.size());\n\
    \    std::vector<std::vector<int>> pred(size), bucket(size);\n    for(int i=1;i<size;++i)\
    \ for(int u:graph[vertex[i]])\n        pred[number[u]].push_back(i); // every\
    \ successor of a reachable vertex is reachable\n\n    std::vector<int> semi(size),label(size),ancestor(size),idom(size),path;\n\
    \    std::iota(semi.begin(),semi.end(),0);\n    std::iota(label.begin(),label.end(),0);\n\
    \    auto eval = [&](int v) {\n        int x=v;\n        path.clear();\n     \
    \   while (ancestor[ancestor[x]] != 0) {\n            path.push_back(x);\n   \
    \         x=ancestor[x];\n        }\n        while (!path.empty()) {\n       \
    \     x=path.back();\n            path.pop_back();\n            int p=ancestor[x];\n\
    \            if (semi[label[p]]<semi[label[x]]) label[x]=label[p];\n         \
    \   ancestor[x]=ancestor[p];\n        }\n        return label[v];\n    };\n  \
    \  for (int v=size-1;v>1;--v) {\n        for (int p : pred[v]) semi[v]=std::min(semi[v],semi[eval(p)]);\n\
    \        bucket[semi[v]].push_back(v);\n        int p=parent[v];\n        ancestor[v]=p;\n\
    \        for (int u : bucket[p]) {\n            int a=eval(u);\n            idom[u]=semi[a]<semi[u]\
    \ ? a : p;\n        }\n        bucket[p].clear();\n    }\n    for (int v=2;v<size;++v)\n\
    \        if (idom[v]!=semi[v]) idom[v]=idom[idom[v]];\n    std::vector<int> result(n,-1);\n\
    \    result[root]=root;\n    for (int v=2;v<size;++v) result[vertex[v]]=vertex[idom[v]];\n\
    \    return result;\n}\n\n} // namespace eez::daily\n#line 2 \"daily/graph/StronglyConnectedComponents.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/graph/StronglyConnectedComponents.hpp.html\n\
    #line 7 \"daily/graph/StronglyConnectedComponents.hpp\"\n\nnamespace eez::daily\
    \ {\n// Vertices are 0..n-1. IDs increase along every edge between distinct SCCs.\n\
    struct SCCIds { int count; std::vector<int> id; };\n\ninline SCCIds scc_ids(const\
    \ std::vector<std::vector<int>>& g) {\n    const int n = static_cast<int>(g.size());\n\
    \    std::vector<std::vector<int>> rev(n);\n    for (int v = 0; v < n; ++v) for\
    \ (int u : g[v]) rev.at(u).push_back(v);\n    std::vector<int> order, stack, id(n,\
    \ -1);\n    std::vector<unsigned char> seen(n);\n    std::vector<std::size_t>\
    \ next(n);\n    for (int s = 0; s < n; ++s) if (!seen[s]) {\n        seen[s] =\
    \ 1; stack.push_back(s);\n        while (!stack.empty()) {\n            int v\
    \ = stack.back();\n            if (next[v] == g[v].size()) { order.push_back(v);\
    \ stack.pop_back(); }\n            else if (int u = g[v][next[v]++]; !seen[u])\
    \ {\n                seen[u] = 1; stack.push_back(u);\n            }\n       \
    \ }\n    }\n    int k = 0;\n    std::reverse(order.begin(), order.end());\n  \
    \  for (int s : order) if (id[s] < 0) {\n        id[s] = k; stack.push_back(s);\n\
    \        while (!stack.empty()) {\n            int v = stack.back(); stack.pop_back();\n\
    \            for (int u : rev[v]) if (id[u] < 0) { id[u] = k; stack.push_back(u);\
    \ }\n        }\n        ++k;\n    }\n    return {k, std::move(id)};\n}\n\nstruct\
    \ SCCDecomposition {\n    std::vector<int> id;\n    std::vector<std::vector<int>>\
    \ groups, dag;\n};\n\ninline SCCDecomposition strongly_connected_components(const\
    \ std::vector<std::vector<int>>& g) {\n    auto [k, id] = scc_ids(g);\n    std::vector<std::vector<int>>\
    \ groups(k), dag(k);\n    for (int v = 0; v < static_cast<int>(g.size()); ++v)\
    \ groups[id[v]].push_back(v);\n    std::vector<int> last(k, -1);\n    for (int\
    \ i = 0; i < k; ++i) for (int v : groups[i]) for (int u : g[v]) {\n        int\
    \ j = id[u];\n        if (j != i && last[j] != i) { dag[i].push_back(j); last[j]\
    \ = i; }\n    }\n    return {std::move(id), std::move(groups), std::move(dag)};\n\
    }\n} // namespace eez::daily\n#line 7 \"daily/graph/DirectedStrongBridges.hpp\"\
    \n#include <span>\n#include <stdexcept>\n#line 11 \"daily/graph/DirectedStrongBridges.hpp\"\
    \n\nnamespace eez::daily {\nstruct DirectedStrongBridge {\n    std::size_t edge;\n\
    \    int root;\n    bool disconnects_from_root,disconnects_to_root;\n};\n\ninline\
    \ std::vector<DirectedStrongBridge> directed_strong_bridges(\n    int n,std::span<const\
    \ std::pair<int,int>> edges) {\n    using Id=std::size_t;\n    if(n<0) throw std::invalid_argument(\"\
    negative strong-bridge graph size\");\n    if(n==std::numeric_limits<int>::max())\
    \ throw std::length_error(\"strong-bridge graph size\");\n    std::vector<std::vector<int>>\
    \ g(n);\n    for(auto [u,v]:edges) {\n        if(u<0 || u>=n || v<0 || v>=n) throw\
    \ std::out_of_range(\"strong-bridge graph endpoint\");\n        g[u].push_back(v);\n\
    \    }\n    const auto scc=scc_ids(g);\n    std::vector<int> root(scc.count,-1),size(scc.count),local(n);\n\
    \    for(int v=0;v<n;++v) {\n        const int c=scc.id[v];\n        if(root[c]<0)\
    \ root[c]=v;\n        local[v]=size[c]++;\n    }\n    std::vector<std::vector<Id>>\
    \ inside(scc.count);\n    for(Id i=0;i<edges.size();++i) {\n        auto [u,v]=edges[i];\n\
    \        if(u!=v && scc.id[u]==scc.id[v]) inside[scc.id[u]].push_back(i);\n  \
    \  }\n    std::vector<unsigned char> flags(edges.size());\n    for(int c=0;c<scc.count;++c)\
    \ if(size[c]>1) {\n        const int k=size[c];\n        for(unsigned dir=0;dir<2;++dir)\
    \ {\n            std::vector<std::vector<int>> subgraph(k);\n            auto\
    \ local_arc=[&](Id i) {\n                auto [u,v]=edges[i];\n              \
    \  if(dir) std::swap(u,v);\n                return std::pair{local[u],local[v]};\n\
    \            };\n            for(Id i:inside[c]) {\n                const auto\
    \ [u,v]=local_arc(i);\n                subgraph[u].push_back(v);\n           \
    \ }\n            const auto parent=dominator_tree(subgraph,0);\n            std::vector<std::vector<int>>\
    \ child(k);\n            for(int v=1;v<k;++v) child[parent[v]].push_back(v);\n\
    \            std::vector<int> entry(k),exit(k);\n            std::vector<std::pair<int,Id>>\
    \ stack{{0,0}};\n            int timer=1;\n            while(!stack.empty()) {\n\
    \                auto& [v,i]=stack.back();\n                if(i==child[v].size())\
    \ {exit[v]=timer;stack.pop_back();}\n                else {\n                \
    \    const int u=child[v][i++];\n                    entry[u]=timer++;stack.emplace_back(u,0);\n\
    \                }\n            }\n            std::vector<unsigned char> count(k);\n\
    \            std::vector<Id> unique(k);\n            // If u is outside v's dominator\
    \ subtree, the root can reach u without\n            // visiting v. Each such\
    \ u->v is a distinct possible final edge.\n            for(Id i:inside[c]) {\n\
    \                const auto [u,v]=local_arc(i);\n                if(entry[v]<=entry[u]\
    \ && entry[u]<exit[v]) continue;\n                if(count[v]<2) {++count[v];unique[v]=i;}\n\
    \            }\n            for(int v=1;v<k;++v) if(count[v]==1) flags[unique[v]]|=1U<<dir;\n\
    \        }\n    }\n    std::vector<DirectedStrongBridge> result;\n    for(Id i=0;i<edges.size();++i)\
    \ if(flags[i])\n        result.push_back({i,root[scc.id[edges[i].first]],bool(flags[i]&1U),bool(flags[i]&2U)});\n\
    \    return result;\n}\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/DirectedStrongBridges.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/graph/DirectedStrongBridges.hpp.html\n\
    #include \"DominatorTree.hpp\"\n#include \"StronglyConnectedComponents.hpp\"\n\
    #include <cstddef>\n#include <limits>\n#include <span>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\nstruct DirectedStrongBridge\
    \ {\n    std::size_t edge;\n    int root;\n    bool disconnects_from_root,disconnects_to_root;\n\
    };\n\ninline std::vector<DirectedStrongBridge> directed_strong_bridges(\n    int\
    \ n,std::span<const std::pair<int,int>> edges) {\n    using Id=std::size_t;\n\
    \    if(n<0) throw std::invalid_argument(\"negative strong-bridge graph size\"\
    );\n    if(n==std::numeric_limits<int>::max()) throw std::length_error(\"strong-bridge\
    \ graph size\");\n    std::vector<std::vector<int>> g(n);\n    for(auto [u,v]:edges)\
    \ {\n        if(u<0 || u>=n || v<0 || v>=n) throw std::out_of_range(\"strong-bridge\
    \ graph endpoint\");\n        g[u].push_back(v);\n    }\n    const auto scc=scc_ids(g);\n\
    \    std::vector<int> root(scc.count,-1),size(scc.count),local(n);\n    for(int\
    \ v=0;v<n;++v) {\n        const int c=scc.id[v];\n        if(root[c]<0) root[c]=v;\n\
    \        local[v]=size[c]++;\n    }\n    std::vector<std::vector<Id>> inside(scc.count);\n\
    \    for(Id i=0;i<edges.size();++i) {\n        auto [u,v]=edges[i];\n        if(u!=v\
    \ && scc.id[u]==scc.id[v]) inside[scc.id[u]].push_back(i);\n    }\n    std::vector<unsigned\
    \ char> flags(edges.size());\n    for(int c=0;c<scc.count;++c) if(size[c]>1) {\n\
    \        const int k=size[c];\n        for(unsigned dir=0;dir<2;++dir) {\n   \
    \         std::vector<std::vector<int>> subgraph(k);\n            auto local_arc=[&](Id\
    \ i) {\n                auto [u,v]=edges[i];\n                if(dir) std::swap(u,v);\n\
    \                return std::pair{local[u],local[v]};\n            };\n      \
    \      for(Id i:inside[c]) {\n                const auto [u,v]=local_arc(i);\n\
    \                subgraph[u].push_back(v);\n            }\n            const auto\
    \ parent=dominator_tree(subgraph,0);\n            std::vector<std::vector<int>>\
    \ child(k);\n            for(int v=1;v<k;++v) child[parent[v]].push_back(v);\n\
    \            std::vector<int> entry(k),exit(k);\n            std::vector<std::pair<int,Id>>\
    \ stack{{0,0}};\n            int timer=1;\n            while(!stack.empty()) {\n\
    \                auto& [v,i]=stack.back();\n                if(i==child[v].size())\
    \ {exit[v]=timer;stack.pop_back();}\n                else {\n                \
    \    const int u=child[v][i++];\n                    entry[u]=timer++;stack.emplace_back(u,0);\n\
    \                }\n            }\n            std::vector<unsigned char> count(k);\n\
    \            std::vector<Id> unique(k);\n            // If u is outside v's dominator\
    \ subtree, the root can reach u without\n            // visiting v. Each such\
    \ u->v is a distinct possible final edge.\n            for(Id i:inside[c]) {\n\
    \                const auto [u,v]=local_arc(i);\n                if(entry[v]<=entry[u]\
    \ && entry[u]<exit[v]) continue;\n                if(count[v]<2) {++count[v];unique[v]=i;}\n\
    \            }\n            for(int v=1;v<k;++v) if(count[v]==1) flags[unique[v]]|=1U<<dir;\n\
    \        }\n    }\n    std::vector<DirectedStrongBridge> result;\n    for(Id i=0;i<edges.size();++i)\
    \ if(flags[i])\n        result.push_back({i,root[scc.id[edges[i].first]],bool(flags[i]&1U),bool(flags[i]&2U)});\n\
    \    return result;\n}\n}  // namespace eez::daily\n"
  dependsOn:
  - daily/graph/DominatorTree.hpp
  - daily/graph/StronglyConnectedComponents.hpp
  isVerificationFile: false
  path: daily/graph/DirectedStrongBridges.hpp
  requiredBy:
  - tests/daily_directed_strong_bridges.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/graph/DirectedStrongBridges.hpp
layout: document
title: "\u6709\u5411\u30B0\u30E9\u30D5\u306E\u5F37\u6A4B (DirectedStrongBridges)"
---

有向多重グラフが与えられる。1 本削除すると強連結成分の個数が増える辺をすべて求める。

## 問題例

一方向の通信回線を一つの故障で取り除いたとき、相互通信できていた端末が分断される回線を列挙する。

## API

- `directed_strong_bridges(n,edges)`: 頂点数と有向辺の端点列を渡す。平行辺は入力 ID で区別し、自己ループは強橋にならない。
- 各 `DirectedStrongBridge` の `edge` は入力辺 ID。`root` は元の強連結成分内で頂点 ID が最小の頂点。
- `disconnects_from_root`: 辺を消すと根からその辺の終点へ到達できない。
- `disconnects_to_root`: 辺を消すとその辺の始点から根へ到達できない。少なくとも一方が真。
- 入力辺 ID 昇順で返す。各フラグは指定辺だけを取り除いた場合の到達を表す。異なる元成分を結ぶ辺は強橋にならない。
- 空グラフでは空列。負の頂点数は `std::invalid_argument`、頂点数が `INT_MAX` なら `std::length_error`、範囲外の端点は `std::out_of_range`。

## 計算量

頂点数 $N$、辺数 $M$。強連結成分 $C$ の頂点数を $N_C$、自己ループ以外の内部辺数を $M_C$ とすると、時間 $O(N+M+\sum_C M_C\log N_C)$、領域 $O(N+M)$。

自己ループ以外の内部辺がない成分では和の項を数えない。
成分をまたぐ辺や自己ループは支配木に渡さない。サイクルのないグラフでは強連結成分分解と入力辺の走査だけで済む。終点の支配部分木の外にある入辺の始点には、終点を避けて到達できます。そのため入辺候補が一つだけなら必須です。参考：[Italiano・Laura・Santaroni](https://doi.org/10.1016/j.tcs.2011.11.011)。本実装の時間は利用する支配木アルゴリズムの上界です。 C++20、AVX2 不要です。

元の各強連結成分で正向き・逆向きの支配木を求め、ある頂点の支配部分木の外からその頂点に直接入る辺が一つだけのとき、その辺を記録する。

```cpp
#include "daily/graph/DirectedStrongBridges.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
    const std::vector<std::pair<int,int>> edges{ {0, 1}, {0, 1}, {1, 0} };
    const auto bridges = directed_strong_bridges(2, edges);
    assert(bridges.size() == 1 && bridges[0].edge == 2 && bridges[0].disconnects_to_root);
}
```
