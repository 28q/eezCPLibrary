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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/MandatoryShortestRoadDiscounts.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MandatoryShortestRoadDiscounts.hpp
  bundledCode: "#line 2 \"daily/algorithm/MandatoryShortestRoadDiscounts.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/daily/algorithm/MandatoryShortestRoadDiscounts.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/MandatoryShortestRoadDiscounts.hpp\"\
    \n#include <functional>\n#include <optional>\n#include <queue>\n#include <utility>\n\
    \nnamespace eez::daily {\nstruct MandatoryRoad{int from,to;std::uint32_t weight;};\n\
    struct MandatoryRoadClass{bool required=false;std::optional<std::uint32_t>discount;};\n\
    inline std::vector<MandatoryRoadClass> mandatory_shortest_road_discounts(int n,const\
    \ std::vector<MandatoryRoad>&road,int s,int t){\n    using namespace transport_detail;check(s>=0&&s<n&&t>=0&&t<n);size(road.size());using\
    \ E=std::pair<int,std::uint32_t>;\n    std::vector<std::vector<E>>g(n),rev(n);for(auto\
    \ e:road){check(e.from>=0&&e.from<n&&e.to>=0&&e.to<n&&e.weight);g[e.from].emplace_back(e.to,e.weight);rev[e.to].emplace_back(e.from,e.weight);}\n\
    \    constexpr U hi=std::numeric_limits<U>::max();using P=std::pair<U,int>;auto\
    \ shortest=[&](auto&graph,int src){\n        std::vector<U>d(n,hi);std::priority_queue<P,std::vector<P>,std::greater<P>>q;d[src]=0;q.emplace(0,src);\n\
    \        while(!q.empty()){auto[x,v]=q.top();q.pop();if(x!=d[v])continue;for(auto[w,c]:graph[v])if(x+c<d[w]){d[w]=x+c;q.emplace(d[w],w);}}return\
    \ d;};\n    auto d=shortest(g,s),h=shortest(rev,t);std::vector<MandatoryRoadClass>r(road.size());if(d[t]==hi)return\
    \ r;\n    std::vector<U>x=d;std::sort(x.begin(),x.end());x.erase(std::unique(x.begin(),x.end()),x.end());std::vector<int>level(n),diff(x.size());\n\
    \    for(int v=0;v<n;++v)level[v]=static_cast<int>(std::lower_bound(x.begin(),x.end(),d[v])-x.begin());\n\
    \    for(auto e:road)if(d[e.from]!=hi&&h[e.to]!=hi&&d[e.from]+e.weight+h[e.to]==d[t]){++diff[level[e.from]];--diff[level[e.to]];}\n\
    \    for(std::size_t i=1;i<diff.size();++i)diff[i]+=diff[i-1];\n    for(std::size_t\
    \ i=0;i<road.size();++i){auto e=road[i];if(d[e.from]==hi||h[e.to]==hi)continue;U\
    \ via=d[e.from]+e.weight+h[e.to];\n        if(via==d[t]&&diff[level[e.from]]==1){r[i].required=true;continue;}\n\
    \        U cut=via-d[t]+1;if(cut<e.weight)r[i].discount=static_cast<std::uint32_t>(cut);}\n\
    \    return r;\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MandatoryShortestRoadDiscounts.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/MandatoryShortestRoadDiscounts.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <functional>\n#include <optional>\n\
    #include <queue>\n#include <utility>\n\nnamespace eez::daily {\nstruct MandatoryRoad{int\
    \ from,to;std::uint32_t weight;};\nstruct MandatoryRoadClass{bool required=false;std::optional<std::uint32_t>discount;};\n\
    inline std::vector<MandatoryRoadClass> mandatory_shortest_road_discounts(int n,const\
    \ std::vector<MandatoryRoad>&road,int s,int t){\n    using namespace transport_detail;check(s>=0&&s<n&&t>=0&&t<n);size(road.size());using\
    \ E=std::pair<int,std::uint32_t>;\n    std::vector<std::vector<E>>g(n),rev(n);for(auto\
    \ e:road){check(e.from>=0&&e.from<n&&e.to>=0&&e.to<n&&e.weight);g[e.from].emplace_back(e.to,e.weight);rev[e.to].emplace_back(e.from,e.weight);}\n\
    \    constexpr U hi=std::numeric_limits<U>::max();using P=std::pair<U,int>;auto\
    \ shortest=[&](auto&graph,int src){\n        std::vector<U>d(n,hi);std::priority_queue<P,std::vector<P>,std::greater<P>>q;d[src]=0;q.emplace(0,src);\n\
    \        while(!q.empty()){auto[x,v]=q.top();q.pop();if(x!=d[v])continue;for(auto[w,c]:graph[v])if(x+c<d[w]){d[w]=x+c;q.emplace(d[w],w);}}return\
    \ d;};\n    auto d=shortest(g,s),h=shortest(rev,t);std::vector<MandatoryRoadClass>r(road.size());if(d[t]==hi)return\
    \ r;\n    std::vector<U>x=d;std::sort(x.begin(),x.end());x.erase(std::unique(x.begin(),x.end()),x.end());std::vector<int>level(n),diff(x.size());\n\
    \    for(int v=0;v<n;++v)level[v]=static_cast<int>(std::lower_bound(x.begin(),x.end(),d[v])-x.begin());\n\
    \    for(auto e:road)if(d[e.from]!=hi&&h[e.to]!=hi&&d[e.from]+e.weight+h[e.to]==d[t]){++diff[level[e.from]];--diff[level[e.to]];}\n\
    \    for(std::size_t i=1;i<diff.size();++i)diff[i]+=diff[i-1];\n    for(std::size_t\
    \ i=0;i<road.size();++i){auto e=road[i];if(d[e.from]==hi||h[e.to]==hi)continue;U\
    \ via=d[e.from]+e.weight+h[e.to];\n        if(via==d[t]&&diff[level[e.from]]==1){r[i].required=true;continue;}\n\
    \        U cut=via-d[t]+1;if(cut<e.weight)r[i].discount=static_cast<std::uint32_t>(cut);}\n\
    \    return r;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/MandatoryShortestRoadDiscounts.hpp
  requiredBy:
  - tests/sequence_transport/batch2_11.cpp
  - tests/sequence_transport/official2_11.cpp
  timestamp: '2026-12-27 03:16:29+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/MandatoryShortestRoadDiscounts.hpp
