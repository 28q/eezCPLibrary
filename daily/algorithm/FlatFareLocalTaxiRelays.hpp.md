---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_26.cpp
    title: tests/sequence_transport/batch2_26.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_26.cpp
    title: tests/sequence_transport/official2_26.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/FlatFareLocalTaxiRelays.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FlatFareLocalTaxiRelays.hpp
  bundledCode: "#line 2 \"daily/algorithm/FlatFareLocalTaxiRelays.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/FlatFareLocalTaxiRelays.hpp.html\n\
    #line 2 \"daily/algorithm/detail/TransportTree.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/detail/TransportTree.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <limits>\n#include <span>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily::transport_detail\
    \ {\nusing U = std::uint64_t;\ninline U add(U a,U b) {\n    if (b>std::numeric_limits<U>::max()-a)\
    \ throw std::overflow_error(\"transport total\");\n    return a+b;\n}\ninline\
    \ int size(std::size_t n) {\n    if (n>static_cast<std::size_t>(std::numeric_limits<int>::max()))\
    \ throw std::length_error(\"transport size\");\n    return static_cast<int>(n);\n\
    }\ninline void check(bool ok) { if (!ok) throw std::invalid_argument(\"invalid\
    \ transport input\"); }\ninline void bits(std::span<const int> a) { for(int x:a)\
    \ check(x==0 || x==1); }\nstruct Tree {\n    int root=-1,n;\n    std::vector<std::vector<int>>\
    \ child;\n    std::vector<int> order,depth;\n    explicit Tree(std::span<const\
    \ int> p):n(size(p.size())),child(n),depth(n) {\n        for(int v=0;v<n;++v)\
    \ {\n            if(p[v]==-1) {check(root==-1);root=v;}\n            else {check(0<=p[v]\
    \ && p[v]<n && v!=p[v]);child[p[v]].push_back(v);}\n        }\n        check(root>=0);\
    \ order.push_back(root);\n        for(std::size_t i=0;i<order.size();++i) for(int\
    \ u:child[order[i]]) {\n            depth[u]=depth[order[i]]+1; order.push_back(u);\n\
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/FlatFareLocalTaxiRelays.hpp\"\
    \n#include <queue>\n#include <optional>\n#include <utility>\n#include <functional>\n\
    \nnamespace eez::daily {\nstruct FlatFareLocalTaxiRelays {\n    struct Taxi{std::uint32_t\
    \ radius,fare;};struct Road{int u,v;std::uint32_t length;};\n    struct Result{std::uint64_t\
    \ cost;std::vector<int> stops;};\n    static std::optional<Result> solve(std::span<const\
    \ Taxi> cars,std::span<const Road> roads,int s,int t){\n        using namespace\
    \ transport_detail;int n=size(cars.size());check(0<=s&&s<n&&0<=t&&t<n);\n    \
    \    std::vector<std::vector<std::pair<int,std::uint32_t>>>g(n);\n        for(auto\
    \ [u,v,w]:roads){check(0<=u&&u<n&&0<=v&&v<n);g[u].emplace_back(v,w);g[v].emplace_back(u,w);}\n\
    \        using Item=std::pair<U,int>;using Heap=std::priority_queue<Item,std::vector<Item>,std::greater<Item>>;\n\
    \        const U inf=std::numeric_limits<U>::max();std::vector<U> fare(n,inf);std::vector<int>\
    \ parent(n,-1);\n        Heap h;fare[s]=0;h.emplace(0,s);\n        while(!h.empty()){\n\
    \            auto [f,u]=h.top();h.pop();if(f!=fare[u])continue;\n            if(u==t){std::vector<int>\
    \ a;for(int v=t;v>=0;v=parent[v])a.push_back(v);\n                std::reverse(a.begin(),a.end());return\
    \ Result{f,std::move(a)};}\n            std::vector<U> d(n,inf);d[u]=0;Heap q;q.emplace(0,u);\n\
    \            while(!q.empty()){\n                auto [du,v]=q.top();q.pop();if(du!=d[v])continue;\n\
    \                U nf=f+cars[u].fare;\n                if(nf<fare[v]){fare[v]=nf;parent[v]=u;h.emplace(nf,v);}\n\
    \                for(auto [w,len]:g[v]){U z=du+len;if(z<=cars[u].radius&&z<d[w]){d[w]=z;q.emplace(z,w);}}\n\
    \            }\n        }\n        return std::nullopt;\n    }\n};\n} // namespace\
    \ eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FlatFareLocalTaxiRelays.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/FlatFareLocalTaxiRelays.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <queue>\n#include <optional>\n\
    #include <utility>\n#include <functional>\n\nnamespace eez::daily {\nstruct FlatFareLocalTaxiRelays\
    \ {\n    struct Taxi{std::uint32_t radius,fare;};struct Road{int u,v;std::uint32_t\
    \ length;};\n    struct Result{std::uint64_t cost;std::vector<int> stops;};\n\
    \    static std::optional<Result> solve(std::span<const Taxi> cars,std::span<const\
    \ Road> roads,int s,int t){\n        using namespace transport_detail;int n=size(cars.size());check(0<=s&&s<n&&0<=t&&t<n);\n\
    \        std::vector<std::vector<std::pair<int,std::uint32_t>>>g(n);\n       \
    \ for(auto [u,v,w]:roads){check(0<=u&&u<n&&0<=v&&v<n);g[u].emplace_back(v,w);g[v].emplace_back(u,w);}\n\
    \        using Item=std::pair<U,int>;using Heap=std::priority_queue<Item,std::vector<Item>,std::greater<Item>>;\n\
    \        const U inf=std::numeric_limits<U>::max();std::vector<U> fare(n,inf);std::vector<int>\
    \ parent(n,-1);\n        Heap h;fare[s]=0;h.emplace(0,s);\n        while(!h.empty()){\n\
    \            auto [f,u]=h.top();h.pop();if(f!=fare[u])continue;\n            if(u==t){std::vector<int>\
    \ a;for(int v=t;v>=0;v=parent[v])a.push_back(v);\n                std::reverse(a.begin(),a.end());return\
    \ Result{f,std::move(a)};}\n            std::vector<U> d(n,inf);d[u]=0;Heap q;q.emplace(0,u);\n\
    \            while(!q.empty()){\n                auto [du,v]=q.top();q.pop();if(du!=d[v])continue;\n\
    \                U nf=f+cars[u].fare;\n                if(nf<fare[v]){fare[v]=nf;parent[v]=u;h.emplace(nf,v);}\n\
    \                for(auto [w,len]:g[v]){U z=du+len;if(z<=cars[u].radius&&z<d[w]){d[w]=z;q.emplace(z,w);}}\n\
    \            }\n        }\n        return std::nullopt;\n    }\n};\n} // namespace\
    \ eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/FlatFareLocalTaxiRelays.hpp
  requiredBy:
  - tests/sequence_transport/official2_26.cpp
  - tests/sequence_transport/batch2_26.cpp
  timestamp: '2026-12-27 18:00:57+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/FlatFareLocalTaxiRelays.hpp
