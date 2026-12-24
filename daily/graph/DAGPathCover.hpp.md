---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/graph/BipartiteMatching.hpp
    title: "\u4E8C\u90E8\u6700\u5927\u30DE\u30C3\u30C1\u30F3\u30B0\u30FB\u6700\u5C0F\
      \u9802\u70B9\u88AB\u8986"
  - icon: ':heavy_check_mark:'
    path: daily/graph/TopologicalSort.hpp
    title: "\u30C8\u30DD\u30ED\u30B8\u30AB\u30EB\u9806\u5E8F\u3068\u6709\u5411\u9589\
      \u8DEF"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: daily/algorithm/TaxiFleetChains.hpp
    title: "\u4E88\u7D04\u6E08\u307F\u306E\u4E57\u964D\u3092\u62C5\u5F53\u3059\u308B\
      \u6700\u5C11\u30BF\u30AF\u30B7\u30FC\u53F0\u6570\u3092\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: tests/daily_constructive_graph.cpp
    title: tests/daily_constructive_graph.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/batch05.cpp
    title: tests/sequence_transport/batch05.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/graph/DAGPathCover.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/graph/DAGPathCover.hpp
  bundledCode: "#line 2 \"daily/graph/DAGPathCover.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/DAGPathCover.hpp.html\n\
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
    }\n\n} // namespace eez::daily\n#line 2 \"daily/graph/TopologicalSort.hpp\"\n\
    // https://28q.github.io/eezCPLibrary/daily/graph/TopologicalSort.hpp.html\n#line\
    \ 5 \"daily/graph/TopologicalSort.hpp\"\n#include <functional>\n#include <queue>\n\
    #line 8 \"daily/graph/TopologicalSort.hpp\"\n\nnamespace eez::daily {\nstruct\
    \ TopologicalOrder {\n    std::vector<int> order, cycle; // cycle omits the repeated\
    \ closing vertex\n    bool unique; // false if the graph is cyclic\n    bool acyclic()\
    \ const { return cycle.empty(); }\n};\n\ninline TopologicalOrder topological_sort(const\
    \ std::vector<std::vector<int>>& g,\n                                        \
    \ bool lexicographic = false) {\n    int n = static_cast<int>(g.size());\n   \
    \ std::vector<std::size_t> deg(n);\n    for (const auto& row : g) for (int v :\
    \ row) ++deg.at(v);\n    TopologicalOrder r{ {}, {}, true };\n    auto kahn =\
    \ [&](auto& q, auto top) {\n        for (int v = 0; v < n; ++v) if (!deg[v]) q.push(v);\n\
    \        while (!q.empty()) {\n            r.unique &= q.size() == 1;\n      \
    \      int v = top(q); q.pop(); r.order.push_back(v);\n            for (int w\
    \ : g[v]) if (!--deg[w]) q.push(w);\n        }\n    };\n    if (lexicographic)\
    \ {\n        std::priority_queue<int,std::vector<int>,std::greater<int>> q;\n\
    \        kahn(q, [](auto& h){return h.top();});\n    } else {\n        std::queue<int>\
    \ q;\n        kahn(q, [](auto& h){return h.front();});\n    }\n    if (static_cast<int>(r.order.size())\
    \ != n) {\n        r.unique = false;\n        // Every remaining vertex has a\
    \ remaining predecessor. Follow them to a cycle.\n        std::vector<int> pred(n,\
    \ -1), seen(n, -1);\n        int v = -1;\n        for (int u = 0; u < n; ++u)\
    \ if (deg[u]) {\n            v = u;\n            for (int w : g[u]) if (deg[w])\
    \ pred[w] = u;\n        }\n        while (seen[v] < 0) {\n            seen[v]\
    \ = static_cast<int>(r.cycle.size());\n            r.cycle.push_back(v); v = pred[v];\n\
    \        }\n        r.cycle.erase(r.cycle.begin(), r.cycle.begin()+seen[v]);\n\
    \        std::reverse(r.cycle.begin(), r.cycle.end());\n    }\n    return r;\n\
    }\n} // namespace eez::daily\n#line 9 \"daily/graph/DAGPathCover.hpp\"\n\nnamespace\
    \ eez::daily {\n\nstruct DAGPathCover {\n    std::vector<std::vector<int>> paths;\n\
    \    std::vector<int> path_of;\n    // Chosen outgoing edge ID at each vertex,\
    \ or -1 at path ends.\n    std::vector<int> next_edge;\n};\n\ninline DAGPathCover\
    \ minimum_dag_path_cover(int n,std::span<const std::pair<int,int>> edges) {\n\
    \    if (n<0) throw std::invalid_argument(\"negative DAG size\");\n    std::vector<std::vector<int>>\
    \ g(n);\n    for (auto [u,v]:edges) {\n        if (u<0 || u>=n || v<0 || v>=n)\
    \ throw std::out_of_range(\"path cover vertex\");\n        g[u].push_back(v);\n\
    \    }\n    if (!topological_sort(g).acyclic()) throw std::invalid_argument(\"\
    path cover input is not a DAG\");\n    auto m=bipartite_matching(n,n,edges);\n\
    \    DAGPathCover result{{},std::vector<int>(n),std::move(m.left_edge)};\n   \
    \ for (int u=0;u<n;++u) if (m.right_edge[u]==-1) {\n        auto c=int(result.paths.size());\n\
    \        auto& path=result.paths.emplace_back();\n        for (int v=u;v!=-1;)\
    \ {\n            path.push_back(v); result.path_of[v]=c;\n            int e=result.next_edge[v];\n\
    \            v=e==-1 ? -1:edges[e].second;\n        }\n    }\n    return result;\n\
    }\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/DAGPathCover.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/graph/DAGPathCover.hpp.html\n#include\
    \ \"BipartiteMatching.hpp\"\n#include \"TopologicalSort.hpp\"\n#include <span>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\nstruct DAGPathCover {\n    std::vector<std::vector<int>> paths;\n    std::vector<int>\
    \ path_of;\n    // Chosen outgoing edge ID at each vertex, or -1 at path ends.\n\
    \    std::vector<int> next_edge;\n};\n\ninline DAGPathCover minimum_dag_path_cover(int\
    \ n,std::span<const std::pair<int,int>> edges) {\n    if (n<0) throw std::invalid_argument(\"\
    negative DAG size\");\n    std::vector<std::vector<int>> g(n);\n    for (auto\
    \ [u,v]:edges) {\n        if (u<0 || u>=n || v<0 || v>=n) throw std::out_of_range(\"\
    path cover vertex\");\n        g[u].push_back(v);\n    }\n    if (!topological_sort(g).acyclic())\
    \ throw std::invalid_argument(\"path cover input is not a DAG\");\n    auto m=bipartite_matching(n,n,edges);\n\
    \    DAGPathCover result{{},std::vector<int>(n),std::move(m.left_edge)};\n   \
    \ for (int u=0;u<n;++u) if (m.right_edge[u]==-1) {\n        auto c=int(result.paths.size());\n\
    \        auto& path=result.paths.emplace_back();\n        for (int v=u;v!=-1;)\
    \ {\n            path.push_back(v); result.path_of[v]=c;\n            int e=result.next_edge[v];\n\
    \            v=e==-1 ? -1:edges[e].second;\n        }\n    }\n    return result;\n\
    }\n\n} // namespace eez::daily\n"
  dependsOn:
  - daily/graph/BipartiteMatching.hpp
  - daily/graph/TopologicalSort.hpp
  isVerificationFile: false
  path: daily/graph/DAGPathCover.hpp
  requiredBy:
  - tests/sequence_transport/batch05.cpp
  - tests/daily_constructive_graph.cpp
  - daily/algorithm/TaxiFleetChains.hpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/graph/DAGPathCover.hpp
