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
    path: tests/sequence_transport/batch2_40.cpp
    title: tests/sequence_transport/batch2_40.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_40.cpp
    title: tests/sequence_transport/official2_40.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SharedIdentifierTreeWitness.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SharedIdentifierTreeWitness.hpp
  bundledCode: "#line 2 \"daily/algorithm/SharedIdentifierTreeWitness.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/SharedIdentifierTreeWitness.hpp.html\n\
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
    };\n\nnamespace eez::daily { using ::UnionFind; }\n#line 5 \"daily/algorithm/SharedIdentifierTreeWitness.hpp\"\
    \n#include <map>\n#include <optional>\n\nnamespace eez::daily {\nstruct SharedIdentifierTreeWitness\
    \ {\n    struct Edge{int u,v;std::int64_t label;};\n    static std::optional<std::vector<Edge>>\
    \ build(const std::vector<std::vector<std::int64_t>>& labels){\n        int n=transport_detail::size(labels.size());UnionFind\
    \ uf(n);std::map<std::int64_t,int> owner;\n        std::vector<Edge> r;\n    \
    \    for(int v=0;v<n;++v)for(auto x:labels[v]){\n            auto [it,fresh]=owner.emplace(x,v);\n\
    \            if(!fresh && uf.merge(it->second,v))r.push_back({it->second,v,x});\n\
    \        }\n        if(n && uf.component_count()!=1)return std::nullopt;\n   \
    \     return r;\n    }\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SharedIdentifierTreeWitness.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/SharedIdentifierTreeWitness.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include \"../data-structure/UnionFind.hpp\"\
    \n#include <map>\n#include <optional>\n\nnamespace eez::daily {\nstruct SharedIdentifierTreeWitness\
    \ {\n    struct Edge{int u,v;std::int64_t label;};\n    static std::optional<std::vector<Edge>>\
    \ build(const std::vector<std::vector<std::int64_t>>& labels){\n        int n=transport_detail::size(labels.size());UnionFind\
    \ uf(n);std::map<std::int64_t,int> owner;\n        std::vector<Edge> r;\n    \
    \    for(int v=0;v<n;++v)for(auto x:labels[v]){\n            auto [it,fresh]=owner.emplace(x,v);\n\
    \            if(!fresh && uf.merge(it->second,v))r.push_back({it->second,v,x});\n\
    \        }\n        if(n && uf.component_count()!=1)return std::nullopt;\n   \
    \     return r;\n    }\n};\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  - daily/data-structure/UnionFind.hpp
  isVerificationFile: false
  path: daily/algorithm/SharedIdentifierTreeWitness.hpp
  requiredBy:
  - tests/sequence_transport/batch2_40.cpp
  - tests/sequence_transport/official2_40.cpp
  timestamp: '2026-12-28 17:56:05+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SharedIdentifierTreeWitness.hpp
layout: document
title: "\u5171\u901A\u306E\u6240\u5C5E\u756A\u53F7\u3092\u8A3C\u62E0\u306B\u5168\u5730\
  \u70B9\u3092\u9023\u7D50\u3059\u308B"
---

## 問題

各地点に公開された所属番号の集合がある。共通番号を持つ地点間だけを結び、全域木の各辺と、その接続の証拠となる番号を構成する。

## API

`build(labels)`。各頂点の公開番号列（同じ番号の重複可）から、`Edge{u,v,label}` の全域木を返す。同じ番号が両端の入力に存在する。非連結は `nullopt`。0、1 頂点は空列。

## 計算量

番号の延べ数 $S$、異なる番号数 $L$。時間 $O(N+S(\log(L+2)+\alpha(N)))$、空間 $O(N+L)$。

## なぜ正しいか

各番号を持つ頂点を、その番号を最初に見た頂点を中心とした星で結ぶと、同じ番号で作る完全グラフと連結性が同じになる。異なる成分を初めて結ぶ辺だけ採用するので、連結なら番号付きの全域木が得られる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/SharedIdentifierTreeWitness.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    using W=SharedIdentifierTreeWitness;
    auto a=W::build({{3,9},{9,11},{11,8}});
    assert(a && a->size()==2 && a->front().label==9);
}
~~~
{% endraw %}
