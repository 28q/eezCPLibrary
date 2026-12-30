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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/BottleneckFreightPairing.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BottleneckFreightPairing.hpp
  bundledCode: "#line 2 \"daily/algorithm/BottleneckFreightPairing.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/BottleneckFreightPairing.hpp.html\n\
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
    };\n\nnamespace eez::daily { using ::UnionFind; }\n#line 5 \"daily/algorithm/BottleneckFreightPairing.hpp\"\
    \n#include <optional>\n#include <cstdlib>\n\nnamespace eez::daily {\nstruct BottleneckFreightPairing\
    \ {\n    struct Road{int a,b;std::uint32_t weight;};\n    static std::optional<std::uint64_t>\
    \ minimum(int n,std::span<const Road> edges,std::span<const int> from,std::span<const\
    \ int> to){\n        using namespace transport_detail;check(n>=0&&from.size()==to.size());(void)size(from.size());std::vector<int>\
    \ bal(n);\n        for(int x:from){check(0<=x&&x<n);++bal[x];}for(int x:to){check(0<=x&&x<n);--bal[x];}\n\
    \        std::vector<Road>e(edges.begin(),edges.end());for(auto r:e)check(0<=r.a&&r.a<n&&0<=r.b&&r.b<n);\n\
    \        std::sort(e.begin(),e.end(),[](auto a,auto b){return a.weight<b.weight;});UnionFind\
    \ uf(n);U total=0;\n        for(auto[a,b,w]:e){int x=uf.leader(a),y=uf.leader(b);if(x==y)continue;int\
    \ bx=bal[x],by=bal[y];\n            if((bx>0&&by<0)||(bx<0&&by>0))total+=U(std::min(std::abs(bx),std::abs(by)))*w;\n\
    \            uf.merge(x,y);bal[uf.leader(x)]=bx+by;}\n        for(int i=0;i<n;++i)if(uf.leader(i)==i&&bal[i]!=0)return\
    \ {};\n        return total;\n    }\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BottleneckFreightPairing.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/BottleneckFreightPairing.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include \"../data-structure/UnionFind.hpp\"\
    \n#include <optional>\n#include <cstdlib>\n\nnamespace eez::daily {\nstruct BottleneckFreightPairing\
    \ {\n    struct Road{int a,b;std::uint32_t weight;};\n    static std::optional<std::uint64_t>\
    \ minimum(int n,std::span<const Road> edges,std::span<const int> from,std::span<const\
    \ int> to){\n        using namespace transport_detail;check(n>=0&&from.size()==to.size());(void)size(from.size());std::vector<int>\
    \ bal(n);\n        for(int x:from){check(0<=x&&x<n);++bal[x];}for(int x:to){check(0<=x&&x<n);--bal[x];}\n\
    \        std::vector<Road>e(edges.begin(),edges.end());for(auto r:e)check(0<=r.a&&r.a<n&&0<=r.b&&r.b<n);\n\
    \        std::sort(e.begin(),e.end(),[](auto a,auto b){return a.weight<b.weight;});UnionFind\
    \ uf(n);U total=0;\n        for(auto[a,b,w]:e){int x=uf.leader(a),y=uf.leader(b);if(x==y)continue;int\
    \ bx=bal[x],by=bal[y];\n            if((bx>0&&by<0)||(bx<0&&by>0))total+=U(std::min(std::abs(bx),std::abs(by)))*w;\n\
    \            uf.merge(x,y);bal[uf.leader(x)]=bx+by;}\n        for(int i=0;i<n;++i)if(uf.leader(i)==i&&bal[i]!=0)return\
    \ {};\n        return total;\n    }\n};\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  - daily/data-structure/UnionFind.hpp
  isVerificationFile: false
  path: daily/algorithm/BottleneckFreightPairing.hpp
  requiredBy:
  - tests/sequence_transport/batch2_32.cpp
  - tests/sequence_transport/official2_32.cpp
  timestamp: '2026-12-27 18:35:28+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/BottleneckFreightPairing.hpp
layout: document
title: "\u30DC\u30C8\u30EB\u30CD\u30C3\u30AF\u8DDD\u96E2\u3092\u8CBB\u7528\u3068\u3059\
  \u308B\u9802\u70B9\u672D\u306E\u6700\u5C0F\u8CBB\u7528\u5B8C\u5168\u30DE\u30C3\u30C1\
  \u30F3\u30B0"
---

## 問題

重み付き無向網と同数の出荷札・受取札が与えられる。一組の費用を「経路上の最大辺重みの最小値」として、全札を一対一に対応させる最少総費用を求める。

## API

`minimum(n, roads, senders, receivers)`。各札は駅番号。重複や同駅ペアを許し、同駅間費用は 0。道路の重みは非負 `uint32_t`。二列が同長で、札数が `int` の範囲。同一成分で全札を処理できない場合は `nullopt`。

## 計算量

道路数 $M$、札数 $K$ として時間 $O(N+K+M\log M+M\alpha(N))$、空間 $O(N+M)$。

## なぜ正しいか

道路の重みを小さい順に解禁する。あるしきい値で同じ成分の札同士だけがその値以下で対応できる。その成分内で余っている二種の札はすぐ対応させても、次のしきい値で成分から出ていく札数は増えない。併合で正負の余りが相殺する個数に、その時の辺重みを掛けて足す。全しきい値で対応済み個数を最大化するので総額も最小になる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/BottleneckFreightPairing.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    using P=BottleneckFreightPairing;std::vector<P::Road> e{{0,1,5},{1,2,2}};
    std::vector<int> a{0,1},b{1,2};assert(P::minimum(3,e,a,b)==5);
}
~~~
{% endraw %}
