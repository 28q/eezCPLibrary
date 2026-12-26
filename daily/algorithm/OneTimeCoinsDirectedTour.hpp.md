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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/OneTimeCoinsDirectedTour.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OneTimeCoinsDirectedTour.hpp
  bundledCode: "#line 2 \"daily/algorithm/OneTimeCoinsDirectedTour.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/OneTimeCoinsDirectedTour.hpp.html\n\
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
    }\n} // namespace eez::daily\n#line 6 \"daily/algorithm/OneTimeCoinsDirectedTour.hpp\"\
    \n\nnamespace eez::daily {\ninline std::uint64_t one_time_coins_directed_tour(const\
    \ std::vector<std::uint32_t>& coins,const std::vector<std::pair<int,int>>& arcs){\n\
    \    using namespace transport_detail;int n=size(coins.size());std::vector<std::vector<int>>\
    \ g(n);\n    for(auto[a,b]:arcs){check(a>=0 && a<n && b>=0 && b<n);g[a].push_back(b);}\n\
    \    auto s=strongly_connected_components(g);std::vector<U> value(s.groups.size()),prior(s.groups.size());\n\
    \    for(int v=0;v<n;++v)value[s.id[v]]+=coins[v];\n    U best=0;for(std::size_t\
    \ i=0;i<value.size();++i){U sum=prior[i]+value[i];best=std::max(best,sum);for(int\
    \ j:s.dag[i])prior[j]=std::max(prior[j],sum);}\n    return best;\n}\n} // namespace\
    \ eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OneTimeCoinsDirectedTour.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/OneTimeCoinsDirectedTour.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include \"../graph/StronglyConnectedComponents.hpp\"\
    \n#include <utility>\n\nnamespace eez::daily {\ninline std::uint64_t one_time_coins_directed_tour(const\
    \ std::vector<std::uint32_t>& coins,const std::vector<std::pair<int,int>>& arcs){\n\
    \    using namespace transport_detail;int n=size(coins.size());std::vector<std::vector<int>>\
    \ g(n);\n    for(auto[a,b]:arcs){check(a>=0 && a<n && b>=0 && b<n);g[a].push_back(b);}\n\
    \    auto s=strongly_connected_components(g);std::vector<U> value(s.groups.size()),prior(s.groups.size());\n\
    \    for(int v=0;v<n;++v)value[s.id[v]]+=coins[v];\n    U best=0;for(std::size_t\
    \ i=0;i<value.size();++i){U sum=prior[i]+value[i];best=std::max(best,sum);for(int\
    \ j:s.dag[i])prior[j]=std::max(prior[j],sum);}\n    return best;\n}\n} // namespace\
    \ eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  - daily/graph/StronglyConnectedComponents.hpp
  isVerificationFile: false
  path: daily/algorithm/OneTimeCoinsDirectedTour.hpp
  requiredBy:
  - tests/sequence_transport/official2_18.cpp
  - tests/sequence_transport/batch2_18.cpp
  timestamp: '2026-12-27 03:32:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/OneTimeCoinsDirectedTour.hpp
layout: document
title: "\u518D\u8A2A\u3067\u304D\u308B\u6709\u5411\u9053\u8DEF\u3067\u4E00\u5EA6\u9650\
  \u308A\u306E\u91D1\u8CA8\u3092\u6700\u5927\u56DE\u53CE"
---

## 問題

有向道路網の各駅に一度だけ回収できる非負の金貨がある。任意の駅を何度でも通れるとき、一回の旅程で集められる最大金額を求める。

## API

`one_time_coins_directed_tour(coins, arcs)`。金額は非負の `uint32_t`。空入力は 0。

## 計算量

時間・空間ともに $O(N+M)$。

## なぜ正しいか

同じ強連結成分の中なら任意の入口・出口を結ぶ間に全地点を回収できる。成分を一度出ると二度と戻れず、旅程は縮約 DAG の一つの道になる。成分の全金額を重みとする最長路を求める。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/OneTimeCoinsDirectedTour.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(one_time_coins_directed_tour({1,8,3},{{0,1},{1,0},{1,2}})==12);
}
~~~
{% endraw %}
