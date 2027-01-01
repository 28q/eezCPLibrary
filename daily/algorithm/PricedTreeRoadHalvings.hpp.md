---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_15.cpp
    title: tests/sequence_transport/batch2_15.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_15.cpp
    title: tests/sequence_transport/official2_15.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/PricedTreeRoadHalvings.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PricedTreeRoadHalvings.hpp
  bundledCode: "#line 2 \"daily/algorithm/PricedTreeRoadHalvings.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/PricedTreeRoadHalvings.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/PricedTreeRoadHalvings.hpp\"\
    \n#include <array>\n#include <functional>\n\nnamespace eez::daily {\ninline std::uint64_t\
    \ priced_tree_road_halvings(const std::vector<int>& p,const std::vector<std::uint32_t>&\
    \ length,const std::vector<int>& price,std::uint64_t budget){\n    using namespace\
    \ transport_detail;\n    Tree t(p);check(length.size()==p.size() && price.size()==p.size()\
    \ && !length[t.root] && !price[t.root]);\n    std::vector<U> leaves(t.n);std::array<std::vector<U>,2>\
    \ savings;U total=0;\n    for(auto it=t.order.rbegin();it!=t.order.rend();++it){int\
    \ v=*it;\n        if(t.child[v].empty())leaves[v]=1;\n        if(v==t.root)continue;\n\
    \        leaves[p[v]]+=leaves[v];check(price[v]==1 || price[v]==2);U w=length[v];total=add(total,w*leaves[v]);\n\
    \        for(;w;w/=2)savings[price[v]-1].push_back((w-w/2)*leaves[v]);\n    }\n\
    \    if(total<=budget)return 0;\n    U target=total-budget;\n    for(auto& a:savings){std::sort(a.begin(),a.end(),std::greater<U>());U\
    \ sum=0;\n        for(auto& x:a){U inc=x;x=sum;sum+=inc;}a.push_back(sum);}\n\
    \    U best=std::numeric_limits<U>::max();const auto& a=savings[0];const auto&\
    \ b=savings[1];\n    for(std::size_t i=0;i<b.size();++i){U remaining=target> b[i]?target-b[i]:0;auto\
    \ it=std::lower_bound(a.begin(),a.end(),remaining);\n        if(it!=a.end())best=std::min(best,2*U(i)+U(it-a.begin()));}\n\
    \    return best;\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PricedTreeRoadHalvings.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/PricedTreeRoadHalvings.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <array>\n#include <functional>\n\
    \nnamespace eez::daily {\ninline std::uint64_t priced_tree_road_halvings(const\
    \ std::vector<int>& p,const std::vector<std::uint32_t>& length,const std::vector<int>&\
    \ price,std::uint64_t budget){\n    using namespace transport_detail;\n    Tree\
    \ t(p);check(length.size()==p.size() && price.size()==p.size() && !length[t.root]\
    \ && !price[t.root]);\n    std::vector<U> leaves(t.n);std::array<std::vector<U>,2>\
    \ savings;U total=0;\n    for(auto it=t.order.rbegin();it!=t.order.rend();++it){int\
    \ v=*it;\n        if(t.child[v].empty())leaves[v]=1;\n        if(v==t.root)continue;\n\
    \        leaves[p[v]]+=leaves[v];check(price[v]==1 || price[v]==2);U w=length[v];total=add(total,w*leaves[v]);\n\
    \        for(;w;w/=2)savings[price[v]-1].push_back((w-w/2)*leaves[v]);\n    }\n\
    \    if(total<=budget)return 0;\n    U target=total-budget;\n    for(auto& a:savings){std::sort(a.begin(),a.end(),std::greater<U>());U\
    \ sum=0;\n        for(auto& x:a){U inc=x;x=sum;sum+=inc;}a.push_back(sum);}\n\
    \    U best=std::numeric_limits<U>::max();const auto& a=savings[0];const auto&\
    \ b=savings[1];\n    for(std::size_t i=0;i<b.size();++i){U remaining=target> b[i]?target-b[i]:0;auto\
    \ it=std::lower_bound(a.begin(),a.end(),remaining);\n        if(it!=a.end())best=std::min(best,2*U(i)+U(it-a.begin()));}\n\
    \    return best;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/PricedTreeRoadHalvings.hpp
  requiredBy:
  - tests/sequence_transport/batch2_15.cpp
  - tests/sequence_transport/official2_15.cpp
  timestamp: '2026-12-27 03:32:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/PricedTreeRoadHalvings.hpp
layout: document
title: "\u8CBB\u75281\u30FB2\u306E\u8FBA\u91CD\u307F\u534A\u6E1B\u64CD\u4F5C\u3067\
  \u6839\u304B\u3089\u8449\u3078\u306E\u8DDD\u96E2\u548C\u3092\u95BE\u5024\u4EE5\u4E0B\
  \u306B\u3059\u308B\u6700\u5C0F\u8CBB\u7528"
---

## 問題

重み付き根付き木で、道路ごとに 1 または 2 の費用で長さを切り捨て半減できる。全葉への距離和を上限以下にする最小費用を求める。

## API

`priced_tree_road_halvings(parent, length, price, budget)`。根以外で `price` は 1/2、根はダミー値 `(length,price)=(0,0)`。初期距離和が `uint64_t` に収まる入力を対象とし、超過は例外。

## 計算量

辺を 0 になるまで半減する全回数を $H$ とすると、時間 $O(N+H\log H)$、空間 $O(N+H)$。

## なぜ正しいか

辺の長さの削減に子孫葉数を掛けたものが総距離の削減量。各辺で連続する削減効果は非増加なので、同一単価から決まった回数使う最良値は効果の大きい順の累積和で得られる（同率なら先行操作を先に取る）。単価 2 の回数を試し、残りを満たす単価 1 の最少回数を二分探索する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/PricedTreeRoadHalvings.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(priced_tree_road_halvings({-1,0,0},{0,8,2},{0,2,1},6)==2);
}
~~~
{% endraw %}
