---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportHopMatrix.hpp
    title: daily/algorithm/detail/TransportHopMatrix.hpp
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_13.cpp
    title: tests/sequence_transport/batch2_13.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_13.cpp
    title: tests/sequence_transport/official2_13.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/TwoCappedRouteRoadRetention.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoCappedRouteRoadRetention.hpp
  bundledCode: "#line 2 \"daily/algorithm/TwoCappedRouteRoadRetention.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/TwoCappedRouteRoadRetention.hpp.html\n\
    #line 2 \"daily/algorithm/detail/TransportHopMatrix.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/detail/TransportHopMatrix.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/detail/TransportHopMatrix.hpp\"\
    \n#include <utility>\nnamespace eez::daily::transport_detail {\ninline std::vector<std::vector<int>>\
    \ hop_matrix(int n,const std::vector<std::pair<int,int>>&arcs,bool directed,std::size_t\
    \ max_cells){\n    check(n>=0);if(n&&std::size_t(n)>max_cells/std::size_t(n))throw\
    \ std::length_error(\"hop matrix cells\");\n    std::vector<std::vector<int>>g(n),d(n,std::vector<int>(n,-1));for(auto[a,b]:arcs){check(a>=0&&a<n&&b>=0&&b<n);g[a].push_back(b);if(!directed)g[b].push_back(a);}\n\
    \    for(int s=0;s<n;++s){auto&r=d[s];std::vector<int>q{s};r[s]=0;for(std::size_t\
    \ i=0;i<q.size();++i)for(int w:g[q[i]])if(r[w]<0){r[w]=r[q[i]]+1;q.push_back(w);}}\n\
    \    return d;\n}\n}\n#line 4 \"daily/algorithm/TwoCappedRouteRoadRetention.hpp\"\
    \n#include <optional>\n\nnamespace eez::daily {\nstruct CappedCityJourney{int\
    \ from,to,limit;};\ninline std::optional<int> two_capped_route_road_retention(int\
    \ n,const std::vector<std::pair<int,int>>&roads,CappedCityJourney p,CappedCityJourney\
    \ q,std::size_t max_cells=12000000){\n    using namespace transport_detail;for(auto\
    \ a:{p,q})check(a.from>=0&&a.from<n&&a.to>=0&&a.to<n&&a.limit>=0);\n    auto d=hop_matrix(n,roads,false,max_cells);int\
    \ m=size(roads.size());auto direct=[&](auto a){return d[a.from][a.to];};\n   \
    \ if(direct(p)<0||direct(q)<0||direct(p)>p.limit||direct(q)>q.limit)return std::nullopt;\n\
    \    std::int64_t best=std::int64_t(direct(p))+direct(q);auto trial=[&](int i,int\
    \ j,auto a)->std::int64_t{\n        if(d[a.from][i]<0||d[j][a.to]<0)return std::numeric_limits<std::int64_t>::max();\n\
    \        return std::int64_t(d[a.from][i])+d[i][j]+d[j][a.to];};\n    for(int\
    \ i=0;i<n;++i)for(int j=0;j<n;++j)if(d[i][j]>=0){auto x=trial(i,j,p);if(x>p.limit)continue;\n\
    \        auto y=std::min(trial(i,j,q),trial(j,i,q));if(y<=q.limit)best=std::min(best,x+y-d[i][j]);}\n\
    \    return m-static_cast<int>(best);\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoCappedRouteRoadRetention.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/TwoCappedRouteRoadRetention.hpp.html\n\
    #include \"detail/TransportHopMatrix.hpp\"\n#include <optional>\n\nnamespace eez::daily\
    \ {\nstruct CappedCityJourney{int from,to,limit;};\ninline std::optional<int>\
    \ two_capped_route_road_retention(int n,const std::vector<std::pair<int,int>>&roads,CappedCityJourney\
    \ p,CappedCityJourney q,std::size_t max_cells=12000000){\n    using namespace\
    \ transport_detail;for(auto a:{p,q})check(a.from>=0&&a.from<n&&a.to>=0&&a.to<n&&a.limit>=0);\n\
    \    auto d=hop_matrix(n,roads,false,max_cells);int m=size(roads.size());auto\
    \ direct=[&](auto a){return d[a.from][a.to];};\n    if(direct(p)<0||direct(q)<0||direct(p)>p.limit||direct(q)>q.limit)return\
    \ std::nullopt;\n    std::int64_t best=std::int64_t(direct(p))+direct(q);auto\
    \ trial=[&](int i,int j,auto a)->std::int64_t{\n        if(d[a.from][i]<0||d[j][a.to]<0)return\
    \ std::numeric_limits<std::int64_t>::max();\n        return std::int64_t(d[a.from][i])+d[i][j]+d[j][a.to];};\n\
    \    for(int i=0;i<n;++i)for(int j=0;j<n;++j)if(d[i][j]>=0){auto x=trial(i,j,p);if(x>p.limit)continue;\n\
    \        auto y=std::min(trial(i,j,q),trial(j,i,q));if(y<=q.limit)best=std::min(best,x+y-d[i][j]);}\n\
    \    return m-static_cast<int>(best);\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportHopMatrix.hpp
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/TwoCappedRouteRoadRetention.hpp
  requiredBy:
  - tests/sequence_transport/official2_13.cpp
  - tests/sequence_transport/batch2_13.cpp
  timestamp: '2026-12-27 03:16:29+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/TwoCappedRouteRoadRetention.hpp
layout: document
title: "\u4E8C\u3064\u306E\u65C5\u7A0B\u306E\u4E0A\u9650\u624B\u6570\u3092\u540C\u6642\
  \u306B\u4FDD\u3063\u3066\u9053\u8DEF\u3092\u6700\u591A\u5EC3\u6B62\u3059\u308B"
---

## 問題

無向道路と二組の始終点・距離上限から、両方の旅程を守って削除できる道路の最大本数を求める。

## API

`two_capped_route_road_retention(n, roads, p, q, max_cells=12000000)`。`CappedCityJourney{from,to,limit}` の上限は使う辺数。もともと両旅程が実現不能なら `nullopt`。

## 計算量

$N$ 都市・$M$ 道路で時間 $O(N(N+M))$、空間 $O(N^2+M)$。

## なぜ正しいか

二本の残す経路は、共通部分を一本の連続区間にできる。共通頂点間の二つの部分道が異なるなら、短い方を両方で使えば距離上限を悪化させず、辺の和集合も増えない。共通区間の両端を全頂点から選び、両旅程で同じ向き・反対向きの双方を試す。連結区間を最短路に縮めて、二つの経路長の和から共有距離を一度引く。共有しない候補も含めて最小の保存本数を取る。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/TwoCappedRouteRoadRetention.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(two_capped_route_road_retention(4,{{0,1},{1,2},{2,3},{0,3}},{0,2,2},{1,3,2})==1);
}
~~~
{% endraw %}
