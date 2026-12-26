---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_10.cpp
    title: tests/sequence_transport/batch2_10.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_10.cpp
    title: tests/sequence_transport/official2_10.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/MinimumQuadraticRoadDegrees.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MinimumQuadraticRoadDegrees.hpp
  bundledCode: "#line 2 \"daily/algorithm/MinimumQuadraticRoadDegrees.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/MinimumQuadraticRoadDegrees.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/MinimumQuadraticRoadDegrees.hpp\"\
    \n#include <functional>\n#include <queue>\n#include <utility>\n\nnamespace eez::daily\
    \ {\nstruct QuadraticRoadDegreeResult{std::uint64_t cost;std::vector<int>degree;};\n\
    inline QuadraticRoadDegreeResult minimum_quadratic_road_degrees(const std::vector<std::uint32_t>&weight){\n\
    \    using namespace transport_detail;int n=size(weight.size());QuadraticRoadDegreeResult\
    \ a{0,std::vector<int>(n,n>1?1:0)};if(n<=1)return a;\n    using P=std::pair<U,int>;std::priority_queue<P,std::vector<P>,std::greater<P>>q;for(int\
    \ i=0;i<n;++i){a.cost=add(a.cost,weight[i]);q.emplace(3*U(weight[i]),i);}\n  \
    \  for(int step=0;step<n-2;++step){auto [delta,v]=q.top();q.pop();a.cost=add(a.cost,delta);++a.degree[v];\n\
    \        q.emplace((2*U(a.degree[v])+1)*weight[v],v);}\n    return a;\n}\n} //\
    \ namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MinimumQuadraticRoadDegrees.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/MinimumQuadraticRoadDegrees.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <functional>\n#include <queue>\n\
    #include <utility>\n\nnamespace eez::daily {\nstruct QuadraticRoadDegreeResult{std::uint64_t\
    \ cost;std::vector<int>degree;};\ninline QuadraticRoadDegreeResult minimum_quadratic_road_degrees(const\
    \ std::vector<std::uint32_t>&weight){\n    using namespace transport_detail;int\
    \ n=size(weight.size());QuadraticRoadDegreeResult a{0,std::vector<int>(n,n>1?1:0)};if(n<=1)return\
    \ a;\n    using P=std::pair<U,int>;std::priority_queue<P,std::vector<P>,std::greater<P>>q;for(int\
    \ i=0;i<n;++i){a.cost=add(a.cost,weight[i]);q.emplace(3*U(weight[i]),i);}\n  \
    \  for(int step=0;step<n-2;++step){auto [delta,v]=q.top();q.pop();a.cost=add(a.cost,delta);++a.degree[v];\n\
    \        q.emplace((2*U(a.degree[v])+1)*weight[v],v);}\n    return a;\n}\n} //\
    \ namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/MinimumQuadraticRoadDegrees.hpp
  requiredBy:
  - tests/sequence_transport/batch2_10.cpp
  - tests/sequence_transport/official2_10.cpp
  timestamp: '2026-12-27 03:16:29+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/MinimumQuadraticRoadDegrees.hpp
layout: document
title: "\u6B21\u6570\u4E8C\u4E57\u306B\u90FD\u5E02\u5225\u91CD\u307F\u3092\u639B\u3051\
  \u305F\u7DAD\u6301\u8CBB\u304C\u6700\u5C0F\u306E\u9053\u8DEF\u6728\u3092\u8A2D\u8A08\
  \u3059\u308B"
---

## 問題

各都市の非負重みから、全体を木で結び次数二乗に比例する維持費が最小になる次数と総費用を求める。

## API

`minimum_quadratic_road_degrees(weights)` は `{cost, degree}`。0 以上の `uint32_t` 重みを使い、0 または 1 頂点の費用は 0。総費用が `uint64_t` の範囲外なら例外。

## 計算量

$N$ 頂点に対して時間 $O(N\log N)$、空間 $O(N)$。

## なぜ正しいか

$N\ge2$ なら各次数は 1 以上、合計は $2N-2$ である。逆にこの条件を満たす次数は、各頂点を次数より一回少なく並べた Prüfer 列から木で実現できる。全頂点を次数 1 から始め、残る $N-2$ 回は一段増やす追加費用 $(2d+1)w$ の小さい順に選ぶ。同一頂点の追加費用は非減少なので、この貪欲法が最小。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/MinimumQuadraticRoadDegrees.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto r=minimum_quadratic_road_degrees({2,3,5});
    assert(r.cost==16 && r.degree==std::vector<int>({2,1,1}));
}
~~~
{% endraw %}
