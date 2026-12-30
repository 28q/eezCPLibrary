---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_19.cpp
    title: tests/sequence_transport/batch2_19.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_19.cpp
    title: tests/sequence_transport/official2_19.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/EnduranceLimitedRelayHorses.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EnduranceLimitedRelayHorses.hpp
  bundledCode: "#line 2 \"daily/algorithm/EnduranceLimitedRelayHorses.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/EnduranceLimitedRelayHorses.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/EnduranceLimitedRelayHorses.hpp\"\
    \n#include <optional>\n\nnamespace eez::daily {\nstruct RelayHorse{std::uint64_t\
    \ endurance;std::uint32_t speed;};\nstruct HorseRoad{int from,to;std::uint32_t\
    \ length;};\nclass EnduranceLimitedRelayHorses{\n    int n_;std::vector<std::vector<long\
    \ double>> at_;\npublic:\n    EnduranceLimitedRelayHorses(const std::vector<RelayHorse>&\
    \ horses,const std::vector<HorseRoad>& roads):n_(transport_detail::size(horses.size())),\n\
    \        at_(n_,std::vector<long double>(n_,std::numeric_limits<long double>::infinity())){\n\
    \        using namespace transport_detail;const U inf=std::numeric_limits<U>::max();std::vector<std::vector<U>>\
    \ dist(n_,std::vector<U>(n_,inf));\n        for(int i=0;i<n_;++i){check(horses[i].speed>0);dist[i][i]=0;}\n\
    \        for(auto[a,b,w]:roads){check(a>=0 && a<n_ && b>=0 && b<n_);dist[a][b]=std::min(dist[a][b],U(w));}\n\
    \        for(int k=0;k<n_;++k)for(int i=0;i<n_;++i)if(dist[i][k]!=inf)for(int\
    \ j=0;j<n_;++j)if(dist[k][j]!=inf)dist[i][j]=std::min(dist[i][j],dist[i][k]+dist[k][j]);\n\
    \        for(int i=0;i<n_;++i)for(int j=0;j<n_;++j)if(dist[i][j]!=inf && dist[i][j]<=horses[i].endurance)\n\
    \            at_[i][j]=static_cast<long double>(dist[i][j])/horses[i].speed;\n\
    \        for(int k=0;k<n_;++k)for(int i=0;i<n_;++i)for(int j=0;j<n_;++j)at_[i][j]=std::min(at_[i][j],at_[i][k]+at_[k][j]);\n\
    \    }\n    std::optional<long double> time(int a,int b)const{\n        transport_detail::check(a>=0\
    \ && a<n_ && b>=0 && b<n_);auto z=at_[a][b];if(z==std::numeric_limits<long double>::infinity())return\
    \ std::nullopt;return z;\n    }\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EnduranceLimitedRelayHorses.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/EnduranceLimitedRelayHorses.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <optional>\n\nnamespace eez::daily\
    \ {\nstruct RelayHorse{std::uint64_t endurance;std::uint32_t speed;};\nstruct\
    \ HorseRoad{int from,to;std::uint32_t length;};\nclass EnduranceLimitedRelayHorses{\n\
    \    int n_;std::vector<std::vector<long double>> at_;\npublic:\n    EnduranceLimitedRelayHorses(const\
    \ std::vector<RelayHorse>& horses,const std::vector<HorseRoad>& roads):n_(transport_detail::size(horses.size())),\n\
    \        at_(n_,std::vector<long double>(n_,std::numeric_limits<long double>::infinity())){\n\
    \        using namespace transport_detail;const U inf=std::numeric_limits<U>::max();std::vector<std::vector<U>>\
    \ dist(n_,std::vector<U>(n_,inf));\n        for(int i=0;i<n_;++i){check(horses[i].speed>0);dist[i][i]=0;}\n\
    \        for(auto[a,b,w]:roads){check(a>=0 && a<n_ && b>=0 && b<n_);dist[a][b]=std::min(dist[a][b],U(w));}\n\
    \        for(int k=0;k<n_;++k)for(int i=0;i<n_;++i)if(dist[i][k]!=inf)for(int\
    \ j=0;j<n_;++j)if(dist[k][j]!=inf)dist[i][j]=std::min(dist[i][j],dist[i][k]+dist[k][j]);\n\
    \        for(int i=0;i<n_;++i)for(int j=0;j<n_;++j)if(dist[i][j]!=inf && dist[i][j]<=horses[i].endurance)\n\
    \            at_[i][j]=static_cast<long double>(dist[i][j])/horses[i].speed;\n\
    \        for(int k=0;k<n_;++k)for(int i=0;i<n_;++i)for(int j=0;j<n_;++j)at_[i][j]=std::min(at_[i][j],at_[i][k]+at_[k][j]);\n\
    \    }\n    std::optional<long double> time(int a,int b)const{\n        transport_detail::check(a>=0\
    \ && a<n_ && b>=0 && b<n_);auto z=at_[a][b];if(z==std::numeric_limits<long double>::infinity())return\
    \ std::nullopt;return z;\n    }\n};\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/EnduranceLimitedRelayHorses.hpp
  requiredBy:
  - tests/sequence_transport/batch2_19.cpp
  - tests/sequence_transport/official2_19.cpp
  timestamp: '2026-12-27 03:32:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/EnduranceLimitedRelayHorses.hpp
layout: document
title: "\u9802\u70B9\u5225\u901F\u5EA6\u30FB\u6700\u5927\u8DDD\u96E2\u5236\u7D04\u4ED8\
  \u304D\u591A\u6BB5\u4E57\u63DB\u306E\u5168\u9802\u70B9\u5BFE\u6700\u77ED\u6642\u9593"
---

## 問題

各都市で異なる速度と持久距離の乗り物に交換できる。道路距離を消費しながら向かうときの、各出発地から目的地への最短所要時間を求める。

## API

`EnduranceLimitedRelayHorses(horses, roads)`。`RelayHorse{endurance,speed}`、有向 `HorseRoad{from,to,length}`。距離は `uint32_t`、持久距離は `uint64_t`、速度は正。`time(a,b)` は `optional<long double>`。

## 計算量

構築時間 $O(N^3+M)$、空間 $O(N^2)$。問い合わせ $O(1)$。

## なぜ正しいか

一頭を乗り続ける区間では速度一定なので、道路距離の最短路が最も速く限界距離にも有利。最短道路距離が馬の限界以内の都市対だけ、一頭で乗り切る有向辺を張れる。その時間グラフで再び全対最短路を取れば全ての乗換候補を含む。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/EnduranceLimitedRelayHorses.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    EnduranceLimitedRelayHorses h({{3,2},{5,1}},{{0,1,3}});
    assert(h.time(0,1)==1.5L && !h.time(1,0));
}
~~~
{% endraw %}
