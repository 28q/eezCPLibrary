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
    path: tests/sequence_transport/batch2_11.cpp
    title: tests/sequence_transport/batch2_11.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_11.cpp
    title: tests/sequence_transport/official2_11.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/MonotoneBinaryTreeRoutes.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MonotoneBinaryTreeRoutes.hpp
  bundledCode: "#line 2 \"daily/algorithm/MonotoneBinaryTreeRoutes.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/MonotoneBinaryTreeRoutes.hpp.html\n\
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
    };\n\nnamespace eez::daily { using ::UnionFind; }\n#line 5 \"daily/algorithm/MonotoneBinaryTreeRoutes.hpp\"\
    \n\nnamespace eez::daily {\ninline std::uint64_t monotone_binary_tree_routes(const\
    \ std::vector<int>&parent,const std::vector<int>&edge_to_parent){\n    using namespace\
    \ transport_detail;check(parent.size()==edge_to_parent.size());if(parent.empty())return\
    \ 0;Tree t(parent);UnionFind zero(t.n),one(t.n);\n    for(int v:t.order)if(parent[v]>=0){int\
    \ c=edge_to_parent[v];check(c==0||c==1);(c?one:zero).merge(v,parent[v]);}\n  \
    \  U total=0;for(int v=0;v<t.n;++v){U a=zero.size(v)-1,b=one.size(v)-1;total+=a+b+a*b;}return\
    \ total;\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MonotoneBinaryTreeRoutes.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/MonotoneBinaryTreeRoutes.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include \"../data-structure/UnionFind.hpp\"\
    \n\nnamespace eez::daily {\ninline std::uint64_t monotone_binary_tree_routes(const\
    \ std::vector<int>&parent,const std::vector<int>&edge_to_parent){\n    using namespace\
    \ transport_detail;check(parent.size()==edge_to_parent.size());if(parent.empty())return\
    \ 0;Tree t(parent);UnionFind zero(t.n),one(t.n);\n    for(int v:t.order)if(parent[v]>=0){int\
    \ c=edge_to_parent[v];check(c==0||c==1);(c?one:zero).merge(v,parent[v]);}\n  \
    \  U total=0;for(int v=0;v<t.n;++v){U a=zero.size(v)-1,b=one.size(v)-1;total+=a+b+a*b;}return\
    \ total;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  - daily/data-structure/UnionFind.hpp
  isVerificationFile: false
  path: daily/algorithm/MonotoneBinaryTreeRoutes.hpp
  requiredBy:
  - tests/sequence_transport/batch2_11.cpp
  - tests/sequence_transport/official2_11.cpp
  timestamp: '2026-12-27 03:16:29+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/MonotoneBinaryTreeRoutes.hpp
layout: document
title: "0\u8272\u306E\u9053\u306E\u3042\u3068\u306B\u3060\u30511\u8272\u306E\u9053\
  \u3092\u4F7F\u3048\u308B\u9802\u70B9\u5BFE\u3092\u6570\u3048\u308B"
---

## 問題

二色の辺を持つ木から、歩く辺色の列が0の並びに続く1の並びである異なる始終点の順序対を数える。

## API

`monotone_binary_tree_routes(parent, edge_to_parent)`。根の色の値だけは無視し、他の辺には 0 または 1 を指定。値は `uint64_t`。空木は 0。

## 計算量

時間 $O(N\alpha(N))$、空間 $O(N)$。

## なぜ正しいか

色 0 だけの成分と色 1 だけの成分を別々に結ぶ。色が切り替わる頂点 $v$ を固定すると、両色を含む旅程の始点は $v$ と同じ 0 成分の他の頂点、終点は同じ 1 成分の他の頂点から独立に選べる。木なので選んだ二つの単色部分は $v$ 以外で交わらず、切替点も一意。単色の旅程は始点ごとに別に加算する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/MonotoneBinaryTreeRoutes.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(monotone_binary_tree_routes({-1,0,1},{0,0,1})==5);
}
~~~
{% endraw %}
