---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/parametric_closure.cpp
    title: tests/parametric_closure.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/fast/optimization/ParametricClosure.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/fast/optimization/ParametricClosure.hpp
  bundledCode: "#line 2 \"fast/optimization/ParametricClosure.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/optimization/ParametricClosure.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <numeric>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::fast::closure {\nstruct Item { long long profit, cost; };\nstruct\
    \ Penalty { int from, to; long long cost; };\n\nstruct Threshold {\n    long long\
    \ num, den;\n    // At an exact breakpoint choose the minimum or maximum optimal\
    \ set.\n    bool selected(long long p, long long q = 1, bool include_ties = false)\
    \ const {\n        if (q <= 0) throw std::invalid_argument(\"positive denominator\
    \ required\");\n        const auto a = __int128_t(p) * den, b = __int128_t(num)\
    \ * q;\n        return include_ties ? a <= b : a < b;\n    }\n};\n\nnamespace\
    \ detail {\nusing Z = __int128_t;\nstruct Link { int from, to; long long cost;\
    \ }; // -1 for a hard implication\nstruct Part { std::vector<int> ids; std::vector<Link>\
    \ edges; };\n\n// Dinic with an explicit path stack, including the last residual\
    \ BFS.\nclass Flow {\n    struct Arc { int to; std::size_t rev; Z cap; };\n  \
    \  std::vector<std::vector<Arc>> g;\n    std::vector<std::size_t> next;\n    std::vector<int>\
    \ level, path;\n\n    bool bfs(int s, int t) {\n        std::fill(level.begin(),level.end(),-1);\n\
    \        path.assign(1,s);\n        level[s] = 0;\n        for (std::size_t i\
    \ = 0; i < path.size(); ++i) {\n            const int u = path[i];\n         \
    \   for (const auto& e : g[u]) if (e.cap && level[e.to] < 0) {\n             \
    \   level[e.to] = level[u] + 1;\n                path.push_back(e.to);\n     \
    \       }\n        }\n        return level[t] >= 0;\n    }\n\npublic:\n    explicit\
    \ Flow(int n) : g(n), next(n), level(n) {}\n    void add(int a, int b, Z cap)\
    \ {\n        if (a == b || !cap) return;\n        const auto i = g[a].size(),\
    \ j = g[b].size();\n        g[a].push_back({b,j,cap});\n        g[b].push_back({a,i,0});\n\
    \    }\n\n    void cut(int s, int t) {\n        while (bfs(s,t)) {\n         \
    \   std::fill(next.begin(),next.end(),0);\n            path.assign(1,s);\n   \
    \         while (!path.empty()) {\n                const int u = path.back();\n\
    \                if (u == t) {\n                    Z d = g[s][next[s]].cap;\n\
    \                    for (int v : path) if (v != t) d = std::min(d,g[v][next[v]].cap);\n\
    \                    std::size_t keep = path.size();\n                    for\
    \ (std::size_t j = 0; j+1 < path.size(); ++j) {\n                        const\
    \ int v = path[j];\n                        auto& e = g[v][next[v]];\n       \
    \                 e.cap -= d;\n                        g[e.to][e.rev].cap += d;\n\
    \                        if (!e.cap) keep = std::min(keep,j+1);\n            \
    \        }\n                    path.resize(keep);\n                    continue;\n\
    \                }\n                auto& j = next[u];\n                while\
    \ (j < g[u].size() && (!g[u][j].cap || level[g[u][j].to] != level[u]+1)) ++j;\n\
    \                if (j == g[u].size()) {\n                    level[u] = -1;\n\
    \                    path.pop_back();\n                } else path.push_back(g[u][j].to);\n\
    \            }\n        }\n    }\n    bool inside(int v) const { return level[v]\
    \ >= 0; }\n};\n} // namespace detail\n\n// Maximize profit - lambda * cost - outgoing\
    \ penalties subject to hard arcs.\n// All costs of items are positive. Every vertex\
    \ leaves the optimal set once.\ninline std::vector<Threshold> solve(\n    const\
    \ std::vector<Item>& items, const std::vector<Penalty>& soft = {},\n    const\
    \ std::vector<std::pair<int,int>>& hard = {}) {\n    using detail::Z;\n    constexpr\
    \ Z limit = std::numeric_limits<long long>::max();\n    if (items.size() > std::size_t(std::numeric_limits<int>::max()-2))\n\
    \        throw std::length_error(\"too many items\");\n    const int n = static_cast<int>(items.size());\n\
    \    std::vector<Threshold> answer(n);\n    if (!n && soft.empty() && hard.empty())\
    \ return answer;\n    Z budget = 0, cost = 0;\n    std::vector<long long> a;\n\
    \    detail::Part all;\n    for (int i = 0; i < n; ++i) {\n        const auto\
    \ [x,y] = items[i];\n        if (y <= 0) throw std::invalid_argument(\"positive\
    \ item cost required\");\n        budget += x < 0 ? -Z(x) : Z(x);\n        cost\
    \ += y;\n        a.push_back(x);\n        all.ids.push_back(i);\n    }\n    auto\
    \ check = [n](int u, int v) {\n        if (u < 0 || u >= n || v < 0 || v >= n)\
    \ throw std::out_of_range(\"invalid item\");\n    };\n    for (auto [u,v,c] :\
    \ soft) {\n        check(u,v);\n        if (c < 0) throw std::invalid_argument(\"\
    negative penalty\");\n        budget += c;\n        if (u != v && c) all.edges.push_back({u,v,c});\n\
    \    }\n    if (budget > limit || cost > limit) throw std::overflow_error(\"closure\
    \ numeric budget exceeded\");\n    for (auto [u,v] : hard) {\n        check(u,v);\n\
    \        if (u != v) all.edges.push_back({u,v,-1});\n    }\n\n    std::vector<detail::Part>\
    \ todo;\n    todo.push_back(std::move(all));\n    std::vector<int> pos(n);\n \
    \   std::vector<unsigned char> selected(n);\n    while (!todo.empty()) {\n   \
    \     auto part = std::move(todo.back());\n        todo.pop_back();\n        const\
    \ int m = static_cast<int>(part.ids.size());\n        long long p = 0, q = 0;\n\
    \        for (int i = 0; i < m; ++i) {\n            const int v = part.ids[i];\n\
    \            pos[v] = i;\n            p += a[v];\n            q += items[v].cost;\n\
    \        }\n        // At lambda = p/q, choosing all and choosing none are tied.\n\
    \        const auto d = std::gcd(p,q);\n        p /= d;\n        q /= d;\n   \
    \     if (m == 1) {\n            answer[part.ids[0]] = {p,q};\n            continue;\n\
    \        }\n        const int s = m, t = m+1;\n        detail::Flow network(m+2);\n\
    \        Z inf = 1;\n        for (int v : part.ids) {\n            const Z w =\
    \ Z(q)*a[v] - Z(p)*items[v].cost;\n            if (w > 0) {\n                network.add(s,pos[v],w);\n\
    \                inf += w;\n            } else network.add(pos[v],t,-w);\n   \
    \     }\n        for (auto [u,v,c] : part.edges) network.add(pos[u],pos[v], c\
    \ < 0 ? inf : Z(q)*c);\n        network.cut(s,t);\n        detail::Part below,\
    \ above;\n        for (int v : part.ids) {\n            selected[v] = network.inside(pos[v]);\n\
    \            (selected[v] ? above : below).ids.push_back(v);\n        }\n    \
    \    if (above.ids.empty()) {\n            for (int v : part.ids) answer[v] =\
    \ {p,q};\n            continue;\n        }\n        if (below.ids.empty()) throw\
    \ std::logic_error(\"non-minimal minimum cut\");\n        for (const auto& e :\
    \ part.edges) {\n            const int u = e.from, v = e.to;\n            if (selected[u]\
    \ == selected[v]) {\n                (selected[u] ? above : below).edges.push_back(e);\n\
    \            } else if (selected[u]) {\n                // Below p/q, u is fixed\
    \ in; above, v is fixed out.\n                // Each child uses at most one endpoint\
    \ adjustment per edge.\n                if (e.cost < 0) throw std::logic_error(\"\
    implication crossed\");\n                a[u] -= e.cost;\n                a[v]\
    \ += e.cost;\n            }\n        }\n        todo.push_back(std::move(below));\n\
    \        todo.push_back(std::move(above));\n    }\n    return answer;\n}\n} //\
    \ namespace eez::fast::closure\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/optimization/ParametricClosure.hpp\n\
    // https://28q.github.io/eezCPLibrary/fast/optimization/ParametricClosure.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <numeric>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::fast::closure {\nstruct Item { long long profit, cost; };\nstruct\
    \ Penalty { int from, to; long long cost; };\n\nstruct Threshold {\n    long long\
    \ num, den;\n    // At an exact breakpoint choose the minimum or maximum optimal\
    \ set.\n    bool selected(long long p, long long q = 1, bool include_ties = false)\
    \ const {\n        if (q <= 0) throw std::invalid_argument(\"positive denominator\
    \ required\");\n        const auto a = __int128_t(p) * den, b = __int128_t(num)\
    \ * q;\n        return include_ties ? a <= b : a < b;\n    }\n};\n\nnamespace\
    \ detail {\nusing Z = __int128_t;\nstruct Link { int from, to; long long cost;\
    \ }; // -1 for a hard implication\nstruct Part { std::vector<int> ids; std::vector<Link>\
    \ edges; };\n\n// Dinic with an explicit path stack, including the last residual\
    \ BFS.\nclass Flow {\n    struct Arc { int to; std::size_t rev; Z cap; };\n  \
    \  std::vector<std::vector<Arc>> g;\n    std::vector<std::size_t> next;\n    std::vector<int>\
    \ level, path;\n\n    bool bfs(int s, int t) {\n        std::fill(level.begin(),level.end(),-1);\n\
    \        path.assign(1,s);\n        level[s] = 0;\n        for (std::size_t i\
    \ = 0; i < path.size(); ++i) {\n            const int u = path[i];\n         \
    \   for (const auto& e : g[u]) if (e.cap && level[e.to] < 0) {\n             \
    \   level[e.to] = level[u] + 1;\n                path.push_back(e.to);\n     \
    \       }\n        }\n        return level[t] >= 0;\n    }\n\npublic:\n    explicit\
    \ Flow(int n) : g(n), next(n), level(n) {}\n    void add(int a, int b, Z cap)\
    \ {\n        if (a == b || !cap) return;\n        const auto i = g[a].size(),\
    \ j = g[b].size();\n        g[a].push_back({b,j,cap});\n        g[b].push_back({a,i,0});\n\
    \    }\n\n    void cut(int s, int t) {\n        while (bfs(s,t)) {\n         \
    \   std::fill(next.begin(),next.end(),0);\n            path.assign(1,s);\n   \
    \         while (!path.empty()) {\n                const int u = path.back();\n\
    \                if (u == t) {\n                    Z d = g[s][next[s]].cap;\n\
    \                    for (int v : path) if (v != t) d = std::min(d,g[v][next[v]].cap);\n\
    \                    std::size_t keep = path.size();\n                    for\
    \ (std::size_t j = 0; j+1 < path.size(); ++j) {\n                        const\
    \ int v = path[j];\n                        auto& e = g[v][next[v]];\n       \
    \                 e.cap -= d;\n                        g[e.to][e.rev].cap += d;\n\
    \                        if (!e.cap) keep = std::min(keep,j+1);\n            \
    \        }\n                    path.resize(keep);\n                    continue;\n\
    \                }\n                auto& j = next[u];\n                while\
    \ (j < g[u].size() && (!g[u][j].cap || level[g[u][j].to] != level[u]+1)) ++j;\n\
    \                if (j == g[u].size()) {\n                    level[u] = -1;\n\
    \                    path.pop_back();\n                } else path.push_back(g[u][j].to);\n\
    \            }\n        }\n    }\n    bool inside(int v) const { return level[v]\
    \ >= 0; }\n};\n} // namespace detail\n\n// Maximize profit - lambda * cost - outgoing\
    \ penalties subject to hard arcs.\n// All costs of items are positive. Every vertex\
    \ leaves the optimal set once.\ninline std::vector<Threshold> solve(\n    const\
    \ std::vector<Item>& items, const std::vector<Penalty>& soft = {},\n    const\
    \ std::vector<std::pair<int,int>>& hard = {}) {\n    using detail::Z;\n    constexpr\
    \ Z limit = std::numeric_limits<long long>::max();\n    if (items.size() > std::size_t(std::numeric_limits<int>::max()-2))\n\
    \        throw std::length_error(\"too many items\");\n    const int n = static_cast<int>(items.size());\n\
    \    std::vector<Threshold> answer(n);\n    if (!n && soft.empty() && hard.empty())\
    \ return answer;\n    Z budget = 0, cost = 0;\n    std::vector<long long> a;\n\
    \    detail::Part all;\n    for (int i = 0; i < n; ++i) {\n        const auto\
    \ [x,y] = items[i];\n        if (y <= 0) throw std::invalid_argument(\"positive\
    \ item cost required\");\n        budget += x < 0 ? -Z(x) : Z(x);\n        cost\
    \ += y;\n        a.push_back(x);\n        all.ids.push_back(i);\n    }\n    auto\
    \ check = [n](int u, int v) {\n        if (u < 0 || u >= n || v < 0 || v >= n)\
    \ throw std::out_of_range(\"invalid item\");\n    };\n    for (auto [u,v,c] :\
    \ soft) {\n        check(u,v);\n        if (c < 0) throw std::invalid_argument(\"\
    negative penalty\");\n        budget += c;\n        if (u != v && c) all.edges.push_back({u,v,c});\n\
    \    }\n    if (budget > limit || cost > limit) throw std::overflow_error(\"closure\
    \ numeric budget exceeded\");\n    for (auto [u,v] : hard) {\n        check(u,v);\n\
    \        if (u != v) all.edges.push_back({u,v,-1});\n    }\n\n    std::vector<detail::Part>\
    \ todo;\n    todo.push_back(std::move(all));\n    std::vector<int> pos(n);\n \
    \   std::vector<unsigned char> selected(n);\n    while (!todo.empty()) {\n   \
    \     auto part = std::move(todo.back());\n        todo.pop_back();\n        const\
    \ int m = static_cast<int>(part.ids.size());\n        long long p = 0, q = 0;\n\
    \        for (int i = 0; i < m; ++i) {\n            const int v = part.ids[i];\n\
    \            pos[v] = i;\n            p += a[v];\n            q += items[v].cost;\n\
    \        }\n        // At lambda = p/q, choosing all and choosing none are tied.\n\
    \        const auto d = std::gcd(p,q);\n        p /= d;\n        q /= d;\n   \
    \     if (m == 1) {\n            answer[part.ids[0]] = {p,q};\n            continue;\n\
    \        }\n        const int s = m, t = m+1;\n        detail::Flow network(m+2);\n\
    \        Z inf = 1;\n        for (int v : part.ids) {\n            const Z w =\
    \ Z(q)*a[v] - Z(p)*items[v].cost;\n            if (w > 0) {\n                network.add(s,pos[v],w);\n\
    \                inf += w;\n            } else network.add(pos[v],t,-w);\n   \
    \     }\n        for (auto [u,v,c] : part.edges) network.add(pos[u],pos[v], c\
    \ < 0 ? inf : Z(q)*c);\n        network.cut(s,t);\n        detail::Part below,\
    \ above;\n        for (int v : part.ids) {\n            selected[v] = network.inside(pos[v]);\n\
    \            (selected[v] ? above : below).ids.push_back(v);\n        }\n    \
    \    if (above.ids.empty()) {\n            for (int v : part.ids) answer[v] =\
    \ {p,q};\n            continue;\n        }\n        if (below.ids.empty()) throw\
    \ std::logic_error(\"non-minimal minimum cut\");\n        for (const auto& e :\
    \ part.edges) {\n            const int u = e.from, v = e.to;\n            if (selected[u]\
    \ == selected[v]) {\n                (selected[u] ? above : below).edges.push_back(e);\n\
    \            } else if (selected[u]) {\n                // Below p/q, u is fixed\
    \ in; above, v is fixed out.\n                // Each child uses at most one endpoint\
    \ adjustment per edge.\n                if (e.cost < 0) throw std::logic_error(\"\
    implication crossed\");\n                a[u] -= e.cost;\n                a[v]\
    \ += e.cost;\n            }\n        }\n        todo.push_back(std::move(below));\n\
    \        todo.push_back(std::move(above));\n    }\n    return answer;\n}\n} //\
    \ namespace eez::fast::closure\n"
  dependsOn: []
  isVerificationFile: false
  path: fast/optimization/ParametricClosure.hpp
  requiredBy:
  - tests/parametric_closure.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: fast/optimization/ParametricClosure.hpp
