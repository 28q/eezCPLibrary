---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_27.cpp
    title: tests/sequence_transport/batch2_27.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_27.cpp
    title: tests/sequence_transport/official2_27.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/RootReturnBudgetFullTreeTour.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RootReturnBudgetFullTreeTour.hpp
  bundledCode: "#line 2 \"daily/algorithm/RootReturnBudgetFullTreeTour.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/RootReturnBudgetFullTreeTour.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/RootReturnBudgetFullTreeTour.hpp\"\
    \n#include <functional>\n\nnamespace eez::daily {\nclass RootReturnBudgetFullTreeTour\
    \ {\n    std::vector<long long> saving{0};long long base;\npublic:\n    explicit\
    \ RootReturnBudgetFullTreeTour(std::span<const int> p){\n        using namespace\
    \ transport_detail;Tree t(p);base=2LL*(t.n-1);std::vector<int> leaf(t.n);std::vector<long\
    \ long> gain;\n        for(auto i=t.order.rbegin();i!=t.order.rend();++i){\n \
    \           int u=*i;if(t.child[u].empty()){leaf[u]=u;continue;}\n           \
    \ int h=t.child[u][0];for(int v:t.child[u])if(t.depth[leaf[v]]>t.depth[leaf[h]])h=v;\n\
    \            leaf[u]=leaf[h];for(int v:t.child[u])if(v!=h){long long x=t.depth[leaf[v]]-2LL*t.depth[u];if(x>0)gain.push_back(x);}\n\
    \        }\n        gain.push_back(t.depth[leaf[t.root]]);std::sort(gain.begin(),gain.end(),std::greater<>());\n\
    \        for(auto x:gain)saving.push_back(saving.back()+x);\n    }\n    long long\
    \ steps(std::uint64_t k)const{\n        std::size_t use=k>=saving.size()-1?saving.size()-1:static_cast<std::size_t>(k)+1;\n\
    \        return base-saving[use];\n    }\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RootReturnBudgetFullTreeTour.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/RootReturnBudgetFullTreeTour.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <functional>\n\nnamespace eez::daily\
    \ {\nclass RootReturnBudgetFullTreeTour {\n    std::vector<long long> saving{0};long\
    \ long base;\npublic:\n    explicit RootReturnBudgetFullTreeTour(std::span<const\
    \ int> p){\n        using namespace transport_detail;Tree t(p);base=2LL*(t.n-1);std::vector<int>\
    \ leaf(t.n);std::vector<long long> gain;\n        for(auto i=t.order.rbegin();i!=t.order.rend();++i){\n\
    \            int u=*i;if(t.child[u].empty()){leaf[u]=u;continue;}\n          \
    \  int h=t.child[u][0];for(int v:t.child[u])if(t.depth[leaf[v]]>t.depth[leaf[h]])h=v;\n\
    \            leaf[u]=leaf[h];for(int v:t.child[u])if(v!=h){long long x=t.depth[leaf[v]]-2LL*t.depth[u];if(x>0)gain.push_back(x);}\n\
    \        }\n        gain.push_back(t.depth[leaf[t.root]]);std::sort(gain.begin(),gain.end(),std::greater<>());\n\
    \        for(auto x:gain)saving.push_back(saving.back()+x);\n    }\n    long long\
    \ steps(std::uint64_t k)const{\n        std::size_t use=k>=saving.size()-1?saving.size()-1:static_cast<std::size_t>(k)+1;\n\
    \        return base-saving[use];\n    }\n};\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/RootReturnBudgetFullTreeTour.hpp
  requiredBy:
  - tests/sequence_transport/batch2_27.cpp
  - tests/sequence_transport/official2_27.cpp
  timestamp: '2026-12-27 18:00:57+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/RootReturnBudgetFullTreeTour.hpp
layout: document
title: "\u6839\u3078\u306E\u7121\u6599\u5E30\u9084\u56DE\u6570\u306B\u4E0A\u9650\u306E\
  \u3042\u308B\u6728\u306E\u5168\u9802\u70B9\u8A2A\u554F\u6700\u5C11\u79FB\u52D5"
---

## 問題

木の根から全駅を訪問する。隣の駅への移動は一手、任意の駅から根への帰還が高々 K 回だけ無料のとき、任意の駅で終了する最短の総歩数を求める。

## API

`RootReturnBudgetFullTreeTour(parent)` を一度構築。`steps(k)` は無料帰還を高々 `k` 回使うときの歩数。終了駅は自由。`k=0` も一駅だけの木も可。

## 計算量

構築 $O(N\log N)$、各照会 $O(1)$、空間 $O(N)$。

## なぜ正しいか

根から始まる行程を $k+1$ 本以下に分ける。ある親辺の下に終着点が $j$ 個あれば辺の必要歩数は $j>0$ のとき $j$、$j=0$ なら往復の 2。DFS で未選択枝を往復して達成できる。従って終着点を一つ増やす辺ごとの節約は初回 $+1$、以降 $-1$。各部分木の節約の限界値を降順に併合すると、上の辺では最大の一件だけ $+1$、他は $-1$ で順序は保たれる。各頂点で一番深い葉へ続く子を重く選ぶと、葉が最大の一件でなくなる位置は軽い辺の親。根の重経路の葉の利得は深さ、軽い子の重経路の葉はその深さから分岐親の深さの二倍を引いた値になる。正の上位 $k+1$ 件を取ればよい。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/RootReturnBudgetFullTreeTour.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    const std::vector<int> p{-1,0,0};
    RootReturnBudgetFullTreeTour plan(p);
    assert(plan.steps(0)==3 && plan.steps(1)==2);
}
~~~
{% endraw %}
