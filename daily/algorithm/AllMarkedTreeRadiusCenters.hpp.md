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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/AllMarkedTreeRadiusCenters.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AllMarkedTreeRadiusCenters.hpp
  bundledCode: "#line 2 \"daily/algorithm/AllMarkedTreeRadiusCenters.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/AllMarkedTreeRadiusCenters.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/AllMarkedTreeRadiusCenters.hpp\"\
    \n#include <numeric>\n\nnamespace eez::daily {\ninline std::vector<int> all_marked_tree_radius_centers(const\
    \ std::vector<int>&parent,const std::vector<int>&marked,int radius){\n    using\
    \ namespace transport_detail;check(radius>=0);if(parent.empty()){check(marked.empty());return\
    \ {};}Tree t(parent);for(int v:marked)check(v>=0&&v<t.n);\n    if(marked.empty()){std::vector<int>all(t.n);std::iota(all.begin(),all.end(),0);return\
    \ all;}\n    auto distances=[&](int src){std::vector<int>d(t.n,-1),todo{src};d[src]=0;for(std::size_t\
    \ i=0;i<todo.size();++i){int v=todo[i];auto go=[&](int u){\n                if(u>=0&&d[u]<0){d[u]=d[v]+1;todo.push_back(u);}};go(parent[v]);for(int\
    \ u:t.child[v])go(u);}return d;};\n    auto far=[&](const std::vector<int>&d){int\
    \ a=marked[0];for(int v:marked)if(d[v]>d[a])a=v;return a;};\n    int a=far(distances(marked[0]));auto\
    \ da=distances(a),db=distances(far(da));std::vector<int>answer;\n    for(int v=0;v<t.n;++v)if(std::max(da[v],db[v])<=radius)answer.push_back(v);\n\
    \    return answer;\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AllMarkedTreeRadiusCenters.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/AllMarkedTreeRadiusCenters.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <numeric>\n\nnamespace eez::daily\
    \ {\ninline std::vector<int> all_marked_tree_radius_centers(const std::vector<int>&parent,const\
    \ std::vector<int>&marked,int radius){\n    using namespace transport_detail;check(radius>=0);if(parent.empty()){check(marked.empty());return\
    \ {};}Tree t(parent);for(int v:marked)check(v>=0&&v<t.n);\n    if(marked.empty()){std::vector<int>all(t.n);std::iota(all.begin(),all.end(),0);return\
    \ all;}\n    auto distances=[&](int src){std::vector<int>d(t.n,-1),todo{src};d[src]=0;for(std::size_t\
    \ i=0;i<todo.size();++i){int v=todo[i];auto go=[&](int u){\n                if(u>=0&&d[u]<0){d[u]=d[v]+1;todo.push_back(u);}};go(parent[v]);for(int\
    \ u:t.child[v])go(u);}return d;};\n    auto far=[&](const std::vector<int>&d){int\
    \ a=marked[0];for(int v:marked)if(d[v]>d[a])a=v;return a;};\n    int a=far(distances(marked[0]));auto\
    \ da=distances(a),db=distances(far(da));std::vector<int>answer;\n    for(int v=0;v<t.n;++v)if(std::max(da[v],db[v])<=radius)answer.push_back(v);\n\
    \    return answer;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/AllMarkedTreeRadiusCenters.hpp
  requiredBy:
  - tests/sequence_transport/batch2_12.cpp
  - tests/sequence_transport/official2_12.cpp
  timestamp: '2026-12-27 03:16:29+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/AllMarkedTreeRadiusCenters.hpp
layout: document
title: "\u3059\u3079\u3066\u306E\u6307\u5B9A\u5730\u70B9\u306B\u5236\u9650\u8DDD\u96E2\
  \u5185\u3067\u5230\u9054\u3067\u304D\u308B\u6728\u306E\u51FA\u767A\u5730\u3092\u9078\
  \u3076"
---

## 問題

木の上の複数の必須地点と距離上限に対し、どの必須地点へもその距離以内で到達できる頂点を列挙する。

## API

`all_marked_tree_radius_centers(parent, marked, radius)`。無重み木。指定の重複可、$radius\ge0$。指定点なしなら全頂点が条件を満たす。

## 計算量

$N$ 頂点・$K$ 個の指定に対して時間 $O(N+K)$、空間 $O(N)$（入力を除く）。

## なぜ正しいか

指定点集合の直径の両端を $a,b$ とする。木の距離では、任意頂点 $v$ から最も遠い指定点までの距離は $\max(d(v,a),d(v,b))$。直径路への各点の付着位置を考えると、その路からの枝はどちらの直径端をも追い越せない。任意指定点から最遠の指定点、そこからさらに最遠の指定点を求めれば直径端になる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/AllMarkedTreeRadiusCenters.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert((all_marked_tree_radius_centers({-1,0,1,1},{0,2},1)==std::vector<int>{1}));
}
~~~
{% endraw %}
