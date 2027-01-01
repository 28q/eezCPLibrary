---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_18.cpp
    title: tests/sequence_transport/batch2_18.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_18.cpp
    title: tests/sequence_transport/official2_18.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/NoncrossingRoadShortcutStream.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NoncrossingRoadShortcutStream.hpp
  bundledCode: "#line 2 \"daily/algorithm/NoncrossingRoadShortcutStream.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/daily/algorithm/NoncrossingRoadShortcutStream.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/NoncrossingRoadShortcutStream.hpp\"\
    \n#include <numeric>\n#include <utility>\n\nnamespace eez::daily {\ninline std::vector<int>\
    \ noncrossing_road_shortcut_stream(int n,const std::vector<std::pair<int,int>>&\
    \ requests){\n    using namespace transport_detail;check(n>0);auto sorted=requests;for(auto\
    \ [l,r]:sorted)check(l>=0 && l<r && r<n);\n    std::sort(sorted.begin(),sorted.end(),[](auto\
    \ a,auto b){return a.first!=b.first?a.first<b.first:a.second>b.second;});std::vector<int>\
    \ ends;\n    for(auto[l,r]:sorted){while(!ends.empty() && ends.back()<=l)ends.pop_back();check(ends.empty()\
    \ || r<=ends.back());ends.push_back(r);}\n    std::vector<int> next(n),d;for(int\
    \ i=0;i<n;++i)next[i]=(i==n-1?-1:i+1);int dist=n-1;\n    for(auto [l,r]:requests){if(next[l]>=0\
    \ && next[l]<r){int u=next[l];while(u<r){int v=next[u];next[u]=-1;--dist;u=v;}next[l]=r;}d.push_back(dist);}\n\
    \    return d;\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NoncrossingRoadShortcutStream.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/NoncrossingRoadShortcutStream.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <numeric>\n#include <utility>\n\
    \nnamespace eez::daily {\ninline std::vector<int> noncrossing_road_shortcut_stream(int\
    \ n,const std::vector<std::pair<int,int>>& requests){\n    using namespace transport_detail;check(n>0);auto\
    \ sorted=requests;for(auto [l,r]:sorted)check(l>=0 && l<r && r<n);\n    std::sort(sorted.begin(),sorted.end(),[](auto\
    \ a,auto b){return a.first!=b.first?a.first<b.first:a.second>b.second;});std::vector<int>\
    \ ends;\n    for(auto[l,r]:sorted){while(!ends.empty() && ends.back()<=l)ends.pop_back();check(ends.empty()\
    \ || r<=ends.back());ends.push_back(r);}\n    std::vector<int> next(n),d;for(int\
    \ i=0;i<n;++i)next[i]=(i==n-1?-1:i+1);int dist=n-1;\n    for(auto [l,r]:requests){if(next[l]>=0\
    \ && next[l]<r){int u=next[l];while(u<r){int v=next[u];next[u]=-1;--dist;u=v;}next[l]=r;}d.push_back(dist);}\n\
    \    return d;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/NoncrossingRoadShortcutStream.hpp
  requiredBy:
  - tests/sequence_transport/batch2_18.cpp
  - tests/sequence_transport/official2_18.cpp
  timestamp: '2026-12-27 03:32:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/NoncrossingRoadShortcutStream.hpp
layout: document
title: "\u4EA4\u5DEE\u3057\u306A\u3044\u9806\u65B9\u5411\u8FBA\u306E\u9010\u6B21\u8FFD\
  \u52A0\u306B\u3088\u308B\u59CB\u70B9\u7D42\u70B9\u6700\u77ED\u8DDD\u96E2"
---

## 問題

一方向の一本道に、互いに厳密交差しない順方向の近道を順次加える。追加のたびに端から端への最少辺数を求める。

## API

`noncrossing_road_shortcut_stream(n, additions)`。区間 $(a,b)$ は $0\le a<b<N$。$a<c<b<d$ の厳密交差は禁止し、入力時に検査する。包含・共有端は可。

## 計算量

非交差検査は $O(Q\log Q)$。その後の全更新合計 $O(N+Q)$、空間 $O(N+Q)$。

## なぜ正しいか

採用中の最短経路を単方向リストにする。新辺がその経路の途中を飛ばすなら、間の頂点を全て除ける。厳密交差は禁止なので、飛ばされた頂点を後で発進点にしても既存の飛び越しの外へ抜けられない。一度除いた頂点は再訪不要である。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/NoncrossingRoadShortcutStream.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert((noncrossing_road_shortcut_stream(5,{{1,3},{0,4}})==std::vector<int>{3,1}));
}
~~~
{% endraw %}
