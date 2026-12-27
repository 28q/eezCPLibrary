---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_33.cpp
    title: tests/sequence_transport/batch2_33.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_33.cpp
    title: tests/sequence_transport/official2_33.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/BackwardTimeFlightArrivals.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BackwardTimeFlightArrivals.hpp
  bundledCode: "#line 2 \"daily/algorithm/BackwardTimeFlightArrivals.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/BackwardTimeFlightArrivals.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/BackwardTimeFlightArrivals.hpp\"\
    \n#include <optional>\n\nnamespace eez::daily {\nstruct BackwardTimeFlightArrivals\
    \ {\n    using Time=std::uint32_t;struct Flight{int from;Time depart;int to;Time\
    \ arrive;};\n    static std::vector<std::optional<Time>> earliest(std::span<const\
    \ Time> lag,std::span<const Flight> flights,int s,Time start){\n        using\
    \ namespace transport_detail;int n=size(lag.size());check(0<=s&&s<n);std::vector<std::vector<Flight>>g(n);\n\
    \        for(auto f:flights){check(0<=f.from&&f.from<n&&0<=f.to&&f.to<n);g[f.from].push_back(f);}for(auto&r:g)std::sort(r.begin(),r.end(),[](auto\
    \ x,auto y){return x.depart<y.depart;});\n        std::vector<std::optional<Time>>\
    \ a(n);std::vector<U> ready(n,std::numeric_limits<U>::max());std::vector<int>q{s};ready[s]=start;a[s]=start;\n\
    \        for(std::size_t i=0;i<q.size();++i){int u=q[i];auto&r=g[u];while(!r.empty()&&r.back().depart>=ready[u]){\n\
    \                auto f=r.back();r.pop_back();int v=f.to;if(!a[v]||f.arrive<*a[v])a[v]=f.arrive;\n\
    \                U threshold=U(f.arrive)+lag[v];if(threshold<ready[v]){ready[v]=threshold;q.push_back(v);}}}\n\
    \        return a;\n    }\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BackwardTimeFlightArrivals.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/BackwardTimeFlightArrivals.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <optional>\n\nnamespace eez::daily\
    \ {\nstruct BackwardTimeFlightArrivals {\n    using Time=std::uint32_t;struct\
    \ Flight{int from;Time depart;int to;Time arrive;};\n    static std::vector<std::optional<Time>>\
    \ earliest(std::span<const Time> lag,std::span<const Flight> flights,int s,Time\
    \ start){\n        using namespace transport_detail;int n=size(lag.size());check(0<=s&&s<n);std::vector<std::vector<Flight>>g(n);\n\
    \        for(auto f:flights){check(0<=f.from&&f.from<n&&0<=f.to&&f.to<n);g[f.from].push_back(f);}for(auto&r:g)std::sort(r.begin(),r.end(),[](auto\
    \ x,auto y){return x.depart<y.depart;});\n        std::vector<std::optional<Time>>\
    \ a(n);std::vector<U> ready(n,std::numeric_limits<U>::max());std::vector<int>q{s};ready[s]=start;a[s]=start;\n\
    \        for(std::size_t i=0;i<q.size();++i){int u=q[i];auto&r=g[u];while(!r.empty()&&r.back().depart>=ready[u]){\n\
    \                auto f=r.back();r.pop_back();int v=f.to;if(!a[v]||f.arrive<*a[v])a[v]=f.arrive;\n\
    \                U threshold=U(f.arrive)+lag[v];if(threshold<ready[v]){ready[v]=threshold;q.push_back(v);}}}\n\
    \        return a;\n    }\n};\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/BackwardTimeFlightArrivals.hpp
  requiredBy:
  - tests/sequence_transport/batch2_33.cpp
  - tests/sequence_transport/official2_33.cpp
  timestamp: '2026-12-27 18:35:28+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/BackwardTimeFlightArrivals.hpp
layout: document
title: "\u5230\u7740\u304C\u51FA\u767A\u3088\u308A\u904E\u53BB\u3067\u3082\u3088\u3044\
  \u822A\u7A7A\u5238\u306E\u6700\u65E9\u5230\u7740"
---

## 問題

発着時刻つきの便と各駅の最短乗換時間が与えられる。到着時刻が出発より早い便も使えるとき、指定駅から各駅に到着可能な最も早い時刻を求める。

## API

`earliest(layover, flights, s, start)`。時刻は非負の `uint32_t`。`Flight{from, depart, to, arrive}` で `arrive < depart` も可。出発地点では開始時刻に整備待ちなしで乗れ、再訪後は通常の乗換時間を守る。

## 計算量

駅数 $N$、便数 $M$ として時間 $O(N+M\log M)$、空間 $O(N+M)$。

## なぜ正しいか

一つの空港で早く準備できるほど使える出発便の集合が広がる。各駅の便を時刻順に整理し、新しく使えるようになった便だけを後ろから処理する。過去へ戻る便で準備時刻が改善したら、その空港を再びキューに入れる。各便は一度だけ調べられる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/BackwardTimeFlightArrivals.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    using P=BackwardTimeFlightArrivals;std::vector<std::uint32_t> lay{100,1,5};std::vector<P::Flight> f{{0,0,1,10},{1,11,1,0},{1,1,2,20}};
    auto a=P::earliest(lay,f,0,0);assert(a[1]==0 && a[2]==20);
}
~~~
{% endraw %}
