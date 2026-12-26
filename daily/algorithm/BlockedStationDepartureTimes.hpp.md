---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_11.cpp
    title: tests/sequence_transport/batch2_11.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_11.cpp
    title: tests/sequence_transport/official2_11.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/BlockedStationDepartureTimes.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BlockedStationDepartureTimes.hpp
  bundledCode: "#line 2 \"daily/algorithm/BlockedStationDepartureTimes.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/BlockedStationDepartureTimes.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/BlockedStationDepartureTimes.hpp\"\
    \n#include <functional>\n#include <optional>\n#include <queue>\n#include <utility>\n\
    \nnamespace eez::daily {\nstruct BlockedDepartureRoad{int a,b;std::uint32_t minutes;};\n\
    inline std::optional<std::uint64_t> blocked_station_departure_times(std::vector<std::vector<std::uint32_t>>\
    \ banned,\n    const std::vector<BlockedDepartureRoad>&roads,int src,int dest,std::uint32_t\
    \ begin=0){\n    using namespace transport_detail;int n=size(banned.size());check(src>=0&&src<n&&dest>=0&&dest<n);using\
    \ R=std::pair<U,U>;\n    std::vector<std::vector<R>>runs(n);for(int v=0;v<n;++v){auto&a=banned[v];std::sort(a.begin(),a.end());auto&r=runs[v];for(U\
    \ t:a){\n            if(r.empty()||r.back().second+1<t)r.emplace_back(t,t);else\
    \ r.back().second=std::max(r.back().second,t);}}\n    std::vector<std::vector<std::pair<int,std::uint32_t>>>g(n);for(auto\
    \ e:roads){check(e.a>=0&&e.a<n&&e.b>=0&&e.b<n);g[e.a].emplace_back(e.b,e.minutes);g[e.b].emplace_back(e.a,e.minutes);}\n\
    \    constexpr U hi=std::numeric_limits<U>::max();std::vector<U>d(n,hi);using\
    \ P=std::pair<U,int>;std::priority_queue<P,std::vector<P>,std::greater<P>>q;\n\
    \    d[src]=begin;q.emplace(begin,src);while(!q.empty()){auto[time,v]=q.top();q.pop();if(time!=d[v])continue;if(v==dest)return\
    \ time;\n        auto&r=runs[v];auto it=std::upper_bound(r.begin(),r.end(),R{time,hi});if(it!=r.begin()){--it;if(it->second>=time)time=it->second+1;}\n\
    \        for(auto[w,c]:g[v])if(time+c<d[w]){d[w]=time+c;q.emplace(d[w],w);}}\n\
    \    return std::nullopt;\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BlockedStationDepartureTimes.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/BlockedStationDepartureTimes.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <functional>\n#include <optional>\n\
    #include <queue>\n#include <utility>\n\nnamespace eez::daily {\nstruct BlockedDepartureRoad{int\
    \ a,b;std::uint32_t minutes;};\ninline std::optional<std::uint64_t> blocked_station_departure_times(std::vector<std::vector<std::uint32_t>>\
    \ banned,\n    const std::vector<BlockedDepartureRoad>&roads,int src,int dest,std::uint32_t\
    \ begin=0){\n    using namespace transport_detail;int n=size(banned.size());check(src>=0&&src<n&&dest>=0&&dest<n);using\
    \ R=std::pair<U,U>;\n    std::vector<std::vector<R>>runs(n);for(int v=0;v<n;++v){auto&a=banned[v];std::sort(a.begin(),a.end());auto&r=runs[v];for(U\
    \ t:a){\n            if(r.empty()||r.back().second+1<t)r.emplace_back(t,t);else\
    \ r.back().second=std::max(r.back().second,t);}}\n    std::vector<std::vector<std::pair<int,std::uint32_t>>>g(n);for(auto\
    \ e:roads){check(e.a>=0&&e.a<n&&e.b>=0&&e.b<n);g[e.a].emplace_back(e.b,e.minutes);g[e.b].emplace_back(e.a,e.minutes);}\n\
    \    constexpr U hi=std::numeric_limits<U>::max();std::vector<U>d(n,hi);using\
    \ P=std::pair<U,int>;std::priority_queue<P,std::vector<P>,std::greater<P>>q;\n\
    \    d[src]=begin;q.emplace(begin,src);while(!q.empty()){auto[time,v]=q.top();q.pop();if(time!=d[v])continue;if(v==dest)return\
    \ time;\n        auto&r=runs[v];auto it=std::upper_bound(r.begin(),r.end(),R{time,hi});if(it!=r.begin()){--it;if(it->second>=time)time=it->second+1;}\n\
    \        for(auto[w,c]:g[v])if(time+c<d[w]){d[w]=time+c;q.emplace(d[w],w);}}\n\
    \    return std::nullopt;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/BlockedStationDepartureTimes.hpp
  requiredBy:
  - tests/sequence_transport/batch2_11.cpp
  - tests/sequence_transport/official2_11.cpp
  timestamp: '2026-12-27 03:16:29+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/BlockedStationDepartureTimes.hpp
layout: document
title: "\u5404\u99C5\u3067\u767A\u8ECA\u3092\u7981\u3058\u308B\u96E2\u6563\u6642\u523B\
  \u3092\u907F\u3051\u3066\u6700\u65E9\u5230\u7740\u3059\u308B"
---

## 問題

都市ごとの有限個の発車禁止時刻と移動時間つき道路に対し、待機を許すときの最早到着時刻を求める。

## API

`blocked_station_departure_times(banned, roads, src, dest, begin=0)`。各駅の発禁時刻は任意順の `uint32_t` 列。道路は `BlockedDepartureRoad{a,b,minutes}`。終点到達時に待つ必要はない。0 時間道路も許す。

## 計算量

禁止時刻の総数 $B$、道路数 $M$、都市数 $N$ に対して時間 $O(B\log(B+2)+(N+M)\log(N+M+2)+N\log(B+2))$、空間 $O(N+M+B)$。

## なぜ正しいか

駅の連続する禁止時刻を閉区間にまとめる。到着が禁止区間の中ならその右端の次、そうでなければ今が最初の発車可能時刻。この関数は非減少で、早く着いた旅客は遅く着いた旅客の出発を再現できる。従って最早到着を確定する Dijkstra 法の各頂点で一回だけ区間を二分探索すればよい。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/BlockedStationDepartureTimes.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(blocked_station_departure_times({{0,1},{4},{}},{{0,1,2},{1,2,1}},0,2)==6);
}
~~~
{% endraw %}
