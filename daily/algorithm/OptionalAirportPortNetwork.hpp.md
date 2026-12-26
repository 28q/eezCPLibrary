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
    path: tests/sequence_transport/batch2_06.cpp
    title: tests/sequence_transport/batch2_06.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_06.cpp
    title: tests/sequence_transport/official2_06.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/OptionalAirportPortNetwork.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OptionalAirportPortNetwork.hpp
  bundledCode: "#line 2 \"daily/algorithm/OptionalAirportPortNetwork.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/OptionalAirportPortNetwork.hpp.html\n\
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
    };\n\nnamespace eez::daily { using ::UnionFind; }\n#line 5 \"daily/algorithm/OptionalAirportPortNetwork.hpp\"\
    \n#include <tuple>\n\nnamespace eez::daily {\nstruct FacilityBridge{int u,v;std::uint32_t\
    \ cost;};\ninline std::uint64_t optional_terminal_network(std::span<const std::uint32_t>air,std::span<const\
    \ std::uint32_t>sea,std::span<const FacilityBridge>roads){\n    using namespace\
    \ transport_detail;int n=size(air.size());check(air.size()==sea.size()&&n<=std::numeric_limits<int>::max()-2);\n\
    \    struct E{std::uint32_t cost;int a,b,bit;};std::vector<E>e;for(auto [a,b,w]:roads){check(a>=0&&a<n&&b>=0&&b<n);e.push_back({w,a,b,0});}\n\
    \    if(n<=1)return 0;\n    for(int i=0;i<n;++i){e.push_back({air[i],i,n,1});e.push_back({sea[i],i,n+1,2});}\n\
    \    std::sort(e.begin(),e.end(),[](auto a,auto b){return a.cost<b.cost;});U best=std::numeric_limits<U>::max();\n\
    \    for(int mask=0;mask<4;++mask){UnionFind ds(n+2);int used=0;U total=0;for(auto\
    \ z:e)if((z.bit&mask)==z.bit&&ds.merge(z.a,z.b)){++used;total+=z.cost;}\n    \
    \    if(used==n-1+bool(mask&1)+bool(mask&2))best=std::min(best,total);}\n    return\
    \ best;\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OptionalAirportPortNetwork.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/OptionalAirportPortNetwork.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include \"../data-structure/UnionFind.hpp\"\
    \n#include <tuple>\n\nnamespace eez::daily {\nstruct FacilityBridge{int u,v;std::uint32_t\
    \ cost;};\ninline std::uint64_t optional_terminal_network(std::span<const std::uint32_t>air,std::span<const\
    \ std::uint32_t>sea,std::span<const FacilityBridge>roads){\n    using namespace\
    \ transport_detail;int n=size(air.size());check(air.size()==sea.size()&&n<=std::numeric_limits<int>::max()-2);\n\
    \    struct E{std::uint32_t cost;int a,b,bit;};std::vector<E>e;for(auto [a,b,w]:roads){check(a>=0&&a<n&&b>=0&&b<n);e.push_back({w,a,b,0});}\n\
    \    if(n<=1)return 0;\n    for(int i=0;i<n;++i){e.push_back({air[i],i,n,1});e.push_back({sea[i],i,n+1,2});}\n\
    \    std::sort(e.begin(),e.end(),[](auto a,auto b){return a.cost<b.cost;});U best=std::numeric_limits<U>::max();\n\
    \    for(int mask=0;mask<4;++mask){UnionFind ds(n+2);int used=0;U total=0;for(auto\
    \ z:e)if((z.bit&mask)==z.bit&&ds.merge(z.a,z.b)){++used;total+=z.cost;}\n    \
    \    if(used==n-1+bool(mask&1)+bool(mask&2))best=std::min(best,total);}\n    return\
    \ best;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  - daily/data-structure/UnionFind.hpp
  isVerificationFile: false
  path: daily/algorithm/OptionalAirportPortNetwork.hpp
  requiredBy:
  - tests/sequence_transport/batch2_06.cpp
  - tests/sequence_transport/official2_06.cpp
  timestamp: '2026-12-27 02:42:39+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/OptionalAirportPortNetwork.hpp
layout: document
title: "\u7A7A\u6E2F\u30FB\u6E2F\u3092\u4EFB\u610F\u306B\u4F75\u7528\u3057\u3066\u5168\
  \u90FD\u5E02\u3092\u3064\u306A\u3050\u6700\u5C11\u5EFA\u8A2D\u8CBB"
---

## 問題

個別の橋に加え、各都市に空港・港を各々設置できる。同種設備を置いた都市同士はすべて直結する。全都市の最少建設費を求める。

## API

`optional_terminal_network(air,sea,bridges)`。都市ごとの空港・港価格と任意の無向 `FacilityBridge{u,v,cost}` を渡す。同種設備どうしは追加料金なしでつながる。価格は `uint32_t`。空の都市集合または単独都市では 0。

## 計算量

時間 $O((N+M)\log(N+M))$、空間 $O(N+M)$（設備種は 2 に固定）。

## なぜ正しいか

各設備種に超頂点を一つ設け、都市への接続辺を設置費とする。実際に選ばない超頂点まで接続させる必要はないので、使用する設備種の四通りについて、選んだ超頂点だけと全都市を覆う最小全域木を比較する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/OptionalAirportPortNetwork.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t>a{10,1,1},b{1,1,10};std::vector<FacilityBridge>r;
    assert(optional_terminal_network(a,b,r)==4);
}
~~~
{% endraw %}
