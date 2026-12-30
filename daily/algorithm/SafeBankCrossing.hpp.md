---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch04.cpp
    title: tests/sequence_transport/batch04.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SafeBankCrossing.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SafeBankCrossing.hpp
  bundledCode: "#line 2 \"daily/algorithm/SafeBankCrossing.hpp\"\n             //\
    \ https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SafeBankCrossing.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/SafeBankCrossing.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 5 \"daily/algorithm/SafeBankCrossing.hpp\"\
    \n#include <optional>\n#include <utility>\nnamespace eez::daily {\n// Ferry two\
    \ species: a bank is safe if A is absent or A>=B. Both banks must remain safe.\n\
    inline std::optional<std::vector<std::pair<int, int>>>\nsafe_bank_crossing(int\
    \ a, int b, int capacity, std::size_t max_states = 200000) {\n    using namespace\
    \ transport_detail;\n    check(a >= 0 && b >= 0 && capacity >= 0);\n    using\
    \ V = std::vector<std::pair<int, int>>;\n    if (a && a < b)\n        return std::nullopt;\n\
    \    if (!a && !b)\n        return V{};\n    if (!capacity)\n        return std::nullopt;\n\
    \    if (std::int64_t(a) + b <= capacity)\n        return V{{a, b}};\n    const\
    \ auto width = std::size_t(b) + 1, height = std::size_t(a) + 1;\n    if (height\
    \ > max_states / 2 / width ||\n        height > std::size_t(std::numeric_limits<int>::max())\
    \ / 2 / width)\n        throw std::length_error(\"bank states\");\n    const auto\
    \ states = 2 * height * width;\n    auto safe = [](int x, int y) { return x ==\
    \ 0 || x >= y; };\n    auto id = [&](int x, int y, int side) { return int(2 *\
    \ (std::size_t(x) * width + y) + side); };\n    int s = id(a, b, 0), goal = id(0,\
    \ 0, 1);\n    std::vector<int> queue{s}, par(states, -1);\n    par[s] = s;\n \
    \   while (!queue.empty() && par[goal] < 0) {\n        std::vector<int> next;\n\
    \        for (int z : queue) {\n            int side = z % 2, x = int(std::size_t(z\
    \ / 2) / width), y = int(std::size_t(z / 2) % width);\n            for (int i\
    \ = 0; i <= std::min(capacity, side ? a - x : x); ++i)\n                for (int\
    \ j = int(i == 0); j <= std::min(capacity - i, side ? b - y : y); ++j) {\n   \
    \                 int nx = side ? x + i : x - i, ny = side ? y + j : y - j, nz\
    \ = id(nx, ny, 1 - side);\n                    if (par[nz] >= 0 || !safe(nx, ny)\
    \ || !safe(a - nx, b - ny))\n                        continue;\n             \
    \       par[nz] = z;\n                    next.push_back(nz);\n              \
    \  }\n        }\n        queue.swap(next);\n    }\n    if (par[goal] < 0)\n  \
    \      return std::nullopt;\n    V ans;\n    for (int z = goal; z != s; z = par[z])\
    \ {\n        std::size_t u = std::size_t(z / 2), v = std::size_t(par[z] / 2);\n\
    \        auto diff = [](int x, int y) { return std::max(x - y, y - x); };\n  \
    \      ans.emplace_back(diff(int(u / width), int(v / width)), diff(int(u % width),\
    \ int(v % width)));\n    }\n    std::reverse(ans.begin(), ans.end());\n    return\
    \ ans;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SafeBankCrossing.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/SafeBankCrossing.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <optional>\n#include <utility>\n\
    namespace eez::daily {\n// Ferry two species: a bank is safe if A is absent or\
    \ A>=B. Both banks must remain safe.\ninline std::optional<std::vector<std::pair<int,\
    \ int>>>\nsafe_bank_crossing(int a, int b, int capacity, std::size_t max_states\
    \ = 200000) {\n    using namespace transport_detail;\n    check(a >= 0 && b >=\
    \ 0 && capacity >= 0);\n    using V = std::vector<std::pair<int, int>>;\n    if\
    \ (a && a < b)\n        return std::nullopt;\n    if (!a && !b)\n        return\
    \ V{};\n    if (!capacity)\n        return std::nullopt;\n    if (std::int64_t(a)\
    \ + b <= capacity)\n        return V{{a, b}};\n    const auto width = std::size_t(b)\
    \ + 1, height = std::size_t(a) + 1;\n    if (height > max_states / 2 / width ||\n\
    \        height > std::size_t(std::numeric_limits<int>::max()) / 2 / width)\n\
    \        throw std::length_error(\"bank states\");\n    const auto states = 2\
    \ * height * width;\n    auto safe = [](int x, int y) { return x == 0 || x >=\
    \ y; };\n    auto id = [&](int x, int y, int side) { return int(2 * (std::size_t(x)\
    \ * width + y) + side); };\n    int s = id(a, b, 0), goal = id(0, 0, 1);\n   \
    \ std::vector<int> queue{s}, par(states, -1);\n    par[s] = s;\n    while (!queue.empty()\
    \ && par[goal] < 0) {\n        std::vector<int> next;\n        for (int z : queue)\
    \ {\n            int side = z % 2, x = int(std::size_t(z / 2) / width), y = int(std::size_t(z\
    \ / 2) % width);\n            for (int i = 0; i <= std::min(capacity, side ? a\
    \ - x : x); ++i)\n                for (int j = int(i == 0); j <= std::min(capacity\
    \ - i, side ? b - y : y); ++j) {\n                    int nx = side ? x + i :\
    \ x - i, ny = side ? y + j : y - j, nz = id(nx, ny, 1 - side);\n             \
    \       if (par[nz] >= 0 || !safe(nx, ny) || !safe(a - nx, b - ny))\n        \
    \                continue;\n                    par[nz] = z;\n               \
    \     next.push_back(nz);\n                }\n        }\n        queue.swap(next);\n\
    \    }\n    if (par[goal] < 0)\n        return std::nullopt;\n    V ans;\n   \
    \ for (int z = goal; z != s; z = par[z]) {\n        std::size_t u = std::size_t(z\
    \ / 2), v = std::size_t(par[z] / 2);\n        auto diff = [](int x, int y) { return\
    \ std::max(x - y, y - x); };\n        ans.emplace_back(diff(int(u / width), int(v\
    \ / width)), diff(int(u % width), int(v % width)));\n    }\n    std::reverse(ans.begin(),\
    \ ans.end());\n    return ans;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/SafeBankCrossing.hpp
  requiredBy:
  - tests/sequence_transport/batch04.cpp
  timestamp: '2026-12-25 02:14:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SafeBankCrossing.hpp
