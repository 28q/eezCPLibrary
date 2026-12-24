---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch06.cpp
    title: tests/sequence_transport/batch06.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/OrderedDualChecklist.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OrderedDualChecklist.hpp
  bundledCode: "#line 2 \"daily/algorithm/OrderedDualChecklist.hpp\"\n           \
    \  // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OrderedDualChecklist.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/OrderedDualChecklist.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 5 \"daily/algorithm/OrderedDualChecklist.hpp\"\
    \n#include <array>\n#include <optional>\n#include <utility>\nnamespace eez::daily\
    \ {\nstruct OrderedChecklistVisit {\n    int stream, index;\n};\nstruct OrderedChecklistRoute\
    \ {\n    std::uint64_t cost;\n    std::vector<OrderedChecklistVisit> visits;\n\
    };\n// Visit each checkpoint exactly once, preserving the orders of A and B; start\
    \ and end in A.\n// Travel costs are squared Euclidean distances.\ninline std::optional<OrderedChecklistRoute>\n\
    ordered_dual_checklist(std::span<const std::pair<int, int>> a, std::span<const\
    \ std::pair<int, int>> b,\n                       std::size_t budget = 5000000)\
    \ {\n    using namespace transport_detail;\n    check(!a.empty() && budget > 0);\n\
    \    const int n = size(a.size()), m = size(b.size());\n    for (auto s : {a,\
    \ b})\n        for (auto [x, y] : s)\n            check(x >= -1000000 && x <=\
    \ 1000000 && y >= -1000000 && y <= 1000000);\n    if (n == 1 && m)\n        return\
    \ std::nullopt;\n    if (std::size_t(n) + std::size_t(m) > 1000000 || std::size_t(n)\
    \ > budget / (std::size_t(m) + 1))\n        throw std::length_error(\"checklist\
    \ state budget\");\n    auto dist = [](std::pair<int, int> a, std::pair<int, int>\
    \ b) {\n        auto x = std::int64_t(a.first) - b.first, y = std::int64_t(a.second)\
    \ - b.second;\n        return U(x * x + y * y);\n    };\n    struct Cell {\n \
    \       std::array<U, 2> cost{~U(0), ~U(0)};\n        std::array<int, 2> prev{-1,\
    \ -1};\n    };\n    std::vector<Cell> dp(std::size_t(n) * (std::size_t(m) + 1));\n\
    \    auto at = [&](int i, int j) -> Cell & { return dp[std::size_t(i - 1) * (std::size_t(m)\
    \ + 1) + j]; };\n    at(1, 0).cost[0] = 0;\n    for (int i = 1; i <= n; ++i)\n\
    \        for (int j = 0; j <= m; ++j)\n            for (int last = 0; last < 2;\
    \ ++last) {\n                const auto base = at(i, j).cost[last];\n        \
    \        if (base == ~U(0))\n                    continue;\n                const\
    \ auto from = last ? b[j - 1] : a[i - 1];\n                auto relax = [&](int\
    \ u, int v, int k, U w) {\n                    Cell &c = at(u, v);\n         \
    \           if (base + w < c.cost[k]) {\n                        c.cost[k] = base\
    \ + w;\n                        c.prev[k] = last;\n                    }\n   \
    \             };\n                if (i < n)\n                    relax(i + 1,\
    \ j, 0, dist(from, a[i]));\n                if (j < m)\n                    relax(i,\
    \ j + 1, 1, dist(from, b[j]));\n            }\n    if (at(n, m).cost[0] == ~U(0))\n\
    \        return std::nullopt;\n    OrderedChecklistRoute ans{at(n, m).cost[0],\
    \ {}};\n    int i = n, j = m, last = 0;\n    for (;;) {\n        ans.visits.push_back({last,\
    \ last ? j - 1 : i - 1});\n        int p = at(i, j).prev[last];\n        if (p\
    \ < 0)\n            break;\n        if (last)\n            --j;\n        else\n\
    \            --i;\n        last = p;\n    }\n    std::reverse(ans.visits.begin(),\
    \ ans.visits.end());\n    return ans;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OrderedDualChecklist.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/OrderedDualChecklist.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <array>\n#include <optional>\n\
    #include <utility>\nnamespace eez::daily {\nstruct OrderedChecklistVisit {\n \
    \   int stream, index;\n};\nstruct OrderedChecklistRoute {\n    std::uint64_t\
    \ cost;\n    std::vector<OrderedChecklistVisit> visits;\n};\n// Visit each checkpoint\
    \ exactly once, preserving the orders of A and B; start and end in A.\n// Travel\
    \ costs are squared Euclidean distances.\ninline std::optional<OrderedChecklistRoute>\n\
    ordered_dual_checklist(std::span<const std::pair<int, int>> a, std::span<const\
    \ std::pair<int, int>> b,\n                       std::size_t budget = 5000000)\
    \ {\n    using namespace transport_detail;\n    check(!a.empty() && budget > 0);\n\
    \    const int n = size(a.size()), m = size(b.size());\n    for (auto s : {a,\
    \ b})\n        for (auto [x, y] : s)\n            check(x >= -1000000 && x <=\
    \ 1000000 && y >= -1000000 && y <= 1000000);\n    if (n == 1 && m)\n        return\
    \ std::nullopt;\n    if (std::size_t(n) + std::size_t(m) > 1000000 || std::size_t(n)\
    \ > budget / (std::size_t(m) + 1))\n        throw std::length_error(\"checklist\
    \ state budget\");\n    auto dist = [](std::pair<int, int> a, std::pair<int, int>\
    \ b) {\n        auto x = std::int64_t(a.first) - b.first, y = std::int64_t(a.second)\
    \ - b.second;\n        return U(x * x + y * y);\n    };\n    struct Cell {\n \
    \       std::array<U, 2> cost{~U(0), ~U(0)};\n        std::array<int, 2> prev{-1,\
    \ -1};\n    };\n    std::vector<Cell> dp(std::size_t(n) * (std::size_t(m) + 1));\n\
    \    auto at = [&](int i, int j) -> Cell & { return dp[std::size_t(i - 1) * (std::size_t(m)\
    \ + 1) + j]; };\n    at(1, 0).cost[0] = 0;\n    for (int i = 1; i <= n; ++i)\n\
    \        for (int j = 0; j <= m; ++j)\n            for (int last = 0; last < 2;\
    \ ++last) {\n                const auto base = at(i, j).cost[last];\n        \
    \        if (base == ~U(0))\n                    continue;\n                const\
    \ auto from = last ? b[j - 1] : a[i - 1];\n                auto relax = [&](int\
    \ u, int v, int k, U w) {\n                    Cell &c = at(u, v);\n         \
    \           if (base + w < c.cost[k]) {\n                        c.cost[k] = base\
    \ + w;\n                        c.prev[k] = last;\n                    }\n   \
    \             };\n                if (i < n)\n                    relax(i + 1,\
    \ j, 0, dist(from, a[i]));\n                if (j < m)\n                    relax(i,\
    \ j + 1, 1, dist(from, b[j]));\n            }\n    if (at(n, m).cost[0] == ~U(0))\n\
    \        return std::nullopt;\n    OrderedChecklistRoute ans{at(n, m).cost[0],\
    \ {}};\n    int i = n, j = m, last = 0;\n    for (;;) {\n        ans.visits.push_back({last,\
    \ last ? j - 1 : i - 1});\n        int p = at(i, j).prev[last];\n        if (p\
    \ < 0)\n            break;\n        if (last)\n            --j;\n        else\n\
    \            --i;\n        last = p;\n    }\n    std::reverse(ans.visits.begin(),\
    \ ans.visits.end());\n    return ans;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/OrderedDualChecklist.hpp
  requiredBy:
  - tests/sequence_transport/batch06.cpp
  timestamp: '2026-12-25 02:42:32+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/OrderedDualChecklist.hpp
