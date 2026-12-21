---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/graph/MinCostFlow.hpp
    title: "\u6700\u5C0F\u8CBB\u7528\u6D41\u30FB\u8CBB\u7528\u306E\u6298\u308C\u7DDA"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_bipartite_minimum_weight_edge_cover.cpp
    title: tests/daily_bipartite_minimum_weight_edge_cover.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/graph/BipartiteMinimumWeightEdgeCover.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/graph/BipartiteMinimumWeightEdgeCover.hpp
  bundledCode: "#line 2 \"daily/graph/BipartiteMinimumWeightEdgeCover.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/BipartiteMinimumWeightEdgeCover.hpp.html\n\
    #line 2 \"daily/graph/MinCostFlow.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/MinCostFlow.hpp.html\n\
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
    \ namespace eez::daily\n#line 6 \"daily/graph/BipartiteMinimumWeightEdgeCover.hpp\"\
    \n#include <cstdint>\n#line 9 \"daily/graph/BipartiteMinimumWeightEdgeCover.hpp\"\
    \n#include <span>\n#line 12 \"daily/graph/BipartiteMinimumWeightEdgeCover.hpp\"\
    \n\nnamespace eez::daily {\nstruct WeightedEdgeCoverEdge { int left,right; std::int64_t\
    \ weight; };\nstruct BipartiteMinimumWeightEdgeCover { std::int64_t weight; std::vector<std::size_t>\
    \ edges; };\n\ninline std::optional<BipartiteMinimumWeightEdgeCover> minimum_weight_bipartite_edge_cover(\n\
    \    int nl,int nr,std::span<const WeightedEdgeCoverEdge> edges) {\n    using\
    \ Id=std::size_t;\n    using I=std::int64_t;\n    if(nl<0 || nr<0) throw std::invalid_argument(\"\
    negative edge cover size\");\n    if(nl>std::numeric_limits<int>::max()-nr-4)\
    \ throw std::length_error(\"edge cover vertex count\");\n    constexpr I budget=std::numeric_limits<I>::max()/8;\n\
    \    const int n=nl+nr,s=n,t=n+1,x=n+2,y=n+3;\n    I magnitude=0,negative_cost=0;\n\
    \    std::vector<bool> incident(n),covered(n);\n    for(auto [l,r,w]:edges) {\n\
    \        if(l<0 || l>=nl || r<0 || r>=nr) throw std::out_of_range(\"edge cover\
    \ endpoint\");\n        if(w< -budget || w>budget) throw std::overflow_error(\"\
    edge cover weight magnitude\");\n        const I a=w<0?-w:w;\n        if(a>budget-magnitude)\
    \ throw std::overflow_error(\"edge cover absolute weight sum\");\n        magnitude+=a;\n\
    \        incident[l]=incident[nl+r]=true;\n        if(w<0) {covered[l]=covered[nl+r]=true;negative_cost+=w;}\n\
    \    }\n    if(std::find(incident.begin(),incident.end(),false)!=incident.end())\
    \ return std::nullopt;\n\n    // Model lower bounds on s->L and R->t as balances\
    \ at x,y. Vertices\n    // already covered by a negative edge have no lower bound.\n\
    \    MinCostFlow flow(n+4);\n    int need_left=0,need_right=0;\n    for(int l=0;l<nl;++l)\
    \ {\n        const int need=!covered[l];\n        flow.add_edge(s,l,n-need,0);\n\
    \        if(need) {flow.add_edge(x,l,1,0);++need_left;}\n    }\n    for(int r=0;r<nr;++r)\
    \ {\n        const int v=nl+r,need=!covered[v];\n        flow.add_edge(v,t,n-need,0);\n\
    \        if(need) {flow.add_edge(v,y,1,0);++need_right;}\n    }\n    flow.add_edge(t,s,n,0);\n\
    \    flow.add_edge(s,y,need_left,0);\n    flow.add_edge(x,t,need_right,0);\n \
    \   std::vector<Id> ids(edges.size());\n    for(Id i=0;i<edges.size();++i) {\n\
    \        const auto [l,r,w]=edges[i];\n        if(w>=0) ids[i]=flow.add_edge(l,nl+r,1,w);\n\
    \    }\n    const auto opt=flow.flow(x,y,need_left+need_right);\n    if(opt.flow!=need_left+need_right)\
    \ return std::nullopt;\n    BipartiteMinimumWeightEdgeCover result{negative_cost+opt.cost,{}};\n\
    \    for(Id i=0;i<edges.size();++i)\n        if(edges[i].weight<0 || flow.edge(ids[i]).flow)\
    \ result.edges.push_back(i);\n    return result;\n}\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/BipartiteMinimumWeightEdgeCover.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/graph/BipartiteMinimumWeightEdgeCover.hpp.html\n\
    #include \"MinCostFlow.hpp\"\n#include <algorithm>\n#include <cstddef>\n#include\
    \ <cstdint>\n#include <limits>\n#include <optional>\n#include <span>\n#include\
    \ <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\nstruct WeightedEdgeCoverEdge\
    \ { int left,right; std::int64_t weight; };\nstruct BipartiteMinimumWeightEdgeCover\
    \ { std::int64_t weight; std::vector<std::size_t> edges; };\n\ninline std::optional<BipartiteMinimumWeightEdgeCover>\
    \ minimum_weight_bipartite_edge_cover(\n    int nl,int nr,std::span<const WeightedEdgeCoverEdge>\
    \ edges) {\n    using Id=std::size_t;\n    using I=std::int64_t;\n    if(nl<0\
    \ || nr<0) throw std::invalid_argument(\"negative edge cover size\");\n    if(nl>std::numeric_limits<int>::max()-nr-4)\
    \ throw std::length_error(\"edge cover vertex count\");\n    constexpr I budget=std::numeric_limits<I>::max()/8;\n\
    \    const int n=nl+nr,s=n,t=n+1,x=n+2,y=n+3;\n    I magnitude=0,negative_cost=0;\n\
    \    std::vector<bool> incident(n),covered(n);\n    for(auto [l,r,w]:edges) {\n\
    \        if(l<0 || l>=nl || r<0 || r>=nr) throw std::out_of_range(\"edge cover\
    \ endpoint\");\n        if(w< -budget || w>budget) throw std::overflow_error(\"\
    edge cover weight magnitude\");\n        const I a=w<0?-w:w;\n        if(a>budget-magnitude)\
    \ throw std::overflow_error(\"edge cover absolute weight sum\");\n        magnitude+=a;\n\
    \        incident[l]=incident[nl+r]=true;\n        if(w<0) {covered[l]=covered[nl+r]=true;negative_cost+=w;}\n\
    \    }\n    if(std::find(incident.begin(),incident.end(),false)!=incident.end())\
    \ return std::nullopt;\n\n    // Model lower bounds on s->L and R->t as balances\
    \ at x,y. Vertices\n    // already covered by a negative edge have no lower bound.\n\
    \    MinCostFlow flow(n+4);\n    int need_left=0,need_right=0;\n    for(int l=0;l<nl;++l)\
    \ {\n        const int need=!covered[l];\n        flow.add_edge(s,l,n-need,0);\n\
    \        if(need) {flow.add_edge(x,l,1,0);++need_left;}\n    }\n    for(int r=0;r<nr;++r)\
    \ {\n        const int v=nl+r,need=!covered[v];\n        flow.add_edge(v,t,n-need,0);\n\
    \        if(need) {flow.add_edge(v,y,1,0);++need_right;}\n    }\n    flow.add_edge(t,s,n,0);\n\
    \    flow.add_edge(s,y,need_left,0);\n    flow.add_edge(x,t,need_right,0);\n \
    \   std::vector<Id> ids(edges.size());\n    for(Id i=0;i<edges.size();++i) {\n\
    \        const auto [l,r,w]=edges[i];\n        if(w>=0) ids[i]=flow.add_edge(l,nl+r,1,w);\n\
    \    }\n    const auto opt=flow.flow(x,y,need_left+need_right);\n    if(opt.flow!=need_left+need_right)\
    \ return std::nullopt;\n    BipartiteMinimumWeightEdgeCover result{negative_cost+opt.cost,{}};\n\
    \    for(Id i=0;i<edges.size();++i)\n        if(edges[i].weight<0 || flow.edge(ids[i]).flow)\
    \ result.edges.push_back(i);\n    return result;\n}\n}  // namespace eez::daily\n"
  dependsOn:
  - daily/graph/MinCostFlow.hpp
  isVerificationFile: false
  path: daily/graph/BipartiteMinimumWeightEdgeCover.hpp
  requiredBy:
  - tests/daily_bipartite_minimum_weight_edge_cover.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/graph/BipartiteMinimumWeightEdgeCover.hpp
layout: document
title: "\u4E8C\u90E8\u30B0\u30E9\u30D5\u306E\u91CD\u307F\u4ED8\u304D\u6700\u5C0F\u8FBA\
  \u88AB\u8986 (BipartiteMinimumWeightEdgeCover)"
---

重み付き二部多重グラフが与えられる。すべての頂点が少なくとも一つの選択辺に接するように辺を選び、総重みを最小にする。

## 問題例

左右の各拠点が少なくとも一本の回線を持つよう、設置費用付きの回線候補から最小費用の組合せを求める。

## API

- `minimum_weight_bipartite_edge_cover(nl,nr,edges)`: 左右の頂点数と `WeightedEdgeCoverEdge{left,right,weight}`。左右の頂点 ID はそれぞれ 0 始まり。
- `BipartiteMinimumWeightEdgeCover{weight,edges}`: 最小総重みと採用辺の入力 ID を昇順で返す。
- 孤立頂点が一つでもあれば `nullopt`。片側だけが空であれば非空側はすべて孤立する。両側とも空なら成功し、重み 0 の空集合。
- 負重み・重み $0$・平行辺を許す。負重みの入力辺はすべて最適解に含める。既に覆われた頂点に接する辺でも、省くと費用が高くなるため。
- 辺重みの絶対値の総和は `INT64_MAX / 8` 以下で、超過は std::overflow_error。範囲外端点は std::out_of_range。不正入力は孤立頂点による不可能判定とは区別する。
- 頂点を選んで全辺を覆う「頂点被覆」ではなく、辺を選んで全頂点を覆う。

## 計算量

未被覆頂点がある場合、時間 $O(U(N+M)\log(N+M+2))$、領域 $O(N+M)$。
$N$ は左右の頂点数の和、$M$ は辺数、$U$ は負重みの辺だけでは覆えない頂点数です。補助フローの総流量は $U$。$U=0$ の場合や、検査後に孤立頂点を見つけた場合は時間 $O(N+M)$。 C++20、AVX2 不要です。

負重みの辺はすべて選び、残った頂点に必要な辺数の下限を最小費用循環で満たす。各入力辺の容量は 1。

```cpp
#include "daily/graph/BipartiteMinimumWeightEdgeCover.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
    const std::vector<WeightedEdgeCoverEdge> links{ {0, 0, 1}, {0, 1, 2}, {1, 0, 2}, {1, 1, 8} };
    const auto result = minimum_weight_bipartite_edge_cover(2, 2, links);
    assert(result && result->weight == 4 && result->edges.size() == 2);
}
```
