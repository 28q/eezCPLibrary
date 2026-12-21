---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_graph_queries_and_order.cpp
    title: tests/daily_graph_queries_and_order.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/graph/KShortestSimplePaths.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/graph/KShortestSimplePaths.hpp
  bundledCode: "#line 2 \"daily/graph/KShortestSimplePaths.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/KShortestSimplePaths.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <queue>\n#include <set>\n#include <span>\n#include\
    \ <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\
    \nstruct SimplePathEdge { int from,to; std::int64_t weight; };\nstruct SimplePath\
    \ {\n    std::int64_t weight;\n    std::vector<int> vertices;\n    std::vector<std::size_t>\
    \ edges;\n};\n\n// Yen's algorithm, directed nonnegative graph. Equal weights\
    \ have unspecified order.\ninline std::vector<SimplePath> k_shortest_simple_paths(\n\
    \    int n,std::span<const SimplePathEdge> edges,int source,int target,std::size_t\
    \ k) {\n    using Id=std::size_t;\n    using W=std::int64_t;\n    const auto max=std::numeric_limits<W>::max();\n\
    \    if (n<0) throw std::invalid_argument(\"negative path graph size\");\n   \
    \ auto check=[&](int v) { if (v<0 || v>=n) throw std::out_of_range(\"simple path\
    \ vertex\"); };\n    check(source); check(target);\n    std::vector<std::vector<Id>>\
    \ adj(n);\n    for (Id i=0;i<edges.size();++i) {\n        const auto [u,v,w]=edges[i];\n\
    \        check(u); check(v);\n        if (w<0) throw std::invalid_argument(\"\
    simple path edge is negative\");\n        adj[u].push_back(i);\n    }\n    if\
    \ (!k) return {};\n    std::vector<bool> blocked_vertex(n),blocked_edge(edges.size());\n\
    \    auto shortest=[&](int start)->std::optional<SimplePath> {\n        using\
    \ Item=std::pair<W,int>;\n        auto greater=[](const Item& a,const Item& b)\
    \ { return a>b; };\n        std::priority_queue<Item,std::vector<Item>,decltype(greater)>\
    \ queue(greater);\n        std::vector<W> dist(n);\n        std::vector<bool>\
    \ known(n);\n        std::vector<Id> prev(n,edges.size());\n        known[start]=true;\
    \ queue.emplace(0,start);\n        while (!queue.empty()) {\n            const\
    \ auto [x,u]=queue.top(); queue.pop();\n            if (dist[u]!=x) continue;\n\
    \            if (u==target) break;\n            for (Id i:adj[u]) {\n        \
    \        const auto [a,v,w]=edges[i]; (void)a;\n                if (blocked_vertex[v]\
    \ || blocked_edge[i] || w>max-x) continue;\n                const auto y=x+w;\n\
    \                if (!known[v] || y<dist[v]) { known[v]=true; dist[v]=y; prev[v]=i;\
    \ queue.emplace(y,v); }\n            }\n        }\n        if (!known[target])\
    \ return std::nullopt;\n        SimplePath out{dist[target],{target},{}};\n  \
    \      for (int v=target;v!=start;) {\n            const Id i=prev[v];\n     \
    \       out.edges.push_back(i); v=edges[i].from; out.vertices.push_back(v);\n\
    \        }\n        std::reverse(out.edges.begin(),out.edges.end());\n       \
    \ std::reverse(out.vertices.begin(),out.vertices.end());\n        return out;\n\
    \    };\n    auto first=shortest(source);\n    if (!first) return {};\n    auto\
    \ greater=[](const SimplePath& a,const SimplePath& b) {\n        if (a.weight!=b.weight)\
    \ return a.weight>b.weight;\n        return a.edges>b.edges;\n    };\n    std::priority_queue<SimplePath,std::vector<SimplePath>,decltype(greater)>\
    \ queue(greater);\n    std::set<std::vector<Id>> known;\n    known.insert(first->edges);\n\
    \    std::vector<SimplePath> result;\n    result.push_back(std::move(*first));\n\
    \    while (result.size()<k) {\n        const auto& base=result.back();\n    \
    \    const Id len=base.edges.size();\n        std::vector<std::vector<Id>> diverging(len);\n\
    \        for (Id i=0;i<len;++i) diverging[i].push_back(base.edges[i]);\n     \
    \   for (Id j=0;j+1<result.size();++j) {\n            const auto& path=result[j].edges;\n\
    \            Id i=0;\n            while (i<len && i<path.size() && base.edges[i]==path[i])\
    \ ++i;\n            if (i<len && i<path.size()) diverging[i].push_back(path[i]);\n\
    \        }\n        W prefix=0;\n        for (Id i=0;i<len;++i) {\n          \
    \  for (Id e:diverging[i]) blocked_edge[e]=true;\n            auto spur=shortest(base.vertices[i]);\n\
    \            if (spur && spur->weight<=max-prefix) {\n                spur->weight+=prefix;\n\
    \                spur->edges.insert(spur->edges.begin(),base.edges.begin(),base.edges.begin()+i);\n\
    \                if (known.insert(spur->edges).second) {\n                   \
    \ spur->vertices.insert(spur->vertices.begin(),base.vertices.begin(),base.vertices.begin()+i);\n\
    \                    queue.push(std::move(*spur));\n                }\n      \
    \      }\n            for (Id e:diverging[i]) blocked_edge[e]=false;\n       \
    \     blocked_vertex[base.vertices[i]]=true;\n            prefix+=edges[base.edges[i]].weight;\n\
    \        }\n        for (Id i=0;i<len;++i) blocked_vertex[base.vertices[i]]=false;\n\
    \        if (queue.empty()) break;\n        result.push_back(queue.top()); queue.pop();\n\
    \    }\n    return result;\n}\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/KShortestSimplePaths.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/graph/KShortestSimplePaths.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <queue>\n#include <set>\n#include <span>\n#include\
    \ <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\
    \nstruct SimplePathEdge { int from,to; std::int64_t weight; };\nstruct SimplePath\
    \ {\n    std::int64_t weight;\n    std::vector<int> vertices;\n    std::vector<std::size_t>\
    \ edges;\n};\n\n// Yen's algorithm, directed nonnegative graph. Equal weights\
    \ have unspecified order.\ninline std::vector<SimplePath> k_shortest_simple_paths(\n\
    \    int n,std::span<const SimplePathEdge> edges,int source,int target,std::size_t\
    \ k) {\n    using Id=std::size_t;\n    using W=std::int64_t;\n    const auto max=std::numeric_limits<W>::max();\n\
    \    if (n<0) throw std::invalid_argument(\"negative path graph size\");\n   \
    \ auto check=[&](int v) { if (v<0 || v>=n) throw std::out_of_range(\"simple path\
    \ vertex\"); };\n    check(source); check(target);\n    std::vector<std::vector<Id>>\
    \ adj(n);\n    for (Id i=0;i<edges.size();++i) {\n        const auto [u,v,w]=edges[i];\n\
    \        check(u); check(v);\n        if (w<0) throw std::invalid_argument(\"\
    simple path edge is negative\");\n        adj[u].push_back(i);\n    }\n    if\
    \ (!k) return {};\n    std::vector<bool> blocked_vertex(n),blocked_edge(edges.size());\n\
    \    auto shortest=[&](int start)->std::optional<SimplePath> {\n        using\
    \ Item=std::pair<W,int>;\n        auto greater=[](const Item& a,const Item& b)\
    \ { return a>b; };\n        std::priority_queue<Item,std::vector<Item>,decltype(greater)>\
    \ queue(greater);\n        std::vector<W> dist(n);\n        std::vector<bool>\
    \ known(n);\n        std::vector<Id> prev(n,edges.size());\n        known[start]=true;\
    \ queue.emplace(0,start);\n        while (!queue.empty()) {\n            const\
    \ auto [x,u]=queue.top(); queue.pop();\n            if (dist[u]!=x) continue;\n\
    \            if (u==target) break;\n            for (Id i:adj[u]) {\n        \
    \        const auto [a,v,w]=edges[i]; (void)a;\n                if (blocked_vertex[v]\
    \ || blocked_edge[i] || w>max-x) continue;\n                const auto y=x+w;\n\
    \                if (!known[v] || y<dist[v]) { known[v]=true; dist[v]=y; prev[v]=i;\
    \ queue.emplace(y,v); }\n            }\n        }\n        if (!known[target])\
    \ return std::nullopt;\n        SimplePath out{dist[target],{target},{}};\n  \
    \      for (int v=target;v!=start;) {\n            const Id i=prev[v];\n     \
    \       out.edges.push_back(i); v=edges[i].from; out.vertices.push_back(v);\n\
    \        }\n        std::reverse(out.edges.begin(),out.edges.end());\n       \
    \ std::reverse(out.vertices.begin(),out.vertices.end());\n        return out;\n\
    \    };\n    auto first=shortest(source);\n    if (!first) return {};\n    auto\
    \ greater=[](const SimplePath& a,const SimplePath& b) {\n        if (a.weight!=b.weight)\
    \ return a.weight>b.weight;\n        return a.edges>b.edges;\n    };\n    std::priority_queue<SimplePath,std::vector<SimplePath>,decltype(greater)>\
    \ queue(greater);\n    std::set<std::vector<Id>> known;\n    known.insert(first->edges);\n\
    \    std::vector<SimplePath> result;\n    result.push_back(std::move(*first));\n\
    \    while (result.size()<k) {\n        const auto& base=result.back();\n    \
    \    const Id len=base.edges.size();\n        std::vector<std::vector<Id>> diverging(len);\n\
    \        for (Id i=0;i<len;++i) diverging[i].push_back(base.edges[i]);\n     \
    \   for (Id j=0;j+1<result.size();++j) {\n            const auto& path=result[j].edges;\n\
    \            Id i=0;\n            while (i<len && i<path.size() && base.edges[i]==path[i])\
    \ ++i;\n            if (i<len && i<path.size()) diverging[i].push_back(path[i]);\n\
    \        }\n        W prefix=0;\n        for (Id i=0;i<len;++i) {\n          \
    \  for (Id e:diverging[i]) blocked_edge[e]=true;\n            auto spur=shortest(base.vertices[i]);\n\
    \            if (spur && spur->weight<=max-prefix) {\n                spur->weight+=prefix;\n\
    \                spur->edges.insert(spur->edges.begin(),base.edges.begin(),base.edges.begin()+i);\n\
    \                if (known.insert(spur->edges).second) {\n                   \
    \ spur->vertices.insert(spur->vertices.begin(),base.vertices.begin(),base.vertices.begin()+i);\n\
    \                    queue.push(std::move(*spur));\n                }\n      \
    \      }\n            for (Id e:diverging[i]) blocked_edge[e]=false;\n       \
    \     blocked_vertex[base.vertices[i]]=true;\n            prefix+=edges[base.edges[i]].weight;\n\
    \        }\n        for (Id i=0;i<len;++i) blocked_vertex[base.vertices[i]]=false;\n\
    \        if (queue.empty()) break;\n        result.push_back(queue.top()); queue.pop();\n\
    \    }\n    return result;\n}\n}  // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/graph/KShortestSimplePaths.hpp
  requiredBy:
  - tests/daily_graph_queries_and_order.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/graph/KShortestSimplePaths.hpp
