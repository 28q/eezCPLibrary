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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SubdividedRoadBudget.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SubdividedRoadBudget.hpp
  bundledCode: "#line 2 \"daily/algorithm/SubdividedRoadBudget.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/SubdividedRoadBudget.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/SubdividedRoadBudget.hpp\"\
    \n#include <functional>\n#include <queue>\n#include <utility>\n\nnamespace eez::daily\
    \ {\nstruct SubdividedRoad {int u,v;std::uint32_t stops;};\ninline std::uint64_t\
    \ subdivided_road_budget(int n,std::span<const SubdividedRoad> roads,int s,std::uint64_t\
    \ budget){\n    using namespace transport_detail;check(s>=0&&s<n);size(roads.size());\n\
    \    std::vector<std::vector<std::pair<int,U>>> adj(n);\n    for(auto [u,v,k]:roads){check(u>=0&&u<n&&v>=0&&v<n&&u!=v);adj[u].emplace_back(v,U(k)+1);adj[v].emplace_back(u,U(k)+1);}\n\
    \    constexpr U inf=std::numeric_limits<U>::max();using P=std::pair<U,int>;\n\
    \    std::priority_queue<P,std::vector<P>,std::greater<>> q;std::vector<U>d(n,inf);d[s]=0;q.emplace(0,s);\n\
    \    while(!q.empty()){auto [x,u]=q.top();q.pop();if(x!=d[u])continue;\n     \
    \   for(auto [v,w]:adj[u])if(x+w<d[v]){d[v]=x+w;q.emplace(d[v],v);}}\n    U count=0;for(U\
    \ x:d)count+=x!=inf&&x<=budget;\n    for(auto [u,v,k]:roads){\n        auto reach=[&](int\
    \ i)->U{return d[i]!=inf&&d[i]<=budget?std::min<U>(k,budget-d[i]):0;};\n     \
    \   count+=std::min<U>(k,reach(u)+reach(v));\n    }return count;\n}\n} // namespace\
    \ eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SubdividedRoadBudget.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/SubdividedRoadBudget.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <functional>\n#include <queue>\n\
    #include <utility>\n\nnamespace eez::daily {\nstruct SubdividedRoad {int u,v;std::uint32_t\
    \ stops;};\ninline std::uint64_t subdivided_road_budget(int n,std::span<const\
    \ SubdividedRoad> roads,int s,std::uint64_t budget){\n    using namespace transport_detail;check(s>=0&&s<n);size(roads.size());\n\
    \    std::vector<std::vector<std::pair<int,U>>> adj(n);\n    for(auto [u,v,k]:roads){check(u>=0&&u<n&&v>=0&&v<n&&u!=v);adj[u].emplace_back(v,U(k)+1);adj[v].emplace_back(u,U(k)+1);}\n\
    \    constexpr U inf=std::numeric_limits<U>::max();using P=std::pair<U,int>;\n\
    \    std::priority_queue<P,std::vector<P>,std::greater<>> q;std::vector<U>d(n,inf);d[s]=0;q.emplace(0,s);\n\
    \    while(!q.empty()){auto [x,u]=q.top();q.pop();if(x!=d[u])continue;\n     \
    \   for(auto [v,w]:adj[u])if(x+w<d[v]){d[v]=x+w;q.emplace(d[v],v);}}\n    U count=0;for(U\
    \ x:d)count+=x!=inf&&x<=budget;\n    for(auto [u,v,k]:roads){\n        auto reach=[&](int\
    \ i)->U{return d[i]!=inf&&d[i]<=budget?std::min<U>(k,budget-d[i]):0;};\n     \
    \   count+=std::min<U>(k,reach(u)+reach(v));\n    }return count;\n}\n} // namespace\
    \ eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/SubdividedRoadBudget.hpp
  requiredBy:
  - tests/sequence_transport/official2_03.cpp
  - tests/sequence_transport/batch2_03.cpp
  timestamp: '2026-12-27 02:25:53+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SubdividedRoadBudget.hpp
layout: document
title: "\u8FBA\u3054\u3068\u306E\u5206\u5272\u70B9\u6570\u304C\u5927\u304D\u3044\u30B0\
  \u30E9\u30D5\u306E\u6B69\u6570\u5236\u9650\u5185\u5230\u9054\u9802\u70B9\u6570"
---

## 問題

各無向辺の途中に指定個数の停留所を挿入。一定歩数で到達できる元駅と中間駅の総数。

## API

`subdivided_road_budget(n,roads,s,budget)` の各 `SubdividedRoad{u,v,stops}` は、元の2駅の間に `stops` 個の新駅が直列に入ることを表す。道路ごとの新駅は別々。多重辺可。戻り値は非負64ビットの到達地点数。

## 計算量

$O(N+M\log M)$ 時間、$O(N+M)$ 領域。挿入駅数や歩数の大きさには依存しない。

## なぜ正しいか

元の都市だけからなるグラフで1本の重みを挿入駅数+1にすると元駅への距離は変わらない。各辺内部は両端の残り歩数でそれぞれ到達する接頭部・接尾部の和集合なので、その駅数と到達長合計の小さい方だけを足せばよい。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/SubdividedRoadBudget.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<SubdividedRoad> e{{0,1,10},{0,2,1},{1,2,2}};
    assert(subdivided_road_budget(3,e,0,6)==13);
}
~~~
{% endraw %}
