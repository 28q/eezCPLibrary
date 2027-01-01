---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: daily/algorithm/ScoredMarginCells.hpp
    title: "\u6307\u5B9A\u3057\u305F\u884C\u30FB\u5217\u306E\u500B\u6570\u3060\u3051\
      \u30BB\u30EB\u3092\u9078\u3073\u5F97\u70B9\u3092\u6700\u5927\u5316\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/StockedPricedIntervalSteps.hpp
    title: "\u4F7F\u7528\u56DE\u6570\u4E0A\u9650\u3068\u8CBB\u7528\u4ED8\u304D\u6307\
      \u5B9A\u533A\u9593 \xB11 \u306E\u6700\u5C0F\u5909\u63DB\u8CBB\u7528"
  - icon: ':warning:'
    path: daily/algorithm/UncoveredDominoObjectives.hpp
    title: "\u30C9\u30DF\u30CE\u304C\u8986\u308F\u306A\u3044\u30DE\u30B9\u306E\u7DCF\
      \u548C\u30FB\u6392\u4ED6\u7684\u8AD6\u7406\u548C\u3092\u6700\u5927\u5316\u3059\
      \u308B"
  - icon: ':warning:'
    path: daily/graph/BipartiteMinimumWeightEdgeCover.hpp
    title: "\u4E8C\u90E8\u30B0\u30E9\u30D5\u306E\u91CD\u307F\u4ED8\u304D\u6700\u5C0F\
      \u8FBA\u88AB\u8986 (BipartiteMinimumWeightEdgeCover)"
  - icon: ':warning:'
    path: daily/graph/GraphAdapters.hpp
    title: "\u5171\u901A\u30B0\u30E9\u30D5\u306E\u8CA0\u8FBA\u6700\u77ED\u8DEF\u30FB\
      \u5168\u70B9\u5BFE\u6700\u77ED\u8DEF\u30FB\u30D5\u30ED\u30FC\u7528\u30A2\u30C0\
      \u30D7\u30BF"
  - icon: ':warning:'
    path: daily/graph/MinimumCostDisjointPaths.hpp
    title: "\u6307\u5B9A\u672C\u6570\u306E\u8FBA\u7D20\u30FB\u5185\u90E8\u9802\u70B9\
      \u7D20\u30D1\u30B9\u306E\u6700\u5C0F\u8CBB\u7528 (MinimumCostDisjointPaths)"
  - icon: ':warning:'
    path: daily/graph/WeightedDAGPathCover.hpp
    title: "\u672C\u6570\u3092\u6307\u5B9A\u3067\u304D\u308B DAG \u306E\u6700\u5C0F\
      \u8CBB\u7528\u30D1\u30B9\u88AB\u8986 (WeightedDAGPathCover)"
  - icon: ':warning:'
    path: tests/daily_bipartite_minimum_weight_edge_cover.cpp
    title: tests/daily_bipartite_minimum_weight_edge_cover.cpp
  - icon: ':warning:'
    path: tests/daily_graph_toolbox.cpp
    title: tests/daily_graph_toolbox.cpp
  - icon: ':warning:'
    path: tests/daily_minimum_cost_disjoint_paths.cpp
    title: tests/daily_minimum_cost_disjoint_paths.cpp
  - icon: ':warning:'
    path: tests/daily_weighted_dag_path_cover.cpp
    title: tests/daily_weighted_dag_path_cover.cpp
  - icon: ':warning:'
    path: tests/graph_template.cpp
    title: tests/graph_template.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_07.cpp
    title: tests/sequence_grid2_07.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_20.cpp
    title: tests/sequence_grid2_20.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_20_samples.cpp
    title: tests/sequence_grid2_20_samples.cpp
  - icon: ':warning:'
    path: tests/sequence_transforms/range_05.cpp
    title: tests/sequence_transforms/range_05.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/graph/MinCostFlow.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/graph/MinCostFlow.hpp
  bundledCode: "#line 2 \"daily/graph/MinCostFlow.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/MinCostFlow.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <functional>\n#include <limits>\n\
    #include <optional>\n#include <queue>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\nclass MinCostFlow {\n    using\
    \ Int = long long;\n    using Id = std::size_t;\n    static constexpr Int lo=std::numeric_limits<Int>::min(),\
    \ hi=std::numeric_limits<Int>::max();\n    struct Arc { int to; Int cap,cost;\
    \ };\n    std::vector<std::vector<Id>> adj_;\n    std::vector<Arc> arc_;\n\n \
    \   void check(int v) const {\n        if (v<0 || Id(v)>=adj_.size()) throw std::out_of_range(\"\
    min-cost flow vertex\");\n    }\n    static Int add(Int a,Int b) {\n        if\
    \ ((b>0 && a>hi-b) || (b<0 && a<lo-b))\n            throw std::overflow_error(\"\
    min-cost flow addition overflow\");\n        return a+b;\n    }\n    static Int\
    \ subtract(Int a,Int b) {\n        if ((b>0 && a<lo+b) || (b<0 && a>hi+b))\n \
    \           throw std::overflow_error(\"min-cost flow difference overflow\");\n\
    \        return a-b;\n    }\n    // Evaluate a+b-c without rejecting cancellable\
    \ intermediate overflow.\n    static Int reweight(Int a,Int b,Int c) {\n     \
    \   if ((a<0)==(b<0) && (a<0)==(c<0))\n            return add(subtract(a,c),b);\n\
    \        return subtract(add(a,b),c);\n    }\n    static Int product(Int d,Int\
    \ n) {\n        if (d<lo/n || d>hi/n) throw std::overflow_error(\"min-cost flow\
    \ product overflow\");\n        return d*n;\n    }\n\npublic:\n    struct Edge\
    \ { int from,to; Int capacity,flow,cost; };\n    struct Point { Int flow,cost;\
    \ };\n\n    explicit MinCostFlow(int n) {\n        if (n<0) throw std::invalid_argument(\"\
    negative graph size\");\n        adj_.resize(n);\n    }\n\n    Id add_edge(int\
    \ u,int v,Int cap,Int cost) {\n        check(u); check(v);\n        if (cap<0\
    \ || cost==lo) throw std::invalid_argument(\"invalid capacity or cost\");\n  \
    \      Id i=arc_.size();\n        adj_[u].push_back(i); adj_[v].push_back(i+1);\n\
    \        arc_.push_back({v,cap,cost}); arc_.push_back({u,0,-cost});\n        return\
    \ i/2;\n    }\n\n    Id edge_count() const { return arc_.size()/2; }\n    Edge\
    \ edge(Id i) const {\n        if (i>=edge_count()) throw std::out_of_range(\"\
    min-cost flow edge\");\n        const auto& a=arc_[2*i]; const auto& b=arc_[2*i+1];\n\
    \        return {b.to,a.to,a.cap+b.cap,b.cap,a.cost};\n    }\n\n    // Additional\
    \ flow/cost from the current residual graph. Consecutive\n    // augmentations\
    \ of equal marginal cost are coalesced into one segment.\n    std::vector<Point>\
    \ slope(int s,int t,Int limit) {\n        check(s); check(t);\n        if (s==t\
    \ || limit<0) throw std::invalid_argument(\"invalid terminals or limit\");\n \
    \       std::vector<Point> curve{{0,0}};\n        if (limit==0) return curve;\n\
    \        const int n=int(adj_.size());\n        std::vector<Int> h(n);\n     \
    \   if (std::any_of(arc_.begin(),arc_.end(),[](Arc a) { return a.cap>0 && a.cost<0;\
    \ })) {\n            // Shortest distances from an implicit super-source to all\
    \ vertices.\n            for (int step=0;step<n;++step) {\n                bool\
    \ changed=false;\n                for (Id i=0;i<arc_.size();++i) {\n         \
    \           int u=arc_[i^1].to;\n                    auto [v,c,w]=arc_[i];\n \
    \                   if (c==0) continue;\n                    Int candidate=add(h[u],w);\n\
    \                    if (candidate<h[v]) {\n                        if (step==n-1)\
    \ throw std::invalid_argument(\"negative residual cycle\");\n                \
    \        h[v]=candidate; changed=true;\n                    }\n              \
    \  }\n                if (!changed) break;\n            }\n        }\n       \
    \ std::vector<std::optional<Int>> d(n);\n        std::vector<Id> prev(n);\n  \
    \      std::optional<Int> last;\n        Int f=0,cost=0;\n        while (f<limit)\
    \ {\n            std::fill(d.begin(),d.end(),std::nullopt);\n            using\
    \ Node=std::pair<Int,int>;\n            std::priority_queue<Node,std::vector<Node>,std::greater<Node>>\
    \ q;\n            d[s]=0; q.emplace(0,s);\n            while (!q.empty()) {\n\
    \                auto [du,u]=q.top(); q.pop();\n                if (du!=*d[u])\
    \ continue;\n                for (Id i:adj_[u]) {\n                    auto [v,c,w]=arc_[i];\n\
    \                    if (c==0) continue;\n                    Int nd=add(du,reweight(w,h[u],h[v]));\n\
    \                    if (!d[v] || nd<*d[v]) { d[v]=nd; prev[v]=i; q.emplace(nd,v);\
    \ }\n                }\n            }\n            if (!d[t]) break;\n       \
    \     for (int v=0;v<n;++v) if (d[v]) h[v]=add(h[v],*d[v]);\n            Int send=limit-f;\n\
    \            for (int v=t;v!=s;v=arc_[prev[v]^1].to) send=std::min(send,arc_[prev[v]].cap);\n\
    \            Int marginal=subtract(h[t],h[s]);\n            cost=add(cost,product(marginal,send));\n\
    \            for (int v=t;v!=s;v=arc_[prev[v]^1].to) {\n                arc_[prev[v]].cap-=send;\
    \ arc_[prev[v]^1].cap+=send;\n            }\n            f+=send;\n          \
    \  if (last && *last==marginal) curve.pop_back();\n            curve.push_back({f,cost});\n\
    \            last=marginal;\n        }\n        return curve;\n    }\n\n    Point\
    \ flow(int s,int t,Int limit) { return slope(s,t,limit).back(); }\n};\n\n} //\
    \ namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/MinCostFlow.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/graph/MinCostFlow.hpp.html\n#include\
    \ <algorithm>\n#include <cstddef>\n#include <functional>\n#include <limits>\n\
    #include <optional>\n#include <queue>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\nclass MinCostFlow {\n    using\
    \ Int = long long;\n    using Id = std::size_t;\n    static constexpr Int lo=std::numeric_limits<Int>::min(),\
    \ hi=std::numeric_limits<Int>::max();\n    struct Arc { int to; Int cap,cost;\
    \ };\n    std::vector<std::vector<Id>> adj_;\n    std::vector<Arc> arc_;\n\n \
    \   void check(int v) const {\n        if (v<0 || Id(v)>=adj_.size()) throw std::out_of_range(\"\
    min-cost flow vertex\");\n    }\n    static Int add(Int a,Int b) {\n        if\
    \ ((b>0 && a>hi-b) || (b<0 && a<lo-b))\n            throw std::overflow_error(\"\
    min-cost flow addition overflow\");\n        return a+b;\n    }\n    static Int\
    \ subtract(Int a,Int b) {\n        if ((b>0 && a<lo+b) || (b<0 && a>hi+b))\n \
    \           throw std::overflow_error(\"min-cost flow difference overflow\");\n\
    \        return a-b;\n    }\n    // Evaluate a+b-c without rejecting cancellable\
    \ intermediate overflow.\n    static Int reweight(Int a,Int b,Int c) {\n     \
    \   if ((a<0)==(b<0) && (a<0)==(c<0))\n            return add(subtract(a,c),b);\n\
    \        return subtract(add(a,b),c);\n    }\n    static Int product(Int d,Int\
    \ n) {\n        if (d<lo/n || d>hi/n) throw std::overflow_error(\"min-cost flow\
    \ product overflow\");\n        return d*n;\n    }\n\npublic:\n    struct Edge\
    \ { int from,to; Int capacity,flow,cost; };\n    struct Point { Int flow,cost;\
    \ };\n\n    explicit MinCostFlow(int n) {\n        if (n<0) throw std::invalid_argument(\"\
    negative graph size\");\n        adj_.resize(n);\n    }\n\n    Id add_edge(int\
    \ u,int v,Int cap,Int cost) {\n        check(u); check(v);\n        if (cap<0\
    \ || cost==lo) throw std::invalid_argument(\"invalid capacity or cost\");\n  \
    \      Id i=arc_.size();\n        adj_[u].push_back(i); adj_[v].push_back(i+1);\n\
    \        arc_.push_back({v,cap,cost}); arc_.push_back({u,0,-cost});\n        return\
    \ i/2;\n    }\n\n    Id edge_count() const { return arc_.size()/2; }\n    Edge\
    \ edge(Id i) const {\n        if (i>=edge_count()) throw std::out_of_range(\"\
    min-cost flow edge\");\n        const auto& a=arc_[2*i]; const auto& b=arc_[2*i+1];\n\
    \        return {b.to,a.to,a.cap+b.cap,b.cap,a.cost};\n    }\n\n    // Additional\
    \ flow/cost from the current residual graph. Consecutive\n    // augmentations\
    \ of equal marginal cost are coalesced into one segment.\n    std::vector<Point>\
    \ slope(int s,int t,Int limit) {\n        check(s); check(t);\n        if (s==t\
    \ || limit<0) throw std::invalid_argument(\"invalid terminals or limit\");\n \
    \       std::vector<Point> curve{{0,0}};\n        if (limit==0) return curve;\n\
    \        const int n=int(adj_.size());\n        std::vector<Int> h(n);\n     \
    \   if (std::any_of(arc_.begin(),arc_.end(),[](Arc a) { return a.cap>0 && a.cost<0;\
    \ })) {\n            // Shortest distances from an implicit super-source to all\
    \ vertices.\n            for (int step=0;step<n;++step) {\n                bool\
    \ changed=false;\n                for (Id i=0;i<arc_.size();++i) {\n         \
    \           int u=arc_[i^1].to;\n                    auto [v,c,w]=arc_[i];\n \
    \                   if (c==0) continue;\n                    Int candidate=add(h[u],w);\n\
    \                    if (candidate<h[v]) {\n                        if (step==n-1)\
    \ throw std::invalid_argument(\"negative residual cycle\");\n                \
    \        h[v]=candidate; changed=true;\n                    }\n              \
    \  }\n                if (!changed) break;\n            }\n        }\n       \
    \ std::vector<std::optional<Int>> d(n);\n        std::vector<Id> prev(n);\n  \
    \      std::optional<Int> last;\n        Int f=0,cost=0;\n        while (f<limit)\
    \ {\n            std::fill(d.begin(),d.end(),std::nullopt);\n            using\
    \ Node=std::pair<Int,int>;\n            std::priority_queue<Node,std::vector<Node>,std::greater<Node>>\
    \ q;\n            d[s]=0; q.emplace(0,s);\n            while (!q.empty()) {\n\
    \                auto [du,u]=q.top(); q.pop();\n                if (du!=*d[u])\
    \ continue;\n                for (Id i:adj_[u]) {\n                    auto [v,c,w]=arc_[i];\n\
    \                    if (c==0) continue;\n                    Int nd=add(du,reweight(w,h[u],h[v]));\n\
    \                    if (!d[v] || nd<*d[v]) { d[v]=nd; prev[v]=i; q.emplace(nd,v);\
    \ }\n                }\n            }\n            if (!d[t]) break;\n       \
    \     for (int v=0;v<n;++v) if (d[v]) h[v]=add(h[v],*d[v]);\n            Int send=limit-f;\n\
    \            for (int v=t;v!=s;v=arc_[prev[v]^1].to) send=std::min(send,arc_[prev[v]].cap);\n\
    \            Int marginal=subtract(h[t],h[s]);\n            cost=add(cost,product(marginal,send));\n\
    \            for (int v=t;v!=s;v=arc_[prev[v]^1].to) {\n                arc_[prev[v]].cap-=send;\
    \ arc_[prev[v]^1].cap+=send;\n            }\n            f+=send;\n          \
    \  if (last && *last==marginal) curve.pop_back();\n            curve.push_back({f,cost});\n\
    \            last=marginal;\n        }\n        return curve;\n    }\n\n    Point\
    \ flow(int s,int t,Int limit) { return slope(s,t,limit).back(); }\n};\n\n} //\
    \ namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/graph/MinCostFlow.hpp
  requiredBy:
  - tests/sequence_grid2_20.cpp
  - tests/daily_minimum_cost_disjoint_paths.cpp
  - tests/sequence_grid2_20_samples.cpp
  - tests/daily_weighted_dag_path_cover.cpp
  - tests/daily_bipartite_minimum_weight_edge_cover.cpp
  - tests/sequence_transforms/range_05.cpp
  - tests/graph_template.cpp
  - tests/daily_graph_toolbox.cpp
  - tests/sequence_grid2_07.cpp
  - daily/algorithm/UncoveredDominoObjectives.hpp
  - daily/algorithm/StockedPricedIntervalSteps.hpp
  - daily/algorithm/ScoredMarginCells.hpp
  - daily/graph/BipartiteMinimumWeightEdgeCover.hpp
  - daily/graph/GraphAdapters.hpp
  - daily/graph/WeightedDAGPathCover.hpp
  - daily/graph/MinimumCostDisjointPaths.hpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/graph/MinCostFlow.hpp
