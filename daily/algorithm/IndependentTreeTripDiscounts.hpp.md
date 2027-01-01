---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  - icon: ':heavy_check_mark:'
    path: daily/tree/OfflineLCA.hpp
    title: "\u30AA\u30D5\u30E9\u30A4\u30F3 LCA\uFF08\u6700\u8FD1\u5171\u901A\u7956\
      \u5148\uFF09\u306E\u4E00\u62EC\u8A08\u7B97"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_09.cpp
    title: tests/sequence_transport/batch2_09.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_09.cpp
    title: tests/sequence_transport/official2_09.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/IndependentTreeTripDiscounts.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IndependentTreeTripDiscounts.hpp
  bundledCode: "#line 2 \"daily/algorithm/IndependentTreeTripDiscounts.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/IndependentTreeTripDiscounts.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 2 \"daily/tree/OfflineLCA.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/tree/OfflineLCA.hpp.html\n#include\
    \ <cstddef>\n#line 7 \"daily/tree/OfflineLCA.hpp\"\n#include <utility>\n#line\
    \ 9 \"daily/tree/OfflineLCA.hpp\"\n\nnamespace eez::daily {\n\n// Parent -1 denotes\
    \ a root. Answers are in input query order.\ninline std::vector<int> offline_lca(std::span<const\
    \ int> parent,\n                                    std::span<const std::pair<int,int>>\
    \ queries) {\n    using Id = std::size_t;\n    if (parent.size() > static_cast<Id>(std::numeric_limits<int>::max()))\
    \ throw std::length_error(\"too many vertices\");\n    const int n = static_cast<int>(parent.size());\n\
    \    std::vector<std::vector<int>> children(n);\n    for (int v=0; v<n; ++v) {\n\
    \        const int p=parent[v];\n        if (p < -1 || p >= n) throw std::out_of_range(\"\
    parent vertex\");\n        if (p >= 0) children[p].push_back(v);\n    }\n    std::vector<std::vector<std::pair<int,Id>>>\
    \ at(n);\n    for (Id i=0; i<queries.size(); ++i) {\n        const auto [u,v]=queries[i];\n\
    \        if (u<0 || u>=n || v<0 || v>=n) throw std::out_of_range(\"LCA query vertex\"\
    );\n        at[u].emplace_back(v,i);\n        at[v].emplace_back(u,i);\n    }\n\
    \    std::vector<int> ans(queries.size(),-1), dsu(n), size(n,1), ancestor(n),\
    \ root(n,-1);\n    std::vector<bool> done(n);\n    auto find=[&](int u) {\n  \
    \      while (u!=dsu[u]) { dsu[u]=dsu[dsu[u]]; u=dsu[u]; }\n        return u;\n\
    \    };\n    struct Frame { int vertex; Id next; };\n    std::vector<Frame> stack;\n\
    \    int seen=0;\n    auto enter=[&](int v,int r) { dsu[v]=ancestor[v]=v; root[v]=r;\
    \ ++seen; stack.push_back({v,0}); };\n    for (int r=0; r<n; ++r) if (parent[r]==-1)\
    \ {\n        enter(r,r);\n        while (!stack.empty()) {\n            auto&\
    \ [v,i]=stack.back();\n            if (i<children[v].size()) { enter(children[v][i++],r);\
    \ continue; }\n            done[v]=true;\n            for (auto [w,id]:at[v])\
    \ if (root[w]==r && done[w]) ans[id]=ancestor[find(w)];\n            const int\
    \ u=v;\n            stack.pop_back();\n            if (!stack.empty()) {\n   \
    \             const int p=stack.back().vertex;\n                int a=find(p),b=find(u);\n\
    \                if (size[a]<size[b]) std::swap(a,b);\n                dsu[b]=a;\
    \ size[a]+=size[b]; ancestor[a]=p;\n            }\n        }\n    }\n    if (seen!=n)\
    \ throw std::invalid_argument(\"parent array contains a cycle\");\n    return\
    \ ans;\n}\n}  // namespace eez::daily\n#line 5 \"daily/algorithm/IndependentTreeTripDiscounts.hpp\"\
    \n#include <array>\n#line 7 \"daily/algorithm/IndependentTreeTripDiscounts.hpp\"\
    \n\nnamespace eez::daily {\nstruct TreeTripDiscountResult{std::uint64_t cost;std::vector<int>discounted;};\n\
    inline TreeTripDiscountResult independent_tree_trip_discounts(const std::vector<int>&parent,const\
    \ std::vector<std::uint32_t>& fee,const std::vector<std::pair<int,int>>&trips){\n\
    \    using namespace transport_detail;check(parent.size()==fee.size());Tree tree(parent);int\
    \ q=size(trips.size());auto lca=offline_lca(parent,trips);\n    std::vector<std::int64_t>count(tree.n);for(int\
    \ i=0;i<q;++i){auto[a,b]=trips[i];int v=lca[i];++count[a];++count[b];--count[v];if(parent[v]>=0)--count[parent[v]];}\n\
    \    std::vector<std::array<U,2>>cost(tree.n);for(auto it=tree.order.rbegin();it!=tree.order.rend();++it){int\
    \ v=*it;if(parent[v]>=0)count[parent[v]]+=count[v];\n        cost[v]={U(count[v])*fee[v],U(count[v])*(fee[v]/2)};for(int\
    \ w:tree.child[v]){\n            cost[v][0]=add(cost[v][0],std::min(cost[w][0],cost[w][1]));cost[v][1]=add(cost[v][1],cost[w][0]);}}\n\
    \    TreeTripDiscountResult r{std::min(cost[tree.root][0],cost[tree.root][1]),{}};std::vector<bool>use(tree.n);\n\
    \    for(int v:tree.order)use[v]=(parent[v]<0||!use[parent[v]])&&cost[v][1]<cost[v][0];\n\
    \    for(int v=0;v<tree.n;++v)if(use[v])r.discounted.push_back(v);\n    return\
    \ r;\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IndependentTreeTripDiscounts.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/IndependentTreeTripDiscounts.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include \"../tree/OfflineLCA.hpp\"\n#include\
    \ <array>\n#include <utility>\n\nnamespace eez::daily {\nstruct TreeTripDiscountResult{std::uint64_t\
    \ cost;std::vector<int>discounted;};\ninline TreeTripDiscountResult independent_tree_trip_discounts(const\
    \ std::vector<int>&parent,const std::vector<std::uint32_t>& fee,const std::vector<std::pair<int,int>>&trips){\n\
    \    using namespace transport_detail;check(parent.size()==fee.size());Tree tree(parent);int\
    \ q=size(trips.size());auto lca=offline_lca(parent,trips);\n    std::vector<std::int64_t>count(tree.n);for(int\
    \ i=0;i<q;++i){auto[a,b]=trips[i];int v=lca[i];++count[a];++count[b];--count[v];if(parent[v]>=0)--count[parent[v]];}\n\
    \    std::vector<std::array<U,2>>cost(tree.n);for(auto it=tree.order.rbegin();it!=tree.order.rend();++it){int\
    \ v=*it;if(parent[v]>=0)count[parent[v]]+=count[v];\n        cost[v]={U(count[v])*fee[v],U(count[v])*(fee[v]/2)};for(int\
    \ w:tree.child[v]){\n            cost[v][0]=add(cost[v][0],std::min(cost[w][0],cost[w][1]));cost[v][1]=add(cost[v][1],cost[w][0]);}}\n\
    \    TreeTripDiscountResult r{std::min(cost[tree.root][0],cost[tree.root][1]),{}};std::vector<bool>use(tree.n);\n\
    \    for(int v:tree.order)use[v]=(parent[v]<0||!use[parent[v]])&&cost[v][1]<cost[v][0];\n\
    \    for(int v=0;v<tree.n;++v)if(use[v])r.discounted.push_back(v);\n    return\
    \ r;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  - daily/tree/OfflineLCA.hpp
  isVerificationFile: false
  path: daily/algorithm/IndependentTreeTripDiscounts.hpp
  requiredBy:
  - tests/sequence_transport/batch2_09.cpp
  - tests/sequence_transport/official2_09.cpp
  timestamp: '2026-12-27 02:42:39+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/IndependentTreeTripDiscounts.hpp
