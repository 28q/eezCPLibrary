---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_24.cpp
    title: tests/sequence_transport/batch2_24.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_24.cpp
    title: tests/sequence_transport/official2_24.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ExactCountStationLampEdgeFlips.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ExactCountStationLampEdgeFlips.hpp
  bundledCode: "#line 2 \"daily/algorithm/ExactCountStationLampEdgeFlips.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/daily/algorithm/ExactCountStationLampEdgeFlips.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/ExactCountStationLampEdgeFlips.hpp\"\
    \n#include <optional>\n#include <utility>\n\nnamespace eez::daily {\ninline std::optional<std::vector<int>>\
    \ exact_count_station_lamp_edge_flips(int n,const std::vector<std::pair<int,int>>&\
    \ edges,int k){\n    using namespace transport_detail;check(n>=0 && k>=0 && k<=n);int\
    \ m=size(edges.size());std::vector<std::vector<std::pair<int,int>>> g(n);\n  \
    \  for(int i=0;i<m;++i){auto[a,b]=edges[i];check(a>=0 && a<n && b>=0 && b<n);g[a].emplace_back(b,i);g[b].emplace_back(a,i);}\n\
    \    if(k%2)return std::nullopt;\n    std::vector<int> p(n,-1),edge(n,-1),ops;std::vector<char>\
    \ flip(n);\n    for(int s=0;s<n;++s)if(p[s]<0){std::vector<int> q{s};p[s]=s;\n\
    \        for(std::size_t i=0;i<q.size();++i)for(auto[u,j]:g[q[i]])if(p[u]<0){p[u]=q[i];edge[u]=j;q.push_back(u);}\n\
    \        int take=std::min(k,2*(size(q.size())/2));k-=take;for(int i=0;i<take;++i)flip[q[i]]=1;\n\
    \        for(auto it=q.rbegin();it!=q.rend();++it)if(*it!=s && flip[*it]){ops.push_back(edge[*it]);flip[p[*it]]^=1;}}\n\
    \    if(k)return std::nullopt;\n    return ops;\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ExactCountStationLampEdgeFlips.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ExactCountStationLampEdgeFlips.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <optional>\n#include <utility>\n\
    \nnamespace eez::daily {\ninline std::optional<std::vector<int>> exact_count_station_lamp_edge_flips(int\
    \ n,const std::vector<std::pair<int,int>>& edges,int k){\n    using namespace\
    \ transport_detail;check(n>=0 && k>=0 && k<=n);int m=size(edges.size());std::vector<std::vector<std::pair<int,int>>>\
    \ g(n);\n    for(int i=0;i<m;++i){auto[a,b]=edges[i];check(a>=0 && a<n && b>=0\
    \ && b<n);g[a].emplace_back(b,i);g[b].emplace_back(a,i);}\n    if(k%2)return std::nullopt;\n\
    \    std::vector<int> p(n,-1),edge(n,-1),ops;std::vector<char> flip(n);\n    for(int\
    \ s=0;s<n;++s)if(p[s]<0){std::vector<int> q{s};p[s]=s;\n        for(std::size_t\
    \ i=0;i<q.size();++i)for(auto[u,j]:g[q[i]])if(p[u]<0){p[u]=q[i];edge[u]=j;q.push_back(u);}\n\
    \        int take=std::min(k,2*(size(q.size())/2));k-=take;for(int i=0;i<take;++i)flip[q[i]]=1;\n\
    \        for(auto it=q.rbegin();it!=q.rend();++it)if(*it!=s && flip[*it]){ops.push_back(edge[*it]);flip[p[*it]]^=1;}}\n\
    \    if(k)return std::nullopt;\n    return ops;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/ExactCountStationLampEdgeFlips.hpp
  requiredBy:
  - tests/sequence_transport/batch2_24.cpp
  - tests/sequence_transport/official2_24.cpp
  timestamp: '2026-12-27 17:29:11+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ExactCountStationLampEdgeFlips.hpp
layout: document
title: "\u8FBA\u306E\u4E21\u7AEF\u306E\u30D3\u30C3\u30C8\u53CD\u8EE2\u3067 1 \u306E\
  \u500B\u6570\u3092 K \u306B\u3059\u308B\u69CB\u6210"
---

## 問題

全消灯の無向道路網で、道路を一つ選んで両端の駅灯を反転する。ちょうど K 灯を点灯できるか判定し、重複のない道路操作列を求める。

## API

`exact_count_station_lamp_edge_flips(n,edges,k)`。全駅は初期消灯、同一道路を二度使わない。$0\le k\le N$。

## 計算量

時間・空間 $O(N+M)$。

## なぜ正しいか

連結成分内で点灯数は常に偶数。逆に成分内の任意の偶数個の駅を点灯させられる。各成分に偶数の目標駅を割り当て、全域木の葉から順に、状態が目標と異なるときだけ親辺を反転する。根も偶奇により最後に一致する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/ExactCountStationLampEdgeFlips.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto z=exact_count_station_lamp_edge_flips(3,{{0,1},{1,2}},2);
    assert(z && !z->empty() && !exact_count_station_lamp_edge_flips(3,{{0,1},{1,2}},3));
}
~~~
{% endraw %}
