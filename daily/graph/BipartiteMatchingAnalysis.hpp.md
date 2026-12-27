---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/graph/BipartiteMatching.hpp
    title: "\u4E8C\u90E8\u6700\u5927\u30DE\u30C3\u30C1\u30F3\u30B0\u30FB\u6700\u5C0F\
      \u9802\u70B9\u88AB\u8986"
  _extendedRequiredBy:
  - icon: ':heavy_check_mark:'
    path: daily/graph/BipartiteEdgeColoring.hpp
    title: "\u4E8C\u90E8\u591A\u91CD\u30B0\u30E9\u30D5\u306E\u6700\u5C0F\u8FBA\u5F69\
      \u8272"
  - icon: ':warning:'
    path: tests/bipartite_edge_coloring.cpp
    title: tests/bipartite_edge_coloring.cpp
  - icon: ':warning:'
    path: tests/bipartite_matching_analysis.cpp
    title: tests/bipartite_matching_analysis.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-graph/yosupo-bipartite-edge-coloring.test.cpp
    title: verify/verify-yosupo-graph/yosupo-bipartite-edge-coloring.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-graph/yosupo-bipartite-matching.test.cpp
    title: verify/verify-yosupo-graph/yosupo-bipartite-matching.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/graph/BipartiteMatchingAnalysis.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/graph/BipartiteMatchingAnalysis.hpp
  bundledCode: "#line 2 \"daily/graph/BipartiteMatchingAnalysis.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/BipartiteMatchingAnalysis.hpp.html\n\
    \n#line 2 \"daily/graph/BipartiteMatching.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/BipartiteMatching.hpp.html\n\
    \n#include <algorithm>\n#include <cstddef>\n#include <limits>\n#include <span>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\nstruct BipartiteMatching {\n    // Edge ID at each vertex, or -1 if it\
    \ is unmatched.\n    std::vector<int> left_edge, right_edge;\n    std::vector<int>\
    \ edge_ids, left_cover, right_cover;\n};\n\ninline BipartiteMatching bipartite_matching(\n\
    \    int nl,int nr,std::span<const std::pair<int,int>> edges) {\n    constexpr\
    \ int inf=std::numeric_limits<int>::max();\n    if(nl<0 || nr<0) throw std::invalid_argument(\"\
    negative bipartite size\");\n    if (nl==inf || edges.size()>std::size_t(inf))\n\
    \        throw std::length_error(\"bipartite graph too large\");\n    std::vector<std::vector<int>>\
    \ adj(nl);\n    for(int id=0;id<int(edges.size());++id) {\n        auto [u,v]=edges[id];\n\
    \        if(u<0 || u>=nl || v<0 || v>=nr)\n            throw std::out_of_range(\"\
    invalid bipartite endpoint\");\n        adj[u].push_back(id);\n    }\n\n    std::vector<int>\
    \ left(nl,-1),right(nr,-1),dist(nl),queue,stack,path;\n    std::vector<std::size_t>\
    \ cursor(nl);\n    // Hopcroft-Karp; find the shortest augmenting length in left-vertex\
    \ layers.\n    for (;;) {\n        std::fill(dist.begin(),dist.end(),inf);\n \
    \       queue.clear();\n        for(int u=0;u<nl;++u) if(left[u]==-1) {dist[u]=0;queue.push_back(u);}\n\
    \        int limit=inf;\n        for(std::size_t i=0;i<queue.size();++i) {\n \
    \           int u=queue[i];\n            if(dist[u]>=limit) break;\n         \
    \   for(int id:adj[u]) {\n                int other=right[edges[id].second];\n\
    \                if(other==-1) limit=dist[u]+1;\n                else {\n    \
    \                int w=edges[other].first;\n                    if(dist[w]==inf)\
    \ {dist[w]=dist[u]+1;queue.push_back(w);}\n                }\n            }\n\
    \        }\n        if(limit==inf) break;\n        std::fill(cursor.begin(),cursor.end(),0);\n\
    \        for(int start=0;start<nl;++start) if(left[start]==-1 && dist[start]==0)\
    \ {\n            stack.clear(); path.clear(); stack.push_back(start);\n      \
    \      while(!stack.empty()) {\n                int u=stack.back();\n        \
    \        if(cursor[u]==adj[u].size()) {\n                    dist[u]=inf;\n  \
    \                  stack.pop_back();\n                    if(!path.empty()) path.pop_back();\n\
    \                    continue;\n                }\n                int id=adj[u][cursor[u]++],\
    \ other=right[edges[id].second];\n                if(other==-1) {\n          \
    \          if(dist[u]+1!=limit) continue;\n                    path.push_back(id);\n\
    \                    for(int e:path) {\n                        auto [a,b]=edges[e];\n\
    \                        left[a]=right[b]=e;\n                    }\n        \
    \            break;\n                }\n                const int w=edges[other].first;\n\
    \                if(dist[u]+1<limit && dist[w]==dist[u]+1) {\n               \
    \     path.push_back(id);\n                    stack.push_back(w);\n         \
    \       }\n            }\n        }\n    }\n\n    // From free left vertices,\
    \ traverse unmatched L->R and matched R->L arcs.\n    std::vector<bool> reach_l(nl),\
    \ reach_r(nr);\n    queue.clear();\n    for (int u=0;u<nl;++u) if (left[u]==-1)\
    \ {\n        reach_l[u]=true;\n        queue.push_back(u);\n    }\n    for (std::size_t\
    \ i=0;i<queue.size();++i) {\n        int u=queue[i];\n        for (int e:adj[u])\
    \ {\n            int v=edges[e].second;\n            if (e==left[u] || reach_r[v])\
    \ continue;\n            reach_r[v]=true;\n            if (right[v]!=-1) {\n \
    \               int w=edges[right[v]].first;\n                if (!reach_l[w])\
    \ { reach_l[w]=true; queue.push_back(w); }\n            }\n        }\n    }\n\
    \    BipartiteMatching result{std::move(left), std::move(right), {}, {}, {}};\n\
    \    for (int u=0;u<nl;++u) {\n        if (result.left_edge[u]!=-1) result.edge_ids.push_back(result.left_edge[u]);\n\
    \        if (!reach_l[u]) result.left_cover.push_back(u);\n    }\n    for (int\
    \ v=0;v<nr;++v) if (reach_r[v]) result.right_cover.push_back(v);\n    return result;\n\
    }\n\n} // namespace eez::daily\n#line 11 \"daily/graph/BipartiteMatchingAnalysis.hpp\"\
    \n\nnamespace eez::daily {\n\nenum class MatchingEdge { never, optional, forced\
    \ };\nstruct BipartiteMatchingAnalysis {\n    std::vector<int> matching;\n   \
    \ std::vector<MatchingEdge> status;\n};\n\n// Input edge IDs are their indices,\
    \ including parallel edges.\ninline BipartiteMatchingAnalysis analyze_bipartite_matching(\n\
    \    int nl,int nr,std::span<const std::pair<int,int>> edges) {\n    if (nl<0\
    \ || nr<0) throw std::invalid_argument(\"negative bipartite size\");\n    if (nl>std::numeric_limits<int>::max()-2-nr)\n\
    \        throw std::length_error(\"bipartite graph too large\");\n    auto match=bipartite_matching(nl,nr,edges);\n\
    \    const auto& left=match.left_edge;\n    const auto& right=match.right_edge;\n\
    \    // Residual arcs of the unit flow network. Keep source/sink arcs: they\n\
    \    // account for exchanging which vertices are left unmatched.\n    const int\
    \ s=nl+nr,t=s+1,n=t+1;\n    std::vector<std::vector<int>> forward(n),backward(n);\n\
    \    auto arc=[&](int u,int v,bool matched) {\n        if(matched) std::swap(u,v);\n\
    \        forward[u].push_back(v);\n        backward[v].push_back(u);\n    };\n\
    \    for(int u=0;u<nl;++u) arc(s,u,left[u]!=-1);\n    for(int v=0;v<nr;++v) arc(nl+v,t,right[v]!=-1);\n\
    \    for(int id=0;id<int(edges.size());++id) {\n        auto [u,v]=edges[id];\n\
    \        arc(u,nl+v,left[u]==id);\n    }\n\n    // Iterative Kosaraju SCC.\n \
    \   std::vector<bool> seen(n);\n    std::vector<int> finish,stack,component(n,-1);\n\
    \    std::vector<std::pair<int,std::size_t>> dfs;\n    for(int v=0;v<n;++v) if(!seen[v])\
    \ {\n        seen[v]=true; dfs.emplace_back(v,0);\n        while(!dfs.empty())\
    \ {\n            auto& [u,i]=dfs.back();\n            if(i==forward[u].size())\
    \ {finish.push_back(u);dfs.pop_back();continue;}\n            int w=forward[u][i++];\n\
    \            if(!seen[w]) {seen[w]=true;dfs.emplace_back(w,0);}\n        }\n \
    \   }\n    for(auto i=finish.rbegin();i!=finish.rend();++i) if(component[*i]==-1)\
    \ {\n        component[*i]=*i; stack.push_back(*i);\n        while(!stack.empty())\
    \ {\n            int u=stack.back(); stack.pop_back();\n            for(int w:backward[u])\
    \ if(component[w]==-1) {\n                component[w]=*i;\n                stack.push_back(w);\n\
    \            }\n        }\n    }\n    BipartiteMatchingAnalysis result;\n    result.matching=std::move(match.edge_ids);\n\
    \    result.status.reserve(edges.size());\n    for(int id=0;id<int(edges.size());++id)\
    \ {\n        auto [u,v]=edges[id];\n        result.status.push_back(component[u]==component[nl+v]\
    \ ? MatchingEdge::optional :\n                                left[u]==id ? MatchingEdge::forced\
    \ : MatchingEdge::never);\n    }\n    return result;\n}\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/BipartiteMatchingAnalysis.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/graph/BipartiteMatchingAnalysis.hpp.html\n\
    \n#include \"BipartiteMatching.hpp\"\n#include <cstddef>\n#include <limits>\n\
    #include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n\nenum class MatchingEdge { never, optional, forced\
    \ };\nstruct BipartiteMatchingAnalysis {\n    std::vector<int> matching;\n   \
    \ std::vector<MatchingEdge> status;\n};\n\n// Input edge IDs are their indices,\
    \ including parallel edges.\ninline BipartiteMatchingAnalysis analyze_bipartite_matching(\n\
    \    int nl,int nr,std::span<const std::pair<int,int>> edges) {\n    if (nl<0\
    \ || nr<0) throw std::invalid_argument(\"negative bipartite size\");\n    if (nl>std::numeric_limits<int>::max()-2-nr)\n\
    \        throw std::length_error(\"bipartite graph too large\");\n    auto match=bipartite_matching(nl,nr,edges);\n\
    \    const auto& left=match.left_edge;\n    const auto& right=match.right_edge;\n\
    \    // Residual arcs of the unit flow network. Keep source/sink arcs: they\n\
    \    // account for exchanging which vertices are left unmatched.\n    const int\
    \ s=nl+nr,t=s+1,n=t+1;\n    std::vector<std::vector<int>> forward(n),backward(n);\n\
    \    auto arc=[&](int u,int v,bool matched) {\n        if(matched) std::swap(u,v);\n\
    \        forward[u].push_back(v);\n        backward[v].push_back(u);\n    };\n\
    \    for(int u=0;u<nl;++u) arc(s,u,left[u]!=-1);\n    for(int v=0;v<nr;++v) arc(nl+v,t,right[v]!=-1);\n\
    \    for(int id=0;id<int(edges.size());++id) {\n        auto [u,v]=edges[id];\n\
    \        arc(u,nl+v,left[u]==id);\n    }\n\n    // Iterative Kosaraju SCC.\n \
    \   std::vector<bool> seen(n);\n    std::vector<int> finish,stack,component(n,-1);\n\
    \    std::vector<std::pair<int,std::size_t>> dfs;\n    for(int v=0;v<n;++v) if(!seen[v])\
    \ {\n        seen[v]=true; dfs.emplace_back(v,0);\n        while(!dfs.empty())\
    \ {\n            auto& [u,i]=dfs.back();\n            if(i==forward[u].size())\
    \ {finish.push_back(u);dfs.pop_back();continue;}\n            int w=forward[u][i++];\n\
    \            if(!seen[w]) {seen[w]=true;dfs.emplace_back(w,0);}\n        }\n \
    \   }\n    for(auto i=finish.rbegin();i!=finish.rend();++i) if(component[*i]==-1)\
    \ {\n        component[*i]=*i; stack.push_back(*i);\n        while(!stack.empty())\
    \ {\n            int u=stack.back(); stack.pop_back();\n            for(int w:backward[u])\
    \ if(component[w]==-1) {\n                component[w]=*i;\n                stack.push_back(w);\n\
    \            }\n        }\n    }\n    BipartiteMatchingAnalysis result;\n    result.matching=std::move(match.edge_ids);\n\
    \    result.status.reserve(edges.size());\n    for(int id=0;id<int(edges.size());++id)\
    \ {\n        auto [u,v]=edges[id];\n        result.status.push_back(component[u]==component[nl+v]\
    \ ? MatchingEdge::optional :\n                                left[u]==id ? MatchingEdge::forced\
    \ : MatchingEdge::never);\n    }\n    return result;\n}\n\n} // namespace eez::daily\n"
  dependsOn:
  - daily/graph/BipartiteMatching.hpp
  isVerificationFile: false
  path: daily/graph/BipartiteMatchingAnalysis.hpp
  requiredBy:
  - daily/graph/BipartiteEdgeColoring.hpp
  - tests/bipartite_edge_coloring.cpp
  - tests/bipartite_matching_analysis.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-graph/yosupo-bipartite-edge-coloring.test.cpp
  - verify/verify-yosupo-graph/yosupo-bipartite-matching.test.cpp
