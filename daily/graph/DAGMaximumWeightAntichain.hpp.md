---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/graph/MaxFlow.hpp
    title: "\u6700\u5927\u6D41\u30FB\u6700\u5C0F\u30AB\u30C3\u30C8"
  - icon: ':heavy_check_mark:'
    path: daily/graph/TopologicalSort.hpp
    title: "\u30C8\u30DD\u30ED\u30B8\u30AB\u30EB\u9806\u5E8F\u3068\u6709\u5411\u9589\
      \u8DEF"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: daily/string/WordCatalogAndIntervals.hpp
    title: "\u91CD\u307F\u4ED8\u304D\u6587\u5B57\u5217\u9078\u629E\u3068\u7DE8\u96C6\
      \u30FB\u533A\u9593\u5224\u5B9A"
  - icon: ':warning:'
    path: tests/daily_dag_maximum_weight_antichain.cpp
    title: tests/daily_dag_maximum_weight_antichain.cpp
  - icon: ':warning:'
    path: tests/sequence_text2_12.cpp
    title: tests/sequence_text2_12.cpp
  - icon: ':warning:'
    path: tests/sequence_text2_12_samples.cpp
    title: tests/sequence_text2_12_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/graph/DAGMaximumWeightAntichain.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/graph/DAGMaximumWeightAntichain.hpp
  bundledCode: "#line 2 \"daily/graph/DAGMaximumWeightAntichain.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/DAGMaximumWeightAntichain.hpp.html\n\
    #line 2 \"daily/graph/MaxFlow.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/MaxFlow.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <limits>\n#include <queue>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\n\n// Dinic's\
    \ algorithm with an explicit DFS stack.\nclass MaxFlow {\n    struct Arc { int\
    \ to; long long cap; };\n    std::vector<std::vector<std::size_t>> adj_;\n   \
    \ std::vector<Arc> arcs_;\n\n    void check(int v) const {\n        if (v < 0\
    \ || static_cast<std::size_t>(v) >= adj_.size())\n            throw std::out_of_range(\"\
    max-flow vertex\");\n    }\n\npublic:\n    struct Edge { int from, to; long long\
    \ capacity, flow; };\n\n    explicit MaxFlow(int n) {\n        if (n < 0) throw\
    \ std::invalid_argument(\"negative graph size\");\n        adj_.resize(n);\n \
    \   }\n\n    std::size_t add_edge(int u, int v, long long cap) {\n        check(u);\
    \ check(v);\n        if (cap < 0) throw std::invalid_argument(\"negative capacity\"\
    );\n        const auto i = arcs_.size();\n        adj_[u].push_back(i); adj_[v].push_back(i\
    \ + 1);\n        arcs_.push_back({v, cap}); arcs_.push_back({u, 0});\n       \
    \ return i / 2;\n    }\n\n    std::size_t edge_count() const { return arcs_.size()\
    \ / 2; }\n    Edge edge(std::size_t i) const {\n        if (i >= edge_count())\
    \ throw std::out_of_range(\"max-flow edge\");\n        const auto &a = arcs_[2\
    \ * i], &b = arcs_[2 * i + 1];\n        return {b.to, a.to, a.cap + b.cap, b.cap};\n\
    \    }\n\n    // Returns the additional flow, up to limit, in the current residual\
    \ network.\n    long long flow(int s, int t, long long limit = std::numeric_limits<long\
    \ long>::max()) {\n        check(s); check(t);\n        if (s == t || limit <\
    \ 0) throw std::invalid_argument(\"invalid max-flow terminals or limit\");\n \
    \       std::vector<int> level(adj_.size());\n        std::vector<std::size_t>\
    \ next(adj_.size()), path;\n        std::vector<long long> cap;\n        long\
    \ long sent = 0;\n        while (sent < limit) {\n            std::fill(level.begin(),\
    \ level.end(), -1);\n            std::queue<int> q;\n            q.push(s); level[s]\
    \ = 0;\n            while (!q.empty()) {\n                const int u = q.front();\
    \ q.pop();\n                for (auto i : adj_[u]) {\n                    auto\
    \ [v, c] = arcs_[i];\n                    if (c > 0 && level[v] == -1) {\n   \
    \                     level[v] = level[u] + 1;\n                        q.push(v);\n\
    \                    }\n                }\n            }\n            if (level[t]\
    \ == -1) break;\n            std::fill(next.begin(), next.end(), 0);\n       \
    \     while (sent < limit) {\n                path.clear(); cap.clear(); cap.push_back(limit\
    \ - sent);\n                int u = s;\n                while (u != t) {\n   \
    \                 auto& p = next[u];\n                    while (p < adj_[u].size())\
    \ {\n                        auto [v, c] = arcs_[adj_[u][p]];\n              \
    \          if (c > 0 && level[v] == level[u] + 1) break;\n                   \
    \     ++p;\n                    }\n                    if (p == adj_[u].size())\
    \ {\n                        if (path.empty()) break;\n                      \
    \  u = arcs_[path.back() ^ 1].to;\n                        path.pop_back(); cap.pop_back();\n\
    \                        ++next[u];\n                    } else {\n          \
    \              auto i = adj_[u][p];\n                        path.push_back(i);\n\
    \                        cap.push_back(std::min(cap.back(), arcs_[i].cap));\n\
    \                        u = arcs_[i].to;\n                    }\n           \
    \     }\n                if (u != t) break;\n                const auto f = cap.back();\n\
    \                for (auto i : path) {\n                    arcs_[i].cap -= f;\n\
    \                    arcs_[i ^ 1].cap += f;\n                }\n             \
    \   sent += f;\n            }\n        }\n        return sent;\n    }\n\n    //\
    \ Source-side reachability in the current residual graph.\n    std::vector<bool>\
    \ min_cut(int s) const {\n        check(s);\n        std::vector<bool> reachable(adj_.size());\n\
    \        std::queue<int> q;\n        q.push(s); reachable[s] = true;\n       \
    \ while (!q.empty()) {\n            int u = q.front(); q.pop();\n            for\
    \ (auto i : adj_[u]) {\n                auto [v, c] = arcs_[i];\n            \
    \    if (c > 0 && !reachable[v]) {\n                    reachable[v] = true;\n\
    \                    q.push(v);\n                }\n            }\n        }\n\
    \        return reachable;\n    }\n};\n\n} // namespace eez::daily\n#line 2 \"\
    daily/graph/TopologicalSort.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/TopologicalSort.hpp.html\n\
    #line 5 \"daily/graph/TopologicalSort.hpp\"\n#include <functional>\n#line 8 \"\
    daily/graph/TopologicalSort.hpp\"\n\nnamespace eez::daily {\nstruct TopologicalOrder\
    \ {\n    std::vector<int> order, cycle; // cycle omits the repeated closing vertex\n\
    \    bool unique; // false if the graph is cyclic\n    bool acyclic() const {\
    \ return cycle.empty(); }\n};\n\ninline TopologicalOrder topological_sort(const\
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
    }\n} // namespace eez::daily\n#line 6 \"daily/graph/DAGMaximumWeightAntichain.hpp\"\
    \n#include <cstdint>\n#line 8 \"daily/graph/DAGMaximumWeightAntichain.hpp\"\n\
    #include <span>\n#line 10 \"daily/graph/DAGMaximumWeightAntichain.hpp\"\n#include\
    \ <utility>\n#line 12 \"daily/graph/DAGMaximumWeightAntichain.hpp\"\n\nnamespace\
    \ eez::daily {\nstruct DAGMaximumWeightAntichain { std::int64_t weight; std::vector<int>\
    \ vertices; };\n\n// Comparability is strict reachability in the input DAG, not\
    \ just adjacency.\ninline DAGMaximumWeightAntichain maximum_weight_dag_antichain(\n\
    \    std::span<const std::int64_t> weight,std::span<const std::pair<int,int>>\
    \ edges) {\n    using I=std::int64_t;\n    if(weight.size()>static_cast<std::size_t>((std::numeric_limits<int>::max()-2)/2))\n\
    \        throw std::length_error(\"weighted antichain graph size\");\n    const\
    \ int n=static_cast<int>(weight.size()),s=2*n,t=s+1;\n    I total=0;\n    for(I\
    \ w:weight) if(w>0) {\n        if(w>std::numeric_limits<I>::max()-total) throw\
    \ std::overflow_error(\"positive antichain weight sum\");\n        total+=w;\n\
    \    }\n    std::vector<std::vector<int>> g(n);\n    for(auto [u,v]:edges) {\n\
    \        if(u<0 || u>=n || v<0 || v>=n) throw std::out_of_range(\"weighted antichain\
    \ edge endpoint\");\n        g[u].push_back(v);\n    }\n    if(!topological_sort(g).acyclic())\
    \ throw std::invalid_argument(\"weighted antichain requires a DAG\");\n    if(!total)\
    \ return {0,{}};\n    MaxFlow flow(t+1);\n    for(int v=0;v<n;++v) if(weight[v]>0)\
    \ {\n        flow.add_edge(s,v,weight[v]);flow.add_edge(n+v,t,weight[v]);\n  \
    \  }\n    // R vertices also act as transit states, so L(u)->R(v) paths represent\n\
    \    // transitive comparability without explicitly storing the closure.\n   \
    \ for(auto [u,v]:edges) {\n        flow.add_edge(u,n+v,total);\n        flow.add_edge(n+u,n+v,total);\n\
    \    }\n    const auto cut=flow.flow(s,t,total);\n    const auto from_source=flow.min_cut(s);\n\
    \    DAGMaximumWeightAntichain result{0,{}};\n    for(int v=0;v<n;++v) if(weight[v]>0\
    \ && from_source[v] && !from_source[n+v]) {\n        result.vertices.push_back(v);result.weight+=weight[v];\n\
    \    }\n    if(result.weight!=total-cut) throw std::logic_error(\"weighted antichain\
    \ cut invariant\");\n    return result;\n}\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/DAGMaximumWeightAntichain.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/graph/DAGMaximumWeightAntichain.hpp.html\n\
    #include \"MaxFlow.hpp\"\n#include \"TopologicalSort.hpp\"\n#include <cstddef>\n\
    #include <cstdint>\n#include <limits>\n#include <span>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\nstruct DAGMaximumWeightAntichain\
    \ { std::int64_t weight; std::vector<int> vertices; };\n\n// Comparability is\
    \ strict reachability in the input DAG, not just adjacency.\ninline DAGMaximumWeightAntichain\
    \ maximum_weight_dag_antichain(\n    std::span<const std::int64_t> weight,std::span<const\
    \ std::pair<int,int>> edges) {\n    using I=std::int64_t;\n    if(weight.size()>static_cast<std::size_t>((std::numeric_limits<int>::max()-2)/2))\n\
    \        throw std::length_error(\"weighted antichain graph size\");\n    const\
    \ int n=static_cast<int>(weight.size()),s=2*n,t=s+1;\n    I total=0;\n    for(I\
    \ w:weight) if(w>0) {\n        if(w>std::numeric_limits<I>::max()-total) throw\
    \ std::overflow_error(\"positive antichain weight sum\");\n        total+=w;\n\
    \    }\n    std::vector<std::vector<int>> g(n);\n    for(auto [u,v]:edges) {\n\
    \        if(u<0 || u>=n || v<0 || v>=n) throw std::out_of_range(\"weighted antichain\
    \ edge endpoint\");\n        g[u].push_back(v);\n    }\n    if(!topological_sort(g).acyclic())\
    \ throw std::invalid_argument(\"weighted antichain requires a DAG\");\n    if(!total)\
    \ return {0,{}};\n    MaxFlow flow(t+1);\n    for(int v=0;v<n;++v) if(weight[v]>0)\
    \ {\n        flow.add_edge(s,v,weight[v]);flow.add_edge(n+v,t,weight[v]);\n  \
    \  }\n    // R vertices also act as transit states, so L(u)->R(v) paths represent\n\
    \    // transitive comparability without explicitly storing the closure.\n   \
    \ for(auto [u,v]:edges) {\n        flow.add_edge(u,n+v,total);\n        flow.add_edge(n+u,n+v,total);\n\
    \    }\n    const auto cut=flow.flow(s,t,total);\n    const auto from_source=flow.min_cut(s);\n\
    \    DAGMaximumWeightAntichain result{0,{}};\n    for(int v=0;v<n;++v) if(weight[v]>0\
    \ && from_source[v] && !from_source[n+v]) {\n        result.vertices.push_back(v);result.weight+=weight[v];\n\
    \    }\n    if(result.weight!=total-cut) throw std::logic_error(\"weighted antichain\
    \ cut invariant\");\n    return result;\n}\n}  // namespace eez::daily\n"
  dependsOn:
  - daily/graph/MaxFlow.hpp
  - daily/graph/TopologicalSort.hpp
  isVerificationFile: false
  path: daily/graph/DAGMaximumWeightAntichain.hpp
  requiredBy:
  - tests/sequence_text2_12_samples.cpp
  - tests/daily_dag_maximum_weight_antichain.cpp
  - tests/sequence_text2_12.cpp
  - daily/string/WordCatalogAndIntervals.hpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/graph/DAGMaximumWeightAntichain.hpp
layout: document
title: "DAG \u5230\u9054\u9806\u5E8F\u306E\u6700\u5927\u91CD\u307F\u53CD\u9396 (DAGMaximumWeightAntichain)"
---

各頂点に重みを持つ DAG が与えられる。選んだ異なる二頂点の間ではいずれの向きにも到達できないようにし、選んだ頂点の重みの和を最大にする。

## 問題例

先行関係を含む候補から、互いに依存経路のない案だけを選んで、価値の合計を最大にする。

## API

- `maximum_weight_dag_antichain(weights,edges)`: 頂点重み列と有向辺の端点列を渡す。閉路は不可。
- `DAGMaximumWeightAntichain{weight,vertices}`: 最大重みと、選んだ入力頂点 ID の昇順列。空集合を選んでもよい。
- 直接辺だけでなく、途中に別の頂点を通る到達関係も考える。平行辺を許す。
- 非正重みの頂点は選ばないが、他の頂点間を結ぶ経路には含める。正の重みの総和が `int64_t` に収まらなければ `std::overflow_error`。閉路を含む場合は、正の重みがない場合も `std::invalid_argument`。

切断の始点側に左コピーがあり、右コピーがない頂点を選びます。比較できる二頂点では、左コピーから対応する右コピーへ経路があるため、同時には選べません。反鎖からは、反鎖の左コピーとその厳密な後続頂点の左右両コピーを始点側に置くことで、全正重みから反鎖の重みを引いた容量の切断を構成できます。

## 計算量

時間 $O(N^2(N+M))$、領域 $O(N+M)$（$N\geq 1$）。空グラフは定数時間・領域で重み $0$ と空集合を返す。
$N,M$ は頂点数・辺数。最大流のグラフは $2N+2$ 頂点で、到達可能な頂点対をすべて列挙する必要はありません。 C++20、AVX2 不要です。

各頂点を左右に複製し、右側の頂点を経由して到達順序を表す。推移閉包を列挙せず、重み付きの最小カットから反鎖を復元する。

```cpp
#include "daily/graph/DAGMaximumWeightAntichain.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
    const std::vector<std::int64_t> weights{8, -2, 6, 5};
    const std::vector<std::pair<int,int>> edges{ {0, 1}, {1, 2}, {0, 3} };
    const auto answer = maximum_weight_dag_antichain(weights, edges);
    assert((answer.weight == 11 && answer.vertices == std::vector<int>{2, 3}));
}
```
