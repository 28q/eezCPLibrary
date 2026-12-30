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
    path: tests/sequence_transport/batch2_36.cpp
    title: tests/sequence_transport/batch2_36.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_36.cpp
    title: tests/sequence_transport/official2_36.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/CommonForestRoadAugmentations.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CommonForestRoadAugmentations.hpp
  bundledCode: "#line 2 \"daily/algorithm/CommonForestRoadAugmentations.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/daily/algorithm/CommonForestRoadAugmentations.hpp.html\n\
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
    };\n\nnamespace eez::daily { using ::UnionFind; }\n#line 6 \"daily/algorithm/CommonForestRoadAugmentations.hpp\"\
    \n\nnamespace eez::daily {\nstruct CommonForestRoadAugmentations {\n    using\
    \ Edge=std::pair<int,int>;\n    static std::vector<Edge> maximum(int n,const std::vector<Edge>&\
    \ first,const std::vector<Edge>& second) {\n        using namespace transport_detail;check(n>=1);UnionFind\
    \ a(n),b(n);\n        auto init=[&](UnionFind& f,const auto& e){for(auto [u,v]:e){check(0<=u&&u<n&&0<=v&&v<n);check(f.merge(u,v));}};\n\
    \        init(a,first);init(b,second);std::vector<Edge> added;\n        auto link=[&](int\
    \ u,int v){a.merge(u,v);b.merge(u,v);added.emplace_back(u,v);};\n        for(int\
    \ v=1;v<n;++v)if(!a.same(0,v)&&!b.same(0,v))link(0,v);\n        std::vector<int>x,y;for(int\
    \ v=0;v<n;++v){if(a.leader(v)==v&&!a.same(v,0))x.push_back(v);if(b.leader(v)==v&&!b.same(v,0))y.push_back(v);}\n\
    \        for(std::size_t i=0;i<std::min(x.size(),y.size());++i)link(x[i],y[i]);\n\
    \        return added;\n    }\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CommonForestRoadAugmentations.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/CommonForestRoadAugmentations.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include \"../data-structure/UnionFind.hpp\"\
    \n#include <utility>\n\nnamespace eez::daily {\nstruct CommonForestRoadAugmentations\
    \ {\n    using Edge=std::pair<int,int>;\n    static std::vector<Edge> maximum(int\
    \ n,const std::vector<Edge>& first,const std::vector<Edge>& second) {\n      \
    \  using namespace transport_detail;check(n>=1);UnionFind a(n),b(n);\n       \
    \ auto init=[&](UnionFind& f,const auto& e){for(auto [u,v]:e){check(0<=u&&u<n&&0<=v&&v<n);check(f.merge(u,v));}};\n\
    \        init(a,first);init(b,second);std::vector<Edge> added;\n        auto link=[&](int\
    \ u,int v){a.merge(u,v);b.merge(u,v);added.emplace_back(u,v);};\n        for(int\
    \ v=1;v<n;++v)if(!a.same(0,v)&&!b.same(0,v))link(0,v);\n        std::vector<int>x,y;for(int\
    \ v=0;v<n;++v){if(a.leader(v)==v&&!a.same(v,0))x.push_back(v);if(b.leader(v)==v&&!b.same(v,0))y.push_back(v);}\n\
    \        for(std::size_t i=0;i<std::min(x.size(),y.size());++i)link(x[i],y[i]);\n\
    \        return added;\n    }\n};\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  - daily/data-structure/UnionFind.hpp
  isVerificationFile: false
  path: daily/algorithm/CommonForestRoadAugmentations.hpp
  requiredBy:
  - tests/sequence_transport/official2_36.cpp
  - tests/sequence_transport/batch2_36.cpp
  timestamp: '2026-12-28 17:18:14+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/CommonForestRoadAugmentations.hpp
layout: document
title: "\u4E8C\u68EE\u6797\u306E\u4E21\u65B9\u3092\u975E\u5DE1\u56DE\u306B\u4FDD\u3064\
  \u6700\u5927\u5171\u901A\u8FBA\u8FFD\u52A0"
---

## 問題

同じ駅集合上の二つの森に、同一の新しい道路を順次加える。どちらにも閉路を作らず追加可能な最多の道路集合を求める。

## API

`CommonForestRoadAugmentations::maximum(n,first,second)` は 0 始まりの頂点対列を返す。`first`・`second` はそれぞれ森でなければならない。

## 計算量

時間 $O(N\alpha(N))$、空間 $O(N)$。

## なぜ正しいか

基準駅 0 と両方の森で非連結な駅を順に 0 と結ぶ。以後すべての駅は少なくとも一方で 0 に属する。第一の森で 0 の外の成分の代表と、第二の森で 0 の外の成分の代表を一つずつ結ぶと、どちらでも閉路を作らず成分が一つ減る。一方が連結になるまで続くので、追加数は初期成分数の小さい方から 1 を引いた上限に一致する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/CommonForestRoadAugmentations.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    using E=std::pair<int,int>;
    std::vector<E> a{{1,2}},b{{0,1}};
    auto edges=CommonForestRoadAugmentations::maximum(3,a,b);
    assert(edges.size()==1);
}
~~~
{% endraw %}
