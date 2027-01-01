---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_03.cpp
    title: tests/sequence_transport/batch2_03.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_03.cpp
    title: tests/sequence_transport/official2_03.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ExactNearestBeaconPaint.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ExactNearestBeaconPaint.hpp
  bundledCode: "#line 2 \"daily/algorithm/ExactNearestBeaconPaint.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/ExactNearestBeaconPaint.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/ExactNearestBeaconPaint.hpp\"\
    \n#include <optional>\n#include <queue>\n#include <utility>\n\nnamespace eez::daily\
    \ {\ninline std::optional<std::vector<int>> exact_nearest_beacons(int n,std::span<const\
    \ std::pair<int,int>> roads,\n                                   std::span<const\
    \ std::pair<int,int>> requirements){\n    using namespace transport_detail;check(n>=0);std::vector<std::vector<int>>g(n);\n\
    \    for(auto [a,b]:roads){check(a>=0&&a<n&&b>=0&&b<n);g[a].push_back(b);g[b].push_back(a);}\n\
    \    auto bfs=[&](const std::vector<int>& seeds){std::vector<int>d(n,-1);std::queue<int>q;\n\
    \        for(int s:seeds){q.push(s);d[s]=0;}\n        while(!q.empty()){int u=q.front();q.pop();for(int\
    \ v:g[u])if(d[v]<0){d[v]=d[u]+1;q.push(v);}}\n        return d;};\n    std::vector<int>\
    \ black(n,1),seeds;\n    for(auto [s,k]:requirements){check(s>=0&&s<n&&k>=0);auto\
    \ d=bfs({s});\n        for(int i=0;i<n;++i)if(d[i]>=0&&d[i]<k)black[i]=0;}\n \
    \   for(int i=0;i<n;++i)if(black[i])seeds.push_back(i);\n    if(seeds.empty())return\
    \ {};\n    auto nearest=bfs(seeds);for(auto [s,k]:requirements)if(nearest[s]!=k)return\
    \ {};\n    return black;\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ExactNearestBeaconPaint.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ExactNearestBeaconPaint.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <optional>\n#include <queue>\n\
    #include <utility>\n\nnamespace eez::daily {\ninline std::optional<std::vector<int>>\
    \ exact_nearest_beacons(int n,std::span<const std::pair<int,int>> roads,\n   \
    \                                std::span<const std::pair<int,int>> requirements){\n\
    \    using namespace transport_detail;check(n>=0);std::vector<std::vector<int>>g(n);\n\
    \    for(auto [a,b]:roads){check(a>=0&&a<n&&b>=0&&b<n);g[a].push_back(b);g[b].push_back(a);}\n\
    \    auto bfs=[&](const std::vector<int>& seeds){std::vector<int>d(n,-1);std::queue<int>q;\n\
    \        for(int s:seeds){q.push(s);d[s]=0;}\n        while(!q.empty()){int u=q.front();q.pop();for(int\
    \ v:g[u])if(d[v]<0){d[v]=d[u]+1;q.push(v);}}\n        return d;};\n    std::vector<int>\
    \ black(n,1),seeds;\n    for(auto [s,k]:requirements){check(s>=0&&s<n&&k>=0);auto\
    \ d=bfs({s});\n        for(int i=0;i<n;++i)if(d[i]>=0&&d[i]<k)black[i]=0;}\n \
    \   for(int i=0;i<n;++i)if(black[i])seeds.push_back(i);\n    if(seeds.empty())return\
    \ {};\n    auto nearest=bfs(seeds);for(auto [s,k]:requirements)if(nearest[s]!=k)return\
    \ {};\n    return black;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/ExactNearestBeaconPaint.hpp
  requiredBy:
  - tests/sequence_transport/batch2_03.cpp
  - tests/sequence_transport/official2_03.cpp
  timestamp: '2026-12-27 02:25:53+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ExactNearestBeaconPaint.hpp
layout: document
title: "\u6307\u5B9A\u9802\u70B9\u96C6\u5408\u3078\u306E\u6700\u8FD1\u508D\u8DDD\u96E2\
  \u304C\u6307\u5B9A\u5024\u3068\u306A\u308B\u9ED2\u9802\u70B9\u96C6\u5408\u306E\u69CB\
  \u6210"
---

## 問題

道路網上の複数地点で最も近い黒い標識までの距離が指定値。可能なら配置を構成。

## API

`exact_nearest_beacons(n,edges,requirements)` は各頂点の黒標識の有無を0/1列で返す。`requirements` は `(観測駅,要求距離)` の組で非負。判定対象に少なくとも1個の黒標識が必要。矛盾なら `nullopt`。最大数の黒標識を置く解を返す。

## 計算量

要求数 $K$ に対し時間 $O((K+1)(N+M))$、領域 $O(N+M)$。

## なぜ正しいか

各要求距離より真に近い全頂点は白でなければならない。それ以外を全部黒にするのが、どの要求にも違反しない候補の中で最も黒が多い。この配置で要求距離ちょうどに黒がなければ、黒を減らしても達成できない。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/ExactNearestBeaconPaint.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<int,int>> e{{0,1},{1,2}}, req{{0,2}};
    assert(exact_nearest_beacons(3,e,req)==std::optional<std::vector<int>>({{0,0,1}}));
}
~~~
{% endraw %}
