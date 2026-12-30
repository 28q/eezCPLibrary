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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/NeighborBroadcastLabelHistory.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NeighborBroadcastLabelHistory.hpp
  bundledCode: "#line 2 \"daily/algorithm/NeighborBroadcastLabelHistory.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/daily/algorithm/NeighborBroadcastLabelHistory.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/NeighborBroadcastLabelHistory.hpp\"\
    \n#include <cmath>\n#include <utility>\n\nnamespace eez::daily {\nstruct NeighborLabelHistory{std::vector<std::int64_t>\
    \ transmitted,final;};\ninline NeighborLabelHistory neighbor_broadcast_label_history(const\
    \ std::vector<std::int64_t>& initial,const std::vector<std::pair<int,int>>& roads,const\
    \ std::vector<int>& sources){\n    using namespace transport_detail;int n=size(initial.size()),m=size(roads.size()),q=size(sources.size());\n\
    \    std::vector<std::vector<int>> g(n),heavy_neighbors(n);for(auto[a,b]:roads){check(a>=0\
    \ && a<n && b>=0 && b<n);if(a!=b){g[a].push_back(b);g[b].push_back(a);}}\n   \
    \ auto threshold=static_cast<std::size_t>(std::ceil(std::sqrt(2.0*m+1)));for(auto&\
    \ row:g){std::sort(row.begin(),row.end());row.erase(std::unique(row.begin(),row.end()),row.end());}\n\
    \    for(int v=0;v<n;++v)for(int u:g[v])if(g[u].size()>=threshold)heavy_neighbors[v].push_back(u);\n\
    \    using Stamp=std::pair<int,std::int64_t>;std::vector<Stamp> own(n),sent(n,{-2,0});for(int\
    \ v=0;v<n;++v)own[v]={-1,initial[v]};\n    auto get=[&](int v){auto z=own[v];for(int\
    \ u:heavy_neighbors[v])if(sent[u].first>z.first)z=sent[u];return z.second;};\n\
    \    NeighborLabelHistory ans;for(int i=0;i<q;++i){int v=sources[i];check(v>=0\
    \ && v<n);auto a=get(v);ans.transmitted.push_back(a);\n        if(g[v].size()>=threshold)sent[v]={i,a};else\
    \ for(int u:g[v])own[u]={i,a};}\n    for(int v=0;v<n;++v)ans.final.push_back(get(v));\n\
    \    return ans;\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NeighborBroadcastLabelHistory.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/NeighborBroadcastLabelHistory.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <cmath>\n#include <utility>\n\n\
    namespace eez::daily {\nstruct NeighborLabelHistory{std::vector<std::int64_t>\
    \ transmitted,final;};\ninline NeighborLabelHistory neighbor_broadcast_label_history(const\
    \ std::vector<std::int64_t>& initial,const std::vector<std::pair<int,int>>& roads,const\
    \ std::vector<int>& sources){\n    using namespace transport_detail;int n=size(initial.size()),m=size(roads.size()),q=size(sources.size());\n\
    \    std::vector<std::vector<int>> g(n),heavy_neighbors(n);for(auto[a,b]:roads){check(a>=0\
    \ && a<n && b>=0 && b<n);if(a!=b){g[a].push_back(b);g[b].push_back(a);}}\n   \
    \ auto threshold=static_cast<std::size_t>(std::ceil(std::sqrt(2.0*m+1)));for(auto&\
    \ row:g){std::sort(row.begin(),row.end());row.erase(std::unique(row.begin(),row.end()),row.end());}\n\
    \    for(int v=0;v<n;++v)for(int u:g[v])if(g[u].size()>=threshold)heavy_neighbors[v].push_back(u);\n\
    \    using Stamp=std::pair<int,std::int64_t>;std::vector<Stamp> own(n),sent(n,{-2,0});for(int\
    \ v=0;v<n;++v)own[v]={-1,initial[v]};\n    auto get=[&](int v){auto z=own[v];for(int\
    \ u:heavy_neighbors[v])if(sent[u].first>z.first)z=sent[u];return z.second;};\n\
    \    NeighborLabelHistory ans;for(int i=0;i<q;++i){int v=sources[i];check(v>=0\
    \ && v<n);auto a=get(v);ans.transmitted.push_back(a);\n        if(g[v].size()>=threshold)sent[v]={i,a};else\
    \ for(int u:g[v])own[u]={i,a};}\n    for(int v=0;v<n;++v)ans.final.push_back(get(v));\n\
    \    return ans;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/NeighborBroadcastLabelHistory.hpp
  requiredBy:
  - tests/sequence_transport/batch2_24.cpp
  - tests/sequence_transport/official2_24.cpp
  timestamp: '2026-12-27 17:29:11+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/NeighborBroadcastLabelHistory.hpp
layout: document
title: "\u4E00\u70B9\u306E\u30E9\u30D9\u30EB\u3092\u96A3\u63A5\u5168\u9802\u70B9\u306B\
  \u30B3\u30D4\u30FC\u3059\u308B\u53CD\u5FA9\u66F4\u65B0"
---

## 問題

無向道路網の各駅が表示値を持つ。指定駅の現在値を全ての隣駅に同時にコピーする命令を順に処理し、最終表示と各転送値を求める。

## API

`neighbor_broadcast_label_history(initial,roads,sources)`。値は符号付き 64 bit。自己辺・並行辺があっても単一の同時転送として扱う。

## 計算量

$B=\lceil\sqrt{2M+1}\rceil$。時間 $O((N+M)\log(N+M)+(Q+N)B)$、空間 $O(N+M+Q)$。

## なぜ正しいか

次数が $B$ 未満の発信局は隣駅に直接書き込み、それ以外では発信時刻と値だけを記録する。読み出し時に、自駅への直接書き込みと隣接する大次数局の最新発信を比べる。大次数局は $2M/B$ 以下なので、最新値を読み出すために全道路を見る必要はない。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/NeighborBroadcastLabelHistory.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto q=neighbor_broadcast_label_history({5,6,7},{{0,1},{1,2}},{0,1});
    assert((q.transmitted==std::vector<std::int64_t>{5,5}) && q.final[2]==5);
}
~~~
{% endraw %}
