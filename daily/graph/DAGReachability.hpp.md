---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/graph/TopologicalSort.hpp
    title: "\u30C8\u30DD\u30ED\u30B8\u30AB\u30EB\u9806\u5E8F\u3068\u6709\u5411\u9589\
      \u8DEF"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: benchmarks/path_cover_reachability.cpp
    title: benchmarks/path_cover_reachability.cpp
  - icon: ':warning:'
    path: daily/graph/PosetChainDecomposition.hpp
    title: "DAG \u5230\u9054\u9806\u5E8F\u306E\u9396\u5206\u5272\u3068\u53CD\u9396"
  - icon: ':warning:'
    path: tests/daily_constructive_graph.cpp
    title: tests/daily_constructive_graph.cpp
  - icon: ':warning:'
    path: tests/daily_graph_optimal_certificates.cpp
    title: tests/daily_graph_optimal_certificates.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/graph/DAGReachability.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/graph/DAGReachability.hpp
  bundledCode: "#line 2 \"daily/graph/DAGReachability.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/DAGReachability.hpp.html\n\
    #line 2 \"daily/graph/TopologicalSort.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/TopologicalSort.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <functional>\n#include <queue>\n\
    #include <vector>\n\nnamespace eez::daily {\nstruct TopologicalOrder {\n    std::vector<int>\
    \ order, cycle; // cycle omits the repeated closing vertex\n    bool unique; //\
    \ false if the graph is cyclic\n    bool acyclic() const { return cycle.empty();\
    \ }\n};\n\ninline TopologicalOrder topological_sort(const std::vector<std::vector<int>>&\
    \ g,\n                                         bool lexicographic = false) {\n\
    \    int n = static_cast<int>(g.size());\n    std::vector<std::size_t> deg(n);\n\
    \    for (const auto& row : g) for (int v : row) ++deg.at(v);\n    TopologicalOrder\
    \ r{ {}, {}, true };\n    auto kahn = [&](auto& q, auto top) {\n        for (int\
    \ v = 0; v < n; ++v) if (!deg[v]) q.push(v);\n        while (!q.empty()) {\n \
    \           r.unique &= q.size() == 1;\n            int v = top(q); q.pop(); r.order.push_back(v);\n\
    \            for (int w : g[v]) if (!--deg[w]) q.push(w);\n        }\n    };\n\
    \    if (lexicographic) {\n        std::priority_queue<int,std::vector<int>,std::greater<int>>\
    \ q;\n        kahn(q, [](auto& h){return h.top();});\n    } else {\n        std::queue<int>\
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
    \ <bit>\n#line 7 \"daily/graph/DAGReachability.hpp\"\n#include <cstdint>\n#include\
    \ <span>\n#include <stdexcept>\n#include <utility>\n#line 12 \"daily/graph/DAGReachability.hpp\"\
    \n\nnamespace eez::daily {\n\nclass DAGReachability {\n    using Word=std::uint64_t;\n\
    \    std::vector<std::vector<Word>> reach_;\n    std::vector<std::pair<int,int>>\
    \ reduction_;\n    void check(int u) const {\n        if (u<0 || std::size_t(u)>=reach_.size())\
    \ throw std::out_of_range(\"DAG reachability vertex\");\n    }\n    bool test(int\
    \ u,int v) const { return (reach_[u][v/64]>>(v%64)&Word(1))!=0; }\n\npublic:\n\
    \    DAGReachability(int n,std::span<const std::pair<int,int>> edges) {\n    \
    \    if (n<0) throw std::invalid_argument(\"negative DAG size\");\n        const\
    \ std::size_t blocks=(std::size_t(n)+63)/64;\n        reach_.resize(n);\n    \
    \    std::vector<std::vector<int>> g(n);\n        for (auto [u,v]:edges) { check(u);\
    \ check(v); g[u].push_back(v); }\n        auto t=topological_sort(g);\n      \
    \  if (!t.acyclic()) throw std::invalid_argument(\"reachability input is not a\
    \ DAG\");\n        std::vector<int> rank(n);\n        for (int i=0;i<n;++i) rank[t.order[i]]=i;\n\
    \        for (auto i=t.order.rbegin();i!=t.order.rend();++i) {\n            int\
    \ u=*i;\n            auto& row=reach_[u];\n            row.assign(blocks,0);\n\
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
    \ reduction_; }\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/DAGReachability.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/graph/DAGReachability.hpp.html\n#include\
    \ \"TopologicalSort.hpp\"\n#include <algorithm>\n#include <bit>\n#include <cstddef>\n\
    #include <cstdint>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\nclass DAGReachability {\n    using\
    \ Word=std::uint64_t;\n    std::vector<std::vector<Word>> reach_;\n    std::vector<std::pair<int,int>>\
    \ reduction_;\n    void check(int u) const {\n        if (u<0 || std::size_t(u)>=reach_.size())\
    \ throw std::out_of_range(\"DAG reachability vertex\");\n    }\n    bool test(int\
    \ u,int v) const { return (reach_[u][v/64]>>(v%64)&Word(1))!=0; }\n\npublic:\n\
    \    DAGReachability(int n,std::span<const std::pair<int,int>> edges) {\n    \
    \    if (n<0) throw std::invalid_argument(\"negative DAG size\");\n        const\
    \ std::size_t blocks=(std::size_t(n)+63)/64;\n        reach_.resize(n);\n    \
    \    std::vector<std::vector<int>> g(n);\n        for (auto [u,v]:edges) { check(u);\
    \ check(v); g[u].push_back(v); }\n        auto t=topological_sort(g);\n      \
    \  if (!t.acyclic()) throw std::invalid_argument(\"reachability input is not a\
    \ DAG\");\n        std::vector<int> rank(n);\n        for (int i=0;i<n;++i) rank[t.order[i]]=i;\n\
    \        for (auto i=t.order.rbegin();i!=t.order.rend();++i) {\n            int\
    \ u=*i;\n            auto& row=reach_[u];\n            row.assign(blocks,0);\n\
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
    \ reduction_; }\n};\n\n} // namespace eez::daily\n"
  dependsOn:
  - daily/graph/TopologicalSort.hpp
  isVerificationFile: false
  path: daily/graph/DAGReachability.hpp
  requiredBy:
  - tests/daily_graph_optimal_certificates.cpp
  - tests/daily_constructive_graph.cpp
  - benchmarks/path_cover_reachability.cpp
  - daily/graph/PosetChainDecomposition.hpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/graph/DAGReachability.hpp
