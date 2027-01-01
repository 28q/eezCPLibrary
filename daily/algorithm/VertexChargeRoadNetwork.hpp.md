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
    path: tests/sequence_transport/batch2_13.cpp
    title: tests/sequence_transport/batch2_13.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_13.cpp
    title: tests/sequence_transport/official2_13.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/VertexChargeRoadNetwork.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/VertexChargeRoadNetwork.hpp
  bundledCode: "#line 2 \"daily/algorithm/VertexChargeRoadNetwork.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/VertexChargeRoadNetwork.hpp.html\n\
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
    };\n\nnamespace eez::daily { using ::UnionFind; }\n#line 5 \"daily/algorithm/VertexChargeRoadNetwork.hpp\"\
    \n#include <tuple>\n\nnamespace eez::daily {\nstruct CityRoadOffer{int a,b;std::uint32_t\
    \ price;};\nstruct ChosenCityRoad{int a,b,offer;};\nstruct VertexChargeNetworkPlan{std::uint64_t\
    \ cost;std::vector<ChosenCityRoad>edges;};\ninline VertexChargeNetworkPlan vertex_charge_road_network(const\
    \ std::vector<std::uint32_t>&fee,const std::vector<CityRoadOffer>&offers){\n \
    \   using namespace transport_detail;int n=size(fee.size()),m=size(offers.size());std::vector<std::tuple<U,int,int,int>>pool;\n\
    \    for(int i=0;i<m;++i){auto e=offers[i];check(e.a>=0&&e.a<n&&e.b>=0&&e.b<n);pool.emplace_back(e.price,e.a,e.b,i);}\n\
    \    VertexChargeNetworkPlan r{0,{}};if(!n)return r;int hub=static_cast<int>(std::min_element(fee.begin(),fee.end())-fee.begin());\n\
    \    for(int i=0;i<n;++i)if(i!=hub)pool.emplace_back(U(fee[hub])+fee[i],hub,i,-1);\n\
    \    std::sort(pool.begin(),pool.end());UnionFind uf(n);for(auto[c,a,b,id]:pool)if(uf.merge(a,b)){r.cost+=c;r.edges.push_back({a,b,id});}\n\
    \    return r;\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/VertexChargeRoadNetwork.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/VertexChargeRoadNetwork.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include \"../data-structure/UnionFind.hpp\"\
    \n#include <tuple>\n\nnamespace eez::daily {\nstruct CityRoadOffer{int a,b;std::uint32_t\
    \ price;};\nstruct ChosenCityRoad{int a,b,offer;};\nstruct VertexChargeNetworkPlan{std::uint64_t\
    \ cost;std::vector<ChosenCityRoad>edges;};\ninline VertexChargeNetworkPlan vertex_charge_road_network(const\
    \ std::vector<std::uint32_t>&fee,const std::vector<CityRoadOffer>&offers){\n \
    \   using namespace transport_detail;int n=size(fee.size()),m=size(offers.size());std::vector<std::tuple<U,int,int,int>>pool;\n\
    \    for(int i=0;i<m;++i){auto e=offers[i];check(e.a>=0&&e.a<n&&e.b>=0&&e.b<n);pool.emplace_back(e.price,e.a,e.b,i);}\n\
    \    VertexChargeNetworkPlan r{0,{}};if(!n)return r;int hub=static_cast<int>(std::min_element(fee.begin(),fee.end())-fee.begin());\n\
    \    for(int i=0;i<n;++i)if(i!=hub)pool.emplace_back(U(fee[hub])+fee[i],hub,i,-1);\n\
    \    std::sort(pool.begin(),pool.end());UnionFind uf(n);for(auto[c,a,b,id]:pool)if(uf.merge(a,b)){r.cost+=c;r.edges.push_back({a,b,id});}\n\
    \    return r;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  - daily/data-structure/UnionFind.hpp
  isVerificationFile: false
  path: daily/algorithm/VertexChargeRoadNetwork.hpp
  requiredBy:
  - tests/sequence_transport/batch2_13.cpp
  - tests/sequence_transport/official2_13.cpp
  timestamp: '2026-12-27 03:16:29+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/VertexChargeRoadNetwork.hpp
layout: document
title: "\u8FBA\u8CBB\u7528\u304C\u9802\u70B9\u8CBB\u7528\u306E\u548C\u306E\u5B8C\u5168\
  \u30B0\u30E9\u30D5\uFF0B\u8FFD\u52A0\u8FBA\u306E\u6700\u5C0F\u5168\u57DF\u6728"
---

## 問題

都市の料金からすべての都市間に料金和で道を造れ、別に特価の道路候補もある。全都市を結ぶ最小建設費と選ぶ道路を求める。

## API

`vertex_charge_road_network(fee, offers)`。`CityRoadOffer{a,b,price}`、各料金は非負 `uint32_t`。`{cost, edges}` を返し、各 `ChosenCityRoad{a,b,offer}` の `offer=-1` は一般の端点料金の和で建設、他は特価の入力 ID。

## 計算量

$N$ 都市・$M$ 特価候補に対し時間 $O((N+M)\log(N+M))$、空間 $O(N+M)$。

## なぜ正しいか

最安料金の都市を $h$ とする。一般辺 $(u,v)$ を使う代わりに $u-h-v$ を考えると、両辺の料金はいずれも元の辺以下である。したがって各費用閾値で実現する連結性は、一般辺を $h$ を中心にした星型だけに減らしても変わらない。星型と全特価辺を合わせて Kruskal 法を行えばよい。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/VertexChargeRoadNetwork.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto r=vertex_charge_road_network({3,8,4},{{1,2,1}});
    assert(r.cost==8 && r.edges.size()==2);
}
~~~
{% endraw %}
