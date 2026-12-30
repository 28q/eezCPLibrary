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
    path: tests/sequence_transport/batch2_18.cpp
    title: tests/sequence_transport/batch2_18.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_18.cpp
    title: tests/sequence_transport/official2_18.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SummitLevelGoodTreePaths.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SummitLevelGoodTreePaths.hpp
  bundledCode: "#line 2 \"daily/algorithm/SummitLevelGoodTreePaths.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/SummitLevelGoodTreePaths.hpp.html\n\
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
    };\n\nnamespace eez::daily { using ::UnionFind; }\n#line 5 \"daily/algorithm/SummitLevelGoodTreePaths.hpp\"\
    \n#include <numeric>\n\nnamespace eez::daily {\ninline std::uint64_t summit_level_good_tree_paths(const\
    \ std::vector<int>& p,const std::vector<std::int32_t>& height){\n    using namespace\
    \ transport_detail;Tree t(p);check(p.size()==height.size());auto adj=t.child;for(int\
    \ v:t.order)if(v!=t.root)adj[v].push_back(p[v]);\n    std::vector<int> ord(t.n),cnt(t.n);std::iota(ord.begin(),ord.end(),0);std::sort(ord.begin(),ord.end(),[&](int\
    \ a,int b){return height[a]<height[b];});\n    UnionFind uf(t.n);U answer=t.n;\n\
    \    for(int l=0;l<t.n;){int r=l;while(r<t.n && height[ord[r]]==height[ord[l]])++r;\n\
    \        for(int i=l;i<r;++i){int v=ord[i];for(int u:adj[v])if(height[u]<=height[v])uf.merge(u,v);}\n\
    \        for(int i=l;i<r;++i){int a=uf.leader(ord[i]);answer+=cnt[a]++;}\n   \
    \     for(int i=l;i<r;++i)cnt[uf.leader(ord[i])]=0;\n        l=r;\n    }\n   \
    \ return answer;\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SummitLevelGoodTreePaths.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/SummitLevelGoodTreePaths.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include \"../data-structure/UnionFind.hpp\"\
    \n#include <numeric>\n\nnamespace eez::daily {\ninline std::uint64_t summit_level_good_tree_paths(const\
    \ std::vector<int>& p,const std::vector<std::int32_t>& height){\n    using namespace\
    \ transport_detail;Tree t(p);check(p.size()==height.size());auto adj=t.child;for(int\
    \ v:t.order)if(v!=t.root)adj[v].push_back(p[v]);\n    std::vector<int> ord(t.n),cnt(t.n);std::iota(ord.begin(),ord.end(),0);std::sort(ord.begin(),ord.end(),[&](int\
    \ a,int b){return height[a]<height[b];});\n    UnionFind uf(t.n);U answer=t.n;\n\
    \    for(int l=0;l<t.n;){int r=l;while(r<t.n && height[ord[r]]==height[ord[l]])++r;\n\
    \        for(int i=l;i<r;++i){int v=ord[i];for(int u:adj[v])if(height[u]<=height[v])uf.merge(u,v);}\n\
    \        for(int i=l;i<r;++i){int a=uf.leader(ord[i]);answer+=cnt[a]++;}\n   \
    \     for(int i=l;i<r;++i)cnt[uf.leader(ord[i])]=0;\n        l=r;\n    }\n   \
    \ return answer;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  - daily/data-structure/UnionFind.hpp
  isVerificationFile: false
  path: daily/algorithm/SummitLevelGoodTreePaths.hpp
  requiredBy:
  - tests/sequence_transport/official2_18.cpp
  - tests/sequence_transport/batch2_18.cpp
  timestamp: '2026-12-27 03:32:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SummitLevelGoodTreePaths.hpp
layout: document
title: "\u4E21\u7AEF\u5024\u304C\u7B49\u3057\u304F\u7D4C\u8DEF\u4E0A\u306E\u6700\u5927\
  \u5024\u304C\u7AEF\u70B9\u5024\u3068\u306A\u308B\u6728\u30D1\u30B9\u6570"
---

## 問題

標高付き木に対し、両端の標高が同じで、道中の標高がそれを越えない単純路の個数を求める。単独の駅も数える。

## API

`summit_level_good_tree_paths(parent, height)`。標高は `int32_t`、結果は `uint64_t`。

## 計算量

時間 $O(N\log N)$、補助空間 $O(N)$。

## なぜ正しいか

ある標高 $h$ を端点とする道が使えるのは、$h$ 以下の点だけでその両端がつながる場合だけ。このため標高の低い順に点を有効化して隣点を合併し、今回の標高の点を成分ごとに数えて非順序対を足す。途中に同標高の点がいくつあってもよい。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/SummitLevelGoodTreePaths.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(summit_level_good_tree_paths({-1,0,1},{2,2,2})==6);
}
~~~
{% endraw %}
