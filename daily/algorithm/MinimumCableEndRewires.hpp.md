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
    path: tests/sequence_transport/batch2_09.cpp
    title: tests/sequence_transport/batch2_09.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_09.cpp
    title: tests/sequence_transport/official2_09.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/MinimumCableEndRewires.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MinimumCableEndRewires.hpp
  bundledCode: "#line 2 \"daily/algorithm/MinimumCableEndRewires.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/MinimumCableEndRewires.hpp.html\n\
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
    };\n\nnamespace eez::daily { using ::UnionFind; }\n#line 5 \"daily/algorithm/MinimumCableEndRewires.hpp\"\
    \n#include <optional>\n#line 7 \"daily/algorithm/MinimumCableEndRewires.hpp\"\n\
    \nnamespace eez::daily {\nstruct CableEndRewire{int edge,old_end,new_end;};\n\
    inline std::optional<std::vector<CableEndRewire>> minimum_cable_end_rewires(int\
    \ n,const std::vector<std::pair<int,int>>& cables){\n    using namespace transport_detail;check(n>=0);int\
    \ m=size(cables.size());UnionFind uf(n);std::vector<int>extra;\n    for(int i=0;i<m;++i){auto[u,v]=cables[i];check(u>=0&&u<n&&v>=0&&v<n);if(!uf.merge(u,v))extra.push_back(i);}\n\
    \    std::vector<CableEndRewire>out;if(n<=1)return out;\n    if(m<n-1)return std::nullopt;\n\
    \    std::vector<std::vector<int>>pool(n);for(int id:extra)pool[uf.leader(cables[id].first)].push_back(id);\n\
    \    std::vector<int>rich,bare;for(int v=0;v<n;++v)if(uf.leader(v)==v)(pool[v].empty()?bare:rich).push_back(v);\n\
    \    if(rich.empty())return out;\n    std::vector<int>stock=std::move(pool[rich[0]]);\n\
    \    auto connect=[&](int dest){int id=stock.back();stock.pop_back();out.push_back({id,cables[id].second,dest});};\n\
    \    for(std::size_t i=1;i<rich.size();++i){int v=rich[i];connect(v);stock.insert(stock.end(),pool[v].begin(),pool[v].end());}\n\
    \    for(int v:bare)connect(v);\n    return out;\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MinimumCableEndRewires.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/MinimumCableEndRewires.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include \"../data-structure/UnionFind.hpp\"\
    \n#include <optional>\n#include <utility>\n\nnamespace eez::daily {\nstruct CableEndRewire{int\
    \ edge,old_end,new_end;};\ninline std::optional<std::vector<CableEndRewire>> minimum_cable_end_rewires(int\
    \ n,const std::vector<std::pair<int,int>>& cables){\n    using namespace transport_detail;check(n>=0);int\
    \ m=size(cables.size());UnionFind uf(n);std::vector<int>extra;\n    for(int i=0;i<m;++i){auto[u,v]=cables[i];check(u>=0&&u<n&&v>=0&&v<n);if(!uf.merge(u,v))extra.push_back(i);}\n\
    \    std::vector<CableEndRewire>out;if(n<=1)return out;\n    if(m<n-1)return std::nullopt;\n\
    \    std::vector<std::vector<int>>pool(n);for(int id:extra)pool[uf.leader(cables[id].first)].push_back(id);\n\
    \    std::vector<int>rich,bare;for(int v=0;v<n;++v)if(uf.leader(v)==v)(pool[v].empty()?bare:rich).push_back(v);\n\
    \    if(rich.empty())return out;\n    std::vector<int>stock=std::move(pool[rich[0]]);\n\
    \    auto connect=[&](int dest){int id=stock.back();stock.pop_back();out.push_back({id,cables[id].second,dest});};\n\
    \    for(std::size_t i=1;i<rich.size();++i){int v=rich[i];connect(v);stock.insert(stock.end(),pool[v].begin(),pool[v].end());}\n\
    \    for(int v:bare)connect(v);\n    return out;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  - daily/data-structure/UnionFind.hpp
  isVerificationFile: false
  path: daily/algorithm/MinimumCableEndRewires.hpp
  requiredBy:
  - tests/sequence_transport/official2_09.cpp
  - tests/sequence_transport/batch2_09.cpp
  timestamp: '2026-12-27 02:42:39+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/MinimumCableEndRewires.hpp
layout: document
title: "\u65E2\u8A2D\u30B1\u30FC\u30D6\u30EB\u306E\u7247\u7AEF\u3092\u6700\u5C11\u56DE\
  \u3064\u306A\u304E\u66FF\u3048\u3066\u5168\u4F53\u3092\u9023\u7D50\u3059\u308B"
---

## 問題

無向ケーブルのどちらか一端を任意の新しい頂点へつなぎ替える操作で全体を連結し、最短の操作列を返す。

## API

`minimum_cable_end_rewires(n, cables)` は `optional<vector<CableEndRewire>>`。各操作は `{edge,old_end,new_end}`（入力順の辺 ID）。自己ループや多重辺を許す。空グラフは操作 0 回。

## 計算量

$N$ 頂点、$M$ 本に対して時間 $O((N+M)\alpha(N))$、空間 $O(N+M)$。

## なぜ正しいか

初期の連結成分数を $C$ とすると一手で減らせるのは高々一つ。各成分の全域木以外の辺は取り外しても成分が割れない。余剰辺を持つ成分同士から先に統合して在庫を共有し、その後に残りの成分を結ぶ。余剰が $C-1$ 本以上なら下界を達成し、足りなければ最終グラフの辺数自体が不足する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/MinimumCableEndRewires.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto p=minimum_cable_end_rewires(3,{{0,1},{0,1}});
    assert(p && p->size()==1 && (*p)[0].new_end==2);
}
~~~
{% endraw %}
