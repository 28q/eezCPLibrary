---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_04.cpp
    title: tests/sequence_transport/batch2_04.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_04.cpp
    title: tests/sequence_transport/official2_04.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/AlternatingBarterChain.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AlternatingBarterChain.hpp
  bundledCode: "#line 2 \"daily/algorithm/AlternatingBarterChain.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/AlternatingBarterChain.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/AlternatingBarterChain.hpp\"\
    \n#include <set>\n#include <queue>\n#include <utility>\n#include <array>\n\nnamespace\
    \ eez::daily {\nstruct BarterValue{std::uint32_t left,right;};\ninline std::pair<std::vector<int>,std::vector<int>>\
    \ alternating_barter_chains(std::span<const BarterValue> l,std::span<const BarterValue>\
    \ r,std::uint32_t gap){\n    using namespace transport_detail;int n=size(l.size()),m=size(r.size());check(n<=std::numeric_limits<int>::max()-m);\n\
    \    std::array<std::set<std::pair<std::uint32_t,int>>,2> free;\n    std::array<std::span<const\
    \ BarterValue>,2> goods{l,r};std::array<std::vector<int>,2>d{std::vector<int>(n,-1),std::vector<int>(m,-1)};\n\
    \    std::queue<std::pair<int,int>>q;for(int s=0;s<2;++s)for(int i=0;i<int(goods[s].size());++i){\n\
    \        auto p=goods[s][i];auto v=s?p.left:p.right;if(!v){d[s][i]=1;q.emplace(s,i);}else\
    \ free[s].emplace(v,i);}\n    while(!q.empty()){auto [s,i]=q.front();q.pop();auto\
    \ p=goods[s][i];auto upper=s?p.right:p.left;auto& bag=free[1-s];\n        auto\
    \ it=bag.lower_bound({upper>gap?upper-gap:0,-1});\n        while(it!=bag.end()&&it->first<=upper){int\
    \ j=it->second;it=bag.erase(it);d[1-s][j]=d[s][i]+1;q.emplace(1-s,j);}}\n    return\
    \ {std::move(d[0]),std::move(d[1])};\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AlternatingBarterChain.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/AlternatingBarterChain.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <set>\n#include <queue>\n#include\
    \ <utility>\n#include <array>\n\nnamespace eez::daily {\nstruct BarterValue{std::uint32_t\
    \ left,right;};\ninline std::pair<std::vector<int>,std::vector<int>> alternating_barter_chains(std::span<const\
    \ BarterValue> l,std::span<const BarterValue> r,std::uint32_t gap){\n    using\
    \ namespace transport_detail;int n=size(l.size()),m=size(r.size());check(n<=std::numeric_limits<int>::max()-m);\n\
    \    std::array<std::set<std::pair<std::uint32_t,int>>,2> free;\n    std::array<std::span<const\
    \ BarterValue>,2> goods{l,r};std::array<std::vector<int>,2>d{std::vector<int>(n,-1),std::vector<int>(m,-1)};\n\
    \    std::queue<std::pair<int,int>>q;for(int s=0;s<2;++s)for(int i=0;i<int(goods[s].size());++i){\n\
    \        auto p=goods[s][i];auto v=s?p.left:p.right;if(!v){d[s][i]=1;q.emplace(s,i);}else\
    \ free[s].emplace(v,i);}\n    while(!q.empty()){auto [s,i]=q.front();q.pop();auto\
    \ p=goods[s][i];auto upper=s?p.right:p.left;auto& bag=free[1-s];\n        auto\
    \ it=bag.lower_bound({upper>gap?upper-gap:0,-1});\n        while(it!=bag.end()&&it->first<=upper){int\
    \ j=it->second;it=bag.erase(it);d[1-s][j]=d[s][i]+1;q.emplace(1-s,j);}}\n    return\
    \ {std::move(d[0]),std::move(d[1])};\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/AlternatingBarterChain.hpp
  requiredBy:
  - tests/sequence_transport/official2_04.cpp
  - tests/sequence_transport/batch2_04.cpp
  timestamp: '2026-12-27 02:25:53+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/AlternatingBarterChain.hpp
layout: document
title: "\u4E8C\u7A2E\u985E\u306E\u9802\u70B9\u96C6\u5408\u3092\u4EA4\u4E92\u306B\u9032\
  \u3080\u8A55\u4FA1\u5024\u5DEE\u5236\u7D04\u4ED8\u304D\u6700\u77ED\u5230\u9054\u6570"
---

## 問題

二者の品ごとに両者の評価額がある。受取側が評価0なら終了、それ以外は直前と近い評価の品を返す。各開始品の最少贈答回数。

## API

`alternating_barter_chains(left,right,gap)`。各品 `BarterValue{left,right}` は非負の `uint32_t` 評価。両側の所有数は異なってよい。`pair<vector<int>,vector<int>>` はそれぞれを最初に渡したときの個数で、失敗は -1。

## 計算量

全品数を $N$ として時間 $O(N\log N)$、空間 $O(N)$。

## なぜ正しいか

受け取った品の評価が 0 となる状態を始点に、贈答の向きを反転して BFS する。返信した人の評価が $v$ のとき、一つ前の品の評価は $[v-D,v]$ に限られる。評価順の集合から未探索の品だけを列挙、削除するので一品は一度しか列挙されない。最短の贈答列は単純なので同じ品を使い回さない。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/AlternatingBarterChain.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<BarterValue> l{{1,1},{5,0}},r{{4,2},{1,4}};
    assert((alternating_barter_chains(l,r,1).first==std::vector<int>{3,1}));
}
~~~
{% endraw %}
