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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/PoweredCitiesAfterLineRetirements.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PoweredCitiesAfterLineRetirements.hpp
  bundledCode: "#line 2 \"daily/algorithm/PoweredCitiesAfterLineRetirements.hpp\"\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/PoweredCitiesAfterLineRetirements.hpp.html\n\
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
    };\n\nnamespace eez::daily { using ::UnionFind; }\n#line 6 \"daily/algorithm/PoweredCitiesAfterLineRetirements.hpp\"\
    \n\nnamespace eez::daily {\nstruct PoweredCitiesAfterLineRetirements {\n    static\
    \ std::vector<int> counts(int cities,int plants,const std::vector<std::pair<int,int>>&\
    \ edges,const std::vector<int>& removals){\n        using transport_detail::check;check(cities>=0&&plants>=0&&std::int64_t(cities)+plants<=std::numeric_limits<int>::max()&&cities<std::numeric_limits<int>::max());\n\
    \        int n=cities+plants,m=transport_detail::size(edges.size());for(auto[u,v]:edges)check(u>=0&&v>=0&&u<n&&v<n);\n\
    \        std::vector<bool> gone(m);for(int i:removals){check(i>=0&&i<m&&!gone[i]);gone[i]=true;}\n\
    \        UnionFind uf(cities+1);auto link=[&](int i){auto[u,v]=edges[i];uf.merge(std::min(u,cities),std::min(v,cities));};\n\
    \        for(int i=0;i<m;++i)if(!gone[i])link(i);\n        std::vector<int> out(removals.size());for(std::size_t\
    \ i=out.size();i-->0;){out[i]=uf.size(cities)-1;link(removals[i]);}return out;\n\
    \    }\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PoweredCitiesAfterLineRetirements.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/PoweredCitiesAfterLineRetirements.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include \"../data-structure/UnionFind.hpp\"\
    \n#include <utility>\n\nnamespace eez::daily {\nstruct PoweredCitiesAfterLineRetirements\
    \ {\n    static std::vector<int> counts(int cities,int plants,const std::vector<std::pair<int,int>>&\
    \ edges,const std::vector<int>& removals){\n        using transport_detail::check;check(cities>=0&&plants>=0&&std::int64_t(cities)+plants<=std::numeric_limits<int>::max()&&cities<std::numeric_limits<int>::max());\n\
    \        int n=cities+plants,m=transport_detail::size(edges.size());for(auto[u,v]:edges)check(u>=0&&v>=0&&u<n&&v<n);\n\
    \        std::vector<bool> gone(m);for(int i:removals){check(i>=0&&i<m&&!gone[i]);gone[i]=true;}\n\
    \        UnionFind uf(cities+1);auto link=[&](int i){auto[u,v]=edges[i];uf.merge(std::min(u,cities),std::min(v,cities));};\n\
    \        for(int i=0;i<m;++i)if(!gone[i])link(i);\n        std::vector<int> out(removals.size());for(std::size_t\
    \ i=out.size();i-->0;){out[i]=uf.size(cities)-1;link(removals[i]);}return out;\n\
    \    }\n};\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  - daily/data-structure/UnionFind.hpp
  isVerificationFile: false
  path: daily/algorithm/PoweredCitiesAfterLineRetirements.hpp
  requiredBy:
  - tests/sequence_transport/official2_43.cpp
  - tests/sequence_transport/batch2_43.cpp
  timestamp: '2026-12-28 17:56:05+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/PoweredCitiesAfterLineRetirements.hpp
layout: document
title: "\u8FBA\u306E\u9010\u6B21\u524A\u9664\u5F8C\u306B\u6307\u5B9A\u9802\u70B9\u96C6\
  \u5408\u3068\u9023\u7D50\u3059\u308B\u4E00\u822C\u9802\u70B9\u6570"
---

## 問題

複数の発電所と都市を結ぶ線を指定順に撤去する。各回の後でいずれかの発電所と連結した都市数を求める。

## API

`counts(cities,plants,edges,removals)`。0 ～ `cities-1` は都市、以降は発電所。撤去する辺番号は相異なる。

## 計算量

時間 $O((N+M+Q)\alpha(N))$、空間 $O(N+M+Q)$。

## なぜ正しいか

発電所を仮想頂点にまとめると、その成分に含まれる都市だけが受電する。全撤去後の状態から逆順に辺を戻し、各復旧直前の仮想成分の大きさを記録する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/PoweredCitiesAfterLineRetirements.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert((PoweredCitiesAfterLineRetirements::counts(2,1,{{2,0},{0,1}},{1,0})==std::vector<int>{1,0}));
}
~~~
{% endraw %}