layout: document
title: "\u30D1\u30E9\u30E1\u30FC\u30BF\u4ED8\u304D\u6700\u5927\u91CD\u307F\u9589\u96C6\
  \u5408\u306E\u5404\u9802\u70B9\u306E\u95BE\u5024"
---

各項目 i に利益 `a_i` と正の係数 `b_i` を与えます。実数パラメータ λ に対し
集合 S を選び、`Σ(i∈S)(a_i − λ b_i)` から、選択済み→未選択へ向かう
有向ペナルティを引いた値を最大化します。
「u を選ぶなら v も選ぶ」という強制辺も指定できます。
すべての λ に対する最適集合の変化を、項目ごとの有理数の閾値として求めます。

## API

ヘッダー: `fast/optimization/ParametricClosure.hpp`
名前空間: `eez::fast::closure`

- `solve(items, soft = {}, hard = {}) -> std::vector<Threshold>`
  - `items`: `std::vector<Item>`。各項目の `profit=a_i` と `cost=b_i` は
    `long long` で、`cost > 0` が必要です。
  - `soft`: `std::vector<Penalty>`。要素 `{from, to, cost}` の両端は 0 始まりの
    項目 ID です。`from` を選び `to` を選ばない場合に `cost >= 0` を引きます。
    同じ両端の複数ペナルティは加算されます。
  - `hard`: `std::vector<std::pair<int,int>>`。各 `(u,v)` は
    `u ∈ S ⇒ v ∈ S` を課します。閉路も許されます。
  - 結果は項目 ID 順です。各 `Threshold{num,den}` は `den > 0` の既約分数で、
    同じ閾値の項目が複数あっても構いません。空入力の結果は空です。
