---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch09.cpp
    title: tests/sequence_transport/batch09.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/BicycleSwitchRoute.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BicycleSwitchRoute.hpp
  bundledCode: "#line 2 \"daily/algorithm/BicycleSwitchRoute.hpp\"\n// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BicycleSwitchRoute.hpp\
    \ |\n// https://28q.github.io/eezCPLibrary/daily/algorithm/BicycleSwitchRoute.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 5 \"daily/algorithm/BicycleSwitchRoute.hpp\"\
    \n#include <queue>\n#include <tuple>\n#include <optional>\nnamespace eez::daily\
    \ {\nstruct BicycleRoad {\n    int to;\n    std::uint32_t length;\n};\n// At each\
    \ city you may pick its bicycle, paying edge length times current bicycle's multiplier.\n\
    inline std::optional<std::uint64_t>\nbicycle_switch_route(const std::vector<std::vector<BicycleRoad>>\
    \ &roads,\n                     std::span<const std::uint32_t> slow, int start,\
    \ int goal,\n                     std::size_t budget = 5000000) {\n    using namespace\
    \ transport_detail;\n    int n = size(roads.size());\n    check(slow.size() ==\
    \ roads.size() && 0 <= start && start < n && 0 <= goal && goal < n);\n    for\
    \ (auto &v : roads)\n        for (auto e : v)\n            check(e.to >= 0 &&\
    \ e.to < n);\n    std::vector<std::uint32_t> a(slow.begin(), slow.end());\n  \
    \  std::sort(a.begin(), a.end());\n    a.erase(std::unique(a.begin(), a.end()),\
    \ a.end());\n    int k = size(a.size());\n    if (std::size_t(n) > budget / a.size())\n\
    \        throw std::length_error(\"bicycle budget\");\n    std::vector<int> rank(n);\n\
    \    for (int i = 0; i < n; ++i)\n        rank[i] = int(std::lower_bound(a.begin(),\
    \ a.end(), slow[i]) - a.begin());\n    using O = std::optional<U>;\n    using\
    \ S = std::tuple<U, int, int>;\n    std::vector<O> d(std::size_t(n) * k);\n  \
    \  auto at = [&](int v, int b) -> O & { return d[std::size_t(v) * k + b]; };\n\
    \    std::priority_queue<S, std::vector<S>, std::greater<S>> pq;\n    at(start,\
    \ rank[start]) = 0;\n    pq.emplace(0, start, rank[start]);\n    while (!pq.empty())\
    \ {\n        auto [t, v, b] = pq.top();\n        pq.pop();\n        if (at(v,\
    \ b) != t)\n            continue;\n        if (v == goal)\n            return\
    \ t;\n        for (auto [u, len] : roads[v]) {\n            U w = U(len) * a[b];\n\
    \            if (w > ~U(0) - t)\n                continue;\n            int j\
    \ = std::min(b, rank[u]);\n            auto &x = at(u, j);\n            if (!x\
    \ || *x > t + w) {\n                x = t + w;\n                pq.emplace(*x,\
    \ u, j);\n            }\n        }\n    }\n    std::vector<bool> seen(n);\n  \
    \  seen[start] = true;\n    std::vector<int> q{start};\n    for (std::size_t i\
    \ = 0; i < q.size(); ++i)\n        for (auto e : roads[q[i]])\n            if\
    \ (!seen[e.to]) {\n                q.push_back(e.to);\n                seen[e.to]\
    \ = true;\n            }\n    if (seen[goal])\n        throw std::overflow_error(\"\
    bicycle route\");\n    return std::nullopt;\n}\n} // namespace eez::daily\n"
  code: "#pragma once\n// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BicycleSwitchRoute.hpp\
    \ |\n// https://28q.github.io/eezCPLibrary/daily/algorithm/BicycleSwitchRoute.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <queue>\n#include <tuple>\n#include\
    \ <optional>\nnamespace eez::daily {\nstruct BicycleRoad {\n    int to;\n    std::uint32_t\
    \ length;\n};\n// At each city you may pick its bicycle, paying edge length times\
    \ current bicycle's multiplier.\ninline std::optional<std::uint64_t>\nbicycle_switch_route(const\
    \ std::vector<std::vector<BicycleRoad>> &roads,\n                     std::span<const\
    \ std::uint32_t> slow, int start, int goal,\n                     std::size_t\
    \ budget = 5000000) {\n    using namespace transport_detail;\n    int n = size(roads.size());\n\
    \    check(slow.size() == roads.size() && 0 <= start && start < n && 0 <= goal\
    \ && goal < n);\n    for (auto &v : roads)\n        for (auto e : v)\n       \
    \     check(e.to >= 0 && e.to < n);\n    std::vector<std::uint32_t> a(slow.begin(),\
    \ slow.end());\n    std::sort(a.begin(), a.end());\n    a.erase(std::unique(a.begin(),\
    \ a.end()), a.end());\n    int k = size(a.size());\n    if (std::size_t(n) > budget\
    \ / a.size())\n        throw std::length_error(\"bicycle budget\");\n    std::vector<int>\
    \ rank(n);\n    for (int i = 0; i < n; ++i)\n        rank[i] = int(std::lower_bound(a.begin(),\
    \ a.end(), slow[i]) - a.begin());\n    using O = std::optional<U>;\n    using\
    \ S = std::tuple<U, int, int>;\n    std::vector<O> d(std::size_t(n) * k);\n  \
    \  auto at = [&](int v, int b) -> O & { return d[std::size_t(v) * k + b]; };\n\
    \    std::priority_queue<S, std::vector<S>, std::greater<S>> pq;\n    at(start,\
    \ rank[start]) = 0;\n    pq.emplace(0, start, rank[start]);\n    while (!pq.empty())\
    \ {\n        auto [t, v, b] = pq.top();\n        pq.pop();\n        if (at(v,\
    \ b) != t)\n            continue;\n        if (v == goal)\n            return\
    \ t;\n        for (auto [u, len] : roads[v]) {\n            U w = U(len) * a[b];\n\
    \            if (w > ~U(0) - t)\n                continue;\n            int j\
    \ = std::min(b, rank[u]);\n            auto &x = at(u, j);\n            if (!x\
    \ || *x > t + w) {\n                x = t + w;\n                pq.emplace(*x,\
    \ u, j);\n            }\n        }\n    }\n    std::vector<bool> seen(n);\n  \
    \  seen[start] = true;\n    std::vector<int> q{start};\n    for (std::size_t i\
    \ = 0; i < q.size(); ++i)\n        for (auto e : roads[q[i]])\n            if\
    \ (!seen[e.to]) {\n                q.push_back(e.to);\n                seen[e.to]\
    \ = true;\n            }\n    if (seen[goal])\n        throw std::overflow_error(\"\
    bicycle route\");\n    return std::nullopt;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/BicycleSwitchRoute.hpp
  requiredBy:
  - tests/sequence_transport/batch09.cpp
  timestamp: '2026-12-25 02:35:22+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/BicycleSwitchRoute.hpp
