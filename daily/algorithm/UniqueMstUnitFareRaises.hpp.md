---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/UnionFind.hpp
    title: "Union-Find\uFF08\u9023\u7D50\u6210\u5206\u30FB\u30B5\u30A4\u30BA\u30FB\
      \u6210\u5206\u4E00\u89A7\uFF09"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_44.cpp
    title: tests/sequence_transport/batch2_44.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_44.cpp
    title: tests/sequence_transport/official2_44.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/UniqueMstUnitFareRaises.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/UniqueMstUnitFareRaises.hpp
  bundledCode: "#line 2 \"daily/algorithm/UniqueMstUnitFareRaises.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/UniqueMstUnitFareRaises.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 2 \"daily/data-structure/UnionFind.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/data-structure/UnionFind.hpp.html\n\
    #include <cstddef>\n#line 7 \"daily/data-structure/UnionFind.hpp\"\n#include <utility>\n\
    #line 9 \"daily/data-structure/UnionFind.hpp\"\n\nstruct UnionFind {\n    explicit\
    \ UnionFind(std::uint32_t n) : parent_(checked(n), -1), components_(n) {}\n\n\
    \    std::int32_t leader(std::int32_t x) noexcept {\n        while (parent_[x]\
    \ >= 0) {\n            const auto p = parent_[x];\n            if (parent_[p]\
    \ >= 0) parent_[x] = parent_[p];\n            x = p;\n        }\n        return\
    \ x;\n    }\n    bool same(std::int32_t x, std::int32_t y) noexcept { return leader(x)\
    \ == leader(y); }\n    bool merge(std::int32_t x, std::int32_t y) noexcept {\n\
    \        x = leader(x); y = leader(y);\n        if (x == y) return false;\n  \
    \      if (parent_[x] > parent_[y]) std::swap(x, y);\n        parent_[x] += parent_[y];\n\
    \        parent_[y] = x;\n        --components_;\n        return true;\n    }\n\
    \    std::int32_t size(std::int32_t x) noexcept { return -parent_[leader(x)];\
    \ }\n    std::uint32_t component_count() const noexcept { return components_;\
    \ }\n\n    std::vector<std::vector<std::int32_t>> groups() {\n        std::vector<std::vector<std::int32_t>>\
    \ result;\n        result.reserve(components_);\n        std::vector<std::int32_t>\
    \ id(parent_.size(), -1);\n        for (std::int32_t v = 0; std::size_t(v) < parent_.size();\
    \ ++v) {\n            const auto r = leader(v);\n            if (id[r] < 0) {\n\
    \                id[r] = static_cast<std::int32_t>(result.size());\n         \
    \       result.emplace_back().reserve(-parent_[r]);\n            }\n         \
    \   result[id[r]].push_back(v);\n        }\n        return result;\n    }\n\n\
    private:\n    static std::size_t checked(std::uint32_t n) {\n        if (n > std::uint32_t(std::numeric_limits<std::int32_t>::max()))\n\
    \            throw std::length_error(\"UnionFind size\");\n        return n;\n\
    \    }\n    std::vector<std::int32_t> parent_;\n    std::uint32_t components_;\n\
    };\n\nnamespace eez::daily { using ::UnionFind; }\n#line 5 \"daily/algorithm/UniqueMstUnitFareRaises.hpp\"\
    \n#include <numeric>\n\nnamespace eez::daily {\nstruct UniqueMstUnitFareRaises\
    \ {\n    struct Edge{int u,v;std::int64_t weight;};\n    struct Plan{std::vector<int>raise,tree;};\n\
    \    static Plan plan(int n,const std::vector<Edge>&e){\n        transport_detail::check(n>0);int\
    \ m=transport_detail::size(e.size());\n        for(auto x:e)transport_detail::check(0<=x.u&&x.u<n&&0<=x.v&&x.v<n);\n\
    \        std::vector<int>ord(m);std::iota(ord.begin(),ord.end(),0);std::sort(ord.begin(),ord.end(),[&](int\
    \ a,int b){return e[a].weight<e[b].weight;});\n        UnionFind uf(n);Plan z;\n\
    \        for(int i=0;i<m;){int j=i;std::vector<int>candidate;\n            while(j<m&&e[ord[i]].weight==e[ord[j]].weight){int\
    \ k=ord[j++];if(!uf.same(e[k].u,e[k].v))candidate.push_back(k);}\n           \
    \ for(int k:candidate){if(uf.merge(e[k].u,e[k].v))z.tree.push_back(k);else z.raise.push_back(k);}\n\
    \            i=j;\n        }\n        transport_detail::check(uf.component_count()==1);return\
    \ z;\n    }\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/UniqueMstUnitFareRaises.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/UniqueMstUnitFareRaises.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include \"../data-structure/UnionFind.hpp\"\
    \n#include <numeric>\n\nnamespace eez::daily {\nstruct UniqueMstUnitFareRaises\
    \ {\n    struct Edge{int u,v;std::int64_t weight;};\n    struct Plan{std::vector<int>raise,tree;};\n\
    \    static Plan plan(int n,const std::vector<Edge>&e){\n        transport_detail::check(n>0);int\
    \ m=transport_detail::size(e.size());\n        for(auto x:e)transport_detail::check(0<=x.u&&x.u<n&&0<=x.v&&x.v<n);\n\
    \        std::vector<int>ord(m);std::iota(ord.begin(),ord.end(),0);std::sort(ord.begin(),ord.end(),[&](int\
    \ a,int b){return e[a].weight<e[b].weight;});\n        UnionFind uf(n);Plan z;\n\
    \        for(int i=0;i<m;){int j=i;std::vector<int>candidate;\n            while(j<m&&e[ord[i]].weight==e[ord[j]].weight){int\
    \ k=ord[j++];if(!uf.same(e[k].u,e[k].v))candidate.push_back(k);}\n           \
    \ for(int k:candidate){if(uf.merge(e[k].u,e[k].v))z.tree.push_back(k);else z.raise.push_back(k);}\n\
    \            i=j;\n        }\n        transport_detail::check(uf.component_count()==1);return\
    \ z;\n    }\n};\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  - daily/data-structure/UnionFind.hpp
  isVerificationFile: false
  path: daily/algorithm/UniqueMstUnitFareRaises.hpp
  requiredBy:
  - tests/sequence_transport/batch2_44.cpp
  - tests/sequence_transport/official2_44.cpp
  timestamp: '2026-12-28 17:56:05+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/UniqueMstUnitFareRaises.hpp
