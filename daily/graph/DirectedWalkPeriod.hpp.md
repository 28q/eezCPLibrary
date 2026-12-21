---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/graph/StronglyConnectedComponents.hpp
    title: "\u5F37\u9023\u7D50\u6210\u5206\u5206\u89E3\u3068\u7E2E\u7D04 DAG"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_directed_walk_period.cpp
    title: tests/daily_directed_walk_period.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/graph/DirectedWalkPeriod.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/graph/DirectedWalkPeriod.hpp
  bundledCode: "#line 2 \"daily/graph/DirectedWalkPeriod.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/DirectedWalkPeriod.hpp.html\n\
    #line 2 \"daily/graph/StronglyConnectedComponents.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/StronglyConnectedComponents.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n// Vertices are 0..n-1. IDs increase along every edge\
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
    }\n} // namespace eez::daily\n#line 5 \"daily/graph/DirectedWalkPeriod.hpp\"\n\
    #include <cstdint>\n#include <limits>\n#include <numeric>\n#include <optional>\n\
    #include <span>\n#include <stdexcept>\n#line 12 \"daily/graph/DirectedWalkPeriod.hpp\"\
    \n\nnamespace eez::daily {\n\nstruct WalkPeriodArc { int from,to; std::uint64_t\
    \ length = 1; };\nstruct WalkLengthCongruence {\n    std::uint64_t period,residue;\n\
    \    // Necessary for every walk, sufficient at all sufficiently large\n    //\
    \ lengths when period > 0. For period == 0, length zero is exact.\n    bool allows(std::uint64_t\
    \ length) const {\n        return period ? length%period == residue : length ==\
    \ 0;\n    }\n};\n\nclass DirectedWalkPeriod {\n    using W = std::uint64_t;\n\
    \    using Id = std::size_t;\n    std::vector<int> part;\n    std::vector<W> potential,periods;\n\
    \n    void check(int v) const {\n        if (v < 0 || static_cast<Id>(v) >= part.size())\
    \ throw std::out_of_range(\"walk period vertex\");\n    }\n\npublic:\n    DirectedWalkPeriod(int\
    \ n,std::span<const WalkPeriodArc> arcs) {\n        if (n < 0) throw std::invalid_argument(\"\
    negative walk period graph size\");\n        part.resize(n); potential.resize(n);\n\
    \        std::vector<std::vector<int>> graph(n);\n        for (auto [u,v,w] :\
    \ arcs) {\n            check(u); check(v); graph[u].push_back(v);\n        }\n\
    \        auto scc = scc_ids(graph);\n        part = std::move(scc.id);\n     \
    \   periods.resize(scc.count);\n        std::vector<W> total(scc.count);\n   \
    \     std::vector<std::vector<Id>> internal(n);\n        for (Id e = 0; e < arcs.size();\
    \ ++e) {\n            const auto [u,v,w] = arcs[e];\n            if (part[u] !=\
    \ part[v]) continue;\n            auto& x = total[part[u]];\n            if (w\
    \ > std::numeric_limits<W>::max()-x)\n                throw std::overflow_error(\"\
    sum of lengths within a strongly connected component\");\n            x += w;\n\
    \            internal[u].push_back(e);\n        }\n        std::vector<bool> seen(n);\n\
    \        std::vector<int> todo;\n        for (int r = 0; r < n; ++r) if (!seen[r])\
    \ {\n            todo.assign(1,r);\n            seen[r] = true;\n            for\
    \ (Id i = 0; i < todo.size(); ++i) {\n                const int u = todo[i];\n\
    \                for (Id e : internal[u]) {\n                    const auto a\
    \ = arcs[e];\n                    if (!seen[a.to]) {\n                       \
    \ potential[a.to] = potential[u]+a.length;\n                        seen[a.to]\
    \ = true;\n                        todo.push_back(a.to);\n                   \
    \ }\n                }\n            }\n        }\n        for (auto [u,v,w] :\
    \ arcs) if (part[u] == part[v]) {\n            const W a = potential[u]+w, b =\
    \ potential[v];\n            auto& g = periods[part[u]];\n            g = std::gcd(g,a\
    \ >= b ? a-b : b-a);\n        }\n    }\n\n    int component(int v) const { check(v);\
    \ return part[v]; }\n    W period(int v) const { return periods[component(v)];\
    \ }\n    std::optional<WalkLengthCongruence> congruence(int u,int v) const {\n\
    \        check(u); check(v);\n        if (part[u] != part[v]) return std::nullopt;\n\
    \        const W g = periods[part[u]];\n        if (!g) return WalkLengthCongruence{0,0};\n\
    \        const W a = potential[u]%g, b = potential[v]%g;\n        return WalkLengthCongruence{g,b\
    \ >= a ? b-a : g-(a-b)};\n    }\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/DirectedWalkPeriod.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/graph/DirectedWalkPeriod.hpp.html\n\
    #include \"StronglyConnectedComponents.hpp\"\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <numeric>\n#include <optional>\n#include <span>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\n\nstruct WalkPeriodArc\
    \ { int from,to; std::uint64_t length = 1; };\nstruct WalkLengthCongruence {\n\
    \    std::uint64_t period,residue;\n    // Necessary for every walk, sufficient\
    \ at all sufficiently large\n    // lengths when period > 0. For period == 0,\
    \ length zero is exact.\n    bool allows(std::uint64_t length) const {\n     \
    \   return period ? length%period == residue : length == 0;\n    }\n};\n\nclass\
    \ DirectedWalkPeriod {\n    using W = std::uint64_t;\n    using Id = std::size_t;\n\
    \    std::vector<int> part;\n    std::vector<W> potential,periods;\n\n    void\
    \ check(int v) const {\n        if (v < 0 || static_cast<Id>(v) >= part.size())\
    \ throw std::out_of_range(\"walk period vertex\");\n    }\n\npublic:\n    DirectedWalkPeriod(int\
    \ n,std::span<const WalkPeriodArc> arcs) {\n        if (n < 0) throw std::invalid_argument(\"\
    negative walk period graph size\");\n        part.resize(n); potential.resize(n);\n\
    \        std::vector<std::vector<int>> graph(n);\n        for (auto [u,v,w] :\
    \ arcs) {\n            check(u); check(v); graph[u].push_back(v);\n        }\n\
    \        auto scc = scc_ids(graph);\n        part = std::move(scc.id);\n     \
    \   periods.resize(scc.count);\n        std::vector<W> total(scc.count);\n   \
    \     std::vector<std::vector<Id>> internal(n);\n        for (Id e = 0; e < arcs.size();\
    \ ++e) {\n            const auto [u,v,w] = arcs[e];\n            if (part[u] !=\
    \ part[v]) continue;\n            auto& x = total[part[u]];\n            if (w\
    \ > std::numeric_limits<W>::max()-x)\n                throw std::overflow_error(\"\
    sum of lengths within a strongly connected component\");\n            x += w;\n\
    \            internal[u].push_back(e);\n        }\n        std::vector<bool> seen(n);\n\
    \        std::vector<int> todo;\n        for (int r = 0; r < n; ++r) if (!seen[r])\
    \ {\n            todo.assign(1,r);\n            seen[r] = true;\n            for\
    \ (Id i = 0; i < todo.size(); ++i) {\n                const int u = todo[i];\n\
    \                for (Id e : internal[u]) {\n                    const auto a\
    \ = arcs[e];\n                    if (!seen[a.to]) {\n                       \
    \ potential[a.to] = potential[u]+a.length;\n                        seen[a.to]\
    \ = true;\n                        todo.push_back(a.to);\n                   \
    \ }\n                }\n            }\n        }\n        for (auto [u,v,w] :\
    \ arcs) if (part[u] == part[v]) {\n            const W a = potential[u]+w, b =\
    \ potential[v];\n            auto& g = periods[part[u]];\n            g = std::gcd(g,a\
    \ >= b ? a-b : b-a);\n        }\n    }\n\n    int component(int v) const { check(v);\
    \ return part[v]; }\n    W period(int v) const { return periods[component(v)];\
    \ }\n    std::optional<WalkLengthCongruence> congruence(int u,int v) const {\n\
    \        check(u); check(v);\n        if (part[u] != part[v]) return std::nullopt;\n\
    \        const W g = periods[part[u]];\n        if (!g) return WalkLengthCongruence{0,0};\n\
    \        const W a = potential[u]%g, b = potential[v]%g;\n        return WalkLengthCongruence{g,b\
    \ >= a ? b-a : g-(a-b)};\n    }\n};\n\n} // namespace eez::daily\n"
  dependsOn:
  - daily/graph/StronglyConnectedComponents.hpp
  isVerificationFile: false
  path: daily/graph/DirectedWalkPeriod.hpp
  requiredBy:
  - tests/daily_directed_walk_period.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/graph/DirectedWalkPeriod.hpp
layout: document
title: "\u6709\u5411\u30B0\u30E9\u30D5\u306E\u9589\u6B69\u9053\u9577\u306E\u5468\u671F\
  \u3068\u5270\u4F59 (DirectedWalkPeriod)"
---

非負整数の辺長を持つ有向グラフが与えられる。各強連結成分で閉歩道の長さの最大公約数を求め、同じ成分の二頂点間で歩道長が持ちうる剰余を求める。

## 問題例

有向グラフの中で、頂点間の移動にちょうど $K$ ステップ使えるかを大きな $K$ について調べる。成分の周期と移動先までの剰余が合わなければ、その長さの歩道はない。

## API

- `DirectedWalkPeriod(n,arcs)`: `WalkPeriodArc{from,to,length=1}` から構築する。辺長は非負の `uint64_t`。成分内の全辺長合計は同型に収まること。
- `component(v)` は強連結成分番号、`period(v)` は閉歩道長の最大公約数。正の長さの閉歩道がなければ周期は 0。
- `congruence(u,v)` は同じ成分なら `period,residue`、異なる成分なら `nullopt`。`allows(length)` は可能な長さの必要条件で、正の周期では十分大きい長さについて十分条件にもなる。小さい長さの到達可能性までは判定しない。
- 周期 0 の場合は長さ 0 のみ可能。空歩道を含む。

## 計算量

時間 $O(N+M\log(W+2))$、取得 $O(1)$、領域 $O(N+M)$。
$N$ は頂点数、$M$ は辺数、$W$ は一つの成分内の辺長合計の最大値。 C++20、AVX2 不要です。

成分内の根から任意の経路で到達した長さを各頂点に持たせる。各辺を使った場合の到達長の差を集め、その絶対値の最大公約数を取る。

```cpp
#include "daily/graph/DirectedWalkPeriod.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
        const std::vector<WalkPeriodArc> arcs{ {0,1,2}, {1,0,4}, {0,0,10} };
        const DirectedWalkPeriod p(2,arcs);
        const auto a=p.congruence(0,1);
        assert(a && a->period==2 && a->residue==0 && !a->allows(5));
}
```