- `threshold.selected(p, q = 1, include_ties = false) -> bool`:
  λ = `p/q` でこの項目が選ばれるかを返します。分子・分母は `long long`、`q > 0`。
  既定は包含関係で**最小の最適集合**を返す厳密比較 `λ < num/den` です。
  `include_ties=true` なら包含関係で**最大の最適集合**を返す `λ <= num/den` です。

理論上の λ は任意の有限実数ですが、比較用 API は有理数を受け付けます。
集合が空でも全集合でも強制辺を満たすため、どの有限の λ でも最適解は存在します。
空・全集合以外の最適解が切り替え点で複数あっても、API が返す
2 種類は最適集合全体の共通部分と和集合です。

算術条件は `Σ |a_i| + Σ soft.cost <= LLONG_MAX` および
`Σ b_i <= LLONG_MAX` です。自己ペナルティのコストも上限の計算には含めますが、
目的関数には影響しません。内部容量・分数比較には GCC/Clang の
符号付き 128 bit 整数を使い、浮動小数点は使いません。
不正な係数・ペナルティ・比較用分母は `std::invalid_argument`、
範囲外の ID は `std::out_of_range`、算術上限の超過は `std::overflow_error`、
内部添字で表現できない項目数は `std::length_error` です。

## 使用例

0 を選ぶなら 1 も必要で、1 だけ選んで 2 を選ばない場合にはペナルティ 3 を払います。