layout: document
title: "\u9802\u70B9\u5225\u534A\u5F84\u3068\u4E00\u5F8B\u8FBA\u8CBB\u7528\u3092\u6301\
  \u3064\u6697\u9ED9\u30B0\u30E9\u30D5\u6700\u77ED\u8DEF"
---

## 問題

距離付き道路網で各駅のタクシーを初乗りするたび定額を払い、走行上限まで送ってもらえる。始点から終点への最小総額と乗継駅を求める。

## API

`FlatFareLocalTaxiRelays::solve(taxis, roads, s, t)`。`Taxi{radius,fare}` と `Road{u,v,length}` は非負 32 bit の距離・運賃を持つ。`optional<Result>` は不達なら空、`Result{cost, stops}` は経由した全道路ではなく乗継駅のみ。

## 計算量

$N$ 駅 $M$ 辺に対し、時間 $O(N(N+M)\log(N+M+1))$、空間 $O(N^2+M)$。

## なぜ正しいか

ある駅からの一乗車で到達できる駅は道路距離がそのタクシーの上限以内の駅で、全て同じ運賃である。支払額の最小が確定した駅だけを起点に距離制限付き Dijkstra を行い、その結果を乗継料金の Dijkstra に緩和する。運賃が非負なので同じタクシーを二度利用する必要はない。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/FlatFareLocalTaxiRelays.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    using R=FlatFareLocalTaxiRelays;
    const std::vector<R::Taxi> t{{3,8},{4,2},{0,0}};
    const std::vector<R::Road> e{{0,1,3},{1,2,4}};
    auto ans=R::solve(t,e,0,2);
    assert(ans && ans->cost==10 && ans->stops.size()==3);
}
~~~
{% endraw %}