layout: document
title: "\u77ED\u3044\u9806\u306B K \u672C\u306E\u9802\u70B9\u5358\u7D14\u30D1\u30B9"
---

非負重み付き有向多重グラフと始点・終点に対し、重み和が小さい順に頂点を重複しないパスを最大 K 本求める。

平行辺は入力辺番号で区別します。同距離の順序は未規定です。
重み和が符号付き 64 ビットに収まるパスだけを列挙し、候補が足りなければ $K$ 本未満になります。
$K>0$ で始点と終点が同じなら、重み $0$・頂点一つ・辺なしのパスだけを返します。

## API

`k_shortest_simple_paths(n, edges, source, target, k)`。辺型は `SimplePathEdge{from,to,weight}`。出力はパスごとの `weight`、`vertices`、`edges`（$0$ 始まりの入力辺番号）。
$K=0$ でも入力を検査した上で空列を返します。頂点数が負か、負重みがあれば `std::invalid_argument`。範囲外の頂点 ID は `std::out_of_range`。

## 計算量

Yen 法を用いる。$K\ge1$ とし、時間 $O(KN((N+M)\log(N+M+2)+N\log(KN+2)+K))$、領域 $O(N+M+KN^2)$。必要な出力数が小さいとき向けです。
$K=0$ では入力検査に時間・領域 $O(N+M)$。最後に採用した経路の各接頭辞で、既出経路への分岐と過去の頂点を禁止した最短路を候補に加える。

```cpp
#include "daily/graph/KShortestSimplePaths.hpp"
int main() {
    std::vector<eez::daily::SimplePathEdge> e={ {0,1,1},{1,2,1},{0,2,3} };
    auto paths=eez::daily::k_shortest_simple_paths(3,e,0,2,2);
    return !(paths.size()==2 && paths[0].weight==2 && paths[1].weight==3);
}
```