layout: document
title: "2\u672C\u306E\u8A2A\u554F\u9806\u3092\u5B88\u3063\u3066\u5168\u30C1\u30A7\u30C3\
  \u30AF\u5730\u70B9\u3092\u56DE\u308B"
---

## 問題

2本の座標列が与えられる。各列の順序を保って1人が全地点をちょうど一度ずつ回る。
出発・帰着は第1列の最初・最後とし、各移動のユークリッド距離の二乗の総和を最小化する。

## API

`ordered_dual_checklist(a,b,budget=5000000)` は最小費用 `cost` と
訪問順 `visits` を返す。各ステップの `stream` は列番号0/1、
`index` はその列内の0始まりの番号。

- 第1列は空でないこと。各座標は絶対値100万以下。
- 第1列の長さが1で第2列が非空なら不能 (`nullopt`)。
- 総地点数が100万を超えるか DP セル上限を超えると `length_error`。
- 第1列と第2列は独立した訪問順を指定する。同一座標の別チェック地点も別個に訪問する。

## 計算量

第1列の長さを $N$、第2列を $M$ とする。時間・領域 $O(N(M+1))$。

## なぜ正しいか

第1列を $i$ 地点、第2列を $j$ 地点まで訪問した時、
現在地は各列の最後に訪問した点のどちらかに限られる。
よって2通りの現在地を区別し、次に第1列を進めるか第2列を進めるかの二択でDPを行えばよい。
最後に第1列を訪問して終わった状態だけを採用し、親状態をたどって順序を復元する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/OrderedDualChecklist.hpp"
#include <cassert>
int main() {
    std::vector<std::pair<int,int>> a{ {0,0},{2,0} }, b{ {1,0} };
    auto r=eez::daily::ordered_dual_checklist(a,b);
    assert(r && r->cost==2 && r->visits.size()==3);
}
~~~
{% endraw %}
