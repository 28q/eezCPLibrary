---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_43.cpp
    title: tests/sequence_transport/batch2_43.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_43.cpp
    title: tests/sequence_transport/official2_43.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ExactLengthRoadOpeningThresholds.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ExactLengthRoadOpeningThresholds.hpp
  bundledCode: "#line 2 \"daily/algorithm/ExactLengthRoadOpeningThresholds.hpp\"\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ExactLengthRoadOpeningThresholds.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/ExactLengthRoadOpeningThresholds.hpp\"\
    \n#include <utility>\n\nnamespace eez::daily {\nstruct ExactLengthRoadOpeningThresholds\
    \ {\n    static std::vector<int> first(int n,const std::vector<std::pair<int,int>>&\
    \ arcs,int s,std::uint64_t len){\n        using transport_detail::check;check(s>=0&&s<n);int\
    \ m=transport_detail::size(arcs.size());check(m<std::numeric_limits<int>::max());int\
    \ inf=m+1;\n        using Matrix=std::vector<std::vector<int>>;Matrix a(n,std::vector<int>(n,inf));std::vector<int>\
    \ v(n,inf);v[s]=0;\n        for(int i=0;i<m;++i){auto[u,w]=arcs[i];check(u>=0&&u<n&&w>=0&&w<n);a[u][w]=std::min(a[u][w],i+1);}\n\
    \        while(len){if(len&1){std::vector<int> next(n,inf);for(int i=0;i<n;++i)for(int\
    \ j=0;j<n;++j)next[j]=std::min(next[j],std::max(v[i],a[i][j]));v.swap(next);}\n\
    \            len>>=1;if(!len)break;Matrix b(n,std::vector<int>(n,inf));for(int\
    \ i=0;i<n;++i)for(int k=0;k<n;++k)if(a[i][k]!=inf)\n                for(int j=0;j<n;++j)b[i][j]=std::min(b[i][j],std::max(a[i][k],a[k][j]));\n\
    \            a.swap(b);}\n        for(auto&x:v)if(x==inf)x=-1;\n        return\
    \ v;\n    }\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ExactLengthRoadOpeningThresholds.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ExactLengthRoadOpeningThresholds.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <utility>\n\nnamespace eez::daily\
    \ {\nstruct ExactLengthRoadOpeningThresholds {\n    static std::vector<int> first(int\
    \ n,const std::vector<std::pair<int,int>>& arcs,int s,std::uint64_t len){\n  \
    \      using transport_detail::check;check(s>=0&&s<n);int m=transport_detail::size(arcs.size());check(m<std::numeric_limits<int>::max());int\
    \ inf=m+1;\n        using Matrix=std::vector<std::vector<int>>;Matrix a(n,std::vector<int>(n,inf));std::vector<int>\
    \ v(n,inf);v[s]=0;\n        for(int i=0;i<m;++i){auto[u,w]=arcs[i];check(u>=0&&u<n&&w>=0&&w<n);a[u][w]=std::min(a[u][w],i+1);}\n\
    \        while(len){if(len&1){std::vector<int> next(n,inf);for(int i=0;i<n;++i)for(int\
    \ j=0;j<n;++j)next[j]=std::min(next[j],std::max(v[i],a[i][j]));v.swap(next);}\n\
    \            len>>=1;if(!len)break;Matrix b(n,std::vector<int>(n,inf));for(int\
    \ i=0;i<n;++i)for(int k=0;k<n;++k)if(a[i][k]!=inf)\n                for(int j=0;j<n;++j)b[i][j]=std::min(b[i][j],std::max(a[i][k],a[k][j]));\n\
    \            a.swap(b);}\n        for(auto&x:v)if(x==inf)x=-1;\n        return\
    \ v;\n    }\n};\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/ExactLengthRoadOpeningThresholds.hpp
  requiredBy:
  - tests/sequence_transport/official2_43.cpp
  - tests/sequence_transport/batch2_43.cpp
  timestamp: '2026-12-28 17:56:05+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ExactLengthRoadOpeningThresholds.hpp
layout: document
title: "\u6709\u5411\u8FBA\u8FFD\u52A0\u5217\u3067\u3061\u3087\u3046\u3069 K \u6B69\
  \u3067\u5230\u9054\u53EF\u80FD\u3068\u306A\u308B\u6700\u65E9\u6642\u523B"
---

## 問題

有向辺を順に追加する。ちょうど指定歩数で始点から各頂点へ到達できる最初の追加時刻を求める。

## API

`first(n,arcs,source,length)`。有向辺を 1 始まりの時刻順に指定。$L=0$ は始点のみ時刻0。

## 計算量

時間 $O(M+N^3\log L)$（$L<2$ の場合は $O(M+N^2)$）、空間 $O(N^2)$。

## なぜ正しいか

行程の使用可能時刻はその辺の開通時刻の最大値。二つの部分行程をつなぐと最大、複数行程から選ぶと最小を取る。この積で距離一歩の表を二乗し、指定長を二進展開して始点ベクトルに適用する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/ExactLengthRoadOpeningThresholds.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert((ExactLengthRoadOpeningThresholds::first(3,{{1,2},{0,1}},0,2)==std::vector<int>{-1,-1,2}));
}
~~~
{% endraw %}
