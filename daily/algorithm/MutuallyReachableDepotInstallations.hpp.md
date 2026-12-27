---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  - icon: ':heavy_check_mark:'
    path: daily/graph/StronglyConnectedComponents.hpp
    title: "\u5F37\u9023\u7D50\u6210\u5206\u5206\u89E3\u3068\u7E2E\u7D04 DAG"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_34.cpp
    title: tests/sequence_transport/batch2_34.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_34.cpp
    title: tests/sequence_transport/official2_34.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/MutuallyReachableDepotInstallations.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MutuallyReachableDepotInstallations.hpp
  bundledCode: "#line 2 \"daily/algorithm/MutuallyReachableDepotInstallations.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/MutuallyReachableDepotInstallations.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 2 \"daily/graph/StronglyConnectedComponents.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/graph/StronglyConnectedComponents.hpp.html\n\
    #line 4 \"daily/graph/StronglyConnectedComponents.hpp\"\n#include <cstddef>\n\
    #include <utility>\n#line 7 \"daily/graph/StronglyConnectedComponents.hpp\"\n\n\
    namespace eez::daily {\n// Vertices are 0..n-1. IDs increase along every edge\
    \ between distinct SCCs.\nstruct SCCIds { int count; std::vector<int> id; };\n\
    \ninline SCCIds scc_ids(const std::vector<std::vector<int>>& g) {\n    const int\
    \ n = static_cast<int>(g.size());\n    std::vector<std::vector<int>> rev(n);\n\
    \    for (int v = 0; v < n; ++v) for (int u : g[v]) rev.at(u).push_back(v);\n\
    \    std::vector<int> order, stack, id(n, -1);\n    std::vector<unsigned char>\
    \ seen(n);\n    std::vector<std::size_t> next(n);\n    for (int s = 0; s < n;\
    \ ++s) if (!seen[s]) {\n        seen[s] = 1; stack.push_back(s);\n        while\
    \ (!stack.empty()) {\n            int v = stack.back();\n            if (next[v]\
    \ == g[v].size()) { order.push_back(v); stack.pop_back(); }\n            else\
    \ if (int u = g[v][next[v]++]; !seen[u]) {\n                seen[u] = 1; stack.push_back(u);\n\
    \            }\n        }\n    }\n    int k = 0;\n    std::reverse(order.begin(),\
    \ order.end());\n    for (int s : order) if (id[s] < 0) {\n        id[s] = k;\
    \ stack.push_back(s);\n        while (!stack.empty()) {\n            int v = stack.back();\
    \ stack.pop_back();\n            for (int u : rev[v]) if (id[u] < 0) { id[u] =\
    \ k; stack.push_back(u); }\n        }\n        ++k;\n    }\n    return {k, std::move(id)};\n\
    }\n\nstruct SCCDecomposition {\n    std::vector<int> id;\n    std::vector<std::vector<int>>\
    \ groups, dag;\n};\n\ninline SCCDecomposition strongly_connected_components(const\
    \ std::vector<std::vector<int>>& g) {\n    auto [k, id] = scc_ids(g);\n    std::vector<std::vector<int>>\
    \ groups(k), dag(k);\n    for (int v = 0; v < static_cast<int>(g.size()); ++v)\
    \ groups[id[v]].push_back(v);\n    std::vector<int> last(k, -1);\n    for (int\
    \ i = 0; i < k; ++i) for (int v : groups[i]) for (int u : g[v]) {\n        int\
    \ j = id[u];\n        if (j != i && last[j] != i) { dag[i].push_back(j); last[j]\
    \ = i; }\n    }\n    return {std::move(id), std::move(groups), std::move(dag)};\n\
    }\n} // namespace eez::daily\n#line 6 \"daily/algorithm/MutuallyReachableDepotInstallations.hpp\"\
    \n\nnamespace eez::daily {\nstruct MutuallyReachableDepotInstallations {\n   \
    \ using Arc=std::pair<int,int>;struct Result{int depots;std::uint64_t total;int\
    \ ways;};\n    static Result minimum(std::span<const std::uint32_t> cost,std::span<const\
    \ Arc> arcs,int mod=1000000007){\n        using namespace transport_detail;int\
    \ n=size(cost.size());check(mod>0);std::vector<std::vector<int>>g(n);\n      \
    \  for(auto[u,v]:arcs){check(0<=u&&u<n&&0<=v&&v<n);g[u].push_back(v);}auto c=scc_ids(g);std::vector<std::uint32_t>\
    \ price(c.count,UINT32_MAX);std::vector<int>cnt(c.count);\n        for(int i=0;i<n;++i){int\
    \ j=c.id[i];if(cost[i]<price[j]){cnt[j]=0;price[j]=cost[i];}if(cost[i]==price[j])++cnt[j];}\n\
    \        Result a{c.count,0,1%mod};for(int i=0;i<c.count;++i){a.total+=price[i];a.ways=int((std::int64_t(a.ways)*cnt[i])%mod);}\n\
    \        return a;\n    }\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MutuallyReachableDepotInstallations.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/MutuallyReachableDepotInstallations.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include \"../graph/StronglyConnectedComponents.hpp\"\
    \n#include <utility>\n\nnamespace eez::daily {\nstruct MutuallyReachableDepotInstallations\
    \ {\n    using Arc=std::pair<int,int>;struct Result{int depots;std::uint64_t total;int\
    \ ways;};\n    static Result minimum(std::span<const std::uint32_t> cost,std::span<const\
    \ Arc> arcs,int mod=1000000007){\n        using namespace transport_detail;int\
    \ n=size(cost.size());check(mod>0);std::vector<std::vector<int>>g(n);\n      \
    \  for(auto[u,v]:arcs){check(0<=u&&u<n&&0<=v&&v<n);g[u].push_back(v);}auto c=scc_ids(g);std::vector<std::uint32_t>\
    \ price(c.count,UINT32_MAX);std::vector<int>cnt(c.count);\n        for(int i=0;i<n;++i){int\
    \ j=c.id[i];if(cost[i]<price[j]){cnt[j]=0;price[j]=cost[i];}if(cost[i]==price[j])++cnt[j];}\n\
    \        Result a{c.count,0,1%mod};for(int i=0;i<c.count;++i){a.total+=price[i];a.ways=int((std::int64_t(a.ways)*cnt[i])%mod);}\n\
    \        return a;\n    }\n};\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  - daily/graph/StronglyConnectedComponents.hpp
  isVerificationFile: false
  path: daily/algorithm/MutuallyReachableDepotInstallations.hpp
  requiredBy:
  - tests/sequence_transport/official2_34.cpp
  - tests/sequence_transport/batch2_34.cpp
  timestamp: '2026-12-27 18:35:28+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/MutuallyReachableDepotInstallations.hpp
