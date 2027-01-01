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
    path: tests/sequence_transport/batch2_33.cpp
    title: tests/sequence_transport/batch2_33.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_33.cpp
    title: tests/sequence_transport/official2_33.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/UniformSuccessorStationColors.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/UniformSuccessorStationColors.hpp
  bundledCode: "#line 2 \"daily/algorithm/UniformSuccessorStationColors.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/daily/algorithm/UniformSuccessorStationColors.hpp.html\n\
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
    };\n\nnamespace eez::daily { using ::UnionFind; }\n#line 6 \"daily/algorithm/UniformSuccessorStationColors.hpp\"\
    \n\nnamespace eez::daily {\nstruct UniformSuccessorStationColors {\n    using\
    \ Arc=std::pair<int,int>;\n    static std::vector<int> classify(int n,std::span<const\
    \ Arc> edges){\n        using transport_detail::check;check(n>=0);UnionFind uf(n);std::vector<int>dest(n,-1);std::vector<Arc>\
    \ pairs;\n        for(auto[u,v]:edges){check(0<=u&&u<n&&0<=v&&v<n);if(dest[u]>=0)pairs.emplace_back(dest[u],v);else\
    \ dest[u]=v;}\n        for(std::size_t i=0;i<pairs.size();++i){auto [u,v]=pairs[i];int\
    \ a=uf.leader(u),b=uf.leader(v);if(a==b)continue;\n            int x=dest[a],y=dest[b];if(x>=0&&y>=0)pairs.emplace_back(x,y);uf.merge(a,b);dest[uf.leader(a)]=x<0?y:x;}\n\
    \        std::vector<int>color(n,-1),out(n);int next=0;for(int i=0;i<n;++i){auto&\
    \ c=color[uf.leader(i)];if(c<0)c=next++;out[i]=c;}\n        return out;\n    }\n\
    };\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/UniformSuccessorStationColors.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/UniformSuccessorStationColors.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include \"../data-structure/UnionFind.hpp\"\
    \n#include <utility>\n\nnamespace eez::daily {\nstruct UniformSuccessorStationColors\
    \ {\n    using Arc=std::pair<int,int>;\n    static std::vector<int> classify(int\
    \ n,std::span<const Arc> edges){\n        using transport_detail::check;check(n>=0);UnionFind\
    \ uf(n);std::vector<int>dest(n,-1);std::vector<Arc> pairs;\n        for(auto[u,v]:edges){check(0<=u&&u<n&&0<=v&&v<n);if(dest[u]>=0)pairs.emplace_back(dest[u],v);else\
    \ dest[u]=v;}\n        for(std::size_t i=0;i<pairs.size();++i){auto [u,v]=pairs[i];int\
    \ a=uf.leader(u),b=uf.leader(v);if(a==b)continue;\n            int x=dest[a],y=dest[b];if(x>=0&&y>=0)pairs.emplace_back(x,y);uf.merge(a,b);dest[uf.leader(a)]=x<0?y:x;}\n\
    \        std::vector<int>color(n,-1),out(n);int next=0;for(int i=0;i<n;++i){auto&\
    \ c=color[uf.leader(i)];if(c<0)c=next++;out[i]=c;}\n        return out;\n    }\n\
    };\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  - daily/data-structure/UnionFind.hpp
  isVerificationFile: false
  path: daily/algorithm/UniformSuccessorStationColors.hpp
  requiredBy:
  - tests/sequence_transport/batch2_33.cpp
  - tests/sequence_transport/official2_33.cpp
  timestamp: '2026-12-27 18:35:28+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/UniformSuccessorStationColors.hpp
layout: document
title: "\u540C\u8272\u9802\u70B9\u306E\u5168\u5F8C\u7D99\u304C\u540C\u8272\u3068\u306A\
  \u308B\u9802\u70B9\u5F69\u8272\u306E\u6700\u5927\u8272\u6570"
---

## 問題

有向路線網が与えられる。同じ色の出発駅から一辺で進める全ての駅が同色になるように、色数を最大化して駅を分類する。最大色数のうち辞書順最小の色列を求める。

## API

`classify(n, arcs)` は駅番号順の色列を返す。有向辺の重複・自己辺・出辺なしを許す。「同じ出発色なら全ての行先が同色」という固定規則のみを扱う。

## 計算量

時間 $O((N+M)\alpha(N))$、空間 $O(N+M)$。

## なぜ正しいか

一つの駅から複数の行先へ出れば、それらの色は必ず一致する。さらに二つの出発色が等しくなったとき、それぞれに行先があれば、その代表行先同士も等しくなる。併合のたびこの一組だけを追加する。他の同色化は行わないため、どの実現にも必要な併合だけで規則を満たす。最初に現れた類から整数を振ると辞書順最小。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/UniformSuccessorStationColors.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    using P=UniformSuccessorStationColors;std::vector<P::Arc> e{{0,1},{0,2},{1,3},{2,0}};
    auto a=P::classify(4,e);assert(a[1]==a[2] && a[3]==a[0] && a[1]!=a[0]);
}
~~~
{% endraw %}
