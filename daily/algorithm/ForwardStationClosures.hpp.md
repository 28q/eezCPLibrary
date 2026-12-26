---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_01.cpp
    title: tests/sequence_transport/batch2_01.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_01.cpp
    title: tests/sequence_transport/official2_01.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ForwardStationClosures.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ForwardStationClosures.hpp
  bundledCode: "#line 2 \"daily/algorithm/ForwardStationClosures.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/ForwardStationClosures.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/ForwardStationClosures.hpp\"\
    \n#include <functional>\n#include <queue>\n#include <utility>\n\nnamespace eez::daily\
    \ {\ninline std::vector<int> forward_station_closures(int n,std::span<const std::pair<int,int>>\
    \ edges) {\n    transport_detail::check(n>0); std::vector<std::vector<int>> out(n);\n\
    \    for(auto [a,b]:edges) { transport_detail::check(0<=a && a<b && b<n); out[a].push_back(b);\
    \ }\n    std::vector<int> start(n,n),goal(n,n),res(n,-1); start[0]=0;goal.back()=0;\n\
    \    for(int a=0;a<n;++a) if(start[a]<n) for(int b:out[a]) start[b]=std::min(start[b],start[a]+1);\n\
    \    for(int a=n-1;a>=0;--a) for(int b:out[a]) if(goal[b]<n) goal[a]=std::min(goal[a],goal[b]+1);\n\
    \    using Item=std::pair<int,int>;\n    std::priority_queue<Item,std::vector<Item>,std::greater<>>\
    \ candidates;\n    for(int k=1;k<n-1;++k) {\n        int a=k-1;\n        if(start[a]<n)\
    \ for(int b:out[a]) if(b>k && goal[b]<n)\n            candidates.emplace(start[a]+1+goal[b],b);\n\
    \        while(!candidates.empty() && candidates.top().second<=k) candidates.pop();\n\
    \        if(!candidates.empty()) res[k]=candidates.top().first;\n    }\n    return\
    \ res;\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ForwardStationClosures.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ForwardStationClosures.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <functional>\n#include <queue>\n\
    #include <utility>\n\nnamespace eez::daily {\ninline std::vector<int> forward_station_closures(int\
    \ n,std::span<const std::pair<int,int>> edges) {\n    transport_detail::check(n>0);\
    \ std::vector<std::vector<int>> out(n);\n    for(auto [a,b]:edges) { transport_detail::check(0<=a\
    \ && a<b && b<n); out[a].push_back(b); }\n    std::vector<int> start(n,n),goal(n,n),res(n,-1);\
    \ start[0]=0;goal.back()=0;\n    for(int a=0;a<n;++a) if(start[a]<n) for(int b:out[a])\
    \ start[b]=std::min(start[b],start[a]+1);\n    for(int a=n-1;a>=0;--a) for(int\
    \ b:out[a]) if(goal[b]<n) goal[a]=std::min(goal[a],goal[b]+1);\n    using Item=std::pair<int,int>;\n\
    \    std::priority_queue<Item,std::vector<Item>,std::greater<>> candidates;\n\
    \    for(int k=1;k<n-1;++k) {\n        int a=k-1;\n        if(start[a]<n) for(int\
    \ b:out[a]) if(b>k && goal[b]<n)\n            candidates.emplace(start[a]+1+goal[b],b);\n\
    \        while(!candidates.empty() && candidates.top().second<=k) candidates.pop();\n\
    \        if(!candidates.empty()) res[k]=candidates.top().first;\n    }\n    return\
    \ res;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/ForwardStationClosures.hpp
  requiredBy:
  - tests/sequence_transport/batch2_01.cpp
  - tests/sequence_transport/official2_01.cpp
  timestamp: '2026-12-27 01:59:52+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ForwardStationClosures.hpp
layout: document
title: "\u524D\u5411\u304D\u4EA4\u901A\u7DB2\u3067\u5404\u99C5\u3092\u9589\u9396\u3057\
  \u305F\u3068\u304D\u306E\u6700\u5C11\u79FB\u52D5\u56DE\u6570"
---

## 問題

番号の増える方向のみに移動できる交通網が与えられる。各駅を1つずつ閉鎖した場合の、駅0から終点までの最少移動回数をすべて求める。

対応する競技問題: [ABC291F](https://atcoder.jp/contests/abc291/tasks/abc291_f)。

## API

`forward_station_closures(n,roads)` は長さ $N$ の結果を返す。辺は0始まり `(from,to)` で `from<to`。各要素は最短辺数または −1。始点・終点を閉鎖する場合も −1。$N\ge1$。

## 計算量

$O(N+M\log M)$ 時間、$O(N+M)$ 領域。辺長幅に制限はない。

## なぜ正しいか

駅 $k$ を通らない経路は必ず1本の辺 $u<k<v$ を通る。この辺の前後はそれぞれ $k$ より前、後にしかないため、閉鎖前の始点距離・終点距離をそのまま使える。閉鎖駅を右に掃引し、辺の担当開区間が現在駅を含む候補の最小値をヒープで取得する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/ForwardStationClosures.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<int,int>> a{{0,1},{1,3},{0,2},{2,3}};
    assert(forward_station_closures(4,a)==std::vector<int>({-1,2,2,-1}));
}
~~~
{% endraw %}
