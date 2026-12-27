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
    path: tests/sequence_transport/batch2_22.cpp
    title: tests/sequence_transport/batch2_22.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_22.cpp
    title: tests/sequence_transport/official2_22.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/OneCycleNetworkSimpleItineraries.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OneCycleNetworkSimpleItineraries.hpp
  bundledCode: "#line 2 \"daily/algorithm/OneCycleNetworkSimpleItineraries.hpp\"\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/OneCycleNetworkSimpleItineraries.hpp.html\n\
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
    };\n\nnamespace eez::daily { using ::UnionFind; }\n#line 5 \"daily/algorithm/OneCycleNetworkSimpleItineraries.hpp\"\
    \n#include <set>\n#line 7 \"daily/algorithm/OneCycleNetworkSimpleItineraries.hpp\"\
    \n\nnamespace eez::daily {\nstruct OneCycleItineraries{std::uint64_t total;std::vector<int>\
    \ branch_size;};\ninline OneCycleItineraries one_cycle_network_simple_itineraries(int\
    \ n,const std::vector<std::pair<int,int>>& edges){\n    using namespace transport_detail;check(n>=3\
    \ && edges.size()==static_cast<std::size_t>(n));UnionFind uf(n);std::vector<std::vector<int>>\
    \ g(n);std::set<std::pair<int,int>> once;\n    for(auto[a,b]:edges){check(a>=0\
    \ && a<n && b>=0 && b<n && a!=b);check(once.emplace(std::min(a,b),std::max(a,b)).second);uf.merge(a,b);g[a].push_back(b);g[b].push_back(a);}\n\
    \    std::vector<int> degree(n),count(n,1),q;for(int v=0;v<n;++v){check(uf.leader(v)==uf.leader(0));degree[v]=size(g[v].size());if(degree[v]==1)q.push_back(v);}\n\
    \    for(std::size_t i=0;i<q.size();++i){int v=q[i];degree[v]=0;for(int u:g[v])if(degree[u]){count[u]+=count[v];if(--degree[u]==1)q.push_back(u);}count[v]=0;}\n\
    \    U ans=U(n)*(n-1);for(int s:count)if(s)ans-=U(s)*(s-1)/2;\n    return {ans,std::move(count)};\n\
    }\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OneCycleNetworkSimpleItineraries.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/OneCycleNetworkSimpleItineraries.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include \"../data-structure/UnionFind.hpp\"\
    \n#include <set>\n#include <utility>\n\nnamespace eez::daily {\nstruct OneCycleItineraries{std::uint64_t\
    \ total;std::vector<int> branch_size;};\ninline OneCycleItineraries one_cycle_network_simple_itineraries(int\
    \ n,const std::vector<std::pair<int,int>>& edges){\n    using namespace transport_detail;check(n>=3\
    \ && edges.size()==static_cast<std::size_t>(n));UnionFind uf(n);std::vector<std::vector<int>>\
    \ g(n);std::set<std::pair<int,int>> once;\n    for(auto[a,b]:edges){check(a>=0\
    \ && a<n && b>=0 && b<n && a!=b);check(once.emplace(std::min(a,b),std::max(a,b)).second);uf.merge(a,b);g[a].push_back(b);g[b].push_back(a);}\n\
    \    std::vector<int> degree(n),count(n,1),q;for(int v=0;v<n;++v){check(uf.leader(v)==uf.leader(0));degree[v]=size(g[v].size());if(degree[v]==1)q.push_back(v);}\n\
    \    for(std::size_t i=0;i<q.size();++i){int v=q[i];degree[v]=0;for(int u:g[v])if(degree[u]){count[u]+=count[v];if(--degree[u]==1)q.push_back(u);}count[v]=0;}\n\
    \    U ans=U(n)*(n-1);for(int s:count)if(s)ans-=U(s)*(s-1)/2;\n    return {ans,std::move(count)};\n\
    }\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  - daily/data-structure/UnionFind.hpp
  isVerificationFile: false
  path: daily/algorithm/OneCycleNetworkSimpleItineraries.hpp
  requiredBy:
  - tests/sequence_transport/official2_22.cpp
  - tests/sequence_transport/batch2_22.cpp
  timestamp: '2026-12-27 17:29:11+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/OneCycleNetworkSimpleItineraries.hpp
layout: document
title: "\u74B0\u72B6\u7DDA\u4E00\u672C\u3092\u6301\u3064\u9053\u8DEF\u7DB2\u306E\u5358\
  \u7D14\u65C5\u7A0B\u7DCF\u6570"
---

## 問題

無向連結道路網に唯一の単純閉路がある。異なる二駅を結ぶ単純路を、逆向きの同じ旅程を一回だけ数えて合計する。

## API

`one_cycle_network_simple_itineraries(n,edges)`。頂点数と辺数が等しい単純・無向・連結グラフを指定する。`branch_size[v]` は周上で、その駅自身と周を使わず届く枝の総駅数。周外では 0。

## 計算量

単純性検査を含め時間 $O(N\log N)$、空間 $O(N)$。

## なぜ正しいか

次数 1 の駅を葉から剥がし、その属する最終的な周上駅に個数を集約する。二駅が同じ枝群なら単純路は一本道、異なる枝群なら周を右・左に進む二通り。全対を二通りと仮定して、同じ枝群の対数だけ差し引く。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/OneCycleNetworkSimpleItineraries.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto q=one_cycle_network_simple_itineraries(4,{{0,1},{1,2},{2,0},{2,3}});
    assert(q.total==11 && q.branch_size[2]==2);
}
~~~
{% endraw %}
