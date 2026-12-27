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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/BinaryCargoSubtreeReshuffleCost.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BinaryCargoSubtreeReshuffleCost.hpp
  bundledCode: "#line 2 \"daily/algorithm/BinaryCargoSubtreeReshuffleCost.hpp\"\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/BinaryCargoSubtreeReshuffleCost.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/BinaryCargoSubtreeReshuffleCost.hpp\"\
    \n#include <optional>\n#include <array>\n\nnamespace eez::daily {\nstruct BinaryCargoSubtreeReshuffleCost\
    \ {\n    static std::optional<std::uint64_t> solve(std::span<const int> p,std::span<const\
    \ std::uint32_t> price,std::span<const int> a,std::span<const int> b){\n     \
    \   using namespace transport_detail;Tree t(p);check(p.size()==price.size()&&p.size()==a.size()&&p.size()==b.size());bits(a);bits(b);\n\
    \        std::vector<std::uint32_t> cheap(price.begin(),price.end());std::vector<std::array<int,2>>\
    \ miss(t.n);\n        for(int u:t.order){if(p[u]>=0)cheap[u]=std::min(cheap[u],cheap[p[u]]);if(a[u]!=b[u])++miss[u][a[u]];}\n\
    \        U total=0;for(auto it=t.order.rbegin();it!=t.order.rend();++it){int v=*it,k=std::min(miss[v][0],miss[v][1]);total+=2*U(k)*cheap[v];\n\
    \            miss[v][0]-=k;miss[v][1]-=k;if(p[v]>=0)for(int j=0;j<2;++j)miss[p[v]][j]+=miss[v][j];}\n\
    \        if(miss[t.root][0]||miss[t.root][1])return {};\n        return total;\n\
    \    }\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BinaryCargoSubtreeReshuffleCost.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/BinaryCargoSubtreeReshuffleCost.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <optional>\n#include <array>\n\
    \nnamespace eez::daily {\nstruct BinaryCargoSubtreeReshuffleCost {\n    static\
    \ std::optional<std::uint64_t> solve(std::span<const int> p,std::span<const std::uint32_t>\
    \ price,std::span<const int> a,std::span<const int> b){\n        using namespace\
    \ transport_detail;Tree t(p);check(p.size()==price.size()&&p.size()==a.size()&&p.size()==b.size());bits(a);bits(b);\n\
    \        std::vector<std::uint32_t> cheap(price.begin(),price.end());std::vector<std::array<int,2>>\
    \ miss(t.n);\n        for(int u:t.order){if(p[u]>=0)cheap[u]=std::min(cheap[u],cheap[p[u]]);if(a[u]!=b[u])++miss[u][a[u]];}\n\
    \        U total=0;for(auto it=t.order.rbegin();it!=t.order.rend();++it){int v=*it,k=std::min(miss[v][0],miss[v][1]);total+=2*U(k)*cheap[v];\n\
    \            miss[v][0]-=k;miss[v][1]-=k;if(p[v]>=0)for(int j=0;j<2;++j)miss[p[v]][j]+=miss[v][j];}\n\
    \        if(miss[t.root][0]||miss[t.root][1])return {};\n        return total;\n\
    \    }\n};\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/BinaryCargoSubtreeReshuffleCost.hpp
  requiredBy:
  - tests/sequence_transport/official2_28.cpp
  - tests/sequence_transport/batch2_28.cpp
  timestamp: '2026-12-27 18:00:57+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/BinaryCargoSubtreeReshuffleCost.hpp
layout: document
title: "\u90E8\u5206\u6728\u3054\u3068\u306E\u5358\u4FA1\u3067\u4E8C\u8272\u7A4D\u8377\
  \u3092\u76EE\u6A19\u914D\u7F6E\u3078\u4E26\u3079\u66FF\u3048\u308B"
---

## 問題

各駅の二値の積荷と目標値、根付き木の駅単価がある。ある駅の部分木内から任意個の荷を選び、個数にその駅の単価を掛けた費用で並べ替えるときの最小費用を求める。

## API

`BinaryCargoSubtreeReshuffleCost::solve(parent, price, before, after)` は `optional<uint64_t>`。配置は各駅 0/1、単価は非負 32 bit。入力は同じ長さの配列。

## 計算量

時間・空間 $O(N)$。

## なぜ正しいか

逆向きの誤配置一組は、その共通祖先のうち最安の場所で二点を交換できる。任意の部分置換は、動いたゼロと一を対応させても余計に費用を使わない。各点の単価を祖先上の最小単価に置くと子へ進むほど高くならない。部分木の中でできる組は先に対応させても上のより安い選択を失わないので、子から未対応個数を合算して解ける。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/BinaryCargoSubtreeReshuffleCost.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    const std::vector<int> p{-1,0,0}, a{0,1,0}, b{0,0,1};
    assert(BinaryCargoSubtreeReshuffleCost::solve(p,std::vector<std::uint32_t>{4,1,2},a,b)==8);
}
~~~
{% endraw %}
