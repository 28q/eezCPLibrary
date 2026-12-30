---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_43.cpp
    title: tests/sequence_transport/batch2_43.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_43.cpp
    title: tests/sequence_transport/official2_43.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/IncrementalAirportTripDistanceSum.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IncrementalAirportTripDistanceSum.hpp
  bundledCode: "#line 2 \"daily/algorithm/IncrementalAirportTripDistanceSum.hpp\"\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/IncrementalAirportTripDistanceSum.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/IncrementalAirportTripDistanceSum.hpp\"\
    \n#include <utility>\n\nnamespace eez::daily {\nclass IncrementalAirportTripDistanceSum\
    \ {\n    using U=std::uint64_t;static constexpr U inf=std::numeric_limits<U>::max();int\
    \ n;U fare;std::vector<std::vector<U>> d;\n    void arc(int a,int b,U w){if(d[a][b]<=w)return;\n\
    \        for(int i=0;i<=n;++i)if(d[i][a]<=inf-w)for(int j=0;j<=n;++j)\n      \
    \      if(d[b][j]<=inf-w-d[i][a])d[i][j]=std::min(d[i][j],d[i][a]+w+d[b][j]);}\n\
    \    void vertex(int v)const{transport_detail::check(v>=0&&v<n);}\npublic:\n \
    \   struct Road{int u,v;std::uint32_t cost;};\n    IncrementalAirportTripDistanceSum(int\
    \ cities,const std::vector<Road>& roads,const std::vector<int>& airports,std::uint32_t\
    \ flight)\n        :n(cities),fare(flight){transport_detail::check(n>=0&&n<std::numeric_limits<int>::max());d.assign(n+1,std::vector<U>(n+1,inf));\n\
    \        for(int i=0;i<=n;++i)d[i][i]=0;\n        for(auto[u,v,w]:roads){vertex(u);vertex(v);d[u][v]=d[v][u]=std::min(d[u][v],U(w));}\n\
    \        for(int v:airports){vertex(v);d[v][n]=fare;d[n][v]=0;}\n        for(int\
    \ k=0;k<=n;++k)for(int i=0;i<=n;++i)if(d[i][k]!=inf)for(int j=0;j<=n;++j)if(d[k][j]<=inf-d[i][k])d[i][j]=std::min(d[i][j],d[i][k]+d[k][j]);}\n\
    \    void road(int u,int v,std::uint32_t w){vertex(u);vertex(v);arc(u,v,w);arc(v,u,w);}\n\
    \    void airport(int v){vertex(v);arc(v,n,fare);arc(n,v,0);}\n    U sum()const{U\
    \ total=0;for(int i=0;i<n;++i)for(int j=0;j<n;++j)if(d[i][j]!=inf)total=transport_detail::add(total,d[i][j]);return\
    \ total;}\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IncrementalAirportTripDistanceSum.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/IncrementalAirportTripDistanceSum.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <utility>\n\nnamespace eez::daily\
    \ {\nclass IncrementalAirportTripDistanceSum {\n    using U=std::uint64_t;static\
    \ constexpr U inf=std::numeric_limits<U>::max();int n;U fare;std::vector<std::vector<U>>\
    \ d;\n    void arc(int a,int b,U w){if(d[a][b]<=w)return;\n        for(int i=0;i<=n;++i)if(d[i][a]<=inf-w)for(int\
    \ j=0;j<=n;++j)\n            if(d[b][j]<=inf-w-d[i][a])d[i][j]=std::min(d[i][j],d[i][a]+w+d[b][j]);}\n\
    \    void vertex(int v)const{transport_detail::check(v>=0&&v<n);}\npublic:\n \
    \   struct Road{int u,v;std::uint32_t cost;};\n    IncrementalAirportTripDistanceSum(int\
    \ cities,const std::vector<Road>& roads,const std::vector<int>& airports,std::uint32_t\
    \ flight)\n        :n(cities),fare(flight){transport_detail::check(n>=0&&n<std::numeric_limits<int>::max());d.assign(n+1,std::vector<U>(n+1,inf));\n\
    \        for(int i=0;i<=n;++i)d[i][i]=0;\n        for(auto[u,v,w]:roads){vertex(u);vertex(v);d[u][v]=d[v][u]=std::min(d[u][v],U(w));}\n\
    \        for(int v:airports){vertex(v);d[v][n]=fare;d[n][v]=0;}\n        for(int\
    \ k=0;k<=n;++k)for(int i=0;i<=n;++i)if(d[i][k]!=inf)for(int j=0;j<=n;++j)if(d[k][j]<=inf-d[i][k])d[i][j]=std::min(d[i][j],d[i][k]+d[k][j]);}\n\
    \    void road(int u,int v,std::uint32_t w){vertex(u);vertex(v);arc(u,v,w);arc(v,u,w);}\n\
    \    void airport(int v){vertex(v);arc(v,n,fare);arc(n,v,0);}\n    U sum()const{U\
    \ total=0;for(int i=0;i<n;++i)for(int j=0;j<n;++j)if(d[i][j]!=inf)total=transport_detail::add(total,d[i][j]);return\
    \ total;}\n};\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/IncrementalAirportTripDistanceSum.hpp
  requiredBy:
  - tests/sequence_transport/batch2_43.cpp
  - tests/sequence_transport/official2_43.cpp
  timestamp: '2026-12-28 17:56:05+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/IncrementalAirportTripDistanceSum.hpp
layout: document
title: "\u8FBA\u304A\u3088\u3073\u7279\u6B8A\u9802\u70B9\u306E\u9010\u6B21\u8FFD\u52A0\
  \u306B\u3088\u308B\u5168\u9802\u70B9\u5BFE\u6700\u77ED\u8DDD\u96E2\u548C\u66F4\u65B0"
---

## 問題

無向道路または空港の新設が続く。任意の二空港は定額で直行できるとき、到達可能な全順序駅対の最短時間の和を求める。

## API

`IncrementalAirportTripDistanceSum(n,roads,airports,flight)`。`road(u,v,w)` と `airport(v)` で追加、`sum()` は未到達対を 0 とする総和（64 ビットを超えれば例外）。都市番号 0 始まり、道路は無向。

## 計算量

初期化時間 $O(N^3+M)$、追加・総和 $O(N^2)$、空間 $O(N^2)$。

## なぜ正しいか

空港間の直行辺は「各空港から仮想頂点へ運賃 $T$、仮想頂点から各空港へ 0」で正確に表せる。新しい有向辺によって縮む最短路は、その辺を一度だけ通る候補を調べればよい。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/IncrementalAirportTripDistanceSum.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    using A=IncrementalAirportTripDistanceSum;
    A a(3,{{0,1,10}},{0},3); a.airport(2);
    assert(a.sum()==52);
}
~~~
{% endraw %}
