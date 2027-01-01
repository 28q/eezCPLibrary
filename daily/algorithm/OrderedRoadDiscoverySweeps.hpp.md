---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_15.cpp
    title: tests/sequence_transport/batch2_15.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_15.cpp
    title: tests/sequence_transport/official2_15.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/OrderedRoadDiscoverySweeps.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OrderedRoadDiscoverySweeps.hpp
  bundledCode: "#line 2 \"daily/algorithm/OrderedRoadDiscoverySweeps.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/OrderedRoadDiscoverySweeps.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/OrderedRoadDiscoverySweeps.hpp\"\
    \n#include <utility>\n\nnamespace eez::daily {\ninline int ordered_road_discovery_sweeps(int\
    \ n,const std::vector<std::pair<int,int>>& roads,int start){\n    using namespace\
    \ transport_detail;\n    check(0<=start && start<n && size(roads.size())==n-1);\n\
    \    std::vector<std::vector<std::pair<int,int>>> g(n);\n    for(int i=0;i<n-1;++i){auto\
    \ [u,v]=roads[i];check(u>=0 && u<n && v>=0 && v<n && u!=v);g[u].emplace_back(v,i);g[v].emplace_back(u,i);}\n\
    \    std::vector<int> prev(n,-2),turn(n,1),q{start};prev[start]=-1;\n    int answer=0;for(std::size_t\
    \ i=0;i<q.size();++i){int u=q[i];for(auto[v,id]:g[u])if(prev[v]==-2){\n      \
    \  prev[v]=id;turn[v]=turn[u]+(id<prev[u]);answer=std::max(answer,turn[v]);q.push_back(v);\n\
    \    }}\n    check(size(q.size())==n);return answer;\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OrderedRoadDiscoverySweeps.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/OrderedRoadDiscoverySweeps.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <utility>\n\nnamespace eez::daily\
    \ {\ninline int ordered_road_discovery_sweeps(int n,const std::vector<std::pair<int,int>>&\
    \ roads,int start){\n    using namespace transport_detail;\n    check(0<=start\
    \ && start<n && size(roads.size())==n-1);\n    std::vector<std::vector<std::pair<int,int>>>\
    \ g(n);\n    for(int i=0;i<n-1;++i){auto [u,v]=roads[i];check(u>=0 && u<n && v>=0\
    \ && v<n && u!=v);g[u].emplace_back(v,i);g[v].emplace_back(u,i);}\n    std::vector<int>\
    \ prev(n,-2),turn(n,1),q{start};prev[start]=-1;\n    int answer=0;for(std::size_t\
    \ i=0;i<q.size();++i){int u=q[i];for(auto[v,id]:g[u])if(prev[v]==-2){\n      \
    \  prev[v]=id;turn[v]=turn[u]+(id<prev[u]);answer=std::max(answer,turn[v]);q.push_back(v);\n\
    \    }}\n    check(size(q.size())==n);return answer;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/OrderedRoadDiscoverySweeps.hpp
  requiredBy:
  - tests/sequence_transport/batch2_15.cpp
  - tests/sequence_transport/official2_15.cpp
  timestamp: '2026-12-27 03:32:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/OrderedRoadDiscoverySweeps.hpp
layout: document
title: "\u9806\u5E8F\u56FA\u5B9A\u306E\u8FBA\u7DE9\u548C\u3092\u53CD\u5FA9\u3057\u3066\
  \u5168\u6728\u9802\u70B9\u3092\u767A\u898B\u3059\u308B\u6700\u5C11\u8D70\u67FB\u56DE\
  \u6570"
---

## 問題

木の道路を固定順に繰り返し走査し、既知の町につながる道路を見たら新しい町を描く。全て描く最小周回数を求める。

## API

`ordered_road_discovery_sweeps(n, roads, start)` は始点以外の発見に要する周回数を返す。駅が 1 個なら 0。`roads` の配列順が走査順。

## 計算量

時間・空間ともに $O(N)$。

## なぜ正しいか

木で次駅を最初に描けるのは始点からの一意の道を通ったときだけ。直前の辺より走査順が後なら同じ周、そうでなければ次周に進む。最も遅い駅の周番号が答えになる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/OrderedRoadDiscoverySweeps.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(ordered_road_discovery_sweeps(3,{{1,2},{0,1}},0)==2);
}
~~~
{% endraw %}