layout: document
title: "\u6728\u306E\u72EC\u7ACB\u9802\u70B9\u96C6\u5408\u306E\u901A\u904E\u8CBB\u534A\
  \u6E1B\u306B\u3088\u308B\u5168\u6307\u5B9A\u7D4C\u8DEF\u8CBB\u7528\u6700\u5C0F\u5316"
---

## 問題

木の頂点別料金と複数の旅程に対し、隣接しない頂点で恒久的に半額にできるとき、全旅程合計の最少費用を求める。

## API

`independent_tree_trip_discounts(parent, fee, trips)` は `{cost, discounted}` を返す。各旅程は両端を含む単純路。`uint32_t` の料金の半額は切り捨て、割引は全旅程で共通。中間の料金和が `uint64_t` を超えた場合は例外。

## 計算量

$N$ 都市、$Q$ 旅程に対して時間 $O((N+Q)\alpha(N))$、空間 $O(N+Q)$。

## なぜ正しいか

旅程 $(a,b)$ ごとに両端へ $+1$、最小共通祖先とその親へ $-1$ して部分木和を取ると各都市の通過回数になる。割引した親の子は定価、定価の親の子は安い側を自由に選べる。部分木 DP の二状態で総料金が最小の割引独立集合を構成する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/IndependentTreeTripDiscounts.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto p=independent_tree_trip_discounts({-1,0,1},{4,2,4},{{0,2},{0,0}});
    assert(p.cost==8 && p.discounted==std::vector<int>({0,2}));
}
~~~
{% endraw %}
