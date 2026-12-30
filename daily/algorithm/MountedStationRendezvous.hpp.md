---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_23.cpp
    title: tests/sequence_transport/batch2_23.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_23.cpp
    title: tests/sequence_transport/official2_23.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/MountedStationRendezvous.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MountedStationRendezvous.hpp
  bundledCode: "#line 2 \"daily/algorithm/MountedStationRendezvous.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/MountedStationRendezvous.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/MountedStationRendezvous.hpp\"\
    \n#include <array>\n#include <functional>\n#include <optional>\n#include <queue>\n\
    #include <tuple>\n#include <utility>\n\nnamespace eez::daily {\nstruct MountedRoad{int\
    \ a,b;std::uint32_t time;};\ninline std::optional<std::pair<std::uint64_t,int>>\
    \ mounted_station_rendezvous(const std::vector<int>& horse,const std::vector<MountedRoad>&\
    \ roads,int a,int b){\n    using namespace transport_detail;int n=size(horse.size());bits(horse);check(a>=0\
    \ && a<n && b>=0 && b<n);std::vector<std::vector<std::pair<int,std::uint32_t>>>\
    \ g(n);\n    for(auto[x,y,w]:roads){check(x>=0 && x<n && y>=0 && y<n && w%2==0);g[x].emplace_back(y,w);g[y].emplace_back(x,w);}\n\
    \    const U inf=std::numeric_limits<U>::max();auto walk=[&](int s){std::vector<std::array<U,2>>\
    \ d(n,{inf,inf});std::vector<std::array<int,2>> pickup(n,{-1,-1});using Q=std::tuple<U,int,int>;std::priority_queue<Q,std::vector<Q>,std::greater<Q>>\
    \ q;\n        d[s][horse[s]]=0;if(horse[s])pickup[s][1]=s;q.emplace(0,s,horse[s]);while(!q.empty()){auto[z,v,h]=q.top();q.pop();if(z!=d[v][h])continue;\n\
    \            for(auto[u,w]:g[v]){int next=h||horse[u];U cost=h?w/2:w;if(z<=inf-cost\
    \ && z+cost<d[u][next]){d[u][next]=z+cost;pickup[u][next]=h?pickup[v][1]:(horse[u]?u:-1);q.emplace(z+cost,u,next);}}}\n\
    \        std::vector<std::pair<U,int>> best(n);for(int v=0;v<n;++v){int h=d[v][1]<d[v][0];best[v]={d[v][h],pickup[v][h]};}return\
    \ best;};\n    auto x=walk(a),y=walk(b);std::optional<std::pair<U,int>> ans;for(int\
    \ v=0;v<n;++v){auto z=std::max(x[v].first,y[v].first);if(z!=inf && (!ans || z<ans->first)){int\
    \ shared=x[v].second;ans=std::pair{z,shared>=0 && shared==y[v].second?shared:v};}}return\
    \ ans;\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MountedStationRendezvous.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/MountedStationRendezvous.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <array>\n#include <functional>\n\
    #include <optional>\n#include <queue>\n#include <tuple>\n#include <utility>\n\n\
    namespace eez::daily {\nstruct MountedRoad{int a,b;std::uint32_t time;};\ninline\
    \ std::optional<std::pair<std::uint64_t,int>> mounted_station_rendezvous(const\
    \ std::vector<int>& horse,const std::vector<MountedRoad>& roads,int a,int b){\n\
    \    using namespace transport_detail;int n=size(horse.size());bits(horse);check(a>=0\
    \ && a<n && b>=0 && b<n);std::vector<std::vector<std::pair<int,std::uint32_t>>>\
    \ g(n);\n    for(auto[x,y,w]:roads){check(x>=0 && x<n && y>=0 && y<n && w%2==0);g[x].emplace_back(y,w);g[y].emplace_back(x,w);}\n\
    \    const U inf=std::numeric_limits<U>::max();auto walk=[&](int s){std::vector<std::array<U,2>>\
    \ d(n,{inf,inf});std::vector<std::array<int,2>> pickup(n,{-1,-1});using Q=std::tuple<U,int,int>;std::priority_queue<Q,std::vector<Q>,std::greater<Q>>\
    \ q;\n        d[s][horse[s]]=0;if(horse[s])pickup[s][1]=s;q.emplace(0,s,horse[s]);while(!q.empty()){auto[z,v,h]=q.top();q.pop();if(z!=d[v][h])continue;\n\
    \            for(auto[u,w]:g[v]){int next=h||horse[u];U cost=h?w/2:w;if(z<=inf-cost\
    \ && z+cost<d[u][next]){d[u][next]=z+cost;pickup[u][next]=h?pickup[v][1]:(horse[u]?u:-1);q.emplace(z+cost,u,next);}}}\n\
    \        std::vector<std::pair<U,int>> best(n);for(int v=0;v<n;++v){int h=d[v][1]<d[v][0];best[v]={d[v][h],pickup[v][h]};}return\
    \ best;};\n    auto x=walk(a),y=walk(b);std::optional<std::pair<U,int>> ans;for(int\
    \ v=0;v<n;++v){auto z=std::max(x[v].first,y[v].first);if(z!=inf && (!ans || z<ans->first)){int\
    \ shared=x[v].second;ans=std::pair{z,shared>=0 && shared==y[v].second?shared:v};}}return\
    \ ans;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/MountedStationRendezvous.hpp
  requiredBy:
  - tests/sequence_transport/official2_23.cpp
  - tests/sequence_transport/batch2_23.cpp
  timestamp: '2026-12-27 17:29:11+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/MountedStationRendezvous.hpp
layout: document
title: "\u6307\u5B9A\u9802\u70B9\u901A\u904E\u5F8C\u306B\u8FBA\u6642\u9593\u534A\u6E1B\
  \u3067\u304D\u308B\u4E8C\u59CB\u70B9\u306E\u6700\u65E9\u5408\u6D41"
---

## 問題

偶数時間の無向道路、乗馬できる駅、二人の出発駅がある。乗馬後の移動時間が半分となるとき、駅上で合流する最早時刻と合流駅を求める。

## API

`mounted_station_rendezvous(horse,edges,a,b)`。`horse` は 0/1 列。道路所要時間は非負の偶数。乗馬は任意・即時で、以降の全時間を半分にする。合流は駅上のみ、待機可。

## 計算量

時間 $O((N+M)\log(N+M))$、空間 $O(N+M)$。

## なぜ正しいか

徒歩・乗馬の二層で各人の最早到着時刻を求める。一駅に同じ馬を必要とする経路同士でも、両者が初めてその駅に着いた段階で、遅い方の到着時刻までに合流できる。このため共有馬を重複して使わない最適解が存在する。合流駅ごとに二人の到着時刻の大きい方を取り、その最小を選ぶ。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/MountedStationRendezvous.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto r=mounted_station_rendezvous({1,0,0},{{0,1,6},{1,2,4}},0,2);
    assert(r && r->first==4 && r->second==1);
}
~~~
{% endraw %}