```cpp
#include "fast/optimization/ParametricClosure.hpp"
#include <cassert>

int main() {
    using namespace eez::fast::closure;
    const std::vector<Item> items = { {10, 1}, {4, 1}, {2, 1} };
    const auto x = solve(items, { {1, 2, 3} }, { {0, 1} });

    // λ=5: {0,1} と {0,1,2} が同じ最大値。
    assert(x[0].selected(5) && x[1].selected(5));
    assert(!x[2].selected(5) && x[2].selected(5, 1, true));
    assert(x[2].num == 5 && x[2].den == 1);

    // λ=11/2: {0,1} と空集合が最適。
    assert(!x[0].selected(11, 2) && x[0].selected(11, 2, true));
}
```

## 仕組みと計算量

固定 λ での目的関数は超モジュラです。実行可能集合は和集合と共通部分で閉じているため、
最適集合もこれらの演算で閉じています。また、λ が厳密に増えると、
大きい λ で最適な集合は、小さい λ で最適な集合の部分集合になります。
実際、後者に含まれない高 λ 側の要素を加えると、超モジュラ性による利益の下限が
`(λ_high-λ_low) Σ b_i > 0` となり、低 λ 側の最適性に反します。

各部分問題では、全選択と空集合が同点になる λ = `Σa_i/Σb_i` で
最小カットを 1 回解き、包含最小の選択集合 T を取り出します。
T が空なら、この値で残りの全項目が一斉に切り替わります。
それ以外では、低い側で T が必ず選ばれ、高い側で補集合は選ばれないため、
両側を独立に処理できます。T から補集合へのペナルティ c は、
低い側の着点に `+c`、高い側の始点に `−c` を加えて移します。
強制辺がこの向きに分断されることはありません。