layout: document
title: "\u4E8C\u7A2E\u306E\u500B\u6570\u4E0D\u7B49\u5F0F\u3092\u4FDD\u3064\u5BB9\u91CF\
  \u4ED8\u304D\u4E8C\u7FA4\u9593\u79FB\u9001\u306E\u6700\u5C11\u56DE\u6570"
---

## 問題

2種の人数 $A,B$ と船の定員が与えられる。どの岸も「Aが0人、またはAがB以上」を満たすまま、全員を対岸に渡す最少の乗船手順を求める。

## API

`safe_bank_crossing(a,b,capacity,max_states=200000)` は最少渡航回数・各回の2種の乗船人数を返す。

初期位置は全員と船が左岸。船は空で移動できず、自動の空船帰還もない。制約は岸に課し船内には課さない。満たさない初期配置や到達不能なら nullopt。状態数上限超過は length_error。

## 計算量

$C$ は船の定員、$A,B$ は各人数。 時間 $O((A+1)(B+1)(C+1)^2)$、領域 $O((A+1)(B+1))$。

## なぜ正しいか

左岸の2種の残人数と船の岸があれば右岸の人数も確定する。定員内の全ての非空の乗船組を列挙し、到着後に両岸が安全な遷移だけを残して幅優先探索する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/SafeBankCrossing.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto p=safe_bank_crossing(3,3,2);assert(p && p->size()==11);
}
~~~
{% endraw %}
