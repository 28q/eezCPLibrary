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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/TwoCurrencyCommute.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoCurrencyCommute.hpp
  bundledCode: "#line 2 \"daily/algorithm/TwoCurrencyCommute.hpp\"\n// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoCurrencyCommute.hpp\
    \ |\n// https://28q.github.io/eezCPLibrary/daily/algorithm/TwoCurrencyCommute.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 5 \"daily/algorithm/TwoCurrencyCommute.hpp\"\
    \n#include <optional>\n#include <queue>\n#include <tuple>\nnamespace eez::daily\
    \ {\nstruct CoinRoad {\n    int to;\n    std::uint32_t coins, minutes;\n};\nstruct\
    \ CoinExchange {\n    std::uint32_t gain, minutes;\n};\ninline std::vector<std::optional<std::uint64_t>>\n\
    two_currency_commute(const std::vector<std::vector<CoinRoad>> &g,\n          \
    \           std::span<const CoinExchange> exchange, int start, std::uint64_t initial,\n\
    \                     std::size_t budget = 5000000) {\n    using namespace transport_detail;\n\
    \    int n = size(g.size());\n    check(exchange.size() == g.size() && 0 <= start\
    \ && start < n);\n    std::uint32_t fee = 0;\n    for (auto &row : g)\n      \
    \  for (auto e : row) {\n            check(e.to >= 0 && e.to < n);\n         \
    \   fee = std::max(fee, e.coins);\n        }\n    U maxc = U(n - 1) * fee;\n \
    \   if (maxc >= U(std::numeric_limits<int>::max()) || std::size_t(n) > budget\
    \ / (maxc + 1))\n        throw std::length_error(\"coin commute budget\");\n \
    \   int cap = int(maxc);\n    using S = std::tuple<U, int, int>;\n    using O\
    \ = std::optional<U>;\n    std::vector<O> d(std::size_t(n) * (cap + 1)), ans(n);\n\
    \    std::priority_queue<S, std::vector<S>, std::greater<S>> pq;\n    auto put\
    \ = [&](int v, int c, U t) {\n        auto &x = d[std::size_t(v) * (cap + 1) +\
    \ c];\n        if (!x || t < *x) {\n            x = t;\n            pq.emplace(t,\
    \ v, c);\n        }\n    };\n    put(start, int(std::min(initial, maxc)), 0);\n\
    \    while (!pq.empty()) {\n        auto [t, v, c] = pq.top();\n        pq.pop();\n\
    \        if (d[std::size_t(v) * (cap + 1) + c] != t)\n            continue;\n\
    \        if (!ans[v])\n            ans[v] = t;\n        auto [gain, tm] = exchange[v];\n\
    \        if (gain)\n            put(v, int(std::min(maxc, U(c) + gain)), add(t,\
    \ tm));\n        for (auto e : g[v])\n            if (U(c) >= e.coins)\n     \
    \           put(e.to, c - int(e.coins), add(t, e.minutes));\n    }\n    return\
    \ ans;\n}\n} // namespace eez::daily\n"
  code: "#pragma once\n// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoCurrencyCommute.hpp\
    \ |\n// https://28q.github.io/eezCPLibrary/daily/algorithm/TwoCurrencyCommute.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <optional>\n#include <queue>\n\
    #include <tuple>\nnamespace eez::daily {\nstruct CoinRoad {\n    int to;\n   \
    \ std::uint32_t coins, minutes;\n};\nstruct CoinExchange {\n    std::uint32_t\
    \ gain, minutes;\n};\ninline std::vector<std::optional<std::uint64_t>>\ntwo_currency_commute(const\
    \ std::vector<std::vector<CoinRoad>> &g,\n                     std::span<const\
    \ CoinExchange> exchange, int start, std::uint64_t initial,\n                \
    \     std::size_t budget = 5000000) {\n    using namespace transport_detail;\n\
    \    int n = size(g.size());\n    check(exchange.size() == g.size() && 0 <= start\
    \ && start < n);\n    std::uint32_t fee = 0;\n    for (auto &row : g)\n      \
    \  for (auto e : row) {\n            check(e.to >= 0 && e.to < n);\n         \
    \   fee = std::max(fee, e.coins);\n        }\n    U maxc = U(n - 1) * fee;\n \
    \   if (maxc >= U(std::numeric_limits<int>::max()) || std::size_t(n) > budget\
    \ / (maxc + 1))\n        throw std::length_error(\"coin commute budget\");\n \
    \   int cap = int(maxc);\n    using S = std::tuple<U, int, int>;\n    using O\
    \ = std::optional<U>;\n    std::vector<O> d(std::size_t(n) * (cap + 1)), ans(n);\n\
    \    std::priority_queue<S, std::vector<S>, std::greater<S>> pq;\n    auto put\
    \ = [&](int v, int c, U t) {\n        auto &x = d[std::size_t(v) * (cap + 1) +\
    \ c];\n        if (!x || t < *x) {\n            x = t;\n            pq.emplace(t,\
    \ v, c);\n        }\n    };\n    put(start, int(std::min(initial, maxc)), 0);\n\
    \    while (!pq.empty()) {\n        auto [t, v, c] = pq.top();\n        pq.pop();\n\
    \        if (d[std::size_t(v) * (cap + 1) + c] != t)\n            continue;\n\
    \        if (!ans[v])\n            ans[v] = t;\n        auto [gain, tm] = exchange[v];\n\
    \        if (gain)\n            put(v, int(std::min(maxc, U(c) + gain)), add(t,\
    \ tm));\n        for (auto e : g[v])\n            if (U(c) >= e.coins)\n     \
    \           put(e.to, c - int(e.coins), add(t, e.minutes));\n    }\n    return\
    \ ans;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/TwoCurrencyCommute.hpp
  requiredBy:
  - tests/sequence_transport/batch09.cpp
  timestamp: '2026-12-25 02:35:22+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/TwoCurrencyCommute.hpp
layout: document
title: "\u4E8C\u8CC7\u6E90\u306E\u7247\u65B9\u306E\u52A0\u7B97\u3068\u8FBA\u3054\u3068\
  \u306E\u6B8B\u91CF\u6D88\u8CBB\u30FB\u6642\u9593\u4ED8\u304D\u6700\u77ED\u8DEF"
---

## 問題

各道の銀貨運賃と時間、各街の定額両替にかかる時間、最初の銀貨から全都市への最小所要時間を求める。

## API

`two_currency_commute(g,exchange,start,initial,budget=5000000)` は都市ごとの最短時間、到達不能は `nullopt`を返す。

道路は有向でもよい。両替回数は任意で時間・運賃は非負。残高×都市数が状態予算を超えれば length_error。

## 計算量

H=(N−1)C+1、M は道路数。 時間 $O((N+M)H\log((N+M)H+2))$、領域 $O((N+M)H)$。

## なぜ正しいか

最大運賃を C とすると、(N−1)C 枚あれば任意の到達可能な目的地へ時間最短の単純路を追加両替なしで辿れる。これ以上の残高を区別せず、都市と残高の最短路を求める。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/TwoCurrencyCommute.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<std::vector<CoinRoad>> g(2); g[0].push_back({1,2,1}); auto a=two_currency_commute(g,std::vector<CoinExchange>{ {1,3},{0,0} },0,0); assert(a[1]==7);
}
~~~
{% endraw %}
