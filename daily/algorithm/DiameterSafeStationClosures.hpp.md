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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/DiameterSafeStationClosures.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DiameterSafeStationClosures.hpp
  bundledCode: "#line 2 \"daily/algorithm/DiameterSafeStationClosures.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/DiameterSafeStationClosures.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/DiameterSafeStationClosures.hpp\"\
    \n\nnamespace eez::daily {\nstruct ClosureRoad {int u,v;std::uint32_t length;};\n\
    inline std::uint32_t diameter_safe_station_closures(int n,const std::vector<ClosureRoad>&\
    \ roads,std::uint64_t cap){\n    using namespace transport_detail;check(n>=0);if(n>15)throw\
    \ std::length_error(\"station closure subset limit\");\n    const U inf=std::numeric_limits<U>::max()/4;std::vector<std::vector<U>>\
    \ base(n,std::vector<U>(n,inf));\n    for(int i=0;i<n;++i)base[i][i]=0;\n    for(auto[u,v,w]:roads){check(u>=0\
    \ && u<n && v>=0 && v<n);base[u][v]=base[v][u]=std::min(base[u][v],U(w));}\n \
    \   std::uint32_t count=0;\n    for(int mask=0;mask<(1<<n);++mask){std::vector<int>\
    \ open;for(int i=0;i<n;++i)if(mask>>i&1)open.push_back(i);\n        auto d=base;for(int\
    \ k:open)for(int i:open)for(int j:open)d[i][j]=std::min(d[i][j],d[i][k]+d[k][j]);\n\
    \        bool valid=true;for(int i:open)for(int j:open)if(d[i][j]==inf || d[i][j]>cap)valid=false;\n\
    \        count+=valid;\n    }\n    return count;\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DiameterSafeStationClosures.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/DiameterSafeStationClosures.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n\nnamespace eez::daily {\nstruct ClosureRoad\
    \ {int u,v;std::uint32_t length;};\ninline std::uint32_t diameter_safe_station_closures(int\
    \ n,const std::vector<ClosureRoad>& roads,std::uint64_t cap){\n    using namespace\
    \ transport_detail;check(n>=0);if(n>15)throw std::length_error(\"station closure\
    \ subset limit\");\n    const U inf=std::numeric_limits<U>::max()/4;std::vector<std::vector<U>>\
    \ base(n,std::vector<U>(n,inf));\n    for(int i=0;i<n;++i)base[i][i]=0;\n    for(auto[u,v,w]:roads){check(u>=0\
    \ && u<n && v>=0 && v<n);base[u][v]=base[v][u]=std::min(base[u][v],U(w));}\n \
    \   std::uint32_t count=0;\n    for(int mask=0;mask<(1<<n);++mask){std::vector<int>\
    \ open;for(int i=0;i<n;++i)if(mask>>i&1)open.push_back(i);\n        auto d=base;for(int\
    \ k:open)for(int i:open)for(int j:open)d[i][j]=std::min(d[i][j],d[i][k]+d[k][j]);\n\
    \        bool valid=true;for(int i:open)for(int j:open)if(d[i][j]==inf || d[i][j]>cap)valid=false;\n\
    \        count+=valid;\n    }\n    return count;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/DiameterSafeStationClosures.hpp
  requiredBy:
  - tests/sequence_transport/batch2_18.cpp
  - tests/sequence_transport/official2_18.cpp
  timestamp: '2026-12-27 03:32:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/DiameterSafeStationClosures.hpp
layout: document
title: "\u8A98\u5C0E\u90E8\u5206\u30B0\u30E9\u30D5\u306E\u5168\u9802\u70B9\u5BFE\u8DDD\
  \u96E2\u304C\u95BE\u5024\u4EE5\u4E0B\u3068\u306A\u308B\u9802\u70B9\u90E8\u5206\u96C6\
  \u5408\u6570"
---

## 問題

重み付き無向道路網で支店の部分集合を閉鎖し、その頂点を通る道路を使えなくする。営業店間の全最短距離が上限以下となる閉鎖集合を数える。

## API

`diameter_safe_station_closures(n, roads, cap)`。`ClosureRoad{u,v,length}` の列（長さ非負）。$N\le15$、平行道路可。

## 計算量

時間 $O(M+2^N N^3)$、補助空間 $O(N^2)$。

## なぜ正しいか

営業状態の部分集合を一度ずつ選ぶ。閉じた頂点を中継できないため、選ばれた頂点だけを使って全対最短距離を計算する。全ての対が有限で上限以下なら、まさに許された閉鎖集合である。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/DiameterSafeStationClosures.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(diameter_safe_station_closures(3,{{0,1,1},{1,2,1}},1)==6);
}
~~~
{% endraw %}
