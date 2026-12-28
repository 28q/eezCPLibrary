---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportPreorder.hpp
    title: daily/algorithm/detail/TransportPreorder.hpp
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_38.cpp
    title: tests/sequence_transport/batch2_38.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_38.cpp
    title: tests/sequence_transport/official2_38.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ThresholdTruckTollsOnRootRoad.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ThresholdTruckTollsOnRootRoad.hpp
  bundledCode: "#line 2 \"daily/algorithm/ThresholdTruckTollsOnRootRoad.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/daily/algorithm/ThresholdTruckTollsOnRootRoad.hpp.html\n\
    #line 2 \"daily/algorithm/detail/TransportPreorder.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/detail/TransportPreorder.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/detail/TransportPreorder.hpp\"\
    \n#include <utility>\nnamespace eez::daily::transport_detail {\nstruct Preorder{\n\
    \    std::vector<int> first,past,at;\n    explicit Preorder(const Tree& t):first(t.n),past(t.n){\n\
    \        std::vector<std::pair<int,bool>> stack{{t.root,false}};while(!stack.empty()){auto[v,exit]=stack.back();stack.pop_back();\n\
    \            if(exit){past[v]=static_cast<int>(at.size());continue;}first[v]=static_cast<int>(at.size());at.push_back(v);stack.emplace_back(v,true);\n\
    \            for(auto it=t.child[v].rbegin();it!=t.child[v].rend();++it)stack.emplace_back(*it,false);}\n\
    \    }\n    bool contains(int a,int b) const{return first[a]<=first[b] && first[b]<past[a];}\n\
    };\n}\n#line 4 \"daily/algorithm/ThresholdTruckTollsOnRootRoad.hpp\"\n#include\
    \ <numeric>\n\nnamespace eez::daily {\nstruct ThresholdTruckTollsOnRootRoad {\n\
    \    struct Order{int station;std::uint32_t weight;};\n    static std::vector<std::uint64_t>\
    \ answer(const std::vector<int>& p,const std::vector<std::uint32_t>& limit,const\
    \ std::vector<std::uint64_t>& toll,const std::vector<Order>& orders) {\n     \
    \   using namespace transport_detail;Tree t(p);check(p.size()==limit.size()&&p.size()==toll.size()&&!limit[t.root]&&!toll[t.root]);Preorder\
    \ tour(t);\n        auto edges=t.order;edges.erase(edges.begin());std::sort(edges.begin(),edges.end(),[&](int\
    \ x,int y){return limit[x]<limit[y];});\n        std::vector<int>idx(size(orders.size()));std::iota(idx.begin(),idx.end(),0);for(auto\
    \ z:orders)check(0<=z.station&&z.station<t.n);\n        std::sort(idx.begin(),idx.end(),[&](int\
    \ a,int b){return orders[a].weight<orders[b].weight;});\n        std::size_t n=p.size(),j=0;std::vector<U>seg(2*n),res(orders.size());\n\
    \        auto mark=[&](int v){auto l=n+tour.first[v],r=n+tour.past[v];for(;l<r;l/=2,r/=2){if(l%2){seg[l]=std::gcd(seg[l],toll[v]);++l;}if(r%2){--r;seg[r]=std::gcd(seg[r],toll[v]);}}};\n\
    \        for(int id:idx){auto z=orders[id];while(j<edges.size()&&limit[edges[j]]<=z.weight)mark(edges[j++]);\n\
    \            for(auto i=n+tour.first[z.station];i;i/=2)res[id]=std::gcd(res[id],seg[i]);}\n\
    \        return res;\n    }\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ThresholdTruckTollsOnRootRoad.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ThresholdTruckTollsOnRootRoad.hpp.html\n\
    #include \"detail/TransportPreorder.hpp\"\n#include <numeric>\n\nnamespace eez::daily\
    \ {\nstruct ThresholdTruckTollsOnRootRoad {\n    struct Order{int station;std::uint32_t\
    \ weight;};\n    static std::vector<std::uint64_t> answer(const std::vector<int>&\
    \ p,const std::vector<std::uint32_t>& limit,const std::vector<std::uint64_t>&\
    \ toll,const std::vector<Order>& orders) {\n        using namespace transport_detail;Tree\
    \ t(p);check(p.size()==limit.size()&&p.size()==toll.size()&&!limit[t.root]&&!toll[t.root]);Preorder\
    \ tour(t);\n        auto edges=t.order;edges.erase(edges.begin());std::sort(edges.begin(),edges.end(),[&](int\
    \ x,int y){return limit[x]<limit[y];});\n        std::vector<int>idx(size(orders.size()));std::iota(idx.begin(),idx.end(),0);for(auto\
    \ z:orders)check(0<=z.station&&z.station<t.n);\n        std::sort(idx.begin(),idx.end(),[&](int\
    \ a,int b){return orders[a].weight<orders[b].weight;});\n        std::size_t n=p.size(),j=0;std::vector<U>seg(2*n),res(orders.size());\n\
    \        auto mark=[&](int v){auto l=n+tour.first[v],r=n+tour.past[v];for(;l<r;l/=2,r/=2){if(l%2){seg[l]=std::gcd(seg[l],toll[v]);++l;}if(r%2){--r;seg[r]=std::gcd(seg[r],toll[v]);}}};\n\
    \        for(int id:idx){auto z=orders[id];while(j<edges.size()&&limit[edges[j]]<=z.weight)mark(edges[j++]);\n\
    \            for(auto i=n+tour.first[z.station];i;i/=2)res[id]=std::gcd(res[id],seg[i]);}\n\
    \        return res;\n    }\n};\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportPreorder.hpp
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/ThresholdTruckTollsOnRootRoad.hpp
  requiredBy:
  - tests/sequence_transport/batch2_38.cpp
  - tests/sequence_transport/official2_38.cpp
  timestamp: '2026-12-28 17:18:14+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ThresholdTruckTollsOnRootRoad.hpp
layout: document
title: "\u7A4D\u8F09\u91CF\u3092\u95BE\u5024\u3068\u3057\u3066\u5E30\u8DEF\u306B\u304B\
  \u304B\u308B\u901A\u884C\u6599\u306E\u6700\u5927\u516C\u7D04\u6570"
---

## 問題

根付き木の道路に重量制限と通行料がある。各注文は指定駅から根へ戻り、積載量が制限以上の道路で通行料を支払う。各注文の料金の最大公約数を求める。

## API

`ThresholdTruckTollsOnRootRoad::answer(parent,limit,toll,orders)`。各親辺に `uint32_t` の荷重閾値・`uint64_t` の通行料を指定。注文は `Order{station,weight}`。根の親は `-1`、根の閾値・料金は 0。

## 計算量

時間 $O((N+Q)\log(N+Q))$、空間 $O(N+Q)$。料金は固定幅 64 bit とする。

## なぜ正しいか

出発駅から根へ通る道路は、その下端の部分木に出発駅が含まれる場合だけである。閾値を昇順にして道路を有効にし、DFS 順で部分木となる区間に料金を GCD 更新する。注文の一駅だけを点照会すれば、その駅を覆う区間の料金の GCD が得られる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/ThresholdTruckTollsOnRootRoad.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    using T=ThresholdTruckTollsOnRootRoad;
    std::vector<int> p{-1,0,1};
    std::vector<std::uint32_t> l{0,3,3};
    std::vector<std::uint64_t> a{0,6,10};
    std::vector<T::Order> q{{2,2},{2,3}};
    assert(T::answer(p,l,a,q)==std::vector<std::uint64_t>({0,2}));
}
~~~
{% endraw %}