layout: document
title: "\u76F8\u4E92\u5230\u9054\u3067\u304D\u308B\u99C5\u3092\u8986\u3046\u6700\u5C0F\
  \u8CBB\u7528\u306E\u62E0\u70B9\u914D\u7F6E\u3068\u5834\u5408\u306E\u6570"
---

## 問題

有向網と各駅の拠点設置費が与えられる。全駅が少なくとも一つの拠点と相互到達可能なように配置する。設置数を最小にした上で総費用を最小化し、最適配置数も求める。

## API

`minimum(cost, arcs, mod)` に各駅の非負設置費と 0 始まり有向辺を渡す。`{depots,total,ways}` を返す。法は正で既定 $10^9+7$。同額の別の駅は別配置。

## 計算量

時間・空間 $O(N+M)$。

## なぜ正しいか

相互到達可能性で分けた一つの強連結成分内は一拠点で覆えるが、別成分は覆えない。したがって各成分から一駅ずつ必要。費用最小の駅を選ぶ方法の数は成分ごとの候補数の積である。費用ゼロの駅があっても不要な追加拠点は数えない。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/MutuallyReachableDepotInstallations.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    using P=MutuallyReachableDepotInstallations;std::vector<std::uint32_t> c{2,2,5};std::vector<P::Arc> e{{0,1},{1,0}};
    auto a=P::minimum(c,e);assert(a.total==7 && a.depots==2 && a.ways==2);
}
~~~
{% endraw %}
