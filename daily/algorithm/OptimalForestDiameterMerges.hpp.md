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
    path: tests/sequence_transport/batch2_13.cpp
    title: tests/sequence_transport/batch2_13.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_13.cpp
    title: tests/sequence_transport/official2_13.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/OptimalForestDiameterMerges.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OptimalForestDiameterMerges.hpp
  bundledCode: "#line 2 \"daily/algorithm/OptimalForestDiameterMerges.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/OptimalForestDiameterMerges.hpp.html\n\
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
    };\n\nnamespace eez::daily { using ::UnionFind; }\n#line 6 \"daily/algorithm/OptimalForestDiameterMerges.hpp\"\
    \n\nnamespace eez::daily {\nclass OptimalForestDiameterMerges{\n    UnionFind\
    \ uf;std::vector<int>diam;\n    void valid(int v)const{transport_detail::check(v>=0&&static_cast<std::size_t>(v)<diam.size());}\n\
    \    static int nonnegative(int n){transport_detail::check(n>=0);return n;}\n\
    public:\n    OptimalForestDiameterMerges(int n,const std::vector<std::pair<int,int>>&edges):uf(nonnegative(n)),diam(n){\n\
    \        std::vector<std::vector<int>>g(n);for(auto[a,b]:edges){valid(a);valid(b);transport_detail::check(uf.merge(a,b));g[a].push_back(b);g[b].push_back(a);}\n\
    \        std::vector<int>dist(n,-1);auto far=[&](int a){std::vector<int>q{a};dist[a]=0;for(std::size_t\
    \ i=0;i<q.size();++i)for(int w:g[q[i]])if(dist[w]<0){dist[w]=dist[q[i]]+1;q.push_back(w);}\n\
    \            int last=q.back(),d=dist[last];for(int v:q)dist[v]=-1;return std::pair(last,d);};\n\
    \        for(int v=0;v<n;++v)if(uf.leader(v)==v)diam[v]=far(far(v).first).second;\n\
    \    }\n    int diameter(int v){valid(v);return diam[uf.leader(v)];}\n    int\
    \ merge_regions(int a,int b){valid(a);valid(b);a=uf.leader(a);b=uf.leader(b);if(a==b)return\
    \ diam[a];\n        int x=diam[a],y=diam[b],z=std::max({x,y,1+x/2+x%2+y/2+y%2});uf.merge(a,b);diam[uf.leader(a)]=z;return\
    \ z;}\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OptimalForestDiameterMerges.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/OptimalForestDiameterMerges.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include \"../data-structure/UnionFind.hpp\"\
    \n#include <utility>\n\nnamespace eez::daily {\nclass OptimalForestDiameterMerges{\n\
    \    UnionFind uf;std::vector<int>diam;\n    void valid(int v)const{transport_detail::check(v>=0&&static_cast<std::size_t>(v)<diam.size());}\n\
    \    static int nonnegative(int n){transport_detail::check(n>=0);return n;}\n\
    public:\n    OptimalForestDiameterMerges(int n,const std::vector<std::pair<int,int>>&edges):uf(nonnegative(n)),diam(n){\n\
    \        std::vector<std::vector<int>>g(n);for(auto[a,b]:edges){valid(a);valid(b);transport_detail::check(uf.merge(a,b));g[a].push_back(b);g[b].push_back(a);}\n\
    \        std::vector<int>dist(n,-1);auto far=[&](int a){std::vector<int>q{a};dist[a]=0;for(std::size_t\
    \ i=0;i<q.size();++i)for(int w:g[q[i]])if(dist[w]<0){dist[w]=dist[q[i]]+1;q.push_back(w);}\n\
    \            int last=q.back(),d=dist[last];for(int v:q)dist[v]=-1;return std::pair(last,d);};\n\
    \        for(int v=0;v<n;++v)if(uf.leader(v)==v)diam[v]=far(far(v).first).second;\n\
    \    }\n    int diameter(int v){valid(v);return diam[uf.leader(v)];}\n    int\
    \ merge_regions(int a,int b){valid(a);valid(b);a=uf.leader(a);b=uf.leader(b);if(a==b)return\
    \ diam[a];\n        int x=diam[a],y=diam[b],z=std::max({x,y,1+x/2+x%2+y/2+y%2});uf.merge(a,b);diam[uf.leader(a)]=z;return\
    \ z;}\n};\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  - daily/data-structure/UnionFind.hpp
  isVerificationFile: false
  path: daily/algorithm/OptimalForestDiameterMerges.hpp
  requiredBy:
  - tests/sequence_transport/official2_13.cpp
  - tests/sequence_transport/batch2_13.cpp
  timestamp: '2026-12-27 03:16:29+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/OptimalForestDiameterMerges.hpp
layout: document
title: "\u68EE\u306E\u6210\u5206\u3069\u3046\u3057\u3092\u6700\u5584\u306E\u6A4B\u3067\
  \u9806\u306B\u7D50\u3093\u3060\u5F8C\u306E\u76F4\u5F84\u3092\u7B54\u3048\u308B"
---

## 問題

初期の森に対し、指定した二成分から一本ずつ端点を選んで統合したあとの直径が最小になるよう結び、成分直径をオンラインで問う。

## API

`OptimalForestDiameterMerges(n, initial_edges)` は森を初期化。`.merge_regions(a,b)` は両成分を直径最小で統合して新直径を返す。同じ成分なら無変更。`.diameter(v)` で照会。追加辺の具体的な端点は保存しない。

## 計算量

前処理 $O((N+M)\alpha(N))$、各操作は償却 $O(\alpha(N))$、空間 $O(N+M)$。

## なぜ正しいか

木の半径は直径 $D$ の切り上げ半分。二木を一辺で結んだ直径は、元の二直径と両半径の和に 1 を足した値の最大以上である。各木の中心同士を結べば同じ値で実現する。初期直径を各成分の二回の BFS で得れば、その後は Union-Find に直径だけ保存すれば十分。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/OptimalForestDiameterMerges.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    OptimalForestDiameterMerges r(5,{{0,1},{2,3}});
    assert(r.merge_regions(0,2)==3 && r.merge_regions(0,4)==3 && r.diameter(4)==3);
}
~~~
{% endraw %}