documentation_of: daily/graph/BipartiteMatchingAnalysis.hpp
layout: document
title: "\u4E8C\u90E8\u6700\u5927\u30DE\u30C3\u30C1\u30F3\u30B0\u306E\u5FC5\u9808\u8FBA\
  \u30FB\u4EFB\u610F\u8FBA\u30FB\u4E0D\u4F7F\u7528\u8FBA (BipartiteMatchingAnalysis)"
---

二部多重グラフに対し、最大マッチングを一つ求める。
各入力辺を、すべての最大解に含まれる辺、一部だけに含まれる辺、どの最大解にも含まれない辺に分類する。

```cpp
#include "daily/graph/BipartiteMatchingAnalysis.hpp"

int main() {
    using namespace eez::daily;
    std::vector<std::pair<int, int>> edges;
    edges.emplace_back(0, 0);
    edges.emplace_back(0, 0);
    edges.emplace_back(1, 1);
    auto a = analyze_bipartite_matching(2, 2, edges);
    return a.matching.size() != 2 || a.status[0] != MatchingEdge::optional
        || a.status[1] != MatchingEdge::optional || a.status[2] != MatchingEdge::forced;
}
```

## API

`eez::daily::analyze_bipartite_matching(int nl, int nr, std::span<const std::pair<int,int>> edges)`
は `BipartiteMatchingAnalysis` を返します。
辺の端点は左・右それぞれ 0 始まりです。
辺 ID は入力 `edges` の添字とし、平行辺も区別します。
左右どちらかが空で辺もなければ、両方の結果配列は空。負の頂点数は std::invalid_argument、
範囲外の端点は `std::out_of_range`。左右の頂点数の合計が `INT_MAX - 2` を超えるか、入力辺数が `INT_MAX` を超えると `std::length_error`。

- `matching`: 一つの最大マッチングに含まれる辺 ID を、左端頂点の ID 順に並べた列です。
- `status[id]`: すべての最大マッチングに含まれる辺は `MatchingEdge::forced`、
  含む解と含まない解が両方あれば `MatchingEdge::optional`、
  どの最大マッチングにも含まれなければ `MatchingEdge::never` です。

Hopcroft–Karp 法のあと、始点・終点も含めた単位容量ネットワークの
残余グラフで強連結成分を求めます。別の最大解との差は循環なので、
辺の状態を変えられることと、対応する残余辺が有向閉路にあることが同値です。
始点と終点を残すことで、どの頂点が未マッチになるかの交換も扱えます。

左右の頂点数の合計を $N$、入力辺数を $M$ とすると、時間 $O((N+M)\sqrt N)$、
領域 $O(N+M)$。空グラフでは補助の始点・終点だけなので時間・領域とも定数。
マッチング・強連結成分とも反復処理です。C++20・SIMD 不要です。