layout: document
title: "\u5FC5\u9808\u306E\u6700\u77ED\u8DEF\u8FBA\u3068\u8CBB\u7528\u3092\u4E0B\u3052\
  \u308C\u3070\u5FC5\u9808\u306B\u3067\u304D\u308B\u8FBA\u3092\u5206\u985E\u3059\u308B"
---

## 問題

正の有向道路グラフで各辺を、全最短旅程が必ず通る、その辺だけ値下げすれば必須にできる、どちらでもない、に分ける。

## API

`mandatory_shortest_road_discounts(n, roads, s, t)`。`MandatoryRoad{from,to,weight}` は正の `uint32_t`、値下げ後も 1 以上。各辺に `MandatoryRoadClass{required,discount}` を返す。`discount` は新たに必須にできる時だけ値を持つ。到達不能なら全辺が不可。乱数・経路数の剰余比較を使わない。

## 計算量

$N$ 頂点、$M$ 辺で時間 $O((N+M)\log(N+M))$、空間 $O(N+M)$。

## なぜ正しいか

始点距離 $d$ と終点までの距離 $h$ を求め、$d_u+w+h_v=D$ の辺だけを残す。各最短路は始点距離の各中間レベルをちょうど一度横切る。辺 $u\to v$ は区間 $(d_u,d_v)$ を横切る。他の最短路用の辺も $d_u$ のすぐ右を横切れば、その辺を使う最短路はこの辺を使えない。従ってそのレベルの被覆数が 1 かどうかで必須性が厳密に分かる。必須でない辺を必須にするには、最短距離 $D$ より真に短くする最小の値下げ $d_u+w+h_v-D+1$ が正の重みを残せばよい。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/MandatoryShortestRoadDiscounts.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto a=mandatory_shortest_road_discounts(3,{{0,1,2},{1,2,2},{0,2,6}},0,2);
    assert(a[0].required && a[2].discount==3);
}
~~~
{% endraw %}
