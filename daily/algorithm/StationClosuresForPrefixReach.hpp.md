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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/StationClosuresForPrefixReach.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/StationClosuresForPrefixReach.hpp
  bundledCode: "#line 2 \"daily/algorithm/StationClosuresForPrefixReach.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/daily/algorithm/StationClosuresForPrefixReach.hpp.html\n\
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
    };\n\nnamespace eez::daily { using ::UnionFind; }\n#line 6 \"daily/algorithm/StationClosuresForPrefixReach.hpp\"\
    \n\nnamespace eez::daily {\nstruct StationClosuresForPrefixReach {\n    using\
    \ Edge=std::pair<int,int>;\n    static std::vector<int> minimum(int n,std::span<const\
    \ Edge> roads){\n        using transport_detail::check;check(n>=0);std::vector<std::vector<int>>g(n);for(auto[a,b]:roads){check(0<=a&&a<n&&0<=b&&b<n);g[a].push_back(b);g[b].push_back(a);}\n\
    \        std::vector<int> result(n,-1);std::vector<bool> boundary(n);int outside=0;UnionFind\
    \ uf(n);\n        for(int u=0;u<n;++u){if(boundary[u])--outside;\n           \
    \ for(int v:g[u]){if(v<=u)uf.merge(u,v);else if(!boundary[v]){boundary[v]=true;++outside;}}\n\
    \            if(uf.size(0)==u+1)result[u]=outside;}\n        return result;\n\
    \    }\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/StationClosuresForPrefixReach.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/StationClosuresForPrefixReach.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include \"../data-structure/UnionFind.hpp\"\
    \n#include <utility>\n\nnamespace eez::daily {\nstruct StationClosuresForPrefixReach\
    \ {\n    using Edge=std::pair<int,int>;\n    static std::vector<int> minimum(int\
    \ n,std::span<const Edge> roads){\n        using transport_detail::check;check(n>=0);std::vector<std::vector<int>>g(n);for(auto[a,b]:roads){check(0<=a&&a<n&&0<=b&&b<n);g[a].push_back(b);g[b].push_back(a);}\n\
    \        std::vector<int> result(n,-1);std::vector<bool> boundary(n);int outside=0;UnionFind\
    \ uf(n);\n        for(int u=0;u<n;++u){if(boundary[u])--outside;\n           \
    \ for(int v:g[u]){if(v<=u)uf.merge(u,v);else if(!boundary[v]){boundary[v]=true;++outside;}}\n\
    \            if(uf.size(0)==u+1)result[u]=outside;}\n        return result;\n\
    \    }\n};\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  - daily/data-structure/UnionFind.hpp
  isVerificationFile: false
  path: daily/algorithm/StationClosuresForPrefixReach.hpp
  requiredBy:
  - tests/sequence_transport/official2_32.cpp
  - tests/sequence_transport/batch2_32.cpp
  timestamp: '2026-12-27 18:35:28+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/StationClosuresForPrefixReach.hpp
layout: document
title: "\u5230\u9054\u99C5\u3092\u756A\u53F7\u306E\u5148\u982D\u533A\u9593\u3068\u4E00\
  \u81F4\u3055\u305B\u308B\u6700\u5C11\u9589\u9396\u6570"
---

## 問題

無向網が与えられる。全ての $k$ に対して、駅 $0$ から到達できる駅集合が先頭 $k$ 駅とちょうど一致するように閉鎖する駅数の最小値を求める。

## API

`minimum(n, roads)` は長さ $N$ の配列を返す。`a[k-1]` は駅 $0$ から到達可能な集合が $[0,k)$ になるための最少閉鎖数。同じ辺の重複や自己辺は許す。

## 計算量

時間 $O((N+M)\alpha(N))$、空間 $O(N+M)$。

## なぜ正しいか

先頭 $k$ 駅の誘導部分グラフが非連結なら、外部を削除しても指定した集合だけで連結にはできない。連結なら、その外にある直接隣接点を全て削除することが必要十分。駅を番号順に有効にして成分を併合し、未有効の外側頂点を最初に見たときだけ境界数を増やす。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/StationClosuresForPrefixReach.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    using P=StationClosuresForPrefixReach;std::vector<P::Edge> e{{0,2},{1,2}};
    auto a=P::minimum(3,e);assert(a[0]==1 && a[1]==-1 && a[2]==0);
}
~~~
{% endraw %}
