---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch05.cpp
    title: tests/sequence_transport/batch05.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/EscapeBeforeSpread.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EscapeBeforeSpread.hpp
  bundledCode: "#line 2 \"daily/algorithm/EscapeBeforeSpread.hpp\"\n             //\
    \ https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EscapeBeforeSpread.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/EscapeBeforeSpread.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 5 \"daily/algorithm/EscapeBeforeSpread.hpp\"\
    \n#include <optional>\n#include <queue>\n#include <utility>\nnamespace eez::daily\
    \ {\nstruct SpreadEscapePlan {\n    bool unbounded;\n    int delay;\n    std::vector<int>\
    \ route;\n};\n// Fire and walker each cross one undirected edge/tick. At the exit\
    \ ONLY a tie is safe.\ninline std::optional<SpreadEscapePlan> escape_before_spread(int\
    \ n,\n                                                            std::span<const\
    \ std::pair<int, int>> edges,\n                                              \
    \              std::span<const int> burning, int source,\n                   \
    \                                         int exit) {\n    using namespace transport_detail;\n\
    \    auto valid = [&](int x) { return x >= 0 && x < n; };\n    check(valid(source)\
    \ && valid(exit));\n    std::vector<std::vector<int>> adj(n);\n    for (auto [u,\
    \ v] : edges) {\n        check(valid(u) && valid(v));\n        adj[u].push_back(v);\n\
    \        adj[v].push_back(u);\n    }\n    std::vector<int> fire(n, -1), wave;\n\
    \    for (int v : burning) {\n        check(valid(v));\n        if (fire[v] <\
    \ 0) {\n            fire[v] = 0;\n            wave.push_back(v);\n        }\n\
    \    }\n    for (std::size_t i = 0; i < wave.size(); ++i) {\n        int v = wave[i];\n\
    \        for (int u : adj[v])\n            if (fire[u] < 0) {\n              \
    \  fire[u] = fire[v] + 1;\n                wave.push_back(u);\n            }\n\
    \    }\n    std::vector<int> nx(n, -1);\n    nx[exit] = exit;\n    std::vector<int>\
    \ best(n, -1);\n    if (fire[exit] < 0) {\n        wave = {exit};\n        for\
    \ (std::size_t i = 0; i < wave.size(); ++i) {\n            int u = wave[i];\n\
    \            for (int v : adj[u])\n                if (nx[v] < 0) {\n        \
    \            nx[v] = u;\n                    wave.push_back(v);\n            \
    \    }\n        }\n    } else {\n        best[exit] = fire[exit];\n        std::priority_queue<std::pair<int,\
    \ int>> pq;\n        pq.emplace(best[exit], exit);\n        while (!pq.empty())\
    \ {\n            auto [t, v] = pq.top();\n            pq.pop();\n            if\
    \ (t != best[v] || !t)\n                continue;\n            for (int u : adj[v])\
    \ {\n                int value = std::min(t - 1, fire[u] - 1);\n             \
    \   if (value > best[u]) {\n                    best[u] = value;\n           \
    \         nx[u] = v;\n                    pq.emplace(value, u);\n            \
    \    }\n            }\n        }\n    }\n    if (nx[source] < 0)\n        return\
    \ std::nullopt;\n    SpreadEscapePlan ans{fire[exit] < 0, std::max(best[source],\
    \ 0), {source}};\n    while (ans.route.back() != exit)\n        ans.route.push_back(nx[ans.route.back()]);\n\
    \    return ans;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EscapeBeforeSpread.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/EscapeBeforeSpread.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <optional>\n#include <queue>\n\
    #include <utility>\nnamespace eez::daily {\nstruct SpreadEscapePlan {\n    bool\
    \ unbounded;\n    int delay;\n    std::vector<int> route;\n};\n// Fire and walker\
    \ each cross one undirected edge/tick. At the exit ONLY a tie is safe.\ninline\
    \ std::optional<SpreadEscapePlan> escape_before_spread(int n,\n              \
    \                                              std::span<const std::pair<int,\
    \ int>> edges,\n                                                            std::span<const\
    \ int> burning, int source,\n                                                \
    \            int exit) {\n    using namespace transport_detail;\n    auto valid\
    \ = [&](int x) { return x >= 0 && x < n; };\n    check(valid(source) && valid(exit));\n\
    \    std::vector<std::vector<int>> adj(n);\n    for (auto [u, v] : edges) {\n\
    \        check(valid(u) && valid(v));\n        adj[u].push_back(v);\n        adj[v].push_back(u);\n\
    \    }\n    std::vector<int> fire(n, -1), wave;\n    for (int v : burning) {\n\
    \        check(valid(v));\n        if (fire[v] < 0) {\n            fire[v] = 0;\n\
    \            wave.push_back(v);\n        }\n    }\n    for (std::size_t i = 0;\
    \ i < wave.size(); ++i) {\n        int v = wave[i];\n        for (int u : adj[v])\n\
    \            if (fire[u] < 0) {\n                fire[u] = fire[v] + 1;\n    \
    \            wave.push_back(u);\n            }\n    }\n    std::vector<int> nx(n,\
    \ -1);\n    nx[exit] = exit;\n    std::vector<int> best(n, -1);\n    if (fire[exit]\
    \ < 0) {\n        wave = {exit};\n        for (std::size_t i = 0; i < wave.size();\
    \ ++i) {\n            int u = wave[i];\n            for (int v : adj[u])\n   \
    \             if (nx[v] < 0) {\n                    nx[v] = u;\n             \
    \       wave.push_back(v);\n                }\n        }\n    } else {\n     \
    \   best[exit] = fire[exit];\n        std::priority_queue<std::pair<int, int>>\
    \ pq;\n        pq.emplace(best[exit], exit);\n        while (!pq.empty()) {\n\
    \            auto [t, v] = pq.top();\n            pq.pop();\n            if (t\
    \ != best[v] || !t)\n                continue;\n            for (int u : adj[v])\
    \ {\n                int value = std::min(t - 1, fire[u] - 1);\n             \
    \   if (value > best[u]) {\n                    best[u] = value;\n           \
    \         nx[u] = v;\n                    pq.emplace(value, u);\n            \
    \    }\n            }\n        }\n    }\n    if (nx[source] < 0)\n        return\
    \ std::nullopt;\n    SpreadEscapePlan ans{fire[exit] < 0, std::max(best[source],\
    \ 0), {source}};\n    while (ans.route.back() != exit)\n        ans.route.push_back(nx[ans.route.back()]);\n\
    \    return ans;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/EscapeBeforeSpread.hpp
  requiredBy:
  - tests/sequence_transport/batch05.cpp
  timestamp: '2026-12-25 02:14:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/EscapeBeforeSpread.hpp
