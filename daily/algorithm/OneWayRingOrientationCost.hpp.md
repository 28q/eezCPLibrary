---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_34.cpp
    title: tests/sequence_transport/batch2_34.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_34.cpp
    title: tests/sequence_transport/official2_34.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/OneWayRingOrientationCost.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OneWayRingOrientationCost.hpp
  bundledCode: "#line 2 \"daily/algorithm/OneWayRingOrientationCost.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/OneWayRingOrientationCost.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/OneWayRingOrientationCost.hpp\"\
    \n#include <array>\n\nnamespace eez::daily {\nstruct OneWayRingOrientationCost\
    \ {\n    struct Road{int from,to;std::uint32_t cost;};struct Plan{std::uint64_t\
    \ cost=0;std::vector<int> reverse;};\n    static Plan minimum(int n,std::span<const\
    \ Road> roads){\n        using transport_detail::check;check(n>=3&&roads.size()==std::size_t(n));std::vector<std::array<int,2>>\
    \ adj(n);std::vector<int>deg(n);\n        for(int i=0;i<n;++i){auto e=roads[i];check(0<=e.from&&e.from<n&&0<=e.to&&e.to<n&&e.from!=e.to);for(int\
    \ x:{e.from,e.to}){check(deg[x]<2);adj[x][deg[x]++]=i;}}\n        for(int d:deg)check(d==2);\n\
    \        int u=0,prev=-1;Plan a,b;for(int i=0;i<n;++i){check(i==0||u!=0);int id=adj[u][0]==prev?adj[u][1]:adj[u][0];auto\
    \ e=roads[id];Plan& bad=e.from==u?b:a;\n            bad.cost+=e.cost;bad.reverse.push_back(id);u=e.from==u?e.to:e.from;prev=id;}\n\
    \        check(u==0);return a.cost<=b.cost?a:b;\n    }\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OneWayRingOrientationCost.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/OneWayRingOrientationCost.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <array>\n\nnamespace eez::daily\
    \ {\nstruct OneWayRingOrientationCost {\n    struct Road{int from,to;std::uint32_t\
    \ cost;};struct Plan{std::uint64_t cost=0;std::vector<int> reverse;};\n    static\
    \ Plan minimum(int n,std::span<const Road> roads){\n        using transport_detail::check;check(n>=3&&roads.size()==std::size_t(n));std::vector<std::array<int,2>>\
    \ adj(n);std::vector<int>deg(n);\n        for(int i=0;i<n;++i){auto e=roads[i];check(0<=e.from&&e.from<n&&0<=e.to&&e.to<n&&e.from!=e.to);for(int\
    \ x:{e.from,e.to}){check(deg[x]<2);adj[x][deg[x]++]=i;}}\n        for(int d:deg)check(d==2);\n\
    \        int u=0,prev=-1;Plan a,b;for(int i=0;i<n;++i){check(i==0||u!=0);int id=adj[u][0]==prev?adj[u][1]:adj[u][0];auto\
    \ e=roads[id];Plan& bad=e.from==u?b:a;\n            bad.cost+=e.cost;bad.reverse.push_back(id);u=e.from==u?e.to:e.from;prev=id;}\n\
    \        check(u==0);return a.cost<=b.cost?a:b;\n    }\n};\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/OneWayRingOrientationCost.hpp
  requiredBy:
  - tests/sequence_transport/official2_34.cpp
  - tests/sequence_transport/batch2_34.cpp
  timestamp: '2026-12-27 18:35:28+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/OneWayRingOrientationCost.hpp
layout: document
title: "\u5186\u74B0\u9053\u8DEF\u3092\u5F37\u9023\u7D50\u306B\u305D\u308D\u3048\u308B\
  \u6700\u5C11\u5411\u304D\u5909\u66F4\u8CBB"
---

## 問題

向きと反転費用を持つ道路が無向として一つの環をなす。任意の駅から任意の駅に進めるための最小反転費と辺番号を求める。

## API

`minimum(n, roads)`。各 `Road{from,to,cost}` の番号は入力順。無向にすると長さ三以上の単一の単純閉路であることを検査する。費用は非負。

## 計算量

時間・空間 $O(N)$。

## なぜ正しいか

環の各頂点が入辺と出辺をともに持つには、二本の辺が必ず一入一出になる。よって強連結な向き付けは時計回りと逆回りの二通りだけ。環を一周して二通りそれぞれで反転が必要な道路と費用を求めて比較する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/OneWayRingOrientationCost.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    using P=OneWayRingOrientationCost;std::vector<P::Road> e{{0,2,1},{0,1,5},{2,1,1}};
    assert(P::minimum(3,e).cost==2);
}
~~~
{% endraw %}