子問題では元のペナルティ 1 本につき片端だけを調整するため、個々の算術予算は
増えません。強制辺の容量は分母で整数化した全正利益の和より 1 大きく取り、
容量は `1 + 2*LLONG_MAX² < 2^127` に収まります。逆残余容量も対になった辺の
初期容量を超えません。最大流・分割は再帰でなく反復処理です。

n を項目数、m を有向辺数とすると、最大流は高々 `2n−1` 回です
（`n=0` なら 0 回）。分割が均等とは限りません。
Dinic の一般グラフでの上界から、全体の粗い最悪時間は `O(n³(n+m))`、
作業領域は `O(n+m)` です。

## ローカル計測

Linux、GCC C++20 `-O3 -mno-avx -mno-avx2`、3 回の中央値です。

| 項目とグラフ | 全閾値 | ピーク RSS |
| --- | ---: | ---: |
| 5,000 項目、無作為な 15,000 ペナルティ＋1,000 強制辺 | 約 0.022 秒 | 約 4.8 MiB |
| 20,000 項目、無作為な 60,000 ペナルティ＋4,000 強制辺 | 約 0.10 秒 | 約 14.4 MiB |
| 100,000 項目、強制辺の鎖、閾値はすべて同じ | 約 0.022 秒 | 約 21 MiB |
| 100,000 項目、辺なし、閾値はほぼ全て異なる | 約 0.18 秒 | 約 18 MiB |

5,000 項目のケースでは、201 個の整数 λ を個別にカットで解く処理とも照合しました。
全照合点で結果が一致し、201 回のカットは約 0.91 秒でした。
時間はグラフと λ の切り替わり方に依存し、最悪時の速度保証ではありません。
