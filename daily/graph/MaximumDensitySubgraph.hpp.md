---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/graph/MaxFlow.hpp
    title: "\u6700\u5927\u6D41\u30FB\u6700\u5C0F\u30AB\u30C3\u30C8"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_graph_pareto_and_moments.cpp
    title: tests/daily_graph_pareto_and_moments.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/graph/MaximumDensitySubgraph.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/graph/MaximumDensitySubgraph.hpp
  bundledCode: "#line 2 \"daily/graph/MaximumDensitySubgraph.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/MaximumDensitySubgraph.hpp.html\n\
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
    \        return reachable;\n    }\n};\n\n} // namespace eez::daily\n#line 6 \"\
    daily/graph/MaximumDensitySubgraph.hpp\"\n#include <numeric>\n#include <span>\n\
    #line 10 \"daily/graph/MaximumDensitySubgraph.hpp\"\n\nnamespace eez::daily {\n\
    struct DensityEdge { int a,b; long long weight; };\nstruct DensitySubgraph { long\
    \ long numerator,denominator; std::vector<int> vertices; };\n\ninline DensitySubgraph\
    \ maximum_density_subgraph(int n,std::span<const DensityEdge> edges) {\n    using\
    \ W=long long;\n    if (n<0) throw std::invalid_argument(\"negative density graph\
    \ size\");\n    constexpr W max=std::numeric_limits<W>::max();\n    if (n>std::numeric_limits<int>::max()-2)\
    \ throw std::length_error(\"density network size\");\n    std::vector<W> origin_weight(n);\n\
    \    W total=0;\n    for (auto [a,b,w]:edges) {\n        if (a<0 || a>=n || b<0\
    \ || b>=n) throw std::out_of_range(\"density edge endpoint\");\n        if (w<0)\
    \ throw std::invalid_argument(\"negative density edge weight\");\n        if (w>max-total)\
    \ throw std::overflow_error(\"density edge sum\");\n        total+=w; origin_weight[a]+=w;\n\
    \    }\n    if (!n) return {0,1,{}};\n    DensitySubgraph best{0,1,{0}};\n   \
    \ const int source=n,sink=n+1;\n    while (total) {\n        if (best.denominator>max/total)\
    \ throw std::overflow_error(\"density scaled edge sum\");\n        const W bound=best.denominator*total;\n\
    \        MaxFlow network(sink+1);\n        // Orient each undirected edge once,\
    \ arbitrarily. Its source charge\n        // is erased exactly when both endpoints\
    \ lie on the selected side:\n        // selecting only the tail incurs an equally\
    \ large crossing arc.\n        for (int v=0;v<n;++v) {\n            if (origin_weight[v])\
    \ network.add_edge(source,v,best.denominator*origin_weight[v]);\n            if\
    \ (best.numerator) network.add_edge(v,sink,best.numerator);\n        }\n     \
    \   for (auto [a,b,w]:edges) if (a!=b && w) network.add_edge(a,b,best.denominator*w);\n\
    \        if (network.flow(source,sink,bound)==bound) break;\n        const auto\
    \ side=network.min_cut(source);\n        W internal=0;\n        for (auto [a,b,w]:edges)\
    \ if (side[a] && side[b]) internal+=w;\n        best.vertices.clear();\n     \
    \   for (int v=0;v<n;++v) if (side[v]) best.vertices.push_back(v);\n        const\
    \ W count=static_cast<W>(best.vertices.size());\n        const W gcd=std::gcd(internal,count);\n\
    \        best.numerator=internal/gcd; best.denominator=count/gcd;\n    }\n   \
    \ return best;\n}\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/MaximumDensitySubgraph.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/graph/MaximumDensitySubgraph.hpp.html\n\
    #include \"MaxFlow.hpp\"\n#include <cstddef>\n#include <limits>\n#include <numeric>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nstruct DensityEdge { int a,b; long long weight; };\nstruct DensitySubgraph\
    \ { long long numerator,denominator; std::vector<int> vertices; };\n\ninline DensitySubgraph\
    \ maximum_density_subgraph(int n,std::span<const DensityEdge> edges) {\n    using\
    \ W=long long;\n    if (n<0) throw std::invalid_argument(\"negative density graph\
    \ size\");\n    constexpr W max=std::numeric_limits<W>::max();\n    if (n>std::numeric_limits<int>::max()-2)\
    \ throw std::length_error(\"density network size\");\n    std::vector<W> origin_weight(n);\n\
    \    W total=0;\n    for (auto [a,b,w]:edges) {\n        if (a<0 || a>=n || b<0\
    \ || b>=n) throw std::out_of_range(\"density edge endpoint\");\n        if (w<0)\
    \ throw std::invalid_argument(\"negative density edge weight\");\n        if (w>max-total)\
    \ throw std::overflow_error(\"density edge sum\");\n        total+=w; origin_weight[a]+=w;\n\
    \    }\n    if (!n) return {0,1,{}};\n    DensitySubgraph best{0,1,{0}};\n   \
    \ const int source=n,sink=n+1;\n    while (total) {\n        if (best.denominator>max/total)\
    \ throw std::overflow_error(\"density scaled edge sum\");\n        const W bound=best.denominator*total;\n\
    \        MaxFlow network(sink+1);\n        // Orient each undirected edge once,\
    \ arbitrarily. Its source charge\n        // is erased exactly when both endpoints\
    \ lie on the selected side:\n        // selecting only the tail incurs an equally\
    \ large crossing arc.\n        for (int v=0;v<n;++v) {\n            if (origin_weight[v])\
    \ network.add_edge(source,v,best.denominator*origin_weight[v]);\n            if\
    \ (best.numerator) network.add_edge(v,sink,best.numerator);\n        }\n     \
    \   for (auto [a,b,w]:edges) if (a!=b && w) network.add_edge(a,b,best.denominator*w);\n\
    \        if (network.flow(source,sink,bound)==bound) break;\n        const auto\
    \ side=network.min_cut(source);\n        W internal=0;\n        for (auto [a,b,w]:edges)\
    \ if (side[a] && side[b]) internal+=w;\n        best.vertices.clear();\n     \
    \   for (int v=0;v<n;++v) if (side[v]) best.vertices.push_back(v);\n        const\
    \ W count=static_cast<W>(best.vertices.size());\n        const W gcd=std::gcd(internal,count);\n\
    \        best.numerator=internal/gcd; best.denominator=count/gcd;\n    }\n   \
    \ return best;\n}\n}  // namespace eez::daily\n"
  dependsOn:
  - daily/graph/MaxFlow.hpp
  isVerificationFile: false
  path: daily/graph/MaximumDensitySubgraph.hpp
  requiredBy:
  - tests/daily_graph_pareto_and_moments.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/graph/MaximumDensitySubgraph.hpp
