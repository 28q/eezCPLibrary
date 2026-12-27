---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_06.cpp
    title: tests/sequence_transport/batch2_06.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_06.cpp
    title: tests/sequence_transport/official2_06.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/MaximumTreeMetricItinerary.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MaximumTreeMetricItinerary.hpp
  bundledCode: "#line 2 \"daily/algorithm/MaximumTreeMetricItinerary.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/MaximumTreeMetricItinerary.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/MaximumTreeMetricItinerary.hpp\"\
    \n#include <utility>\n\nnamespace eez::daily {\nstruct TreeMetricRoad{int u,v;std::uint32_t\
    \ weight;};\ninline std::uint64_t maximum_tree_metric_itinerary(int n,std::span<const\
    \ TreeMetricRoad>e){\n    using namespace transport_detail;check(n>=0&&e.size()==std::size_t(n?n-1:0));if(n<=1)return\
    \ 0;\n    std::vector<std::vector<std::pair<int,int>>>g(n);for(int i=0;i<n-1;++i){auto\
    \ [u,v,w]=e[i];(void)w;\n        check(u>=0&&u<n&&v>=0&&v<n&&u!=v);g[u].emplace_back(v,i);g[v].emplace_back(u,i);}\n\
    \    std::vector<int>parent(n,-2),via(n,-1),order{0},sz(n,1),maxchild(n);parent[0]=-1;\n\
    \    for(std::size_t ix=0;ix<order.size();++ix){int u=order[ix];for(auto [v,i]:g[u])if(parent[v]==-2){parent[v]=u;via[v]=i;order.push_back(v);}}\n\
    \    check(order.size()==std::size_t(n));int cut=-1;for(int j=n-1;j>0;--j){int\
    \ v=order[j],u=parent[v];sz[u]+=sz[v];\n        maxchild[u]=std::max(maxchild[u],sz[v]);if(sz[v]==n-sz[v])cut=via[v];}\n\
    \    if(cut<0){int center=0;while(std::max(maxchild[center],n-sz[center])>n/2)++center;\n\
    \        cut=g[center].front().second;for(auto [v,id]:g[center]){(void)v;if(e[id].weight<e[cut].weight)cut=id;}}\n\
    \    U val=0;for(int v=1;v<n;++v){int id=via[v];U uses=2*U(std::min(sz[v],n-sz[v]))-(id==cut);\n\
    \        val=add(val,uses*e[id].weight);}return val;\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MaximumTreeMetricItinerary.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/MaximumTreeMetricItinerary.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <utility>\n\nnamespace eez::daily\
    \ {\nstruct TreeMetricRoad{int u,v;std::uint32_t weight;};\ninline std::uint64_t\
    \ maximum_tree_metric_itinerary(int n,std::span<const TreeMetricRoad>e){\n   \
    \ using namespace transport_detail;check(n>=0&&e.size()==std::size_t(n?n-1:0));if(n<=1)return\
    \ 0;\n    std::vector<std::vector<std::pair<int,int>>>g(n);for(int i=0;i<n-1;++i){auto\
    \ [u,v,w]=e[i];(void)w;\n        check(u>=0&&u<n&&v>=0&&v<n&&u!=v);g[u].emplace_back(v,i);g[v].emplace_back(u,i);}\n\
    \    std::vector<int>parent(n,-2),via(n,-1),order{0},sz(n,1),maxchild(n);parent[0]=-1;\n\
    \    for(std::size_t ix=0;ix<order.size();++ix){int u=order[ix];for(auto [v,i]:g[u])if(parent[v]==-2){parent[v]=u;via[v]=i;order.push_back(v);}}\n\
    \    check(order.size()==std::size_t(n));int cut=-1;for(int j=n-1;j>0;--j){int\
    \ v=order[j],u=parent[v];sz[u]+=sz[v];\n        maxchild[u]=std::max(maxchild[u],sz[v]);if(sz[v]==n-sz[v])cut=via[v];}\n\
    \    if(cut<0){int center=0;while(std::max(maxchild[center],n-sz[center])>n/2)++center;\n\
    \        cut=g[center].front().second;for(auto [v,id]:g[center]){(void)v;if(e[id].weight<e[cut].weight)cut=id;}}\n\
    \    U val=0;for(int v=1;v<n;++v){int id=via[v];U uses=2*U(std::min(sz[v],n-sz[v]))-(id==cut);\n\
    \        val=add(val,uses*e[id].weight);}return val;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/MaximumTreeMetricItinerary.hpp
  requiredBy:
  - tests/sequence_transport/official2_06.cpp
  - tests/sequence_transport/batch2_06.cpp
  timestamp: '2026-12-27 02:42:39+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/MaximumTreeMetricItinerary.hpp
layout: document
title: "\u6A39\u4E0A\u8DDD\u96E2\u3092\u79FB\u52D5\u8CBB\u3068\u3059\u308B\u5168\u90FD\
  \u5E02\u5DE1\u56DE\u9806\u3067\u7DCF\u8DDD\u96E2\u3092\u6700\u5927\u5316"
---

## 問題

非負重み木の全頂点を任意順に一度ずつ並べ、連続する頂点間の木距離の最大総和を求める。

## API

`maximum_tree_metric_itinerary(n,roads)`。`TreeMetricRoad{u,v,weight}` は非負の 32 ビット重みを持つ全域木。空の木も 0 とし、不正な木は `invalid_argument`、総距離が `uint64_t` に収まらなければ `overflow_error`。

## 計算量

時間・空間 $O(N)$。

## なぜ正しいか

各辺が分ける小さい側の大きさを $s$ とすると、並びの移動はこの辺を高々 $2s$ 回横切る。重心が二つなら中央辺だけは高々 $N-1$ 回で、両重心を端点に置き左右を交互に並べると全上限を達成する。一重心なら、重心以外の端点への辺で最低一回分の損失が必要。重心と最小重みの隣辺の先を端点にし、異なる重心枝から交互に頂点を並べればこの辺だけ一回少ない。各枝は残り $N-1$ 頂点の半分（端数切り上げではなく、奇数個のときは一重心条件より切り捨て）以下なので、指定端点で終わる交互配置が存在する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/MaximumTreeMetricItinerary.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<TreeMetricRoad>e{{0,1,2},{1,2,5}};
    assert(maximum_tree_metric_itinerary(3,e)==12);
}
~~~
{% endraw %}