layout: document
title: "\u8A2A\u554F\u6E08\u307F\u9802\u70B9\u306E\u4FC2\u6570\u3067\u8FBA\u91CD\u307F\
  \u3092\u4E57\u7B97\u3067\u304D\u308B\u6700\u77ED\u8DEF"
---

## 問題

道路の長さと各街の自転車の遅さが与えられる。訪問済みの街で乗り換え、目的地までの総移動時間を最小化する。

## API

`bicycle_switch_route(roads,slow,start,goal,budget=5000000)` は最短時間、経路なしなら `nullopt`を返す。

移動時間は長さ×乗車中の遅さ。乗換無料で遅さ0も可。状態予算超過・64ビット超過は例外。

## 計算量

N は都市数、M は道路数、K は異なる乗数の個数。 時間 $O((N+M)K\log(NK+M K+2))$、領域 $O((N+M)K)$。

## なぜ正しいか

小さい乗数は常に有利なので今までの最小値だけを保てばよい。街と乗数順位を組にした非負辺グラフで最短路を求める。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/BicycleSwitchRoute.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<std::vector<BicycleRoad>> g(2); g[0].push_back({1,4}); assert(bicycle_switch_route(g,std::vector<std::uint32_t>{3,1},0,1)==12);
}
~~~
{% endraw %}
