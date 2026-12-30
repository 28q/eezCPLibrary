---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_14.cpp
    title: tests/sequence_transport/batch2_14.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_14.cpp
    title: tests/sequence_transport/official2_14.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/MarkedRoadTupleItineraries.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MarkedRoadTupleItineraries.hpp
  bundledCode: "#line 2 \"daily/algorithm/MarkedRoadTupleItineraries.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/MarkedRoadTupleItineraries.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/MarkedRoadTupleItineraries.hpp\"\
    \n\nnamespace eez::daily {\ninline std::uint32_t marked_road_tuple_itineraries(const\
    \ std::vector<int>& p,const std::vector<int>& marked,std::uint64_t k,std::uint32_t\
    \ mod) {\n    using namespace transport_detail;\n    Tree t(p); check(p.size()==marked.size()\
    \ && mod); bits(marked);check(!marked[t.root]);\n    if(k<=1)return 0;\n    std::vector<int>\
    \ root(t.n),cnt(t.n);\n    for(int v:t.order){root[v]=(v==t.root || marked[v])?v:root[p[v]];\
    \ ++cnt[root[v]];}\n    auto pw=[&](U x) {U a=1%mod; x%=mod;for(U e=k;e;e/=2){if(e%2)a=a*x%mod;\
    \ x=x*x%mod;}return a;};\n    U ans=pw(t.n);\n    for(int s:cnt) if(s) ans=(ans+mod-pw(s))%mod;\n\
    \    return static_cast<std::uint32_t>(ans);\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MarkedRoadTupleItineraries.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/MarkedRoadTupleItineraries.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n\nnamespace eez::daily {\ninline std::uint32_t\
    \ marked_road_tuple_itineraries(const std::vector<int>& p,const std::vector<int>&\
    \ marked,std::uint64_t k,std::uint32_t mod) {\n    using namespace transport_detail;\n\
    \    Tree t(p); check(p.size()==marked.size() && mod); bits(marked);check(!marked[t.root]);\n\
    \    if(k<=1)return 0;\n    std::vector<int> root(t.n),cnt(t.n);\n    for(int\
    \ v:t.order){root[v]=(v==t.root || marked[v])?v:root[p[v]]; ++cnt[root[v]];}\n\
    \    auto pw=[&](U x) {U a=1%mod; x%=mod;for(U e=k;e;e/=2){if(e%2)a=a*x%mod; x=x*x%mod;}return\
    \ a;};\n    U ans=pw(t.n);\n    for(int s:cnt) if(s) ans=(ans+mod-pw(s))%mod;\n\
    \    return static_cast<std::uint32_t>(ans);\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/MarkedRoadTupleItineraries.hpp
  requiredBy:
  - tests/sequence_transport/official2_14.cpp
  - tests/sequence_transport/batch2_14.cpp
  timestamp: '2026-12-27 03:16:29+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/MarkedRoadTupleItineraries.hpp
layout: document
title: "\u6307\u5B9A\u8FBA\u3092\u5C11\u306A\u304F\u3068\u3082\u4E00\u5EA6\u901A\u308B\
  \ K \u9802\u70B9\u306E\u5217\u306E\u500B\u6570"
---

## 問題

辺に印のある木と整数 K に対し、K 個の訪問地点を順に最短路で結んだとき印付き辺を通る地点列を数える。

## API

`marked_road_tuple_itineraries(parent, marked, k, mod)`。根に対応する `marked` は 0、他は親辺の印 (0/1)。`mod>0`。長さ 0, 1 の答えは 0。

## 計算量

時間 $O(N+C\log K)$、空間 $O(N)$（$C$ は印なし連結成分数、$K\ge2$）。

## なぜ正しいか

印付き辺を使わないことと、全訪問地点が同じ印なし連結成分に属することは同値。長さ正の列について全列から各成分内に閉じる列を引く。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/MarkedRoadTupleItineraries.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(marked_road_tuple_itineraries({-1,0,1},{0,1,0},2,100)==4);
}
~~~
{% endraw %}