layout: document
title: "DAG \u306E\u5230\u9054\u53EF\u80FD\u6027\u3068\u63A8\u79FB\u7C21\u7D04"
---

有向非巡回グラフに対し、指定した頂点対にパスが存在するか判定し、すべての到達関係を保つ最小の辺集合を構成する。

頂点番号は 0 始まり。平行辺は到達可能性に影響しない。始点と終点が同じなら、空のパスにより到達可能とする。
閉路（自己ループを含む）や負の頂点数は std::invalid_argument、範囲外の頂点は std::out_of_range。

## API

- `DAGReachability(n,edges)`: DAG の有向辺 `(u,v)` の列を渡す。閉路がある場合は例外。
- `reachable(u,v)`、`reachable_count(u)`: 頂点 $u$ から $v$ への到達、または到達可能な頂点数。自分自身を含む。
- `reduction_edges()`: 同じ到達関係を保つ唯一の最小の端点対集合（推移簡約）への const 参照。入力辺番号は返さない。
平行辺は一つにまとめる。返す順序は端点番号の昇順ではありません。辺がなければ空。

## 計算量

頂点数 $N$、辺数 $M$、簡約後の辺数 $R$、64ビットブロック数 $W=\lceil N/64\rceil$ とする。
各頂点の入力出次数を $d_v$ とすると、構築 $O(M+\sum_{v:\,d_v\ge2} d_v\log d_v+(N+R)W)$。

空グラフの構築・保持領域は定数。
出辺を行き先のトポロジカル順に整列するので、平行辺も $d_v$ に含める。
閉路がある場合は到達表を作らず、検出・入力検査に $O(N+M)$ 時間と領域を使います。
構築時の領域は $O(NW+M)$、構築後は $O(NW+R)$。
到達判定は $O(1)$、到達頂点数は $O(W)$。
到達表を保持するため、頂点数が大きい DAG には適さない。

```cpp
#include "daily/graph/DAGReachability.hpp"
int main() {
    std::vector<std::pair<int,int>> e = { {0,1}, {1,2}, {0,2} };
    eez::daily::DAGReachability r(3,e);
    return !(r.reachable(0,2) && r.reachable_count(0)==3 && r.reduction_edges().size()==2);
}
```
