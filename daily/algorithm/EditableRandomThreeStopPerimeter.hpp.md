---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_28.cpp
    title: tests/sequence_transport/batch2_28.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_28.cpp
    title: tests/sequence_transport/official2_28.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/EditableRandomThreeStopPerimeter.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EditableRandomThreeStopPerimeter.hpp
  bundledCode: "#line 2 \"daily/algorithm/EditableRandomThreeStopPerimeter.hpp\"\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/EditableRandomThreeStopPerimeter.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/EditableRandomThreeStopPerimeter.hpp\"\
    \n\nnamespace eez::daily {\nclass EditableRandomThreeStopPerimeter {\n    using\
    \ U=std::uint64_t;int n,root;std::vector<U> coeff;std::vector<std::uint32_t> w;U\
    \ total=0;\n    static U times(U x,U y){if(y&&x>std::numeric_limits<U>::max()/y)throw\
    \ std::overflow_error(\"trip perimeter\");return x*y;}\npublic:\n    EditableRandomThreeStopPerimeter(std::span<const\
    \ int> p,std::span<const std::uint32_t> lengths):n(transport_detail::size(p.size())),coeff(n),w(lengths.begin(),lengths.end()){\n\
    \        using namespace transport_detail;Tree t(p);root=t.root;check(n>=3&&p.size()==w.size());std::vector<int>\
    \ sub(n,1);\n        for(auto i=t.order.rbegin();i!=t.order.rend();++i){int u=*i;if(p[u]>=0){coeff[u]=U(sub[u])*(n-sub[u]);total=add(total,times(coeff[u],w[u]));sub[p[u]]+=sub[u];}}}\n\
    \    void set(int v,std::uint32_t length){transport_detail::check(0<=v&&v<n&&v!=root);\n\
    \        U next=transport_detail::add(total-times(coeff[v],w[v]),times(coeff[v],length));total=next;w[v]=length;}\n\
    \    U pair_sum()const{return total;}\n    long double expectation()const{return\
    \ 6.0L*total/(static_cast<long double>(n)*(n-1));}\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EditableRandomThreeStopPerimeter.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/EditableRandomThreeStopPerimeter.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n\nnamespace eez::daily {\nclass EditableRandomThreeStopPerimeter\
    \ {\n    using U=std::uint64_t;int n,root;std::vector<U> coeff;std::vector<std::uint32_t>\
    \ w;U total=0;\n    static U times(U x,U y){if(y&&x>std::numeric_limits<U>::max()/y)throw\
    \ std::overflow_error(\"trip perimeter\");return x*y;}\npublic:\n    EditableRandomThreeStopPerimeter(std::span<const\
    \ int> p,std::span<const std::uint32_t> lengths):n(transport_detail::size(p.size())),coeff(n),w(lengths.begin(),lengths.end()){\n\
    \        using namespace transport_detail;Tree t(p);root=t.root;check(n>=3&&p.size()==w.size());std::vector<int>\
    \ sub(n,1);\n        for(auto i=t.order.rbegin();i!=t.order.rend();++i){int u=*i;if(p[u]>=0){coeff[u]=U(sub[u])*(n-sub[u]);total=add(total,times(coeff[u],w[u]));sub[p[u]]+=sub[u];}}}\n\
    \    void set(int v,std::uint32_t length){transport_detail::check(0<=v&&v<n&&v!=root);\n\
    \        U next=transport_detail::add(total-times(coeff[v],w[v]),times(coeff[v],length));total=next;w[v]=length;}\n\
    \    U pair_sum()const{return total;}\n    long double expectation()const{return\
    \ 6.0L*total/(static_cast<long double>(n)*(n-1));}\n};\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/EditableRandomThreeStopPerimeter.hpp
  requiredBy:
  - tests/sequence_transport/official2_28.cpp
  - tests/sequence_transport/batch2_28.cpp
  timestamp: '2026-12-27 18:00:57+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/EditableRandomThreeStopPerimeter.hpp
layout: document
title: "\u9053\u8DEF\u9577\u306E\u66F4\u65B0\u306B\u8FFD\u5F93\u3059\u308B\u7121\u4F5C\
  \u70BA\u4E09\u99C5\u5468\u56DE\u306E\u5E73\u5747\u8DDD\u96E2"
---

## 問題

木の道路長を一本ずつ更新する。一様に選ばれた相異なる三駅を一周する距離の期待値を各更新後に求める。

## API

`EditableRandomThreeStopPerimeter(parent,length)`（3 駅以上）。`set(v,w)` は駅 `v` の親辺長を更新。`pair_sum()` は順序なし駅対距離の整数和、`expectation()` は `long double`。長さは非負 32 bit。和が `uint64_t` を超える入力・更新は `overflow_error`。

## 計算量

構築 $O(N)$、更新・照会 $O(1)$、空間 $O(N)$。

## なぜ正しいか

辺の片側に $s$ 駅あると $s(N-s)$ 対がそこを通る。各辺の距離和への係数は変化しないので一本の差し替えは定数時間。無作為な三駅の三辺はそれぞれ一様な無順序駅対だから、周回期待値は $6\sum_{u<v}d(u,v)/(N(N-1))$。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/EditableRandomThreeStopPerimeter.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    EditableRandomThreeStopPerimeter c(std::vector<int>{-1,0,1},std::vector<std::uint32_t>{0,2,3});
    assert(c.pair_sum()==10 && c.expectation()==10);
    c.set(1,1); assert(c.expectation()==8);
}
~~~
{% endraw %}
