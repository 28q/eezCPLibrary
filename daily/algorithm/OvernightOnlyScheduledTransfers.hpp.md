---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_39.cpp
    title: tests/sequence_transport/batch2_39.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_39.cpp
    title: tests/sequence_transport/official2_39.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/OvernightOnlyScheduledTransfers.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OvernightOnlyScheduledTransfers.hpp
  bundledCode: "#line 2 \"daily/algorithm/OvernightOnlyScheduledTransfers.hpp\"\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/OvernightOnlyScheduledTransfers.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/OvernightOnlyScheduledTransfers.hpp\"\
    \n#include <queue>\n#include <tuple>\n#include <functional>\n#include <optional>\n\
    \nnamespace eez::daily {\nstruct OvernightOnlyScheduledTransfers {\n    struct\
    \ Trip{int u,v,departure,duration;};\n    static std::optional<int> minimum(int\
    \ n,const std::vector<Trip>& trips,int s,int t) {\n        using namespace transport_detail;check(n>0&&s>=0&&s<n&&t>=0&&t<n);struct\
    \ Ride{int to,dep,arr;};std::vector<std::vector<Ride>>g(n);\n        for(auto\
    \ [u,v,depart,duration]:trips){check(u>=0&&u<n&&v>=0&&v<n&&depart>=0&&depart<=24&&duration>0);int\
    \ phase=(depart+6)%24;\n            if(phase<=12&&duration<=12-phase)g[u].push_back({v,phase,phase+duration});}\n\
    \        using Label=std::pair<int,int>;using State=std::tuple<int,int,int>;std::vector<std::optional<Label>>best(n);\n\
    \        std::priority_queue<State,std::vector<State>,std::greater<State>>q;q.emplace(0,0,s);best[s]=Label{0,0};\n\
    \        while(!q.empty()){auto [nights,clock,u]=q.top();q.pop();if(*best[u]!=Label{nights,clock})continue;if(u==t)return\
    \ nights;\n            for(auto [v,dep,arr]:g[u]){Label x{nights+(dep<clock),arr};if(!best[v]||x<*best[v]){best[v]=x;q.emplace(x.first,x.second,v);}}}\n\
    \        return std::nullopt;\n    }\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OvernightOnlyScheduledTransfers.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/OvernightOnlyScheduledTransfers.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <queue>\n#include <tuple>\n#include\
    \ <functional>\n#include <optional>\n\nnamespace eez::daily {\nstruct OvernightOnlyScheduledTransfers\
    \ {\n    struct Trip{int u,v,departure,duration;};\n    static std::optional<int>\
    \ minimum(int n,const std::vector<Trip>& trips,int s,int t) {\n        using namespace\
    \ transport_detail;check(n>0&&s>=0&&s<n&&t>=0&&t<n);struct Ride{int to,dep,arr;};std::vector<std::vector<Ride>>g(n);\n\
    \        for(auto [u,v,depart,duration]:trips){check(u>=0&&u<n&&v>=0&&v<n&&depart>=0&&depart<=24&&duration>0);int\
    \ phase=(depart+6)%24;\n            if(phase<=12&&duration<=12-phase)g[u].push_back({v,phase,phase+duration});}\n\
    \        using Label=std::pair<int,int>;using State=std::tuple<int,int,int>;std::vector<std::optional<Label>>best(n);\n\
    \        std::priority_queue<State,std::vector<State>,std::greater<State>>q;q.emplace(0,0,s);best[s]=Label{0,0};\n\
    \        while(!q.empty()){auto [nights,clock,u]=q.top();q.pop();if(*best[u]!=Label{nights,clock})continue;if(u==t)return\
    \ nights;\n            for(auto [v,dep,arr]:g[u]){Label x{nights+(dep<clock),arr};if(!best[v]||x<*best[v]){best[v]=x;q.emplace(x.first,x.second,v);}}}\n\
    \        return std::nullopt;\n    }\n};\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/OvernightOnlyScheduledTransfers.hpp
  requiredBy:
  - tests/sequence_transport/batch2_39.cpp
  - tests/sequence_transport/official2_39.cpp
  timestamp: '2026-12-28 17:18:14+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/OvernightOnlyScheduledTransfers.hpp
layout: document
title: "\u591C\u9593\u306E\u307F\u306E\u5468\u671F\u6642\u523B\u4ED8\u304D\u8FBA\u3092\
  \u901A\u308B\u6700\u5C11\u5468\u671F\u8DE8\u304E\u6570"
---

## 問題

毎日繰り返す時刻表で、夕方から翌朝までに完結する便だけを利用する。指定駅間を結ぶとき、駅で昼間を越して次の夜を待つ回数の最小値を求める。

## API

`OvernightOnlyScheduledTransfers::minimum(n,trips,s,t)`。`Trip{u,v,departure,duration}` は毎日の有向便で、時刻は整数時（0..24）、所要は正。18 時から翌 6 時までに乗降できる便のみ使用し、最初の日の 18 時から駅にいる。

## 計算量

時間 $O((N+M)\log(N+M))$、空間 $O(N+M)$。一日を固定の 24 時間として扱う。

## なぜ正しいか

夜の開始を位相 0、翌朝を位相 12 に置く。夜間に完結する便だけを残し、駅・到着位相を状態とする。便の出発位相を過ぎていれば次夜まで 1 回待ち、それ以外は同じ夜に乗れる。各駅で（待った回数、到着位相）の辞書順最小だけを残す。早い到着は待つことで遅い到着を再現できるため、優先度付き探索で終点の最小待機回数が得られる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/OvernightOnlyScheduledTransfers.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    using A=OvernightOnlyScheduledTransfers;
    std::vector<A::Trip> e{{0,1,22,3},{1,2,23,2}};
    assert(A::minimum(3,e,0,2)==1);
}
~~~
{% endraw %}
