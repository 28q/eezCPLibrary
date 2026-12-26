---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_12.cpp
    title: tests/sequence_transport/batch2_12.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_12.cpp
    title: tests/sequence_transport/official2_12.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/DegreeCappedLongestRoadTree.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DegreeCappedLongestRoadTree.hpp
  bundledCode: "#line 2 \"daily/algorithm/DegreeCappedLongestRoadTree.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/DegreeCappedLongestRoadTree.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/DegreeCappedLongestRoadTree.hpp\"\
    \n#include <optional>\n#include <utility>\n\nnamespace eez::daily {\nstruct DegreeCappedRoadPlan{int\
    \ diameter;std::vector<std::pair<int,int>>edges;};\ninline std::optional<DegreeCappedRoadPlan>\
    \ degree_capped_longest_road_tree(std::vector<int>cap){\n    using namespace transport_detail;int\
    \ n=size(cap.size());for(int x:cap)check(x>=0);DegreeCappedRoadPlan r{0,{}};if(n<2)return\
    \ r;\n    std::vector<int>core,leaf;for(int v=0;v<n;++v){if(!cap[v])return std::nullopt;(cap[v]>1?core:leaf).push_back(v);}\n\
    \    if(core.empty()){if(n!=2)return std::nullopt;r.edges.emplace_back(0,1);r.diameter=1;return\
    \ r;}\n    auto link=[&](int a,int b){--cap[a];--cap[b];r.edges.emplace_back(a,b);};\n\
    \    for(std::size_t i=1;i<core.size();++i)link(core[i-1],core[i]);\n    r.diameter=size(core.size())-1;std::size_t\
    \ idx=0;\n    if(idx<leaf.size()){link(core.front(),leaf[idx++]);++r.diameter;}\n\
    \    if(idx<leaf.size()){link(core.back(),leaf[idx++]);++r.diameter;}\n    for(int\
    \ v:core)while(cap[v]>0&&idx<leaf.size())link(v,leaf[idx++]);\n    if(idx!=leaf.size())return\
    \ std::nullopt;\n    return r;\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DegreeCappedLongestRoadTree.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/DegreeCappedLongestRoadTree.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <optional>\n#include <utility>\n\
    \nnamespace eez::daily {\nstruct DegreeCappedRoadPlan{int diameter;std::vector<std::pair<int,int>>edges;};\n\
    inline std::optional<DegreeCappedRoadPlan> degree_capped_longest_road_tree(std::vector<int>cap){\n\
    \    using namespace transport_detail;int n=size(cap.size());for(int x:cap)check(x>=0);DegreeCappedRoadPlan\
    \ r{0,{}};if(n<2)return r;\n    std::vector<int>core,leaf;for(int v=0;v<n;++v){if(!cap[v])return\
    \ std::nullopt;(cap[v]>1?core:leaf).push_back(v);}\n    if(core.empty()){if(n!=2)return\
    \ std::nullopt;r.edges.emplace_back(0,1);r.diameter=1;return r;}\n    auto link=[&](int\
    \ a,int b){--cap[a];--cap[b];r.edges.emplace_back(a,b);};\n    for(std::size_t\
    \ i=1;i<core.size();++i)link(core[i-1],core[i]);\n    r.diameter=size(core.size())-1;std::size_t\
    \ idx=0;\n    if(idx<leaf.size()){link(core.front(),leaf[idx++]);++r.diameter;}\n\
    \    if(idx<leaf.size()){link(core.back(),leaf[idx++]);++r.diameter;}\n    for(int\
    \ v:core)while(cap[v]>0&&idx<leaf.size())link(v,leaf[idx++]);\n    if(idx!=leaf.size())return\
    \ std::nullopt;\n    return r;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/DegreeCappedLongestRoadTree.hpp
  requiredBy:
  - tests/sequence_transport/batch2_12.cpp
  - tests/sequence_transport/official2_12.cpp
  timestamp: '2026-12-27 03:16:29+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/DegreeCappedLongestRoadTree.hpp
layout: document
title: "\u5404\u90FD\u5E02\u306E\u9053\u8DEF\u672C\u6570\u4E0A\u9650\u3092\u5B88\u308B\
  \u5168\u57DF\u6728\u306E\u6700\u5927\u76F4\u5F84\u3092\u69CB\u6210\u3059\u308B"
---

## 問題

各都市の次数上限から、許される連結な道路網で直径を最大にする木の辺列を返す。

## API

`degree_capped_longest_road_tree(cap)`。各次数上限は非負整数。`optional<DegreeCappedRoadPlan>` の `.diameter`, `.edges` を返す。空・単頂点の直径は 0、$N>1$ で孤立必須なら不可能。

## 計算量

時間・空間 $O(N)$。

## なぜ正しいか

直径をなす道の内部には、上限が 2 以上の都市しか置けない。これらをすべて一列に並べ、両端には可能なら上限 1 の都市を一つずつ置く。これで道に使える頂点数の上界に達する。他の上限 1 の都市は残る枠へ葉として接続する。枠が不足する場合は、どの連結グラフでも必要な次数和に足りない。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/DegreeCappedLongestRoadTree.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto r=degree_capped_longest_road_tree({1,3,2,1,1});
    assert(r && r->diameter==3 && r->edges.size()==4);
}
~~~
{% endraw %}
