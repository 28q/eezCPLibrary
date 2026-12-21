---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/graph/BipartiteMatching.hpp
    title: "\u4E8C\u90E8\u6700\u5927\u30DE\u30C3\u30C1\u30F3\u30B0\u30FB\u6700\u5C0F\
      \u9802\u70B9\u88AB\u8986"
  - icon: ':warning:'
    path: daily/graph/DAGReachability.hpp
    title: "DAG \u306E\u5230\u9054\u53EF\u80FD\u6027\u3068\u63A8\u79FB\u7C21\u7D04"
  - icon: ':heavy_check_mark:'
    path: daily/graph/TopologicalSort.hpp
    title: "\u30C8\u30DD\u30ED\u30B8\u30AB\u30EB\u9806\u5E8F\u3068\u6709\u5411\u9589\
      \u8DEF"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_graph_optimal_certificates.cpp
    title: tests/daily_graph_optimal_certificates.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/graph/PosetChainDecomposition.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/graph/PosetChainDecomposition.hpp
  bundledCode: "#line 2 \"daily/graph/PosetChainDecomposition.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/PosetChainDecomposition.hpp.html\n\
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
    }\n\n} // namespace eez::daily\n#line 2 \"daily/graph/DAGReachability.hpp\"\n\
    // https://28q.github.io/eezCPLibrary/daily/graph/DAGReachability.hpp.html\n#line\
    \ 2 \"daily/graph/TopologicalSort.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/TopologicalSort.hpp.html\n\
    #line 5 \"daily/graph/TopologicalSort.hpp\"\n#include <functional>\n#include <queue>\n\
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
    }\n} // namespace eez::daily\n#line 5 \"daily/graph/DAGReachability.hpp\"\n#include\
    \ <bit>\n#line 7 \"daily/graph/DAGReachability.hpp\"\n#include <cstdint>\n#line\
    \ 12 \"daily/graph/DAGReachability.hpp\"\n\nnamespace eez::daily {\n\nclass DAGReachability\
    \ {\n    using Word=std::uint64_t;\n    std::vector<std::vector<Word>> reach_;\n\
    \    std::vector<std::pair<int,int>> reduction_;\n    void check(int u) const\
    \ {\n        if (u<0 || std::size_t(u)>=reach_.size()) throw std::out_of_range(\"\
    DAG reachability vertex\");\n    }\n    bool test(int u,int v) const { return\
    \ (reach_[u][v/64]>>(v%64)&Word(1))!=0; }\n\npublic:\n    DAGReachability(int\
    \ n,std::span<const std::pair<int,int>> edges) {\n        if (n<0) throw std::invalid_argument(\"\
    negative DAG size\");\n        const std::size_t blocks=(std::size_t(n)+63)/64;\n\
    \        reach_.resize(n);\n        std::vector<std::vector<int>> g(n);\n    \
    \    for (auto [u,v]:edges) { check(u); check(v); g[u].push_back(v); }\n     \
    \   auto t=topological_sort(g);\n        if (!t.acyclic()) throw std::invalid_argument(\"\
    reachability input is not a DAG\");\n        std::vector<int> rank(n);\n     \
    \   for (int i=0;i<n;++i) rank[t.order[i]]=i;\n        for (auto i=t.order.rbegin();i!=t.order.rend();++i)\
    \ {\n            int u=*i;\n            auto& row=reach_[u];\n            row.assign(blocks,0);\n\
    \            row[u/64] |= Word(1)<<(u%64);\n            // Earlier outgoing neighbors\
    \ are the only ones that can reach a\n            // later neighbor. Skip an edge\
    \ when an alternate path is known.\n            std::sort(g[u].begin(),g[u].end(),[&](int\
    \ a,int b) { return rank[a]<rank[b]; });\n            for (int v:g[u]) if (!test(u,v))\
    \ {\n                reduction_.emplace_back(u,v);\n                for (std::size_t\
    \ j=0;j<blocks;++j) row[j]|=reach_[v][j];\n            }\n        }\n    }\n\n\
    \    bool reachable(int u,int v) const { check(u); check(v); return test(u,v);\
    \ }\n    int reachable_count(int u) const {\n        check(u);\n        int count=0;\n\
    \        for (Word w:reach_[u]) count+=std::popcount(w);\n        return count;\n\
    \    }\n    const std::vector<std::pair<int,int>>& reduction_edges() const { return\
    \ reduction_; }\n};\n\n} // namespace eez::daily\n#line 9 \"daily/graph/PosetChainDecomposition.hpp\"\
    \n\nnamespace eez::daily {\n\nstruct PosetChains {\n    std::vector<std::vector<int>>\
    \ chains;\n    std::vector<int> maximum_antichain;\n};\n\n// A chain only requires\
    \ comparability; missing direct arcs are allowed.\ninline PosetChains decompose_reachability_poset(\n\
    \    int n,std::span<const std::pair<int,int>> edges) {\n    const DAGReachability\
    \ reach(n,edges);\n    std::vector<std::pair<int,int>> strict;\n    for (int u=0;u<n;++u)\
    \ for (int v=0;v<n;++v)\n        if (u!=v && reach.reachable(u,v)) strict.emplace_back(u,v);\n\
    \    const auto match=bipartite_matching(n,n,strict);\n    std::vector<bool> covered(n);\n\
    \    for (int u:match.left_cover) covered[u]=true;\n    for (int u:match.right_cover)\
    \ covered[u]=true;\n    PosetChains out;\n    for (int u=0;u<n;++u) {\n      \
    \  if (!covered[u]) out.maximum_antichain.push_back(u);\n        if (match.right_edge[u]!=-1)\
    \ continue;\n        auto& chain=out.chains.emplace_back();\n        for (int\
    \ v=u;v!=-1;) {\n            chain.push_back(v);\n            const auto e=match.left_edge[v];\n\
    \            v=e==-1 ? -1 : strict[e].second;\n        }\n    }\n    return out;\n\
    }\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/PosetChainDecomposition.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/graph/PosetChainDecomposition.hpp.html\n\
    #include \"BipartiteMatching.hpp\"\n#include \"DAGReachability.hpp\"\n#include\
    \ <cstddef>\n#include <span>\n#include <utility>\n#include <vector>\n\nnamespace\
    \ eez::daily {\n\nstruct PosetChains {\n    std::vector<std::vector<int>> chains;\n\
    \    std::vector<int> maximum_antichain;\n};\n\n// A chain only requires comparability;\
    \ missing direct arcs are allowed.\ninline PosetChains decompose_reachability_poset(\n\
    \    int n,std::span<const std::pair<int,int>> edges) {\n    const DAGReachability\
    \ reach(n,edges);\n    std::vector<std::pair<int,int>> strict;\n    for (int u=0;u<n;++u)\
    \ for (int v=0;v<n;++v)\n        if (u!=v && reach.reachable(u,v)) strict.emplace_back(u,v);\n\
    \    const auto match=bipartite_matching(n,n,strict);\n    std::vector<bool> covered(n);\n\
    \    for (int u:match.left_cover) covered[u]=true;\n    for (int u:match.right_cover)\
    \ covered[u]=true;\n    PosetChains out;\n    for (int u=0;u<n;++u) {\n      \
    \  if (!covered[u]) out.maximum_antichain.push_back(u);\n        if (match.right_edge[u]!=-1)\
    \ continue;\n        auto& chain=out.chains.emplace_back();\n        for (int\
    \ v=u;v!=-1;) {\n            chain.push_back(v);\n            const auto e=match.left_edge[v];\n\
    \            v=e==-1 ? -1 : strict[e].second;\n        }\n    }\n    return out;\n\
    }\n}  // namespace eez::daily\n"
  dependsOn:
  - daily/graph/BipartiteMatching.hpp
  - daily/graph/DAGReachability.hpp
  - daily/graph/TopologicalSort.hpp
  isVerificationFile: false
  path: daily/graph/PosetChainDecomposition.hpp
  requiredBy:
  - tests/daily_graph_optimal_certificates.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/graph/PosetChainDecomposition.hpp
