---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/graph/MinCostFlow.hpp
    title: "\u6700\u5C0F\u8CBB\u7528\u6D41\u30FB\u8CBB\u7528\u306E\u6298\u308C\u7DDA"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range_05.cpp
    title: tests/sequence_transforms/range_05.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/StockedPricedIntervalSteps.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/StockedPricedIntervalSteps.hpp
  bundledCode: "#line 2 \"daily/algorithm/StockedPricedIntervalSteps.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/StockedPricedIntervalSteps.hpp.html\n\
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
    \ namespace eez::daily\n#line 5 \"daily/algorithm/StockedPricedIntervalSteps.hpp\"\
    \n#include <cstdint>\n#line 8 \"daily/algorithm/StockedPricedIntervalSteps.hpp\"\
    \n#include <span>\n#line 11 \"daily/algorithm/StockedPricedIntervalSteps.hpp\"\
    \n\nnamespace eez::daily {\nstruct StockedIntervalStep{int left,right,sign,inventory,price;};\n\
    struct StockedIntervalStepAnswer{std::int64_t cost;std::vector<std::int64_t> uses;};\n\
    // Each offer adds its fixed +1 or -1 to its whole interval, at a cost per use.\n\
    inline std::optional<StockedIntervalStepAnswer> stocked_priced_interval_steps(\n\
    \        std::span<const int> p,std::span<const int> q,std::span<const StockedIntervalStep>\
    \ options){\n    if(p.size()!=q.size())return std::nullopt;\n    if(p.size()>std::size_t(std::numeric_limits<int>::max()-3))throw\
    \ std::length_error(\"sequence too long\");\n    const int n=int(p.size()),s=n+1,t=n+2;MinCostFlow\
    \ flow(n+3);\n    for(auto [l,r,sign,cap,cost]:options){\n        if(l<0 || l>r\
    \ || r>n || (sign!=1 && sign!=-1) || cap<0 || cost<0)return std::nullopt;\n  \
    \      flow.add_edge(sign>0?l:r,sign>0?r:l,cap,cost);\n    }\n    std::int64_t\
    \ prev=0;long long total=0;\n    for(int i=0;i<=n;++i){\n        auto d=i==n?std::int64_t(0):std::int64_t(q[i])-p[i];auto\
    \ b=d-prev;prev=d;\n        if(b>0){flow.add_edge(s,i,b,0);total+=b;}else if(b<0){flow.add_edge(i,t,-b,0);}\n\
    \    }\n    auto a=flow.flow(s,t,total);if(a.flow!=total)return std::nullopt;\n\
    \    StockedIntervalStepAnswer out{a.cost,{}};\n    for(std::size_t i=0;i<options.size();++i)out.uses.push_back(flow.edge(i).flow);\n\
    \    return out;\n}\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/StockedPricedIntervalSteps.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/StockedPricedIntervalSteps.hpp.html\n\
    #include \"../graph/MinCostFlow.hpp\"\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <optional>\n#include <span>\n#include <stdexcept>\n\
    #include <vector>\n\nnamespace eez::daily {\nstruct StockedIntervalStep{int left,right,sign,inventory,price;};\n\
    struct StockedIntervalStepAnswer{std::int64_t cost;std::vector<std::int64_t> uses;};\n\
    // Each offer adds its fixed +1 or -1 to its whole interval, at a cost per use.\n\
    inline std::optional<StockedIntervalStepAnswer> stocked_priced_interval_steps(\n\
    \        std::span<const int> p,std::span<const int> q,std::span<const StockedIntervalStep>\
    \ options){\n    if(p.size()!=q.size())return std::nullopt;\n    if(p.size()>std::size_t(std::numeric_limits<int>::max()-3))throw\
    \ std::length_error(\"sequence too long\");\n    const int n=int(p.size()),s=n+1,t=n+2;MinCostFlow\
    \ flow(n+3);\n    for(auto [l,r,sign,cap,cost]:options){\n        if(l<0 || l>r\
    \ || r>n || (sign!=1 && sign!=-1) || cap<0 || cost<0)return std::nullopt;\n  \
    \      flow.add_edge(sign>0?l:r,sign>0?r:l,cap,cost);\n    }\n    std::int64_t\
    \ prev=0;long long total=0;\n    for(int i=0;i<=n;++i){\n        auto d=i==n?std::int64_t(0):std::int64_t(q[i])-p[i];auto\
    \ b=d-prev;prev=d;\n        if(b>0){flow.add_edge(s,i,b,0);total+=b;}else if(b<0){flow.add_edge(i,t,-b,0);}\n\
    \    }\n    auto a=flow.flow(s,t,total);if(a.flow!=total)return std::nullopt;\n\
    \    StockedIntervalStepAnswer out{a.cost,{}};\n    for(std::size_t i=0;i<options.size();++i)out.uses.push_back(flow.edge(i).flow);\n\
    \    return out;\n}\n}  // namespace eez::daily\n"
  dependsOn:
  - daily/graph/MinCostFlow.hpp
  isVerificationFile: false
  path: daily/algorithm/StockedPricedIntervalSteps.hpp
  requiredBy:
  - tests/sequence_transforms/range_05.cpp
  timestamp: '2026-12-25 02:14:10+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/StockedPricedIntervalSteps.hpp
layout: document
title: "\u4F7F\u7528\u56DE\u6570\u4E0A\u9650\u3068\u8CBB\u7528\u4ED8\u304D\u6307\u5B9A\
  \u533A\u9593 \xB11 \u306E\u6700\u5C0F\u5909\u63DB\u8CBB\u7528"
---

各操作について区間、+1 または −1 の方向、使用回数上限、費用が与えられる。区間の全値への単位加減算で目標列を作る最小費用を求める。 最小費用と道具別の使用回数。

## API

`eez::daily::stocked_priced_interval_steps(p,q,options)`

sign は +1 または −1。inventory と price は非負。道具は必ず区間全体に作用する。不正・在庫不足は `std::nullopt`。計算中の 64 ビット費用が表現できない場合は `std::overflow_error`。N≤INT_MAX−3。

**計算量：** 点数 $N$、道具数 $M$、増加路を送った回数 $A$ として $O((A+1)(N+M)\log(N+M+2))$ 時間、$O(N+M+A)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/StockedPricedIntervalSteps.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p(3),q{1,0,1};
    std::vector<StockedIntervalStep> g{ {0,3,1,1,2},{1,2,-1,1,1} };
    auto a=stocked_priced_interval_steps(p,q,g);
    assert(a && a->cost==3);
}
~~~

## 成立する理由

必要差分の境界変化を需給量とする。[l,r) の +1 は l の差分を増やし r を減らすので、l から r への流量 1 に対応する。−1 は逆向き。各辺容量を在庫、費用を単価として最小費用流を送れば、整数流量がそのまま道具の使用回数となる。符号が混ざっても最終差分が一致すればよく、中間値に制限はない。