layout: document
title: "\u591A\u59CB\u70B9\u306E\u6700\u65E9\u5230\u9054\u6642\u523B\u3088\u308A\u524D\
  \u3092\u901A\u308B\u7D4C\u8DEF\u306E\u6700\u9045\u51FA\u767A\u6642\u523B"
---

## 問題

無向グラフの発生源から毎時1辺ずつ火が広がる。歩行者も1辺1時間で進むとき、火より先に出口へ逃げられる最大の出発待ち時間と経路を求める。

## API

`escape_before_spread(n,edges,burning,source,exit)` は不可能・待機無制限・最大待ち時間と避難経路を返す。

途中頂点は到着が火と同時では不可、出口だけ同時可。出発まで始点に留まる。出口への経路があっても、時刻0から安全に出られなければ nullopt。無制限なら unbounded=true で delay は0の代表値。

## 計算量

$N,M$ は頂点数と無向辺数。 時間 $O((N+M)\log N)$、領域 $O(N+M)$。

## なぜ正しいか

全発生点からのBFSで各頂点の火の到着時刻を求める。出口から逆向きに、前の頂点を出られる最遅時刻を「次へ間に合う時刻」と「自身が燃える直前」の小さい方で更新する。遅い候補を優先すると確定値を下げずに経路を復元できる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/EscapeBeforeSpread.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<int,int>> e{ {0,1},{1,2},{3,4},{4,2}};std::vector<int> fire{3};
    auto p=escape_before_spread(5,e,fire,0,2);assert(p && !p->unbounded && p->delay==0);
}
~~~
{% endraw %}
