---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_31.cpp
    title: tests/sequence_transport/batch2_31.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_31.cpp
    title: tests/sequence_transport/official2_31.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/IrredundantPositiveRoadMetric.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IrredundantPositiveRoadMetric.hpp
  bundledCode: "#line 2 \"daily/algorithm/IrredundantPositiveRoadMetric.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/daily/algorithm/IrredundantPositiveRoadMetric.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/IrredundantPositiveRoadMetric.hpp\"\
    \n#include <optional>\n#include <tuple>\n\nnamespace eez::daily {\nstruct IrredundantPositiveRoadMetric\
    \ {\n    using U=std::uint64_t;struct Plan{std::vector<std::tuple<int,int,U>>\
    \ edges;U total=0;};\n    static std::optional<Plan> realize(const std::vector<std::vector<U>>&d){\n\
    \        using namespace transport_detail;int n=size(d.size());for(auto&r:d)check(r.size()==d.size());\n\
    \        for(int i=0;i<n;++i){if(d[i][i])return {};for(int j=0;j<i;++j)if(!d[i][j]||d[i][j]!=d[j][i])return\
    \ {};}\n        Plan a;for(int i=0;i<n;++i)for(int j=0;j<i;++j){auto w=d[i][j];bool\
    \ split=false;for(int k=0;k<n;++k)if(k!=i&&k!=j&&d[i][k]<=w){\n              \
    \  U need=w-d[i][k];if(d[k][j]<need)return {};if(d[k][j]==need)split=true;}\n\
    \            if(!split)a.edges.emplace_back(j,i,w);}\n        for(auto [u,v,w]:a.edges){(void)u;(void)v;a.total=add(a.total,w);}\n\
    \        return a;\n    }\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IrredundantPositiveRoadMetric.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/IrredundantPositiveRoadMetric.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <optional>\n#include <tuple>\n\
    \nnamespace eez::daily {\nstruct IrredundantPositiveRoadMetric {\n    using U=std::uint64_t;struct\
    \ Plan{std::vector<std::tuple<int,int,U>> edges;U total=0;};\n    static std::optional<Plan>\
    \ realize(const std::vector<std::vector<U>>&d){\n        using namespace transport_detail;int\
    \ n=size(d.size());for(auto&r:d)check(r.size()==d.size());\n        for(int i=0;i<n;++i){if(d[i][i])return\
    \ {};for(int j=0;j<i;++j)if(!d[i][j]||d[i][j]!=d[j][i])return {};}\n        Plan\
    \ a;for(int i=0;i<n;++i)for(int j=0;j<i;++j){auto w=d[i][j];bool split=false;for(int\
    \ k=0;k<n;++k)if(k!=i&&k!=j&&d[i][k]<=w){\n                U need=w-d[i][k];if(d[k][j]<need)return\
    \ {};if(d[k][j]==need)split=true;}\n            if(!split)a.edges.emplace_back(j,i,w);}\n\
    \        for(auto [u,v,w]:a.edges){(void)u;(void)v;a.total=add(a.total,w);}\n\
    \        return a;\n    }\n};\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/IrredundantPositiveRoadMetric.hpp
  requiredBy:
  - tests/sequence_transport/official2_31.cpp
  - tests/sequence_transport/batch2_31.cpp
  timestamp: '2026-12-27 18:35:28+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/IrredundantPositiveRoadMetric.hpp
layout: document
title: "\u5168\u9802\u70B9\u5BFE\u6B63\u8DDD\u96E2\u884C\u5217\u3092\u5B9F\u73FE\u3059\
  \u308B\u6700\u5C0F\u91CD\u307F\u30B0\u30E9\u30D5"
---

## 問題

対称な整数距離表が与えられる。正の長さの無向道路で表の全距離を実現できるか判定し、可能なら道路の総延長が最小となる網を求める。

## API

`realize(distance)`。正方 64 ビット符号なし行列を渡す。対角が 0、非対角が正、対称で三角不等式を満たす場合に `{edges,total}` を返す。非正方は入力エラー、距離表として実現できない場合は `nullopt`。最小網の辺重みの総和が収まらなければ `overflow_error`。

## 計算量

時間 $O(N^3)$、出力辺数を $E$ として補助空間 $O(1)$、出力空間 $O(E)$。

## なぜ正しいか

三角不等式に違反すれば実現不能。それ以外で、$i$ と $j$ の間に等号を与える別駅がなければ直接辺は不可欠である。等号を与える駅があれば、正の距離なので二つの区間は元より短く、短い距離から帰納して不可欠辺のみで元の最短距離を実現できる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/IrredundantPositiveRoadMetric.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    using P=IrredundantPositiveRoadMetric;std::vector<std::vector<P::U>> a{{0,3,8},{3,0,5},{8,5,0}};
    auto v=P::realize(a);assert(v && v->edges.size()==2 && v->total==8);
}
~~~
{% endraw %}