layout: document
title: "DAG \u5230\u9054\u9806\u5E8F\u306E\u9396\u5206\u5272\u3068\u53CD\u9396"
---

有向非巡回グラフに対し、到達関係で比較可能な頂点列への最小本数の分割と、比較不能な頂点の最大集合を求める。

鎖の隣り合う頂点間には経路があればよく、直接辺は不要。経路は返さない。
鎖の要素は重複しないが、比較を証明する元グラフ上の経路どうしは重なってよい。

## API

`decompose_reachability_poset(n, edges)` に有向辺を渡す。
- `chains`: 互いに頂点素な鎖の列。全頂点がちょうど一度だけ現れる。
- `maximum_antichain`: どちら向きにも到達できない頂点の、最大サイズの集合。

空グラフでは両方空。負の頂点数・閉路は std::invalid_argument、範囲外の端点は std::out_of_range。
鎖数と反鎖の大きさは一致する（Dilworth の定理）。反鎖の頂点列は昇順。鎖は始点の頂点 ID 昇順で、各鎖の内部は到達する向きに並びます。
内部の二部マッチングでは、頂点数は `INT_MAX` 未満、到達可能な異頂点の順序付き対の数は `INT_MAX` 以下であることが必要です。

## 計算量

DAG の到達閉包を作り、比較可能な順序付けを左右のコピー間の辺として最大マッチングを解く。元の頂点数を $N$、辺数を $M$、異なる頂点の到達可能な順序付き対数を $C$ として時間 $O(M\log M+N^2+M\lceil N/64\rceil+C\sqrt N)$、領域 $O(M+C+N\lceil N/64\rceil)$。二部グラフの最小頂点被覆から最大反鎖も得る。辺数 $1$ 以下の整列費用は到達閉包の計算に含まれる。空グラフの処理は定数。

```cpp
#include "daily/graph/PosetChainDecomposition.hpp"
int main() {
    std::vector<std::pair<int,int>> e={ {0,2},{1,2},{2,3},{2,4} };
    auto ans=eez::daily::decompose_reachability_poset(5,e);
    return !(ans.chains.size()==2 && ans.maximum_antichain.size()==2);
}
```