layout: document
title: "\u6700\u5BC6\u306A\u8A98\u5C0E\u90E8\u5206\u30B0\u30E9\u30D5"
---

非負重み付き無向多重グラフに対し、含まれる辺の重みの和を頂点数で割った値が最大の誘導部分グラフを求める。

辺は両端を選んだ時に一度だけ数える。平行辺を個別に足し、自己ループは頂点を選んだ時に一度だけ足す。
$N>0$ なら非空集合から選ぶ。0 頂点だけは空集合と比 $0/1$ を返す。

## 問題例

交流の強さが付いたネットワークで、人数あたりの内部の交流量を最大にするグループとその値を求める。

## API

`maximum_density_subgraph(n, edges)` に `DensityEdge{a,b,weight}` の列を渡す。結果の `numerator,denominator` は既約比、`vertices` は頂点番号の昇順の最適集合。最適密度が同じとき、最大の頂点数を選ぶ保証はない。全辺の重みが 0 で $N>0$ なら頂点 0 だけを返す。
全入力辺の重みの総和と、途中で用いる各既約分母を掛けた総和は `long long` に収まること。超過は `std::overflow_error`。これは入力総和と各試行の条件であり、答えの既約比が表せるだけでは不十分。負の重み・頂点数は `std::invalid_argument`、範囲外の端点は `std::out_of_range`。

## 計算量

最大流を高々 $N+1$ 回解く。非空グラフでは Dinic の一般上界で時間 $O(N^3(N+M))$、領域 $O(N+M)$。現在の比を $p/q$ として $q$ 倍の辺重みから選択頂点ごとに $p$ を引く最適集合を最小カットで得る。最初の最小カットで得た集合を基準にすると、以降の厳密な改善では選択頂点数が減る。初期の仮解（密度 $0$・頂点 $0$ のみ）から最初の集合へは、頂点数が増えることがある。全辺の重みが $0$ の場合は最大流を構築せず時間・領域 $O(N+M)$ で返る。

```cpp
#include "daily/graph/MaximumDensitySubgraph.hpp"
int main() {
    std::vector<eez::daily::DensityEdge> e={ {0,1,5},{1,2,1} };
    auto x=eez::daily::maximum_density_subgraph(3,e);
    return !(x.numerator==5 && x.denominator==2);
}
```