layout: document
title: "\u6700\u5C0F\u8CBB\u7528\u6D41\u30FB\u8CBB\u7528\u306E\u6298\u308C\u7DDA"
---

各辺に容量と単位費用をもつ有向グラフに対し、始点から終点へ指定量まで流し、達成できる最大流量と、その流量での最小費用を求める。

頂点は 0 始まり。容量は非負、単位費用は負でもよいが `LLONG_MIN` は不可。
正の残余容量を持つ辺のグラフでは、始点から到達できない成分も含めて負閉路を許しません。
一般の負閉路を含む最小費用循環とは異なります。

## API

- `MinCostFlow(n)`、`add_edge(u,v,cap,cost)`: 有向辺を追加し、入力辺番号を返す。
- `flow(s,t,limit)`: 現在の残余グラフで上限まで追加し、増分の `flow,cost` を返す。ちょうど `limit` 流したい場合は、返った流量が `limit` か確認する。
- `slope(s,t,limit)`：この呼び出しでの流量・費用の増分を、$(0,0)$ から始まる折れ線で返します。
  限界費用が同じ連続区間は一つにまとめます。`flow` は同じ処理を行い、その末尾の点だけを返します。
- `edge(i)`: 辺の `from,to,capacity,flow,cost`。 `edge_count()` は入力辺数。

始点・終点は異なり、`limit` は非負でなければなりません。`limit=0` なら始点・終点を検査したうえで、流量・費用ともに $0$ を返します。負閉路の検査や流量の変更は行いません。
`flow` と `slope` はどちらも残余グラフを更新し、同じ始点・終点で続けて追加できます。負閉路を検出すると `std::invalid_argument`、中間演算が符号付き 64 ビットに収まらなければ `std::overflow_error`。例外が発生する前に完了した増分は残る。

## 計算量

頂点数 $N$、辺数 $M$、増加パスの回数 $A$、折れ線の点数 $K$ とする。負費用の残余辺がある場合、初期ポテンシャルの最悪計算量は $O(NM+N)$。以降は Dijkstra 法で $O((A+1)(N+M)\log(2+M))$、領域は $O(N+M+K)$。`flow` も内部で折れ線を構築するため、同じ領域上界です。

```cpp
#include "daily/graph/MinCostFlow.hpp"
int main() {
    eez::daily::MinCostFlow g(3);
    g.add_edge(0,1,2,-1);
    g.add_edge(1,2,2,3);
    g.add_edge(0,2,1,6);
    auto r=g.flow(0,2,3);
    return !(r.flow==3 && r.cost==10);
}
```
