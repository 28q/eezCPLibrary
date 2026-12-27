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
    path: tests/sequence_transport/batch2_32.cpp
    title: tests/sequence_transport/batch2_32.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_32.cpp
    title: tests/sequence_transport/official2_32.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ReachableContactCandidates.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ReachableContactCandidates.hpp
  bundledCode: "#line 2 \"daily/algorithm/ReachableContactCandidates.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/ReachableContactCandidates.hpp.html\n\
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
    };\n\nnamespace eez::daily { using ::UnionFind; }\n#line 6 \"daily/algorithm/ReachableContactCandidates.hpp\"\
    \n\nnamespace eez::daily {\nstruct ReachableContactCandidates {\n    using Edge=std::pair<int,int>;\n\
    \    static std::vector<int> counts(int n,std::span<const Edge> direct,std::span<const\
    \ Edge> blocked){\n        using transport_detail::check;check(n>=0);UnionFind\
    \ uf(n);std::vector<Edge> exclude;\n        for(bool active:{true,false})for(auto\
    \ [u,v]:(active?direct:blocked)){check(0<=u&&u<n&&0<=v&&v<n);if(u==v)continue;\n\
    \            if(active)uf.merge(u,v);\n            if(u>v)std::swap(u,v);\n  \
    \          exclude.emplace_back(u,v);}\n        std::sort(exclude.begin(),exclude.end());exclude.erase(std::unique(exclude.begin(),exclude.end()),exclude.end());\n\
    \        std::vector<int> a(n);for(int i=0;i<n;++i)a[i]=uf.size(i)-1;\n      \
    \  for(auto[u,v]:exclude)if(uf.same(u,v)){--a[u];--a[v];}\n        return a;\n\
    \    }\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ReachableContactCandidates.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ReachableContactCandidates.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include \"../data-structure/UnionFind.hpp\"\
    \n#include <utility>\n\nnamespace eez::daily {\nstruct ReachableContactCandidates\
    \ {\n    using Edge=std::pair<int,int>;\n    static std::vector<int> counts(int\
    \ n,std::span<const Edge> direct,std::span<const Edge> blocked){\n        using\
    \ transport_detail::check;check(n>=0);UnionFind uf(n);std::vector<Edge> exclude;\n\
    \        for(bool active:{true,false})for(auto [u,v]:(active?direct:blocked)){check(0<=u&&u<n&&0<=v&&v<n);if(u==v)continue;\n\
    \            if(active)uf.merge(u,v);\n            if(u>v)std::swap(u,v);\n  \
    \          exclude.emplace_back(u,v);}\n        std::sort(exclude.begin(),exclude.end());exclude.erase(std::unique(exclude.begin(),exclude.end()),exclude.end());\n\
    \        std::vector<int> a(n);for(int i=0;i<n;++i)a[i]=uf.size(i)-1;\n      \
    \  for(auto[u,v]:exclude)if(uf.same(u,v)){--a[u];--a[v];}\n        return a;\n\
    \    }\n};\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  - daily/data-structure/UnionFind.hpp
  isVerificationFile: false
  path: daily/algorithm/ReachableContactCandidates.hpp
  requiredBy:
  - tests/sequence_transport/batch2_32.cpp
  - tests/sequence_transport/official2_32.cpp
  timestamp: '2026-12-27 18:35:28+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ReachableContactCandidates.hpp
layout: document
title: "\u65E2\u63A5\u7D9A\u3068\u7981\u6B62\u76F8\u624B\u3092\u9664\u3044\u305F\u5230\
  \u9054\u570F\u5185\u306E\u65B0\u898F\u63A5\u7D9A\u5019\u88DC"
---

## 問題

無向の既接続ペアと新規接続を認めないペアが与えられる。各地点について、既接続網をたどって到達でき、直接には未接続で禁止でもない別地点の数を求める。

## API

`counts(n, direct, blocked)`。0 始まりの無向ペア列を渡す。重複、向きの反転、既接続と禁止の重複は一度だけ数える。自己ペアは候補から常に除く。

## 計算量

$P$ を入力ペア総数として時間 $O((N+P)\alpha(N)+P\log P)$、空間 $O(N+P)$。

## なぜ正しいか

到達可能性は既接続辺の連結成分で決まる。各頂点で成分サイズから自分を引いた後、成分内にある既接続・禁止ペアの和集合ぶんを一つずつ引く。異なる成分への禁止はもともと候補でない。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/ReachableContactCandidates.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    using P=ReachableContactCandidates;std::vector<P::Edge> e{{0,1},{1,2},{2,3}},b{{0,2}};
    auto a=P::counts(4,e,b);assert(a[0]==1 && a[2]==0);
}
~~~
{% endraw %}
