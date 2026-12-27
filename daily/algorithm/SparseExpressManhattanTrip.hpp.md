---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_07.cpp
    title: tests/sequence_transport/batch2_07.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_07.cpp
    title: tests/sequence_transport/official2_07.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SparseExpressManhattanTrip.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SparseExpressManhattanTrip.hpp
  bundledCode: "#line 2 \"daily/algorithm/SparseExpressManhattanTrip.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/SparseExpressManhattanTrip.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/SparseExpressManhattanTrip.hpp\"\
    \n\nnamespace eez::daily {\nstruct ExpressPoint{std::int32_t x,y;};struct ExpressRoad{ExpressPoint\
    \ from,to;std::uint32_t cost;};\ninline std::uint64_t sparse_express_fare(ExpressPoint\
    \ start,ExpressPoint finish,std::span<const ExpressRoad>roads){\n    using namespace\
    \ transport_detail;int m=size(roads.size());auto gap=[](std::int32_t a,std::int32_t\
    \ b)->U{return a<b?std::int64_t(b)-a:std::int64_t(a)-b;};\n    auto walk=[&](ExpressPoint\
    \ x,ExpressPoint y){return gap(x.x,y.x)+gap(x.y,y.y);};\n    U ans=walk(start,finish);std::vector<U>d(m);std::vector<bool>used(m);\n\
    \    for(int i=0;i<m;++i)d[i]=walk(start,roads[i].from)+roads[i].cost;\n    for(int\
    \ rep=0;rep<m;++rep){int u=-1;for(int i=0;i<m;++i)if(!used[i]&&(u<0||d[i]<d[u]))u=i;\n\
    \        if(d[u]>=ans)break;\n        used[u]=true;auto p=roads[u].to;ans=std::min(ans,d[u]+walk(p,finish));\n\
    \        for(int i=0;i<m;++i)if(!used[i])d[i]=std::min(d[i],d[u]+walk(p,roads[i].from)+roads[i].cost);}\n\
    \    return ans;\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SparseExpressManhattanTrip.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/SparseExpressManhattanTrip.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n\nnamespace eez::daily {\nstruct ExpressPoint{std::int32_t\
    \ x,y;};struct ExpressRoad{ExpressPoint from,to;std::uint32_t cost;};\ninline\
    \ std::uint64_t sparse_express_fare(ExpressPoint start,ExpressPoint finish,std::span<const\
    \ ExpressRoad>roads){\n    using namespace transport_detail;int m=size(roads.size());auto\
    \ gap=[](std::int32_t a,std::int32_t b)->U{return a<b?std::int64_t(b)-a:std::int64_t(a)-b;};\n\
    \    auto walk=[&](ExpressPoint x,ExpressPoint y){return gap(x.x,y.x)+gap(x.y,y.y);};\n\
    \    U ans=walk(start,finish);std::vector<U>d(m);std::vector<bool>used(m);\n \
    \   for(int i=0;i<m;++i)d[i]=walk(start,roads[i].from)+roads[i].cost;\n    for(int\
    \ rep=0;rep<m;++rep){int u=-1;for(int i=0;i<m;++i)if(!used[i]&&(u<0||d[i]<d[u]))u=i;\n\
    \        if(d[u]>=ans)break;\n        used[u]=true;auto p=roads[u].to;ans=std::min(ans,d[u]+walk(p,finish));\n\
    \        for(int i=0;i<m;++i)if(!used[i])d[i]=std::min(d[i],d[u]+walk(p,roads[i].from)+roads[i].cost);}\n\
    \    return ans;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/SparseExpressManhattanTrip.hpp
  requiredBy:
  - tests/sequence_transport/batch2_07.cpp
  - tests/sequence_transport/official2_07.cpp
  timestamp: '2026-12-27 02:42:39+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SparseExpressManhattanTrip.hpp
layout: document
title: "\u5E73\u9762\u306E\u81EA\u7531\u79FB\u52D5\u3068\u7279\u6025\u9053\u8DEF\u3092\
  \u7D44\u307F\u5408\u308F\u305B\u3066\u6700\u5C11\u904B\u8CC3\u306B\u3059\u308B"
---

## 問題

平面はマンハッタン距離で自由に移動できる。端点と料金が指定された有向特急を好きなだけ使い、出発地から目的地への最少運賃。

## API

`sparse_express_fare(start,finish,roads)`。 `ExpressPoint{x,y}` は 32 ビット整数座標、`ExpressRoad{from,to,cost}` は片方向の特急。自由移動と特急のどちらを何度使ってもよい。

## 計算量

特急数を $K$ として時間 $O(K^2)$、空間 $O(K)$。

## なぜ正しいか

特急と特急の間を自由移動する区間は、その両端のマンハッタン距離に短縮できる。特急の終点だけを状態に持ち、次の特急の始点へ歩く費用とその特急代を一辺として暗黙的に探索する。最後に目的地へ直接歩く候補を比較する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/SparseExpressManhattanTrip.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<ExpressRoad> e{{{1,1},{5,5},1}};
    assert(sparse_express_fare({0,0},{6,5},e)==4);
}
~~~
{% endraw %}
