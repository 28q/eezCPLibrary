---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/graph/BipartiteMatching.hpp
    title: "\u4E8C\u90E8\u6700\u5927\u30DE\u30C3\u30C1\u30F3\u30B0\u30FB\u6700\u5C0F\
      \u9802\u70B9\u88AB\u8986"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_density_and_scheduling.cpp
    title: tests/daily_density_and_scheduling.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/optimization/BottleneckAssignment.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/optimization/BottleneckAssignment.hpp
  bundledCode: "#line 2 \"daily/optimization/BottleneckAssignment.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/optimization/BottleneckAssignment.hpp.html\n\
    #line 2 \"daily/graph/BipartiteMatching.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/BipartiteMatching.hpp.html\n\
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
    }\n\n} // namespace eez::daily\n#line 6 \"daily/optimization/BottleneckAssignment.hpp\"\
    \n#include <cstdint>\n#line 8 \"daily/optimization/BottleneckAssignment.hpp\"\n\
    #include <optional>\n#line 13 \"daily/optimization/BottleneckAssignment.hpp\"\n\
    \nnamespace eez::daily {\n\nstruct BottleneckAssignmentEdge { int row,column;std::int64_t\
    \ cost; };\nstruct BottleneckAssignmentResult {\n    std::optional<std::int64_t>\
    \ maximum_cost;\n    std::vector<std::size_t> edge;\n};\n\ninline std::optional<BottleneckAssignmentResult>\
    \ bottleneck_assignment(\n    int rows,int cols,std::span<const BottleneckAssignmentEdge>\
    \ edges) {\n    if (rows<0 || cols<0) throw std::invalid_argument(\"negative bottleneck\
    \ assignment size\");\n    if (rows==std::numeric_limits<int>::max() ||\n    \
    \    edges.size()>std::size_t(std::numeric_limits<int>::max()))\n        throw\
    \ std::length_error(\"bottleneck assignment is too large\");\n    std::vector<std::int64_t>\
    \ costs;\n    for (auto e:edges) {\n        if (e.row<0 || e.row>=rows || e.column<0\
    \ || e.column>=cols)\n            throw std::out_of_range(\"bottleneck assignment\
    \ endpoint\");\n        costs.push_back(e.cost);\n    }\n    if (!rows) return\
    \ BottleneckAssignmentResult{};\n    if (rows>cols || costs.empty()) return std::nullopt;\n\
    \    std::sort(costs.begin(),costs.end());\n    costs.erase(std::unique(costs.begin(),costs.end()),costs.end());\n\
    \    const auto try_cost=[&](std::int64_t cost, bool want_witness) -> std::optional<BottleneckAssignmentResult>\
    \ {\n        std::vector<std::pair<int,int>> allowed;\n        std::vector<std::size_t>\
    \ from;\n        for (std::size_t i=0;i<edges.size();++i) if (edges[i].cost<=cost)\
    \ {\n            allowed.emplace_back(edges[i].row,edges[i].column);\n       \
    \     if (want_witness) from.push_back(i);\n        }\n        auto match=bipartite_matching(rows,cols,allowed);\n\
    \        if (match.edge_ids.size()!=std::size_t(rows)) return std::nullopt;\n\
    \        BottleneckAssignmentResult result{cost,{}};\n        if (want_witness)\
    \ for (auto i:match.left_edge) result.edge.push_back(from[i]);\n        return\
    \ result;\n    };\n    std::size_t lo=0,hi=costs.size();\n    while (lo<hi) {\n\
    \        const auto m=lo+(hi-lo)/2;\n        if (try_cost(costs[m],false)) hi=m;\n\
    \        else lo=m+1;\n    }\n    return lo==costs.size()?std::nullopt:try_cost(costs[lo],true);\n\
    }\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/optimization/BottleneckAssignment.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/optimization/BottleneckAssignment.hpp.html\n\
    #include \"../graph/BipartiteMatching.hpp\"\n#include <algorithm>\n#include <cstddef>\n\
    #include <cstdint>\n#include <limits>\n#include <optional>\n#include <span>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\nstruct BottleneckAssignmentEdge { int row,column;std::int64_t cost; };\n\
    struct BottleneckAssignmentResult {\n    std::optional<std::int64_t> maximum_cost;\n\
    \    std::vector<std::size_t> edge;\n};\n\ninline std::optional<BottleneckAssignmentResult>\
    \ bottleneck_assignment(\n    int rows,int cols,std::span<const BottleneckAssignmentEdge>\
    \ edges) {\n    if (rows<0 || cols<0) throw std::invalid_argument(\"negative bottleneck\
    \ assignment size\");\n    if (rows==std::numeric_limits<int>::max() ||\n    \
    \    edges.size()>std::size_t(std::numeric_limits<int>::max()))\n        throw\
    \ std::length_error(\"bottleneck assignment is too large\");\n    std::vector<std::int64_t>\
    \ costs;\n    for (auto e:edges) {\n        if (e.row<0 || e.row>=rows || e.column<0\
    \ || e.column>=cols)\n            throw std::out_of_range(\"bottleneck assignment\
    \ endpoint\");\n        costs.push_back(e.cost);\n    }\n    if (!rows) return\
    \ BottleneckAssignmentResult{};\n    if (rows>cols || costs.empty()) return std::nullopt;\n\
    \    std::sort(costs.begin(),costs.end());\n    costs.erase(std::unique(costs.begin(),costs.end()),costs.end());\n\
    \    const auto try_cost=[&](std::int64_t cost, bool want_witness) -> std::optional<BottleneckAssignmentResult>\
    \ {\n        std::vector<std::pair<int,int>> allowed;\n        std::vector<std::size_t>\
    \ from;\n        for (std::size_t i=0;i<edges.size();++i) if (edges[i].cost<=cost)\
    \ {\n            allowed.emplace_back(edges[i].row,edges[i].column);\n       \
    \     if (want_witness) from.push_back(i);\n        }\n        auto match=bipartite_matching(rows,cols,allowed);\n\
    \        if (match.edge_ids.size()!=std::size_t(rows)) return std::nullopt;\n\
    \        BottleneckAssignmentResult result{cost,{}};\n        if (want_witness)\
    \ for (auto i:match.left_edge) result.edge.push_back(from[i]);\n        return\
    \ result;\n    };\n    std::size_t lo=0,hi=costs.size();\n    while (lo<hi) {\n\
    \        const auto m=lo+(hi-lo)/2;\n        if (try_cost(costs[m],false)) hi=m;\n\
    \        else lo=m+1;\n    }\n    return lo==costs.size()?std::nullopt:try_cost(costs[lo],true);\n\
    }\n\n} // namespace eez::daily\n"
  dependsOn:
  - daily/graph/BipartiteMatching.hpp
  isVerificationFile: false
  path: daily/optimization/BottleneckAssignment.hpp
  requiredBy:
  - tests/daily_density_and_scheduling.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/optimization/BottleneckAssignment.hpp
layout: document
title: "\u6700\u5927\u8FBA\u8CBB\u7528\u3092\u6700\u5C0F\u5316\u3059\u308B\u5272\u5F53"
---

行から列へ割当可能な辺と費用が与えられる。全ての行を相異なる列へ割り当て、使う辺のうち最大の費用を最小にする。

## API

- `bottleneck_assignment(rows, cols, edges)`：辺は `BottleneckAssignmentEdge{row,column,cost}`。結果は `std::optional<BottleneckAssignmentResult>`。`maximum_cost` は選んだ辺の最大費用（任意の符号付き64ビット）、`edge[i]` は行 $i$ が使った元の入力辺の0始まり番号。
- 未登録の辺は使えない。平行辺と負の費用は可。割当不能なら結果全体が `std::nullopt`。行がない場合は割当ありで、内部の `maximum_cost` のみ `std::nullopt`、`edge` は空。費用の総和は最適化しない。

## 使用例

合計費用ではなく、最も高い辺の費用を下げる。ここでは対角以外の2辺を選ぶ。

~~~cpp
#include "daily/optimization/BottleneckAssignment.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
    const BottleneckAssignmentEdge edges[]{ {0,0,0}, {0,1,5}, {1,0,6}, {1,1,9}};
    const auto r = bottleneck_assignment(2, 2, edges);
    assert(r && r->maximum_cost == 6);
    assert(r->edge[0] == 1 && r->edge[1] == 2);
}
~~~

## 制約（適用条件）

- 頂点番号は0始まり。負の行・列数は `std::invalid_argument`、範囲外の端点は `std::out_of_range`。辺数は `INT_MAX` 以下、行数は `INT_MAX` 未満（上限違反は `std::length_error`）。
- 異なる辺費用を候補として二分探索し、各閾値で二部マッチングを解く。辺数 $E$、異なる費用数 $D$、行と列の総数 $V$ とする。費用列のソートは $E\ge2$ で $O(E\log E)$。許可辺の構築を含む各マッチング判定は $O((V+E)\sqrt V)$。判定は $D\ge2$ で $O(\log D)$ 回、候補が1つなら一度でよい。追加空間は $O(V+E)$。

検索例：割当で最も悪い費用を下げる、最小最大マッチング、bottleneck assignment.
