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
    path: tests/sequence_transport/batch2_44.cpp
    title: tests/sequence_transport/batch2_44.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_44.cpp
    title: tests/sequence_transport/official2_44.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ProperIntervalCrossingTree.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ProperIntervalCrossingTree.hpp
  bundledCode: "#line 2 \"daily/algorithm/ProperIntervalCrossingTree.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/ProperIntervalCrossingTree.hpp.html\n\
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
    };\n\nnamespace eez::daily { using ::UnionFind; }\n#line 5 \"daily/algorithm/ProperIntervalCrossingTree.hpp\"\
    \n#include <set>\n#line 7 \"daily/algorithm/ProperIntervalCrossingTree.hpp\"\n\
    \nnamespace eez::daily {\nstruct ProperIntervalCrossingTree {\n    using Interval=std::pair<std::int64_t,std::int64_t>;\n\
    \    static bool is_tree(std::vector<Interval> a){\n        int n=transport_detail::size(a.size());transport_detail::check(n>0);std::set<std::int64_t>ends;\n\
    \        for(auto[l,r]:a)transport_detail::check(l<r&&ends.insert(l).second&&ends.insert(r).second);\n\
    \        std::sort(a.begin(),a.end());std::set<std::pair<std::int64_t,int>>open;UnionFind\
    \ uf(n);\n        for(int i=0;i<n;++i){auto[l,r]=a[i];while(!open.empty()&&open.begin()->first<l)open.erase(open.begin());\n\
    \            for(auto it=open.begin();it!=open.end()&&it->first<r;++it)if(!uf.merge(i,it->second))return\
    \ false;\n            open.emplace(r,i);\n        }\n        return uf.component_count()==1;\n\
    \    }\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ProperIntervalCrossingTree.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ProperIntervalCrossingTree.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include \"../data-structure/UnionFind.hpp\"\
    \n#include <set>\n#include <utility>\n\nnamespace eez::daily {\nstruct ProperIntervalCrossingTree\
    \ {\n    using Interval=std::pair<std::int64_t,std::int64_t>;\n    static bool\
    \ is_tree(std::vector<Interval> a){\n        int n=transport_detail::size(a.size());transport_detail::check(n>0);std::set<std::int64_t>ends;\n\
    \        for(auto[l,r]:a)transport_detail::check(l<r&&ends.insert(l).second&&ends.insert(r).second);\n\
    \        std::sort(a.begin(),a.end());std::set<std::pair<std::int64_t,int>>open;UnionFind\
    \ uf(n);\n        for(int i=0;i<n;++i){auto[l,r]=a[i];while(!open.empty()&&open.begin()->first<l)open.erase(open.begin());\n\
    \            for(auto it=open.begin();it!=open.end()&&it->first<r;++it)if(!uf.merge(i,it->second))return\
    \ false;\n            open.emplace(r,i);\n        }\n        return uf.component_count()==1;\n\
    \    }\n};\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  - daily/data-structure/UnionFind.hpp
  isVerificationFile: false
  path: daily/algorithm/ProperIntervalCrossingTree.hpp
  requiredBy:
  - tests/sequence_transport/batch2_44.cpp
  - tests/sequence_transport/official2_44.cpp
  timestamp: '2026-12-28 17:56:05+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ProperIntervalCrossingTree.hpp
layout: document
title: "\u533A\u9593\u306E\u975E\u5305\u542B\u4EA4\u5DEE\u3092\u8FBA\u3068\u3059\u308B\
  \u30B0\u30E9\u30D5\u306E\u6728\u5224\u5B9A"
---

## 問題

端点の相異なる区間が与えられる。一方の端点だけが他方の内部にある二区間を結ぶと木になるかを求める。

## API

`is_tree(intervals)` は両端の座標がすべて異なる非空区間列を受け取る。包含・分離の組は辺にしない。

## 計算量

時間 \(O(N\log N)\)、空間 \(O(N)\)。

## なぜ正しいか

左端の昇順に見て、現在の左端より右かつ右端未満で終わる既出区間だけを列挙する。これは交差辺と一対一。連結成分内に辺が出た時点で木ではないので終了し、密な入力でも \(N\) 本を超えて辺を調べない。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/ProperIntervalCrossingTree.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(ProperIntervalCrossingTree::is_tree({{0,3},{2,5},{4,6}}));
}
~~~
{% endraw %}
