---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_20.cpp
    title: tests/sequence_transport/batch2_20.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_20.cpp
    title: tests/sequence_transport/official2_20.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/AllPairsPreservingRoadRemovals.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AllPairsPreservingRoadRemovals.hpp
  bundledCode: "#line 2 \"daily/algorithm/AllPairsPreservingRoadRemovals.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/daily/algorithm/AllPairsPreservingRoadRemovals.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/AllPairsPreservingRoadRemovals.hpp\"\
    \n\nnamespace eez::daily {\nstruct DistancePreservingRoad{int u,v;std::uint32_t\
    \ length;};\ninline std::vector<int> all_pairs_preserving_road_removals(int n,const\
    \ std::vector<DistancePreservingRoad>& roads){\n    using namespace transport_detail;check(n>=0);int\
    \ m=size(roads.size());const U inf=std::numeric_limits<U>::max();std::vector<std::vector<U>>\
    \ d(n,std::vector<U>(n,inf));\n    for(int i=0;i<n;++i)d[i][i]=0;\n    for(auto\
    \ [a,b,w]:roads){check(a>=0 && a<n && b>=0 && b<n && w);d[a][b]=d[b][a]=std::min(d[a][b],U(w));}\n\
    \    for(int k=0;k<n;++k)for(int i=0;i<n;++i)if(d[i][k]!=inf)for(int j=0;j<n;++j)if(d[k][j]!=inf)d[i][j]=std::min(d[i][j],d[i][k]+d[k][j]);\n\
    \    std::vector<std::vector<char>> necessary(n,std::vector<char>(n));\n    for(int\
    \ a=0;a<n;++a)for(int b=0;b<a;++b)if(d[a][b]!=inf){bool direct=true;\n       \
    \ for(int k=0;k<n && direct;++k)if(k!=a && k!=b && d[a][k]!=inf && d[k][b]!=inf\
    \ && d[a][b]==d[a][k]+d[k][b])direct=false;\n        necessary[a][b]=necessary[b][a]=direct;}\n\
    \    std::vector<int> remove;for(int e=0;e<m;++e){auto[a,b,w]=roads[e];if(w==d[a][b]\
    \ && necessary[a][b])necessary[a][b]=necessary[b][a]=0;else remove.push_back(e);}\n\
    \    return remove;\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AllPairsPreservingRoadRemovals.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/AllPairsPreservingRoadRemovals.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n\nnamespace eez::daily {\nstruct DistancePreservingRoad{int\
    \ u,v;std::uint32_t length;};\ninline std::vector<int> all_pairs_preserving_road_removals(int\
    \ n,const std::vector<DistancePreservingRoad>& roads){\n    using namespace transport_detail;check(n>=0);int\
    \ m=size(roads.size());const U inf=std::numeric_limits<U>::max();std::vector<std::vector<U>>\
    \ d(n,std::vector<U>(n,inf));\n    for(int i=0;i<n;++i)d[i][i]=0;\n    for(auto\
    \ [a,b,w]:roads){check(a>=0 && a<n && b>=0 && b<n && w);d[a][b]=d[b][a]=std::min(d[a][b],U(w));}\n\
    \    for(int k=0;k<n;++k)for(int i=0;i<n;++i)if(d[i][k]!=inf)for(int j=0;j<n;++j)if(d[k][j]!=inf)d[i][j]=std::min(d[i][j],d[i][k]+d[k][j]);\n\
    \    std::vector<std::vector<char>> necessary(n,std::vector<char>(n));\n    for(int\
    \ a=0;a<n;++a)for(int b=0;b<a;++b)if(d[a][b]!=inf){bool direct=true;\n       \
    \ for(int k=0;k<n && direct;++k)if(k!=a && k!=b && d[a][k]!=inf && d[k][b]!=inf\
    \ && d[a][b]==d[a][k]+d[k][b])direct=false;\n        necessary[a][b]=necessary[b][a]=direct;}\n\
    \    std::vector<int> remove;for(int e=0;e<m;++e){auto[a,b,w]=roads[e];if(w==d[a][b]\
    \ && necessary[a][b])necessary[a][b]=necessary[b][a]=0;else remove.push_back(e);}\n\
    \    return remove;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/AllPairsPreservingRoadRemovals.hpp
  requiredBy:
  - tests/sequence_transport/batch2_20.cpp
  - tests/sequence_transport/official2_20.cpp
  timestamp: '2026-12-27 17:29:11+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/AllPairsPreservingRoadRemovals.hpp
layout: document
title: "\u5168\u99C5\u5BFE\u306E\u6700\u77ED\u8DDD\u96E2\u3092\u4FDD\u3063\u305F\u6700\
  \u5927\u9053\u8DEF\u64A4\u53BB"
---

## 問題

正の辺長を持つ無向道路網で、全ての駅対の距離を変えずに一斉撤去できる最大本数と道路番号を求める。

## API

`all_pairs_preserving_road_removals(n, roads)`。`DistancePreservingRoad{u,v,length}` は長さ正の無向道路。平行辺・ループ可。

## 計算量

時間 $O(N^3+M)$、空間 $O(N^2+M)$。

## なぜ正しいか

真の距離より長い辺は不要。距離そのものの辺でも、別駅を経由して同距離になるなら、正辺長なので二つのより短い距離に分解できる。距離の昇順で帰納すれば、そのような辺を一斉に消してよい。分解できない二駅間ではその距離の直接辺を少なくとも一本残す必要があり、平行辺の代表一本だけを残す。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/AllPairsPreservingRoadRemovals.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert((all_pairs_preserving_road_removals(3,{{0,1,2},{1,2,3},{0,2,5}})==std::vector<int>{2}));
}
~~~
{% endraw %}
