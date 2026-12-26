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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/RedundantCapitalExpressTrains.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RedundantCapitalExpressTrains.hpp
  bundledCode: "#line 2 \"daily/algorithm/RedundantCapitalExpressTrains.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/daily/algorithm/RedundantCapitalExpressTrains.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/RedundantCapitalExpressTrains.hpp\"\
    \n#include <functional>\n#include <queue>\n#include <utility>\n\nnamespace eez::daily\
    \ {\nstruct ExpressRoad{int a,b;std::uint32_t weight;};\ninline std::vector<int>\
    \ redundant_capital_express_trains(int n,const std::vector<ExpressRoad>&roads,const\
    \ std::vector<std::pair<int,std::uint32_t>>&trains,int capital){\n    using namespace\
    \ transport_detail;check(capital>=0&&capital<n);int k=size(trains.size());\n \
    \   std::vector<std::vector<std::pair<int,std::uint32_t>>>g(n);for(auto e:roads){check(e.a>=0&&e.a<n&&e.b>=0&&e.b<n&&e.weight);g[e.a].emplace_back(e.b,e.weight);g[e.b].emplace_back(e.a,e.weight);}\n\
    \    constexpr U hi=std::numeric_limits<U>::max();std::vector<U>d(n,hi);d[capital]=0;using\
    \ P=std::pair<U,int>;std::priority_queue<P,std::vector<P>,std::greater<P>>q;q.emplace(0,capital);\n\
    \    auto relax=[&](int v,U val){if(val<d[v]){d[v]=val;q.emplace(val,v);}};\n\
    \    for(auto[v,w]:trains){check(v>=0&&v<n);relax(v,w);}while(!q.empty()){auto[x,v]=q.top();q.pop();if(x!=d[v])continue;for(auto[u,w]:g[v])relax(u,x+w);}\n\
    \    std::vector<bool>covered(n);covered[capital]=true;for(auto[a,b,w]:roads){if(d[a]!=hi&&d[a]+w==d[b])covered[b]=true;if(d[b]!=hi&&d[b]+w==d[a])covered[a]=true;}\n\
    \    std::vector<int>removed;for(int i=0;i<k;++i){auto[v,w]=trains[i];if(!covered[v]&&w==d[v])covered[v]=true;else\
    \ removed.push_back(i);}return removed;\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RedundantCapitalExpressTrains.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/RedundantCapitalExpressTrains.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <functional>\n#include <queue>\n\
    #include <utility>\n\nnamespace eez::daily {\nstruct ExpressRoad{int a,b;std::uint32_t\
    \ weight;};\ninline std::vector<int> redundant_capital_express_trains(int n,const\
    \ std::vector<ExpressRoad>&roads,const std::vector<std::pair<int,std::uint32_t>>&trains,int\
    \ capital){\n    using namespace transport_detail;check(capital>=0&&capital<n);int\
    \ k=size(trains.size());\n    std::vector<std::vector<std::pair<int,std::uint32_t>>>g(n);for(auto\
    \ e:roads){check(e.a>=0&&e.a<n&&e.b>=0&&e.b<n&&e.weight);g[e.a].emplace_back(e.b,e.weight);g[e.b].emplace_back(e.a,e.weight);}\n\
    \    constexpr U hi=std::numeric_limits<U>::max();std::vector<U>d(n,hi);d[capital]=0;using\
    \ P=std::pair<U,int>;std::priority_queue<P,std::vector<P>,std::greater<P>>q;q.emplace(0,capital);\n\
    \    auto relax=[&](int v,U val){if(val<d[v]){d[v]=val;q.emplace(val,v);}};\n\
    \    for(auto[v,w]:trains){check(v>=0&&v<n);relax(v,w);}while(!q.empty()){auto[x,v]=q.top();q.pop();if(x!=d[v])continue;for(auto[u,w]:g[v])relax(u,x+w);}\n\
    \    std::vector<bool>covered(n);covered[capital]=true;for(auto[a,b,w]:roads){if(d[a]!=hi&&d[a]+w==d[b])covered[b]=true;if(d[b]!=hi&&d[b]+w==d[a])covered[a]=true;}\n\
    \    std::vector<int>removed;for(int i=0;i<k;++i){auto[v,w]=trains[i];if(!covered[v]&&w==d[v])covered[v]=true;else\
    \ removed.push_back(i);}return removed;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/RedundantCapitalExpressTrains.hpp
  requiredBy:
  - tests/sequence_transport/batch2_11.cpp
  - tests/sequence_transport/official2_11.cpp
  timestamp: '2026-12-27 03:16:29+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/RedundantCapitalExpressTrains.hpp
layout: document
title: "\u5168\u90FD\u5E02\u3078\u306E\u6700\u77ED\u8DDD\u96E2\u3092\u5909\u3048\u305A\
  \u53D6\u308A\u6B62\u3081\u3089\u308C\u308B\u9996\u90FD\u7279\u6025\u306E\u6700\u5927\
  \u96C6\u5408"
---

## 問題

通常の無向道路と首都発の特急候補がある。各都市への最短距離を保存したまま廃止可能な最多の特急IDを返す。

## API

`redundant_capital_express_trains(n, roads, trains, capital)`。一般道は `ExpressRoad{a,b,weight}`、**正**の重みの無向辺。首都からの特急 `(行先,料金)` は非負、同じ都市への複数便を許す。戻り値は廃止 ID（0 始まり、入力順）。

## 計算量

$M$ 道路、$K$ 特急に対して時間 $O(N+(M+K)\log(N+M+K))$、空間 $O(N+M+K)$。

## なぜ正しいか

特急だけでの距離を初期値に道路 Dijkstra を行う。より近い都市から通常の道路で最短距離を実現できる都市は特急不要。通常道路は正なので、この根拠を逆にたどると必ず距離が減って首都か特急必須都市に着く。それ以外の到達可能な非首都には同額最短の特急が少なくとも一本必要であり、その一本だけ残せば全距離を保つ。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/RedundantCapitalExpressTrains.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto a=redundant_capital_express_trains(3,{{1,2,2}},{{1,3},{2,5},{1,3}},0);
    assert((a==std::vector<int>{1,2}));
}
~~~
{% endraw %}
