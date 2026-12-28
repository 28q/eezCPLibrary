---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_37.cpp
    title: tests/sequence_transport/batch2_37.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_37.cpp
    title: tests/sequence_transport/official2_37.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/PartitionRoadsIntoTwoHopTrips.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PartitionRoadsIntoTwoHopTrips.hpp
  bundledCode: "#line 2 \"daily/algorithm/PartitionRoadsIntoTwoHopTrips.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/daily/algorithm/PartitionRoadsIntoTwoHopTrips.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/PartitionRoadsIntoTwoHopTrips.hpp\"\
    \n#include <optional>\n#include <utility>\n\nnamespace eez::daily {\nstruct PartitionRoadsIntoTwoHopTrips\
    \ {\n    struct Trip{int start,middle,finish,left,right;};\n    static std::optional<std::vector<Trip>>\
    \ split(int n,const std::vector<std::pair<int,int>>& e) {\n        using namespace\
    \ transport_detail;check(n>=0);int m=size(e.size());std::vector<std::vector<int>>adj(n),pending(n);auto\
    \ pairs=e;\n        for(int i=0;i<m;++i){auto [u,v]=e[i];check(u>=0&&u<n&&v>=0&&v<n&&u!=v);adj[u].push_back(i);adj[v].push_back(i);if(u>v)std::swap(pairs[i].first,pairs[i].second);}\n\
    \        std::sort(pairs.begin(),pairs.end());check(std::adjacent_find(pairs.begin(),pairs.end())==pairs.end());\n\
    \        auto other=[&](int id,int v){return e[id].first==v?e[id].second:e[id].first;};\n\
    \        std::vector<int>pe(n,-2),order;std::vector<bool>tree(m);\n        for(int\
    \ r=0;r<n;++r)if(pe[r]==-2){auto i=order.size();order.push_back(r);pe[r]=-1;for(;i<order.size();++i){int\
    \ v=order[i];for(int id:adj[v]){int u=other(id,v);if(pe[u]==-2){pe[u]=id;tree[id]=true;order.push_back(u);}}}}\n\
    \        for(int i=0;i<m;++i)if(!tree[i])pending[e[i].first].push_back(i);\n \
    \       std::vector<Trip>ans;for(auto it=order.rbegin();it!=order.rend();++it){int\
    \ v=*it;auto& a=pending[v];\n            if(a.size()%2){if(pe[v]<0)return std::nullopt;a.push_back(pe[v]);}else\
    \ if(pe[v]>=0)pending[other(pe[v],v)].push_back(pe[v]);\n            for(std::size_t\
    \ j=0;j<a.size();j+=2)ans.push_back({other(a[j],v),v,other(a[j+1],v),a[j],a[j+1]});}\n\
    \        return ans;\n    }\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PartitionRoadsIntoTwoHopTrips.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/PartitionRoadsIntoTwoHopTrips.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <optional>\n#include <utility>\n\
    \nnamespace eez::daily {\nstruct PartitionRoadsIntoTwoHopTrips {\n    struct Trip{int\
    \ start,middle,finish,left,right;};\n    static std::optional<std::vector<Trip>>\
    \ split(int n,const std::vector<std::pair<int,int>>& e) {\n        using namespace\
    \ transport_detail;check(n>=0);int m=size(e.size());std::vector<std::vector<int>>adj(n),pending(n);auto\
    \ pairs=e;\n        for(int i=0;i<m;++i){auto [u,v]=e[i];check(u>=0&&u<n&&v>=0&&v<n&&u!=v);adj[u].push_back(i);adj[v].push_back(i);if(u>v)std::swap(pairs[i].first,pairs[i].second);}\n\
    \        std::sort(pairs.begin(),pairs.end());check(std::adjacent_find(pairs.begin(),pairs.end())==pairs.end());\n\
    \        auto other=[&](int id,int v){return e[id].first==v?e[id].second:e[id].first;};\n\
    \        std::vector<int>pe(n,-2),order;std::vector<bool>tree(m);\n        for(int\
    \ r=0;r<n;++r)if(pe[r]==-2){auto i=order.size();order.push_back(r);pe[r]=-1;for(;i<order.size();++i){int\
    \ v=order[i];for(int id:adj[v]){int u=other(id,v);if(pe[u]==-2){pe[u]=id;tree[id]=true;order.push_back(u);}}}}\n\
    \        for(int i=0;i<m;++i)if(!tree[i])pending[e[i].first].push_back(i);\n \
    \       std::vector<Trip>ans;for(auto it=order.rbegin();it!=order.rend();++it){int\
    \ v=*it;auto& a=pending[v];\n            if(a.size()%2){if(pe[v]<0)return std::nullopt;a.push_back(pe[v]);}else\
    \ if(pe[v]>=0)pending[other(pe[v],v)].push_back(pe[v]);\n            for(std::size_t\
    \ j=0;j<a.size();j+=2)ans.push_back({other(a[j],v),v,other(a[j+1],v),a[j],a[j+1]});}\n\
    \        return ans;\n    }\n};\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/PartitionRoadsIntoTwoHopTrips.hpp
  requiredBy:
  - tests/sequence_transport/batch2_37.cpp
  - tests/sequence_transport/official2_37.cpp
  timestamp: '2026-12-28 17:18:14+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/PartitionRoadsIntoTwoHopTrips.hpp
layout: document
title: "\u5168\u9053\u8DEF\u3092\u4E8C\u8FBA\u305A\u3064\u306E\u9023\u7D9A\u3057\u305F\
  \u884C\u7A0B\u306B\u5206\u3051\u308B"
---

## 問題

単純無向道路網のすべての道路を一度ずつ使い、各行程を異なる二辺からなる長さ二の道に分割する。可能なら全行程を返す。

## API

`PartitionRoadsIntoTwoHopTrips::split(n,roads)` は `optional<vector<Trip>>`。`Trip{start,middle,finish,left,right}` は三駅・入力の二辺番号（すべて 0 始まり）。入力は単純無向グラフで、非連結でもよい。

## 計算量

単純性の検査込みで時間 $O(N+M\log M)$、空間 $O(N+M)$。

## なぜ正しいか

全域森を取り、非木辺を片端に預ける。森を下から処理し、駅に預かった辺をそこを中継する二辺路として組にする。余りが一辺あれば親辺と組み、なければ親辺だけを親に預ける。根に一辺が残る場合だけ成分辺数が奇数で不可能となる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/PartitionRoadsIntoTwoHopTrips.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<int,int>> e{{0,1},{1,2},{2,3},{3,4}};
    auto p=PartitionRoadsIntoTwoHopTrips::split(5,e);
    assert(p && p->size()==2);
}
~~~
{% endraw %}
