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
    path: tests/sequence_transport/batch2_43.cpp
    title: tests/sequence_transport/batch2_43.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_43.cpp
    title: tests/sequence_transport/official2_43.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/IncrementalClosestCityGroupMerges.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IncrementalClosestCityGroupMerges.hpp
  bundledCode: "#line 2 \"daily/algorithm/IncrementalClosestCityGroupMerges.hpp\"\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/IncrementalClosestCityGroupMerges.hpp.html\n\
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
    };\n\nnamespace eez::daily { using ::UnionFind; }\n#line 5 \"daily/algorithm/IncrementalClosestCityGroupMerges.hpp\"\
    \n#include <tuple>\n#include <queue>\n#include <optional>\n#include <functional>\n\
    #include <cstdlib>\n\nnamespace eez::daily {\nclass IncrementalClosestCityGroupMerges\
    \ {\n    using I=std::int64_t;using E=std::tuple<I,int,int>;int cap;UnionFind\
    \ uf;std::vector<std::pair<int,int>> p;\n    std::priority_queue<E,std::vector<E>,std::greater<E>>\
    \ q;\npublic:\n    explicit IncrementalClosestCityGroupMerges(int capacity):cap(capacity),uf(capacity>=0?capacity:0){transport_detail::check(cap>=0);}\n\
    \    int add(int x,int y){int n=transport_detail::size(p.size());transport_detail::check(n<cap);\n\
    \        for(int i=0;i<n;++i)q.emplace(std::abs(I(x)-p[i].first)+std::abs(I(y)-p[i].second),i,n);\n\
    \        p.emplace_back(x,y);return n;}\n    bool same(int a,int b){transport_detail::check(a>=0&&b>=0&&std::size_t(a)<p.size()&&std::size_t(b)<p.size());return\
    \ uf.same(a,b);}\n    std::optional<I> join_nearest(){\n        while(!q.empty()){auto\
    \ [d,a,b]=q.top();q.pop();if(!uf.merge(a,b))continue;\n            while(!q.empty()&&std::get<0>(q.top())==d){auto\
    \ [w,u,v]=q.top();(void)w;q.pop();uf.merge(u,v);}return d;}\n        return std::nullopt;\n\
    \    }\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IncrementalClosestCityGroupMerges.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/IncrementalClosestCityGroupMerges.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include \"../data-structure/UnionFind.hpp\"\
    \n#include <tuple>\n#include <queue>\n#include <optional>\n#include <functional>\n\
    #include <cstdlib>\n\nnamespace eez::daily {\nclass IncrementalClosestCityGroupMerges\
    \ {\n    using I=std::int64_t;using E=std::tuple<I,int,int>;int cap;UnionFind\
    \ uf;std::vector<std::pair<int,int>> p;\n    std::priority_queue<E,std::vector<E>,std::greater<E>>\
    \ q;\npublic:\n    explicit IncrementalClosestCityGroupMerges(int capacity):cap(capacity),uf(capacity>=0?capacity:0){transport_detail::check(cap>=0);}\n\
    \    int add(int x,int y){int n=transport_detail::size(p.size());transport_detail::check(n<cap);\n\
    \        for(int i=0;i<n;++i)q.emplace(std::abs(I(x)-p[i].first)+std::abs(I(y)-p[i].second),i,n);\n\
    \        p.emplace_back(x,y);return n;}\n    bool same(int a,int b){transport_detail::check(a>=0&&b>=0&&std::size_t(a)<p.size()&&std::size_t(b)<p.size());return\
    \ uf.same(a,b);}\n    std::optional<I> join_nearest(){\n        while(!q.empty()){auto\
    \ [d,a,b]=q.top();q.pop();if(!uf.merge(a,b))continue;\n            while(!q.empty()&&std::get<0>(q.top())==d){auto\
    \ [w,u,v]=q.top();(void)w;q.pop();uf.merge(u,v);}return d;}\n        return std::nullopt;\n\
    \    }\n};\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  - daily/data-structure/UnionFind.hpp
  isVerificationFile: false
  path: daily/algorithm/IncrementalClosestCityGroupMerges.hpp
  requiredBy:
  - tests/sequence_transport/batch2_43.cpp
  - tests/sequence_transport/official2_43.cpp
  timestamp: '2026-12-28 17:56:05+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/IncrementalClosestCityGroupMerges.hpp
layout: document
title: "\u30AA\u30F3\u30E9\u30A4\u30F3\u306E\u5730\u70B9\u8FFD\u52A0\u3068\u6700\u77ED\
  \u8DDD\u96E2\u306E\u5168\u6210\u5206\u540C\u6642\u7D50\u5408"
---

## 問題

座標点を逐次追加する。異成分間のマンハッタン距離の最小値を求め、同率の全組を一度に結合する操作と連結照会を行う。

## API

`IncrementalClosestCityGroupMerges(capacity)` は最終地点数の上限を取る。`add(x,y)` は新番号、`join_nearest()` は現時点の最短の全異成分ペアを一括結合し距離を返す。成分が一つ以下なら `nullopt`。`same(u,v)` は現時点の連結性。

## 計算量

全 $N$ 地点の追加・結合の合計時間 $O(N^2\log N)$、空間 $O(N^2)$。空の結合照会と所属照会も別に各 $O(1)$、$O(\alpha(N))$。

## なぜ正しいか

新点から既存点への全距離をヒープに登録する。既に同成分の辺を捨て、最初の有効距離に等しい候補を全てまとめて結ぶ。必要な同率結合を逃さず、各ペアが取り出されるのは一度だけ。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/IncrementalClosestCityGroupMerges.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    IncrementalClosestCityGroupMerges a(4);
    a.add(0,0); a.add(1,0); a.add(2,0);
    assert(a.join_nearest()==1 && a.same(0,2));
}
~~~
{% endraw %}
