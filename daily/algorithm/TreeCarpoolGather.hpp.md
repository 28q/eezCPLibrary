---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch01.cpp
    title: tests/sequence_transport/batch01.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/TreeCarpoolGather.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TreeCarpoolGather.hpp
  bundledCode: "#line 2 \"daily/algorithm/TreeCarpoolGather.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/TreeCarpoolGather.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/TreeCarpoolGather.hpp\"\
    \n\nnamespace eez::daily {\nstruct TreeCarpoolGather {std::uint64_t trips;std::vector<std::uint64_t>\
    \ by_child;};\n// Each upward trip carries up to seats[v] passengers, who can\
    \ transfer at stops.\ninline TreeCarpoolGather tree_carpool_gather(std::span<const\
    \ int> parent,\n        std::span<const std::uint64_t> people,std::span<const\
    \ std::uint64_t> seats) {\n    using namespace transport_detail;Tree t(parent);\n\
    \    check(people.size()==parent.size() && seats.size()==parent.size());\n   \
    \ std::vector<U> a(people.begin(),people.end());TreeCarpoolGather ans{0,std::vector<U>(t.n)};\n\
    \    for(auto it=t.order.rbegin();it!=t.order.rend();++it) if(*it!=t.root) {\n\
    \        int v=*it;check(seats[v]>0);\n        U cnt=a[v]/seats[v]+(a[v]%seats[v]!=0);ans.by_child[v]=cnt;\n\
    \        ans.trips=add(ans.trips,cnt);\n        if(parent[v]!=t.root)a[parent[v]]=add(a[parent[v]],a[v]);\n\
    \    }\n    return ans;\n}\n}\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TreeCarpoolGather.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/TreeCarpoolGather.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n\nnamespace eez::daily {\nstruct TreeCarpoolGather\
    \ {std::uint64_t trips;std::vector<std::uint64_t> by_child;};\n// Each upward\
    \ trip carries up to seats[v] passengers, who can transfer at stops.\ninline TreeCarpoolGather\
    \ tree_carpool_gather(std::span<const int> parent,\n        std::span<const std::uint64_t>\
    \ people,std::span<const std::uint64_t> seats) {\n    using namespace transport_detail;Tree\
    \ t(parent);\n    check(people.size()==parent.size() && seats.size()==parent.size());\n\
    \    std::vector<U> a(people.begin(),people.end());TreeCarpoolGather ans{0,std::vector<U>(t.n)};\n\
    \    for(auto it=t.order.rbegin();it!=t.order.rend();++it) if(*it!=t.root) {\n\
    \        int v=*it;check(seats[v]>0);\n        U cnt=a[v]/seats[v]+(a[v]%seats[v]!=0);ans.by_child[v]=cnt;\n\
    \        ans.trips=add(ans.trips,cnt);\n        if(parent[v]!=t.root)a[parent[v]]=add(a[parent[v]],a[v]);\n\
    \    }\n    return ans;\n}\n}\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/TreeCarpoolGather.hpp
  requiredBy:
  - tests/sequence_transport/batch01.cpp
  timestamp: '2026-12-25 01:47:08+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/TreeCarpoolGather.hpp
layout: document
title: "\u6728\u306E\u5404\u9802\u70B9\u304B\u3089\u6839\u3078\u306E\u5B9A\u54E1\u4ED8\
  \u304D\u79FB\u9001\u306E\u6700\u5C0F\u8CBB\u7528"
---

## 問題

木の各頂点の乗客数と各辺を上る車の定員が与えられる。合流点で自由に乗り換えられるとき、全員を根へ運ぶ最小の延べ走行回数を求める。

## API

`tree_carpool_gather(parent,people,seats)` は最小延べ走行回数・各辺で必要な便数を返す。

people, seats は uint64_t 配列。非根 v の辺定員は正。各頂点で必要な台数の車を用意でき、下向き移動は不要。by_child[v] は親へ向かう便数。部分木の乗客数（根を除く）と戻り値は uint64_t に収まる必要がある。

親配列は0始まりで、根だけ `-1` とする。空の木、閉路、範囲外の親は `invalid_argument`。

## 計算量

$N$ は頂点数。 時間 $O(N)$、補助領域 $O(N)$。

## なぜ正しいか

根への経路は一意なので、ある辺の通過人数はその下の部分木の人口に等しい。各辺で定員まで詰めて最後の端数だけ別便にすれば、全ての辺の切り上げ下界を同時に達成する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/TreeCarpoolGather.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<int> parent{-1,0,1}; std::vector<std::uint64_t> people{0,1,3}, seats{0,3,2};
    auto r=tree_carpool_gather(parent,people,seats);
    assert(r.trips==4);
}
~~~
{% endraw %}
