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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/TreeStockRedistribution.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TreeStockRedistribution.hpp
  bundledCode: "#line 2 \"daily/algorithm/TreeStockRedistribution.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/TreeStockRedistribution.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/TreeStockRedistribution.hpp\"\
    \n#include <optional>\n\nnamespace eez::daily {\nstruct StockTreeMove{int from,to;std::uint64_t\
    \ quantity;};\ninline std::optional<std::vector<StockTreeMove>> tree_stock_redistribution(const\
    \ std::vector<int>&parent,\n    const std::vector<std::uint32_t>&initial,const\
    \ std::vector<std::uint32_t>&goal){\n    using namespace transport_detail;check(initial.size()==parent.size()&&goal.size()==parent.size());\n\
    \    if(parent.empty())return std::vector<StockTreeMove>{};\n    Tree tr(parent);std::vector<std::int64_t>excess(tr.n);std::vector<StockTreeMove>up,down;\n\
    \    for(int v=0;v<tr.n;++v)excess[v]=std::int64_t(initial[v])-goal[v];\n    for(auto\
    \ it=tr.order.rbegin();it!=tr.order.rend();++it){int v=*it,p=parent[v];if(p<0)continue;\n\
    \        excess[p]+=excess[v];if(excess[v]>0)up.push_back({v,p,U(excess[v])});if(excess[v]<0)down.push_back({p,v,U(-excess[v])});}\n\
    \    if(excess[tr.root])return std::nullopt;\n    up.insert(up.end(),down.rbegin(),down.rend());return\
    \ up;\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TreeStockRedistribution.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/TreeStockRedistribution.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <optional>\n\nnamespace eez::daily\
    \ {\nstruct StockTreeMove{int from,to;std::uint64_t quantity;};\ninline std::optional<std::vector<StockTreeMove>>\
    \ tree_stock_redistribution(const std::vector<int>&parent,\n    const std::vector<std::uint32_t>&initial,const\
    \ std::vector<std::uint32_t>&goal){\n    using namespace transport_detail;check(initial.size()==parent.size()&&goal.size()==parent.size());\n\
    \    if(parent.empty())return std::vector<StockTreeMove>{};\n    Tree tr(parent);std::vector<std::int64_t>excess(tr.n);std::vector<StockTreeMove>up,down;\n\
    \    for(int v=0;v<tr.n;++v)excess[v]=std::int64_t(initial[v])-goal[v];\n    for(auto\
    \ it=tr.order.rbegin();it!=tr.order.rend();++it){int v=*it,p=parent[v];if(p<0)continue;\n\
    \        excess[p]+=excess[v];if(excess[v]>0)up.push_back({v,p,U(excess[v])});if(excess[v]<0)down.push_back({p,v,U(-excess[v])});}\n\
    \    if(excess[tr.root])return std::nullopt;\n    up.insert(up.end(),down.rbegin(),down.rend());return\
    \ up;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/TreeStockRedistribution.hpp
  requiredBy:
  - tests/sequence_transport/batch2_10.cpp
  - tests/sequence_transport/official2_10.cpp
  timestamp: '2026-12-27 03:16:29+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/TreeStockRedistribution.hpp
layout: document
title: "\u6728\u306E\u8FBA\u306B\u6CBF\u3046\u975E\u8CA0\u5728\u5EAB\u306E\u4E00\u62EC\
  \u79FB\u9001\u306B\u3088\u308B\u6307\u5B9A\u5206\u5E03\u4E00\u81F4\u306E\u6700\u5C11\
  \u64CD\u4F5C\u5217"
---

## 問題

木の各頂点の初期量と目標量から、在庫を超えない一括輸送による最少回数の移動列を返す。

## API

`tree_stock_redistribution(parent, initial, goal)`。各倉庫の在庫は `uint32_t`。`optional<vector<StockTreeMove>>` の各操作は `{from,to,quantity}`。隣接間の任意の正量を 1 回で移す。重み付き単位輸送費を求める `DynamicTreeTransport` とは目的量が異なる。

## 計算量

時間・空間とも $O(N)$。

## なぜ正しいか

辺を切った部分木の初期在庫合計と目標合計の差が、必ずその辺を通る正味量になる。差が非零の辺は少なくとも一度使わなければならない。まず余剰の部分木から上へ帰りがけ順に送る。次に不足の部分木へ上から下へ送る。この順なら各頂点は外部へ送る前に必要な分を受け取れるので、非零辺を各一回使う下界を達成できる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/TreeStockRedistribution.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto r=tree_stock_redistribution({-1,0,0},{0,4,0},{1,1,2});
    assert(r && r->size()==2 && r->front().quantity==3);
}
~~~
{% endraw %}
