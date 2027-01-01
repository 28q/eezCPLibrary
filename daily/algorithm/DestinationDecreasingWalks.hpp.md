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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/DestinationDecreasingWalks.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DestinationDecreasingWalks.hpp
  bundledCode: "#line 2 \"daily/algorithm/DestinationDecreasingWalks.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/DestinationDecreasingWalks.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/DestinationDecreasingWalks.hpp\"\
    \n#include <functional>\n#include <numeric>\n#include <queue>\n#include <utility>\n\
    \nnamespace eez::daily {\nstruct DistanceWalkRoad{int u,v;std::uint32_t w;};\n\
    inline std::uint32_t destination_decreasing_walks(int n,std::span<const DistanceWalkRoad>\
    \ roads,int s,int t,std::uint32_t mod){\n    using namespace transport_detail;check(s>=0&&s<n&&t>=0&&t<n&&mod>0);\n\
    \    std::vector<std::vector<std::pair<int,std::uint32_t>>> g(n);\n    for(auto\
    \ [a,b,w]:roads){check(a>=0&&a<n&&b>=0&&b<n&&w>0);g[a].emplace_back(b,w);g[b].emplace_back(a,w);}\n\
    \    using P=std::pair<U,int>;std::priority_queue<P,std::vector<P>,std::greater<>>\
    \ q;\n    std::vector<U>d(n,std::numeric_limits<U>::max());d[t]=0;q.emplace(0,t);std::vector<int>\
    \ order;\n    while(!q.empty()){auto [x,u]=q.top();q.pop();if(x!=d[u])continue;order.push_back(u);\n\
    \        for(auto [v,w]:g[u])if(x+w<d[v]){d[v]=x+w;q.emplace(d[v],v);}}\n    std::vector<std::uint32_t>\
    \ ways(n);ways[t]=1%mod;\n    for(int u:order)for(auto [v,w]:g[u]){(void)w;if(d[v]<d[u])ways[u]=(U(ways[u])+ways[v])%mod;}\n\
    \    return ways[s];\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DestinationDecreasingWalks.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/DestinationDecreasingWalks.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <functional>\n#include <numeric>\n\
    #include <queue>\n#include <utility>\n\nnamespace eez::daily {\nstruct DistanceWalkRoad{int\
    \ u,v;std::uint32_t w;};\ninline std::uint32_t destination_decreasing_walks(int\
    \ n,std::span<const DistanceWalkRoad> roads,int s,int t,std::uint32_t mod){\n\
    \    using namespace transport_detail;check(s>=0&&s<n&&t>=0&&t<n&&mod>0);\n  \
    \  std::vector<std::vector<std::pair<int,std::uint32_t>>> g(n);\n    for(auto\
    \ [a,b,w]:roads){check(a>=0&&a<n&&b>=0&&b<n&&w>0);g[a].emplace_back(b,w);g[b].emplace_back(a,w);}\n\
    \    using P=std::pair<U,int>;std::priority_queue<P,std::vector<P>,std::greater<>>\
    \ q;\n    std::vector<U>d(n,std::numeric_limits<U>::max());d[t]=0;q.emplace(0,t);std::vector<int>\
    \ order;\n    while(!q.empty()){auto [x,u]=q.top();q.pop();if(x!=d[u])continue;order.push_back(u);\n\
    \        for(auto [v,w]:g[u])if(x+w<d[v]){d[v]=x+w;q.emplace(d[v],v);}}\n    std::vector<std::uint32_t>\
    \ ways(n);ways[t]=1%mod;\n    for(int u:order)for(auto [v,w]:g[u]){(void)w;if(d[v]<d[u])ways[u]=(U(ways[u])+ways[v])%mod;}\n\
    \    return ways[s];\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/DestinationDecreasingWalks.hpp
  requiredBy:
  - tests/sequence_transport/batch2_03.cpp
  - tests/sequence_transport/official2_03.cpp
  timestamp: '2026-12-27 02:25:53+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/DestinationDecreasingWalks.hpp
layout: document
title: "\u76EE\u7684\u5730\u307E\u3067\u306E\u6700\u77ED\u8DDD\u96E2\u304C\u6BCE\u56DE\
  \u7E2E\u3080\u7D4C\u8DEF\u6570"
---

## 問題

正重み無向交通網で終点への距離が単調減少する経路数。

## API

`destination_decreasing_walks(n,roads,s,t,mod)` の `DistanceWalkRoad{u,v,w}` は正重み無向辺。道を選ぶ順を区別し、多重辺も別々に数える。`s==t` の空路は1通り、未到達は0。法は正。

## 計算量

$O(N\log N+M\log M)$ 時間、$O(N+M)$ 領域。

## なぜ正しいか

終点までの最短距離で頂点を整列すると、使える向きの辺は全てより手前の頂点へ向く。よって始点距離のみを最適化する必要はなく、終点を1とする DAG 上の経路数 DP で数えられる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/DestinationDecreasingWalks.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<DistanceWalkRoad> e{{0,1,3},{1,2,1},{0,2,2}};
    assert(destination_decreasing_walks(3,e,0,2,100)==2);
}
~~~
{% endraw %}
