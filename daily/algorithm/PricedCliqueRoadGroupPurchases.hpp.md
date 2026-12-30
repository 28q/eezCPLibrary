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
    path: tests/sequence_transport/batch2_20.cpp
    title: tests/sequence_transport/batch2_20.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_20.cpp
    title: tests/sequence_transport/official2_20.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/PricedCliqueRoadGroupPurchases.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PricedCliqueRoadGroupPurchases.hpp
  bundledCode: "#line 2 \"daily/algorithm/PricedCliqueRoadGroupPurchases.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/daily/algorithm/PricedCliqueRoadGroupPurchases.hpp.html\n\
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
    };\n\nnamespace eez::daily { using ::UnionFind; }\n#line 6 \"daily/algorithm/PricedCliqueRoadGroupPurchases.hpp\"\
    \n#include <array>\n#include <numeric>\n#include <optional>\n\nnamespace eez::daily\
    \ {\nstruct CliqueRoadOffer{std::vector<int> members;std::uint32_t price;};\n\
    struct CliqueRoadPurchases{std::uint64_t cost=0;std::vector<std::array<int,3>>\
    \ edges;};\ninline std::optional<CliqueRoadPurchases> priced_clique_road_group_purchases(int\
    \ n,const std::vector<CliqueRoadOffer>& offers){\n    using namespace transport_detail;check(n>0);int\
    \ groups=size(offers.size());std::vector<int> order(groups);\n    for(const auto&\
    \ o:offers)for(int v:o.members)check(v>=0 && v<n);\n    std::iota(order.begin(),order.end(),0);std::stable_sort(order.begin(),order.end(),[&](int\
    \ a,int b){return offers[a].price<offers[b].price;});\n    UnionFind uf(n);CliqueRoadPurchases\
    \ ans;\n    for(int i:order){const auto& o=offers[i];if(o.members.empty())continue;\n\
    \        int a=o.members.front();for(int b:o.members)if(uf.leader(a)!=uf.leader(b)){\n\
    \            uf.merge(a,b);ans.edges.push_back({a,b,i});ans.cost+=o.price;}}\n\
    \    if(ans.edges.size()!=static_cast<std::size_t>(n-1))return std::nullopt;\n\
    \    return ans;\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PricedCliqueRoadGroupPurchases.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/PricedCliqueRoadGroupPurchases.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include \"../data-structure/UnionFind.hpp\"\
    \n#include <algorithm>\n#include <array>\n#include <numeric>\n#include <optional>\n\
    \nnamespace eez::daily {\nstruct CliqueRoadOffer{std::vector<int> members;std::uint32_t\
    \ price;};\nstruct CliqueRoadPurchases{std::uint64_t cost=0;std::vector<std::array<int,3>>\
    \ edges;};\ninline std::optional<CliqueRoadPurchases> priced_clique_road_group_purchases(int\
    \ n,const std::vector<CliqueRoadOffer>& offers){\n    using namespace transport_detail;check(n>0);int\
    \ groups=size(offers.size());std::vector<int> order(groups);\n    for(const auto&\
    \ o:offers)for(int v:o.members)check(v>=0 && v<n);\n    std::iota(order.begin(),order.end(),0);std::stable_sort(order.begin(),order.end(),[&](int\
    \ a,int b){return offers[a].price<offers[b].price;});\n    UnionFind uf(n);CliqueRoadPurchases\
    \ ans;\n    for(int i:order){const auto& o=offers[i];if(o.members.empty())continue;\n\
    \        int a=o.members.front();for(int b:o.members)if(uf.leader(a)!=uf.leader(b)){\n\
    \            uf.merge(a,b);ans.edges.push_back({a,b,i});ans.cost+=o.price;}}\n\
    \    if(ans.edges.size()!=static_cast<std::size_t>(n-1))return std::nullopt;\n\
    \    return ans;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  - daily/data-structure/UnionFind.hpp
  isVerificationFile: false
  path: daily/algorithm/PricedCliqueRoadGroupPurchases.hpp
  requiredBy:
  - tests/sequence_transport/batch2_20.cpp
  - tests/sequence_transport/official2_20.cpp
  timestamp: '2026-12-27 17:29:11+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/PricedCliqueRoadGroupPurchases.hpp
layout: document
title: "\u4E00\u69D8\u91CD\u307F\u306E\u30AF\u30EA\u30FC\u30AF\u96C6\u5408\u306E\u548C\
  \u30B0\u30E9\u30D5\u306E\u6700\u5C0F\u5168\u57DF\u6728"
---

## 問題

各グループ内の任意の二駅を固定単価で結べるとき、全駅を連結する最小敷設費と購入辺を、各グループの完全グラフを展開せず求める。

## API

`priced_clique_road_group_purchases(n,offers)`。`CliqueRoadOffer` の `members` は駅番号列、`price` は非負 32 bit 単価。空・重複のあるグループも許す。購入辺は `(駅, 駅, 元のグループ番号)`。$N\ge1$。

## 計算量

全会員数を $L$、グループ数を $G$ として時間 $O(G\log G+(N+L)\alpha(N))$、入力を除く空間 $O(N+G)$。

## なぜ正しいか

単価が小さい順にグループを処理する。同一価格のクリークは、内部の異なる連結成分全てをその価格でつなげる。任意の会員を中心とする星で同じ成分の合併と費用が実現するので、全辺を列挙した Kruskal 法と同じ最小費用になる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/PricedCliqueRoadGroupPurchases.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto r=priced_clique_road_group_purchases(3,{{{0,1,2},7},{{0,2},2}});
    assert(r && r->cost==9 && r->edges.size()==2);
}
~~~
{% endraw %}
