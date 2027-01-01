---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_22.cpp
    title: tests/sequence_transport/batch2_22.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_22.cpp
    title: tests/sequence_transport/official2_22.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ZeroFareRoadForDeliveryList.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ZeroFareRoadForDeliveryList.hpp
  bundledCode: "#line 2 \"daily/algorithm/ZeroFareRoadForDeliveryList.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/ZeroFareRoadForDeliveryList.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/ZeroFareRoadForDeliveryList.hpp\"\
    \n#include <functional>\n#include <optional>\n#include <queue>\n#include <utility>\n\
    \nnamespace eez::daily {\nstruct FreeRoadCandidate{int from,to;std::uint32_t length;};\n\
    inline std::optional<std::pair<std::uint64_t,int>> zero_fare_road_for_delivery_list(int\
    \ n,const std::vector<FreeRoadCandidate>& roads,const std::vector<std::pair<int,int>>&\
    \ trips){\n    using namespace transport_detail;check(n>=0);int m=size(roads.size());const\
    \ U inf=std::numeric_limits<U>::max();\n    std::vector<std::vector<std::pair<int,std::uint32_t>>>\
    \ g(n);for(auto[a,b,w]:roads){check(a>=0 && a<n && b>=0 && b<n);g[a].emplace_back(b,w);g[b].emplace_back(a,w);}\n\
    \    for(auto[a,b]:trips)check(a>=0 && a<n && b>=0 && b<n);\n    std::vector<std::vector<U>>\
    \ d(n,std::vector<U>(n,inf));using Q=std::pair<U,int>;\n    for(int s=0;s<n;++s){auto&\
    \ row=d[s];row[s]=0;std::priority_queue<Q,std::vector<Q>,std::greater<Q>> q;q.emplace(0,s);\n\
    \        while(!q.empty()){auto[z,v]=q.top();q.pop();if(z!=row[v])continue;for(auto[u,w]:g[v])if(z+w<row[u]){row[u]=z+w;q.emplace(z+w,u);}}}\n\
    \    for(auto[s,t]:trips)if(d[s][t]==inf)return std::nullopt;\n    std::optional<std::pair<U,int>>\
    \ best;\n    for(int i=-1;i<m;++i){U cost=0;bool over=false;for(auto[s,t]:trips){U\
    \ val=d[s][t];if(i>=0){auto[a,b,w]=roads[i];if(d[s][a]!=inf && d[b][t]!=inf)val=std::min(val,d[s][a]+d[b][t]);\n\
    \                if(d[s][b]!=inf && d[a][t]!=inf)val=std::min(val,d[s][b]+d[a][t]);}\n\
    \            if(val>inf-cost){over=true;break;}cost+=val;if(best && cost>=best->first)break;}\n\
    \        if(!over && (!best || cost<best->first))best=std::pair{cost,i};}\n  \
    \  if(!best)throw std::overflow_error(\"delivery total\");\n    return best;\n\
    }\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ZeroFareRoadForDeliveryList.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ZeroFareRoadForDeliveryList.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <functional>\n#include <optional>\n\
    #include <queue>\n#include <utility>\n\nnamespace eez::daily {\nstruct FreeRoadCandidate{int\
    \ from,to;std::uint32_t length;};\ninline std::optional<std::pair<std::uint64_t,int>>\
    \ zero_fare_road_for_delivery_list(int n,const std::vector<FreeRoadCandidate>&\
    \ roads,const std::vector<std::pair<int,int>>& trips){\n    using namespace transport_detail;check(n>=0);int\
    \ m=size(roads.size());const U inf=std::numeric_limits<U>::max();\n    std::vector<std::vector<std::pair<int,std::uint32_t>>>\
    \ g(n);for(auto[a,b,w]:roads){check(a>=0 && a<n && b>=0 && b<n);g[a].emplace_back(b,w);g[b].emplace_back(a,w);}\n\
    \    for(auto[a,b]:trips)check(a>=0 && a<n && b>=0 && b<n);\n    std::vector<std::vector<U>>\
    \ d(n,std::vector<U>(n,inf));using Q=std::pair<U,int>;\n    for(int s=0;s<n;++s){auto&\
    \ row=d[s];row[s]=0;std::priority_queue<Q,std::vector<Q>,std::greater<Q>> q;q.emplace(0,s);\n\
    \        while(!q.empty()){auto[z,v]=q.top();q.pop();if(z!=row[v])continue;for(auto[u,w]:g[v])if(z+w<row[u]){row[u]=z+w;q.emplace(z+w,u);}}}\n\
    \    for(auto[s,t]:trips)if(d[s][t]==inf)return std::nullopt;\n    std::optional<std::pair<U,int>>\
    \ best;\n    for(int i=-1;i<m;++i){U cost=0;bool over=false;for(auto[s,t]:trips){U\
    \ val=d[s][t];if(i>=0){auto[a,b,w]=roads[i];if(d[s][a]!=inf && d[b][t]!=inf)val=std::min(val,d[s][a]+d[b][t]);\n\
    \                if(d[s][b]!=inf && d[a][t]!=inf)val=std::min(val,d[s][b]+d[a][t]);}\n\
    \            if(val>inf-cost){over=true;break;}cost+=val;if(best && cost>=best->first)break;}\n\
    \        if(!over && (!best || cost<best->first))best=std::pair{cost,i};}\n  \
    \  if(!best)throw std::overflow_error(\"delivery total\");\n    return best;\n\
    }\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/ZeroFareRoadForDeliveryList.hpp
  requiredBy:
  - tests/sequence_transport/batch2_22.cpp
  - tests/sequence_transport/official2_22.cpp
  timestamp: '2026-12-27 17:29:11+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ZeroFareRoadForDeliveryList.hpp
layout: document
title: "\u4E00\u8FBA\u91CD\u307F\u30920\u306B\u3059\u308B\u3053\u3068\u3067\u5168\u6307\
  \u5B9A\u9802\u70B9\u5BFE\u8DDD\u96E2\u548C\u3092\u6700\u5C0F\u5316"
---

## 問題

非負距離の無向道路網と配達の始終点リストに対し、最大一本道路を無料にした後の配達最短距離の総和を最小化する。

## API

`zero_fare_road_for_delivery_list(n,edges,trips)`。`FreeRoadCandidate` の長さは非負 32 bit、配達リストは重複可。配達距離の最適総和が `uint64_t` を超えれば `overflow_error`。

## 計算量

配達数 $Q$ に対し時間 $O(N(N+M)\log(N+M)+MQ)$、空間 $O(N^2+M)$。

## なぜ正しいか

各駅からの最短距離を先に計算する。無料化した辺を通る回数は高々一度で十分であり、配送ごとに通らない・どちらかの向きに通る三通りの距離を比べる。全配達について同じ辺を使ってコストを合計し、全候補の最小を選ぶ。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/ZeroFareRoadForDeliveryList.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto ans=zero_fare_road_for_delivery_list(3,{{0,1,8},{1,2,3}},{{0,2},{0,1}});
    assert(ans && ans->first==3 && ans->second==0);
}
~~~
{% endraw %}
