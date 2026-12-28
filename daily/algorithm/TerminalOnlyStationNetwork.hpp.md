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
    path: tests/sequence_transport/batch2_42.cpp
    title: tests/sequence_transport/batch2_42.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_42.cpp
    title: tests/sequence_transport/official2_42.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/TerminalOnlyStationNetwork.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TerminalOnlyStationNetwork.hpp
  bundledCode: "#line 2 \"daily/algorithm/TerminalOnlyStationNetwork.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/TerminalOnlyStationNetwork.hpp.html\n\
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
    };\n\nnamespace eez::daily { using ::UnionFind; }\n#line 5 \"daily/algorithm/TerminalOnlyStationNetwork.hpp\"\
    \n#include <optional>\n#include <numeric>\n\nnamespace eez::daily {\nstruct TerminalOnlyStationNetwork\
    \ {\n    struct Link{int a,b;std::uint32_t cost;};struct Result{std::uint64_t\
    \ cost;std::vector<int> edges;};\n    static std::optional<Result> minimum(const\
    \ std::vector<int>& leaf,const std::vector<Link>& links){\n        int n=transport_detail::size(leaf.size()),m=transport_detail::size(links.size());transport_detail::bits(leaf);\n\
    \        auto legal=[n](int v){return v>=0&&v<n;};for(auto e:links)transport_detail::check(legal(e.a)&&legal(e.b)&&e.a!=e.b);\n\
    \        Result r{0,{}};if(n<=1)return r;\n        std::vector<int> order(m);std::iota(order.begin(),order.end(),0);\n\
    \        std::stable_sort(order.begin(),order.end(),[&](int a,int b){return links[a].cost<links[b].cost;});\n\
    \        UnionFind uf(n);std::vector<bool> used(n);\n        auto take=[&](int\
    \ i){r.edges.push_back(i);r.cost+=links[i].cost;};\n        if(n==2){if(order.empty())return\
    \ std::nullopt;take(order.front());return r;}\n        for(int i:order){auto[a,b,w]=links[i];(void)w;\n\
    \            if(!leaf[a]&&!leaf[b]){if(uf.merge(a,b))take(i);}\n            else\
    \ if(leaf[a]!=leaf[b]){int l=leaf[a]?a:b;if(!used[l]){used[l]=true;take(i);}}}\n\
    \        if(r.edges.size()!=std::size_t(n-1))return std::nullopt;\n        return\
    \ r;\n    }\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TerminalOnlyStationNetwork.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/TerminalOnlyStationNetwork.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include \"../data-structure/UnionFind.hpp\"\
    \n#include <optional>\n#include <numeric>\n\nnamespace eez::daily {\nstruct TerminalOnlyStationNetwork\
    \ {\n    struct Link{int a,b;std::uint32_t cost;};struct Result{std::uint64_t\
    \ cost;std::vector<int> edges;};\n    static std::optional<Result> minimum(const\
    \ std::vector<int>& leaf,const std::vector<Link>& links){\n        int n=transport_detail::size(leaf.size()),m=transport_detail::size(links.size());transport_detail::bits(leaf);\n\
    \        auto legal=[n](int v){return v>=0&&v<n;};for(auto e:links)transport_detail::check(legal(e.a)&&legal(e.b)&&e.a!=e.b);\n\
    \        Result r{0,{}};if(n<=1)return r;\n        std::vector<int> order(m);std::iota(order.begin(),order.end(),0);\n\
    \        std::stable_sort(order.begin(),order.end(),[&](int a,int b){return links[a].cost<links[b].cost;});\n\
    \        UnionFind uf(n);std::vector<bool> used(n);\n        auto take=[&](int\
    \ i){r.edges.push_back(i);r.cost+=links[i].cost;};\n        if(n==2){if(order.empty())return\
    \ std::nullopt;take(order.front());return r;}\n        for(int i:order){auto[a,b,w]=links[i];(void)w;\n\
    \            if(!leaf[a]&&!leaf[b]){if(uf.merge(a,b))take(i);}\n            else\
    \ if(leaf[a]!=leaf[b]){int l=leaf[a]?a:b;if(!used[l]){used[l]=true;take(i);}}}\n\
    \        if(r.edges.size()!=std::size_t(n-1))return std::nullopt;\n        return\
    \ r;\n    }\n};\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  - daily/data-structure/UnionFind.hpp
  isVerificationFile: false
  path: daily/algorithm/TerminalOnlyStationNetwork.hpp
  requiredBy:
  - tests/sequence_transport/official2_42.cpp
  - tests/sequence_transport/batch2_42.cpp
  timestamp: '2026-12-28 17:56:05+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/TerminalOnlyStationNetwork.hpp
layout: document
title: "\u4E2D\u7D99\u7981\u6B62\u99C5\u3092\u3059\u3079\u3066\u8449\u306B\u3059\u308B\
  \u6700\u5B89\u306E\u56DE\u7DDA\u7DB2\u3092\u69CB\u6210"
---

## 問題

無向回線の候補と一部の中継禁止駅を与える。どの禁止駅も他駅間の連絡の中継にならないよう全体を結ぶ最小費用と採用辺を求める。

## API

`minimum(leaf,links)`。`leaf[v]` は 0/1。`Link{a,b,cost}` は非負コストの無向辺。指定頂点の次数を高々 1 とする。単頂点は費用 0。

## 計算量

時間 $O((N+M)\log(N+M))$、空間 $O(N+M)$。

## なぜ正しいか

3 頂点以上の木では葉同士は隣接しない。従って非指定頂点だけで最小全域木を作り、各指定頂点は非指定頂点への最安の一本で接続すれば十分。2 頂点の場合は両方が指定でも直接接続できる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/TerminalOnlyStationNetwork.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    using F=TerminalOnlyStationNetwork;
    auto a=F::minimum({0,0,1},{{0,1,8},{0,2,1},{1,2,2}});
    assert(a && a->cost==9);
}
~~~
{% endraw %}
