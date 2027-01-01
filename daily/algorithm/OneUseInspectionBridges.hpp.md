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
    path: tests/sequence_transport/batch2_06.cpp
    title: tests/sequence_transport/batch2_06.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_06.cpp
    title: tests/sequence_transport/official2_06.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/OneUseInspectionBridges.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OneUseInspectionBridges.hpp
  bundledCode: "#line 2 \"daily/algorithm/OneUseInspectionBridges.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/OneUseInspectionBridges.hpp.html\n\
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
    };\n\nnamespace eez::daily { using ::UnionFind; }\n#line 5 \"daily/algorithm/OneUseInspectionBridges.hpp\"\
    \n#include <optional>\n#line 7 \"daily/algorithm/OneUseInspectionBridges.hpp\"\
    \n\nnamespace eez::daily {\ninline std::optional<std::vector<std::pair<int,bool>>>\
    \ one_use_inspection_bridges(int n,\n        std::span<const std::pair<int,int>>roads,std::span<const\
    \ int>marked){\n    using namespace transport_detail;check(n>=0);int m=size(roads.size());std::vector<bool>special(m),used(m);for(int\
    \ id:marked){\n        check(id>=0&&id<m&&!special[id]);special[id]=true;}UnionFind\
    \ uf(n);\n    for(int i=0;i<m;++i){auto [u,v]=roads[i];check(u>=0&&u<n&&v>=0&&v<n);if(!special[i])uf.merge(u,v);}\n\
    \    using E=std::pair<int,bool>;std::vector<std::vector<E>>g(n);for(int id:marked){auto\
    \ [u,v]=roads[id];\n        g[uf.leader(u)].emplace_back(id,false);g[uf.leader(v)].emplace_back(id,true);}\n\
    \    std::vector<E> ans;if(marked.empty())return ans;int odd=0,s=uf.leader(roads[marked.front()].first);\n\
    \    for(int i=0;i<n;++i)if(g[i].size()&1){++odd;s=i;}\n    if(odd>2)return {};\n\
    \    std::vector<int>at{s};std::vector<E>incoming;std::vector<std::size_t>pos(n);\n\
    \    while(!at.empty()){int u=at.back();auto& j=pos[u];while(j<g[u].size()&&used[g[u][j].first])++j;\n\
    \        if(j==g[u].size()){at.pop_back();if(!incoming.empty()){ans.push_back(incoming.back());incoming.pop_back();}}\n\
    \        else{auto [id,rev]=g[u][j++];used[id]=true;auto [a,b]=roads[id];at.push_back(uf.leader(rev?a:b));incoming.emplace_back(id,rev);}}\n\
    \    if(ans.size()!=marked.size())return {};\n    std::reverse(ans.begin(),ans.end());return\
    \ ans;\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OneUseInspectionBridges.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/OneUseInspectionBridges.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include \"../data-structure/UnionFind.hpp\"\
    \n#include <optional>\n#include <utility>\n\nnamespace eez::daily {\ninline std::optional<std::vector<std::pair<int,bool>>>\
    \ one_use_inspection_bridges(int n,\n        std::span<const std::pair<int,int>>roads,std::span<const\
    \ int>marked){\n    using namespace transport_detail;check(n>=0);int m=size(roads.size());std::vector<bool>special(m),used(m);for(int\
    \ id:marked){\n        check(id>=0&&id<m&&!special[id]);special[id]=true;}UnionFind\
    \ uf(n);\n    for(int i=0;i<m;++i){auto [u,v]=roads[i];check(u>=0&&u<n&&v>=0&&v<n);if(!special[i])uf.merge(u,v);}\n\
    \    using E=std::pair<int,bool>;std::vector<std::vector<E>>g(n);for(int id:marked){auto\
    \ [u,v]=roads[id];\n        g[uf.leader(u)].emplace_back(id,false);g[uf.leader(v)].emplace_back(id,true);}\n\
    \    std::vector<E> ans;if(marked.empty())return ans;int odd=0,s=uf.leader(roads[marked.front()].first);\n\
    \    for(int i=0;i<n;++i)if(g[i].size()&1){++odd;s=i;}\n    if(odd>2)return {};\n\
    \    std::vector<int>at{s};std::vector<E>incoming;std::vector<std::size_t>pos(n);\n\
    \    while(!at.empty()){int u=at.back();auto& j=pos[u];while(j<g[u].size()&&used[g[u][j].first])++j;\n\
    \        if(j==g[u].size()){at.pop_back();if(!incoming.empty()){ans.push_back(incoming.back());incoming.pop_back();}}\n\
    \        else{auto [id,rev]=g[u][j++];used[id]=true;auto [a,b]=roads[id];at.push_back(uf.leader(rev?a:b));incoming.emplace_back(id,rev);}}\n\
    \    if(ans.size()!=marked.size())return {};\n    std::reverse(ans.begin(),ans.end());return\
    \ ans;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  - daily/data-structure/UnionFind.hpp
  isVerificationFile: false
  path: daily/algorithm/OneUseInspectionBridges.hpp
  requiredBy:
  - tests/sequence_transport/official2_06.cpp
  - tests/sequence_transport/batch2_06.cpp
  timestamp: '2026-12-27 02:42:39+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/OneUseInspectionBridges.hpp
layout: document
title: "\u6307\u5B9A\u8FBA\u3092\u5404\u4E00\u5EA6\u3001\u4ED6\u8FBA\u3092\u4EFB\u610F\
  \u56DE\u901A\u308B\u6B69\u9053\u306E\u69CB\u6210"
---

## 問題

指定された無向道路はちょうど一度、その他は自由に反復して使ってよい。両端を任意に選ぶ歩道が可能か。

## API

`one_use_inspection_bridges(n,roads,marked)` は指定した道路 ID をちょうど一度使う証人を圧縮して返す。各 `(id,reversed)` の真は入力と逆向き。非指定道路は間を自由に移動するため出力しない。指定 ID は重複不可。

## 計算量

時間 $O((N+M)\alpha(N))$、空間 $O(N+M)$。

## なぜ正しいか

非指定辺を縮約すると、その連結成分内は自由に移動できる。指定道路だけを残した多重グラフで各辺を一度使う歩道があることと同値。奇数次数が 0 または 2 で、辺のある頂点が連結なら Euler 路で実現する。縮約自己ループや多重辺も区別する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/OneUseInspectionBridges.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<int,int>> e{{0,1},{1,2},{2,0}};std::vector<int> mark{0,2};
    auto path=one_use_inspection_bridges(3,e,mark);assert(path && path->size()==2);
}
~~~
{% endraw %}