layout: document
title: "DAG \u306E\u6700\u5C0F\u9802\u70B9\u7D20\u30D1\u30B9\u88AB\u8986"
---

有向非巡回グラフに対し、各頂点がちょうど一つのパスに含まれるような、有向パスの最小本数とそのパス列を求める。

頂点と入力辺の番号は 0 始まり。平行辺を許す。長さ 0 のパス（単独の頂点）も使える。
空グラフの結果はすべて空。自己ループを含む閉路、負の頂点数は std::invalid_argument、
範囲外の端点は std::out_of_range。頂点数が `INT_MAX` に達するか、辺数が `INT_MAX` を超える入力は、二部マッチング側の上限を超えます。
二つのパスで同じ頂点を使ったり、元のグラフにない辺を通ったりすることはできない。

## API

`minimum_dag_path_cover(n,edges)` に有向辺 `(u,v)` を渡す。

- `paths`: 最小本数の、互いに頂点素なパスを頂点列で返す。
- `path_of[v]`: 頂点 $v$ が属するパスの番号。
- `next_edge[v]`: パス次頂点への入力辺番号。終端では `-1`。

## 計算量

頂点数 $N$、辺数 $M$ として時間 $O((N+M)\sqrt{N})$、領域 $O(N+M)$。
頂点の左右コピー間で、元の辺に沿った最大マッチングを得る。選んだ辺は閉路を作らず、各頂点の入出次数が高々 1 なので頂点素パスに分かれる。
マッチングのサイズを $K$ とすると答えは $N-K$。到達可能なら直接辺がなくてもよい鎖分割とは異なる。

```cpp
#include "daily/graph/DAGPathCover.hpp"
int main() {
    std::vector<std::pair<int,int>> e = { {0,1}, {1,2} };
    auto r=eez::daily::minimum_dag_path_cover(4,e);
    return !(r.paths.size()==2 && r.path_of[0]==r.path_of[1]);
}
```
