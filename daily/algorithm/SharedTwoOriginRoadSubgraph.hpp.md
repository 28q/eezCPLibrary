---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_19.cpp
    title: tests/sequence_transport/batch2_19.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_19.cpp
    title: tests/sequence_transport/official2_19.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SharedTwoOriginRoadSubgraph.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SharedTwoOriginRoadSubgraph.hpp
  bundledCode: "#line 2 \"daily/algorithm/SharedTwoOriginRoadSubgraph.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/SharedTwoOriginRoadSubgraph.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/SharedTwoOriginRoadSubgraph.hpp\"\
    \n#include <functional>\n#include <optional>\n#include <queue>\n#include <utility>\n\
    \nnamespace eez::daily {\nstruct PurchasedRouteArc{int from,to;std::uint32_t cost;};\n\
    inline std::optional<std::pair<std::uint64_t,int>> shared_two_origin_road_subgraph(int\
    \ n,const std::vector<PurchasedRouteArc>& roads,int s,int t,int goal){\n    using\
    \ namespace transport_detail;check(s>=0 && s<n && t>=0 && t<n && goal>=0 && goal<n);using\
    \ E=std::pair<int,std::uint32_t>;\n    std::vector<std::vector<E>> forw(n),rev(n);for(auto[a,b,c]:roads){check(a>=0\
    \ && a<n && b>=0 && b<n);forw[a].emplace_back(b,c);rev[b].emplace_back(a,c);}\n\
    \    const U inf=std::numeric_limits<U>::max();auto run=[&](int start,const auto&\
    \ g){std::vector<U> d(n,inf);using Q=std::pair<U,int>;std::priority_queue<Q,std::vector<Q>,std::greater<Q>>\
    \ q;\n        d[start]=0;q.emplace(0,start);while(!q.empty()){auto [x,v]=q.top();q.pop();if(d[v]!=x)continue;for(auto[u,w]:g[v])if(x+w<d[u]){d[u]=x+w;q.emplace(d[u],u);}}\n\
    \        return d;};\n    auto a=run(s,forw),b=run(t,forw),c=run(goal,rev);std::optional<std::pair<U,int>>\
    \ ans;\n    for(int v=0;v<n;++v)if(a[v]!=inf && b[v]!=inf && c[v]!=inf && a[v]<=inf-b[v]\
    \ && a[v]+b[v]<=inf-c[v]){\n        std::pair<U,int> candidate{a[v]+b[v]+c[v],v};if(!ans\
    \ || candidate<*ans)ans=candidate;}\n    return ans;\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SharedTwoOriginRoadSubgraph.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/SharedTwoOriginRoadSubgraph.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <functional>\n#include <optional>\n\
    #include <queue>\n#include <utility>\n\nnamespace eez::daily {\nstruct PurchasedRouteArc{int\
    \ from,to;std::uint32_t cost;};\ninline std::optional<std::pair<std::uint64_t,int>>\
    \ shared_two_origin_road_subgraph(int n,const std::vector<PurchasedRouteArc>&\
    \ roads,int s,int t,int goal){\n    using namespace transport_detail;check(s>=0\
    \ && s<n && t>=0 && t<n && goal>=0 && goal<n);using E=std::pair<int,std::uint32_t>;\n\
    \    std::vector<std::vector<E>> forw(n),rev(n);for(auto[a,b,c]:roads){check(a>=0\
    \ && a<n && b>=0 && b<n);forw[a].emplace_back(b,c);rev[b].emplace_back(a,c);}\n\
    \    const U inf=std::numeric_limits<U>::max();auto run=[&](int start,const auto&\
    \ g){std::vector<U> d(n,inf);using Q=std::pair<U,int>;std::priority_queue<Q,std::vector<Q>,std::greater<Q>>\
    \ q;\n        d[start]=0;q.emplace(0,start);while(!q.empty()){auto [x,v]=q.top();q.pop();if(d[v]!=x)continue;for(auto[u,w]:g[v])if(x+w<d[u]){d[u]=x+w;q.emplace(d[u],u);}}\n\
    \        return d;};\n    auto a=run(s,forw),b=run(t,forw),c=run(goal,rev);std::optional<std::pair<U,int>>\
    \ ans;\n    for(int v=0;v<n;++v)if(a[v]!=inf && b[v]!=inf && c[v]!=inf && a[v]<=inf-b[v]\
    \ && a[v]+b[v]<=inf-c[v]){\n        std::pair<U,int> candidate{a[v]+b[v]+c[v],v};if(!ans\
    \ || candidate<*ans)ans=candidate;}\n    return ans;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/SharedTwoOriginRoadSubgraph.hpp
  requiredBy:
  - tests/sequence_transport/batch2_19.cpp
  - tests/sequence_transport/official2_19.cpp
  timestamp: '2026-12-27 03:32:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SharedTwoOriginRoadSubgraph.hpp
layout: document
title: "\u4E8C\u59CB\u70B9\u304B\u3089\u540C\u4E00\u7D42\u70B9\u306B\u9054\u3059\u308B\
  \u6700\u5C0F\u91CD\u307F\u6709\u5411\u90E8\u5206\u30B0\u30E9\u30D5"
---

## 問題

正の費用を持つ有向路から、二つの始点が同一の目的地に達するために購入すべき道路集合の最小費用を求める。

## API

`shared_two_origin_road_subgraph(n, roads, source_a, source_b, target)`。`PurchasedRouteArc{from,to,cost}` は有向、費用は非負の `uint32_t`。結果は `(費用, 合流駅)`。

## 計算量

時間 $O((N+M)\log(N+M))$、空間 $O(N+M)$。

## なぜ正しいか

最適な二経路は、一度合流した後に同じ経路を辿る形に直せる。最初の合流駅を固定すれば、二始点からそこへの最短費用と、そこから目的地への最短費用の和が候補。これら三経路が他にも辺を共有すればその購入費はさらに安くなり、最適形の下界と合わせて最小候補が正答となる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/SharedTwoOriginRoadSubgraph.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto z=shared_two_origin_road_subgraph(4,{{0,2,3},{1,2,2},{2,3,4}},0,1,3);
    assert(z && z->first==9 && z->second==2);
}
~~~
{% endraw %}
