---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_37.cpp
    title: tests/sequence_transport/batch2_37.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_37.cpp
    title: tests/sequence_transport/official2_37.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/LastDepartureTransitBlackout.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LastDepartureTransitBlackout.hpp
  bundledCode: "#line 2 \"daily/algorithm/LastDepartureTransitBlackout.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/LastDepartureTransitBlackout.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/LastDepartureTransitBlackout.hpp\"\
    \n#include <queue>\n#include <utility>\n\nnamespace eez::daily {\nstruct LastDepartureTransitBlackout\
    \ {\n    struct Road {int u,v;std::uint32_t bus,walk;};\n    static std::vector<std::int64_t>\
    \ times(int n,const std::vector<Road>& roads,int goal,std::int64_t deadline,std::int64_t\
    \ begin,std::int64_t end) {\n        using namespace transport_detail;check(n>0&&goal>=0&&goal<n&&deadline>=0&&begin>=0&&begin<end);\n\
    \        struct Link{int u;std::uint32_t b,w;};std::vector<std::vector<Link>>g(n);\n\
    \        for(auto [u,v,b,w]:roads){check(0<=u&&u<n&&0<=v&&v<n&&b>0&&w>0);g[u].push_back({v,b,w});g[v].push_back({u,b,w});}\n\
    \        std::vector<std::int64_t>d(n,-1);d[goal]=deadline;std::priority_queue<std::pair<std::int64_t,int>>q;q.emplace(deadline,goal);\n\
    \        while(!q.empty()){auto [t,v]=q.top();q.pop();if(d[v]!=t)continue;for(auto\
    \ [u,b,w]:g[v]){\n            auto start=t-b;if(start<end)start=std::min(t,begin)-b;start=std::max(start,t-w);if(start>d[u]){d[u]=start;q.emplace(start,u);}}}\n\
    \        return d;\n    }\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LastDepartureTransitBlackout.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/LastDepartureTransitBlackout.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <queue>\n#include <utility>\n\n\
    namespace eez::daily {\nstruct LastDepartureTransitBlackout {\n    struct Road\
    \ {int u,v;std::uint32_t bus,walk;};\n    static std::vector<std::int64_t> times(int\
    \ n,const std::vector<Road>& roads,int goal,std::int64_t deadline,std::int64_t\
    \ begin,std::int64_t end) {\n        using namespace transport_detail;check(n>0&&goal>=0&&goal<n&&deadline>=0&&begin>=0&&begin<end);\n\
    \        struct Link{int u;std::uint32_t b,w;};std::vector<std::vector<Link>>g(n);\n\
    \        for(auto [u,v,b,w]:roads){check(0<=u&&u<n&&0<=v&&v<n&&b>0&&w>0);g[u].push_back({v,b,w});g[v].push_back({u,b,w});}\n\
    \        std::vector<std::int64_t>d(n,-1);d[goal]=deadline;std::priority_queue<std::pair<std::int64_t,int>>q;q.emplace(deadline,goal);\n\
    \        while(!q.empty()){auto [t,v]=q.top();q.pop();if(d[v]!=t)continue;for(auto\
    \ [u,b,w]:g[v]){\n            auto start=t-b;if(start<end)start=std::min(t,begin)-b;start=std::max(start,t-w);if(start>d[u]){d[u]=start;q.emplace(start,u);}}}\n\
    \        return d;\n    }\n};\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/LastDepartureTransitBlackout.hpp
  requiredBy:
  - tests/sequence_transport/official2_37.cpp
  - tests/sequence_transport/batch2_37.cpp
  timestamp: '2026-12-28 17:18:14+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/LastDepartureTransitBlackout.hpp
layout: document
title: "\u5171\u901A\u6642\u9593\u5E2F\u306E\u4F7F\u7528\u7981\u6B62\u4ED8\u304D\u8FBA\
  \u3068\u901A\u5E38\u8FBA\u306B\u3088\u308B\u6700\u9045\u51FA\u767A\u6642\u523B"
---

## 問題

道路ごとにバスと徒歩の所要時間がある。共通の休止時間帯にバスに乗らず、指定の締切までに着く最も遅い出発時刻を求める。

## API

`LastDepartureTransitBlackout::times(n,roads,goal,deadline,begin,end)` は駅別時刻列を返す。`Road{u,v,bus,walk}` は無向、所要時間は正の `uint32_t`。$0\le begin<end$。バスは `begin` ちょうどに下車、`end` ちょうどに乗車できる。

## 計算量

時間 $O((N+M)\log(N+M))$、空間 $O(N+M)$。

## なぜ正しいか

隣駅への到着限界を $t$ とすると徒歩の最遅出発は $t-w$。バス時間を $b$ とし、$t-b$ が休止終了以後ならその時刻、そうでなければ $\min(t,begin)-b$ が最遅。両者の最大は $t$ について単調かつ $t$ 以下なので、終点からの最大優先度探索で最遅時刻を確定できる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/LastDepartureTransitBlackout.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    using P=LastDepartureTransitBlackout;
    std::vector<P::Road> r{{0,1,2,6}};
    auto t=P::times(2,r,1,7,3,6);
    assert(t[0]==1 && t[1]==7);
}
~~~
{% endraw %}