layout: document
title: "\u6700\u5C0F\u5168\u57DF\u6728\u306E\u7DCF\u91CD\u307F\u3092\u5909\u3048\u306A\
  \u3044\u4E00\u610F\u5316\u306E\u305F\u3081\u306E\u6700\u5C11\u8FBA\u91CD\u307F\u5897\
  \u52A0"
---

## 問題

連結な重み付き無向グラフの辺を一回につき一単位値上げする。最小全域木の総重みを変えずにそれを一意化する最少値上げと対象辺を求める。

## API

`plan(n,edges)` の `Edge{u,v,weight}` は0始まり。返値 `raise` の各辺を一回ずつ値上げする。連結性は必須。

## 計算量

辺数 \(M\)、頂点数 \(N\) として時間 \(O(M\log M+N)\)、空間 \(O(M+N)\)。

## なぜ正しいか

小さい重みで既に繋がった点を縮約する。同重みの非ループ辺のうち森に入らない辺が一つでも無値上げなら、同額交換で別の最小木が生じる。どの最小木を選んでも重み別の森の辺数は一定。森外の候補だけを一度ずつ上げれば、元の費用で残る木は選んだ一本だけになる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/UniqueMstUnitFareRaises.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    using A=UniqueMstUnitFareRaises;
    auto p=A::plan(3,{{0,1,5},{1,2,5},{0,2,5}});
    assert(p.raise.size()==1 && p.tree.size()==2);
}
~~~
{% endraw %}
