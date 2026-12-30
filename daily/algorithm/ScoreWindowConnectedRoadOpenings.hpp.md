---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_38.cpp
    title: tests/sequence_transport/batch2_38.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_38.cpp
    title: tests/sequence_transport/official2_38.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ScoreWindowConnectedRoadOpenings.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ScoreWindowConnectedRoadOpenings.hpp
  bundledCode: "#line 2 \"daily/algorithm/ScoreWindowConnectedRoadOpenings.hpp\"\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ScoreWindowConnectedRoadOpenings.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/ScoreWindowConnectedRoadOpenings.hpp\"\
    \n#include <bit>\n#include <utility>\n\nnamespace eez::daily {\nstruct ScoreWindowConnectedRoadOpenings\
    \ {\n    struct Station{std::uint32_t low,high,gain;};\n    static std::uint64_t\
    \ count(const std::vector<Station>& stations,const std::vector<std::pair<int,int>>&\
    \ roads,std::uint64_t goal) {\n        using namespace transport_detail;int n=size(stations.size());if(n>20)throw\
    \ std::length_error(\"at most 20 stations\");\n        std::vector<unsigned>adj(n);for(auto\
    \ z:stations)check(z.low<=z.high);for(auto[u,v]:roads){check(u>=0&&u<n&&v>=0&&v<n);adj[u]|=1U<<v;adj[v]|=1U<<u;}\n\
    \        unsigned lim=1U<<n;std::vector<U>ways(lim),sum(lim);std::vector<unsigned>border(lim);for(int\
    \ v=0;v<n;++v)ways[1U<<v]=1;\n        U total=0;for(unsigned s=1;s<lim;++s){int\
    \ v=std::countr_zero(s);unsigned prev=s&(s-1);sum[s]=sum[prev]+stations[v].gain;border[s]=border[prev]|adj[v];\n\
    \            if(sum[s]==goal)total+=ways[s];\n            if(!ways[s]||sum[s]>goal)continue;\n\
    \            for(unsigned can=border[s]&~s;can;can&=can-1){int u=std::countr_zero(can);if(sum[s]>=stations[u].low&&sum[s]<=stations[u].high)ways[s|(1U<<u)]+=ways[s];}}\n\
    \        return total;\n    }\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ScoreWindowConnectedRoadOpenings.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ScoreWindowConnectedRoadOpenings.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <bit>\n#include <utility>\n\n\
    namespace eez::daily {\nstruct ScoreWindowConnectedRoadOpenings {\n    struct\
    \ Station{std::uint32_t low,high,gain;};\n    static std::uint64_t count(const\
    \ std::vector<Station>& stations,const std::vector<std::pair<int,int>>& roads,std::uint64_t\
    \ goal) {\n        using namespace transport_detail;int n=size(stations.size());if(n>20)throw\
    \ std::length_error(\"at most 20 stations\");\n        std::vector<unsigned>adj(n);for(auto\
    \ z:stations)check(z.low<=z.high);for(auto[u,v]:roads){check(u>=0&&u<n&&v>=0&&v<n);adj[u]|=1U<<v;adj[v]|=1U<<u;}\n\
    \        unsigned lim=1U<<n;std::vector<U>ways(lim),sum(lim);std::vector<unsigned>border(lim);for(int\
    \ v=0;v<n;++v)ways[1U<<v]=1;\n        U total=0;for(unsigned s=1;s<lim;++s){int\
    \ v=std::countr_zero(s);unsigned prev=s&(s-1);sum[s]=sum[prev]+stations[v].gain;border[s]=border[prev]|adj[v];\n\
    \            if(sum[s]==goal)total+=ways[s];\n            if(!ways[s]||sum[s]>goal)continue;\n\
    \            for(unsigned can=border[s]&~s;can;can&=can-1){int u=std::countr_zero(can);if(sum[s]>=stations[u].low&&sum[s]<=stations[u].high)ways[s|(1U<<u)]+=ways[s];}}\n\
    \        return total;\n    }\n};\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/ScoreWindowConnectedRoadOpenings.hpp
  requiredBy:
  - tests/sequence_transport/batch2_38.cpp
  - tests/sequence_transport/official2_38.cpp
  timestamp: '2026-12-28 17:18:14+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ScoreWindowConnectedRoadOpenings.hpp
layout: document
title: "\u63A5\u982D\u8F9E\u91CD\u307F\u548C\u304C\u8A31\u5BB9\u533A\u9593\u5185\u3068\
  \u306A\u308B\u9023\u7D50\u9802\u70B9\u8FFD\u52A0\u9806\u306E\u6570"
---

## 問題

各駅に得点と開設直前の許容得点区間がある。最初の駅は自由で、以降は既開設のどれかに隣接する駅を一つずつ開く。合計が目標となる異なる開設順序数を求める。

## API

`ScoreWindowConnectedRoadOpenings::count(stations,roads,goal)`。`Station{low,high,gain}` は非負。最初の一駅は窓条件を無視し、二駅目以降は既開設集合との隣接が必要。得点が目標に一致した時点で停止する非空順序を数える。$N\le20$、超過時は `length_error`。

## 計算量

時間 $O(N2^N+M)$、空間 $O(2^N+N)$。

## なぜ正しいか

集合内の得点和と外側の隣駅は集合だけで決まる。各一駅を開始順序として一通りずつ置き、現在の得点が窓に入る隣駅へ一つ増やす。順序の最後の駅は一意なので重複しない。得点が 0 の駅もあり得るため、目標に達しても延長可能な別順序を落とさない。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/ScoreWindowConnectedRoadOpenings.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    using R=ScoreWindowConnectedRoadOpenings;
    std::vector<R::Station> s{{0,3,1},{0,3,2}};
    std::vector<std::pair<int,int>> e{{0,1}};
    assert(R::count(s,e,3)==2);
}
~~~
{% endraw %}
