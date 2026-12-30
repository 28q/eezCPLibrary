---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_17.cpp
    title: tests/sequence_transport/batch2_17.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_17.cpp
    title: tests/sequence_transport/official2_17.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/OutdegreeOneRoadOrientations.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OutdegreeOneRoadOrientations.hpp
  bundledCode: "#line 2 \"daily/algorithm/OutdegreeOneRoadOrientations.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/OutdegreeOneRoadOrientations.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/OutdegreeOneRoadOrientations.hpp\"\
    \n#include <utility>\n\nnamespace eez::daily {\ninline std::uint32_t outdegree_one_road_orientations(int\
    \ n,const std::vector<std::pair<int,int>>& edges,std::uint32_t mod){\n    using\
    \ namespace transport_detail;check(n>=0 && mod>0);std::vector<std::vector<int>>\
    \ g(n);\n    for(auto[a,b]:edges){check(a>=0 && a<n && b>=0 && b<n && a!=b);g[a].push_back(b);g[b].push_back(a);}\n\
    \    std::vector<char> seen(n);U ways=1%mod;\n    for(int r=0;r<n;++r)if(!seen[r]){std::vector<int>\
    \ q{r};seen[r]=1;U degrees=0;\n        for(std::size_t i=0;i<q.size();++i){int\
    \ v=q[i];degrees+=g[v].size();for(int u:g[v])if(!seen[u]){seen[u]=1;q.push_back(u);}}\n\
    \        if(degrees!=2*U(q.size()))return 0;\n        ways=2*ways%mod;\n    }\n\
    \    return static_cast<std::uint32_t>(ways);\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OutdegreeOneRoadOrientations.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/OutdegreeOneRoadOrientations.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <utility>\n\nnamespace eez::daily\
    \ {\ninline std::uint32_t outdegree_one_road_orientations(int n,const std::vector<std::pair<int,int>>&\
    \ edges,std::uint32_t mod){\n    using namespace transport_detail;check(n>=0 &&\
    \ mod>0);std::vector<std::vector<int>> g(n);\n    for(auto[a,b]:edges){check(a>=0\
    \ && a<n && b>=0 && b<n && a!=b);g[a].push_back(b);g[b].push_back(a);}\n    std::vector<char>\
    \ seen(n);U ways=1%mod;\n    for(int r=0;r<n;++r)if(!seen[r]){std::vector<int>\
    \ q{r};seen[r]=1;U degrees=0;\n        for(std::size_t i=0;i<q.size();++i){int\
    \ v=q[i];degrees+=g[v].size();for(int u:g[v])if(!seen[u]){seen[u]=1;q.push_back(u);}}\n\
    \        if(degrees!=2*U(q.size()))return 0;\n        ways=2*ways%mod;\n    }\n\
    \    return static_cast<std::uint32_t>(ways);\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/OutdegreeOneRoadOrientations.hpp
  requiredBy:
  - tests/sequence_transport/official2_17.cpp
  - tests/sequence_transport/batch2_17.cpp
  timestamp: '2026-12-27 03:32:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/OutdegreeOneRoadOrientations.hpp
layout: document
title: "\u7121\u5411\u30B0\u30E9\u30D5\u3092\u5168\u9802\u70B9\u51FA\u6B21\u65701\u306B\
  \u5411\u304D\u4ED8\u3051\u308B\u65B9\u6CD5\u6570"
---

## 問題

無向道路に向きを付け、各駅からちょうど一本だけ出発できるようにする。実現する向き付けの総数を求める。

## API

`outdegree_one_road_orientations(n, roads, mod)`。自己ループを含まない無向グラフ。平行辺は区別する。空グラフの答えは 1 を法で割った余り。

## 計算量

時間・空間ともに $O(N+M)$。

## なぜ正しいか

各成分の出次数の和は辺数なので、辺数と頂点数が一致することが必要。そのとき成分には閉路が一つだけあり、枝の葉は内向きに強制され、閉路の二方向だけが自由。成分ごとの 2 通りを掛ける。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/OutdegreeOneRoadOrientations.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(outdegree_one_road_orientations(3,{{0,1},{1,2},{2,0}},100)==2);
}
~~~
{% endraw %}
