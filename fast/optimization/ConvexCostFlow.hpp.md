---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':heavy_check_mark:'
    path: fast/optimization/DifferenceProgram.hpp
    title: "\u6574\u6570\u5DEE\u5206\u5236\u7D04\u3068\u8D85\u904E\u30DA\u30CA\u30EB\
      \u30C6\u30A3\u4ED8\u304D\u7DDA\u5F62\u76EE\u7684\u6700\u5C0F\u5316"
  - icon: ':warning:'
    path: tests/convex_cost_flow.cpp
    title: tests/convex_cost_flow.cpp
  - icon: ':warning:'
    path: tests/difference_program.cpp
    title: tests/difference_program.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-graph/yosupo-min-cost-b-flow-difference-program.test.cpp
    title: verify/verify-yosupo-graph/yosupo-min-cost-b-flow-difference-program.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/fast/optimization/ConvexCostFlow.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/fast/optimization/ConvexCostFlow.hpp
  bundledCode: "#line 2 \"fast/optimization/ConvexCostFlow.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/optimization/ConvexCostFlow.hpp.html\n\
    #include <algorithm>\n#include <bit>\n#include <cstddef>\n#include <cstdint>\n\
    #include <functional>\n#include <limits>\n#include <optional>\n#include <queue>\n\
    #include <stdexcept>\n#include <type_traits>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::fast::convex_flow {\nstruct Arc {\n    int from, to;\n    long\
    \ long lower, upper;\n};\nstruct Solution {\n    __int128_t cost;\n    std::vector<long\
    \ long> flow;\n};\n\nnamespace detail {\nusing Wide = __int128_t;\n\n// Optimize\
    \ on the fiber of flows with the same divergence as x.\n// Each directed residual\
    \ half-edge stores the cost for one block, not per unit.\ntemplate<class F>\n\
    void optimize(int n, const std::vector<Arc>& edges, std::vector<long long>& x,\
    \ F cost) {\n    const int m = int(edges.size());\n    constexpr Wide inf = Wide(1)\
    \ << 124;\n    long long width = 0;\n    std::vector<std::vector<int>> adj(n);\n\
    \    for (int i = 0; i < m; ++i) {\n        const auto [u,v,l,h] = edges[i];\n\
    \        if (l == h) continue;\n        width = std::max(width,h-l);\n       \
    \ adj[u].push_back(2*i);\n        adj[v].push_back(2*i+1);\n    }\n    std::vector<Wide>\
    \ price(n), dist(n,inf), marginal(2*m);\n    std::vector<int> pred(n), excess(n),\
    \ touched;\n    auto to = [&](int a) { return (a&1) ? edges[a/2].from : edges[a/2].to;\
    \ };\n    for (long long d = std::bit_floor(static_cast<unsigned long long>(width));\
    \ d; d >>= 1) {\n        for (auto& p : price) p = p/2 - (p%2 < 0);\n        auto\
    \ refresh = [&](int i) {\n            const auto& e = edges[i];\n            const\
    \ long long v = x[i];\n            Wide here = cost(i,v);\n            marginal[2*i]\
    \ = e.upper-v >= d ? Wide(cost(i,v+d))-here : inf;\n            marginal[2*i+1]\
    \ = v-e.lower >= d ? Wide(cost(i,v-d))-here : inf;\n        };\n        auto push\
    \ = [&](int a) {\n            x[a/2] += (a&1) ? -d : d;\n            refresh(a/2);\n\
    \        };\n        // Convexity and dual feasibility at 2d imply adjacent d-block\n\
    \        // reduced costs sum to at least -1. At most one can be negative.\n \
    \       for (int i = 0; i < m; ++i) {\n            refresh(i);\n            const\
    \ auto [u,v,l,h] = edges[i];\n            int a = 2*i;\n            Wide diff\
    \ = price[u]-price[v];\n            if (marginal[a]+diff >= 0) {\n           \
    \     if (marginal[a+1]-diff >= 0) continue;\n                ++a;\n         \
    \   }\n            --excess[to(a^1)];\n            ++excess[to(a)];\n        \
    \    push(a);\n        }\n\n        // Count imbalance in blocks, so even an LLONG_MAX\
    \ capacity per\n        // incident edge gives at most m units of positive excess\
    \ in total.\n        using Item = std::pair<Wide,int>;\n        for (int s = 0;\
    \ s < n; ++s) while (excess[s] > 0) {\n            std::priority_queue<Item,std::vector<Item>,std::greater<Item>>\
    \ q;\n            q.emplace(0,s);\n            dist[s] = 0;\n            touched.push_back(s);\n\
    \            int t = -1;\n            while (!q.empty()) {\n                const\
    \ auto [du,u] = q.top();\n                q.pop();\n                if (du !=\
    \ dist[u]) continue;\n                if (excess[u] < 0) { t = u; break; }\n \
    \               for (int a : adj[u]) if (marginal[a] != inf) {\n             \
    \       const int v = to(a);\n                    Wide reduced = marginal[a]+price[u]-price[v];\n\
    \                    if (reduced < 0) throw std::invalid_argument(\"nonconvex\
    \ cost\");\n                    Wide nd = du+reduced;\n                    if\
    \ (nd >= dist[v]) continue;\n                    if (dist[v] == inf) touched.push_back(v);\n\
    \                    dist[v] = nd;\n                    pred[v] = a;\n       \
    \             q.emplace(nd,v);\n                }\n            }\n           \
    \ if (t < 0) throw std::logic_error(\"no residual correction\");\n           \
    \ // Truncate distances at dist[t] then subtract it globally.\n            //\
    \ Unsettled labels therefore need no update.\n            const Wide cut = dist[t];\n\
    \            for (int v : touched) {\n                if (dist[v] < cut) price[v]\
    \ += dist[v]-cut;\n                dist[v] = inf;\n            }\n           \
    \ touched.clear();\n            --excess[s];\n            ++excess[t];\n     \
    \       for (int v = t; v != s; v = to(pred[v]^1)) push(pred[v]);\n        }\n\
    \    }\n}\n} // namespace detail\n\n// supply[v] is outgoing minus incoming flow.\n\
    // cost(i,x) returns total cost (not marginal) of assigning x to edge i.\n// Its\
    \ first differences must be nondecreasing on [lower,upper].\ntemplate<class CostFunction>\n\
    std::optional<Solution> solve(const std::vector<long long>& supply,\n        \
    \                      const std::vector<Arc>& edges, CostFunction cost) {\n \
    \   using detail::Wide;\n    using Value = std::remove_cvref_t<std::invoke_result_t<CostFunction&,int,long\
    \ long>>;\n    static_assert(std::is_integral_v<Value> && std::is_signed_v<Value>\
    \ &&\n                  sizeof(Value) <= sizeof(long long), \"signed 64-bit or\
    \ narrower costs required\");\n    constexpr unsigned limit = 1u << 24;\n    if\
    \ (supply.size() > limit || edges.size() > limit)\n        throw std::length_error(\"\
    network too large\");\n    int n = int(supply.size()), m = int(edges.size());\n\
    \    Wide balance = 0, budget = 0;\n    for (long long b : supply) {\n       \
    \ balance += b;\n        budget += b < 0 ? -Wide(b) : Wide(b);\n    }\n    for\
    \ (auto [u,v,l,h] : edges) {\n        if (u < 0 || u >= n || v < 0 || v >= n)\n\
    \            throw std::out_of_range(\"invalid endpoint\");\n        if (l < 0\
    \ || h < l) throw std::invalid_argument(\"invalid bounds\");\n        budget +=\
    \ l;\n    }\n    if (budget > std::numeric_limits<long long>::max())\n       \
    \ throw std::overflow_error(\"supply/lower budget exceeded\");\n    if (balance\
    \ != 0) return std::nullopt;\n\n    std::vector<long long> need(supply), x;\n\
    \    x.reserve(m);\n    for (auto [u,v,l,h] : edges) {\n        x.push_back(l);\n\
    \        need[u] -= l;\n        need[v] += l;\n    }\n    // Phase I: keep divergence\
    \ fixed while minimizing artificial flow.\n    if (std::any_of(need.begin(),need.end(),[](long\
    \ long b) { return b != 0; })) {\n        auto star = edges;\n        for (int\
    \ i = 0; i < n; ++i) if (need[i] != 0) {\n            Arc a = need[i] > 0 ? Arc{i,n,0,need[i]}\
    \ : Arc{n,i,0,-need[i]};\n            star.push_back(a);\n            x.push_back(a.upper);\n\
    \        }\n        detail::optimize(n+1,star,x,[m](int i,long long f) { return\
    \ i < m ? 0LL : f; });\n        for (int i = m; i < int(x.size()); ++i) if (x[i])\
    \ return std::nullopt;\n        x.resize(m);\n    }\n    detail::optimize(n,edges,x,std::ref(cost));\n\
    \    Wide answer = 0;\n    for (int i = 0; i < m; ++i) answer += cost(i,x[i]);\n\
    \    return Solution{answer,std::move(x)};\n}\n} // namespace eez::fast::convex_flow\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/optimization/ConvexCostFlow.hpp\n\
    // https://28q.github.io/eezCPLibrary/fast/optimization/ConvexCostFlow.hpp.html\n\
    #include <algorithm>\n#include <bit>\n#include <cstddef>\n#include <cstdint>\n\
    #include <functional>\n#include <limits>\n#include <optional>\n#include <queue>\n\
    #include <stdexcept>\n#include <type_traits>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::fast::convex_flow {\nstruct Arc {\n    int from, to;\n    long\
    \ long lower, upper;\n};\nstruct Solution {\n    __int128_t cost;\n    std::vector<long\
    \ long> flow;\n};\n\nnamespace detail {\nusing Wide = __int128_t;\n\n// Optimize\
    \ on the fiber of flows with the same divergence as x.\n// Each directed residual\
    \ half-edge stores the cost for one block, not per unit.\ntemplate<class F>\n\
    void optimize(int n, const std::vector<Arc>& edges, std::vector<long long>& x,\
    \ F cost) {\n    const int m = int(edges.size());\n    constexpr Wide inf = Wide(1)\
    \ << 124;\n    long long width = 0;\n    std::vector<std::vector<int>> adj(n);\n\
    \    for (int i = 0; i < m; ++i) {\n        const auto [u,v,l,h] = edges[i];\n\
    \        if (l == h) continue;\n        width = std::max(width,h-l);\n       \
    \ adj[u].push_back(2*i);\n        adj[v].push_back(2*i+1);\n    }\n    std::vector<Wide>\
    \ price(n), dist(n,inf), marginal(2*m);\n    std::vector<int> pred(n), excess(n),\
    \ touched;\n    auto to = [&](int a) { return (a&1) ? edges[a/2].from : edges[a/2].to;\
    \ };\n    for (long long d = std::bit_floor(static_cast<unsigned long long>(width));\
    \ d; d >>= 1) {\n        for (auto& p : price) p = p/2 - (p%2 < 0);\n        auto\
    \ refresh = [&](int i) {\n            const auto& e = edges[i];\n            const\
    \ long long v = x[i];\n            Wide here = cost(i,v);\n            marginal[2*i]\
    \ = e.upper-v >= d ? Wide(cost(i,v+d))-here : inf;\n            marginal[2*i+1]\
    \ = v-e.lower >= d ? Wide(cost(i,v-d))-here : inf;\n        };\n        auto push\
    \ = [&](int a) {\n            x[a/2] += (a&1) ? -d : d;\n            refresh(a/2);\n\
    \        };\n        // Convexity and dual feasibility at 2d imply adjacent d-block\n\
    \        // reduced costs sum to at least -1. At most one can be negative.\n \
    \       for (int i = 0; i < m; ++i) {\n            refresh(i);\n            const\
    \ auto [u,v,l,h] = edges[i];\n            int a = 2*i;\n            Wide diff\
    \ = price[u]-price[v];\n            if (marginal[a]+diff >= 0) {\n           \
    \     if (marginal[a+1]-diff >= 0) continue;\n                ++a;\n         \
    \   }\n            --excess[to(a^1)];\n            ++excess[to(a)];\n        \
    \    push(a);\n        }\n\n        // Count imbalance in blocks, so even an LLONG_MAX\
    \ capacity per\n        // incident edge gives at most m units of positive excess\
    \ in total.\n        using Item = std::pair<Wide,int>;\n        for (int s = 0;\
    \ s < n; ++s) while (excess[s] > 0) {\n            std::priority_queue<Item,std::vector<Item>,std::greater<Item>>\
    \ q;\n            q.emplace(0,s);\n            dist[s] = 0;\n            touched.push_back(s);\n\
    \            int t = -1;\n            while (!q.empty()) {\n                const\
    \ auto [du,u] = q.top();\n                q.pop();\n                if (du !=\
    \ dist[u]) continue;\n                if (excess[u] < 0) { t = u; break; }\n \
    \               for (int a : adj[u]) if (marginal[a] != inf) {\n             \
    \       const int v = to(a);\n                    Wide reduced = marginal[a]+price[u]-price[v];\n\
    \                    if (reduced < 0) throw std::invalid_argument(\"nonconvex\
    \ cost\");\n                    Wide nd = du+reduced;\n                    if\
    \ (nd >= dist[v]) continue;\n                    if (dist[v] == inf) touched.push_back(v);\n\
    \                    dist[v] = nd;\n                    pred[v] = a;\n       \
    \             q.emplace(nd,v);\n                }\n            }\n           \
    \ if (t < 0) throw std::logic_error(\"no residual correction\");\n           \
    \ // Truncate distances at dist[t] then subtract it globally.\n            //\
    \ Unsettled labels therefore need no update.\n            const Wide cut = dist[t];\n\
    \            for (int v : touched) {\n                if (dist[v] < cut) price[v]\
    \ += dist[v]-cut;\n                dist[v] = inf;\n            }\n           \
    \ touched.clear();\n            --excess[s];\n            ++excess[t];\n     \
    \       for (int v = t; v != s; v = to(pred[v]^1)) push(pred[v]);\n        }\n\
    \    }\n}\n} // namespace detail\n\n// supply[v] is outgoing minus incoming flow.\n\
    // cost(i,x) returns total cost (not marginal) of assigning x to edge i.\n// Its\
    \ first differences must be nondecreasing on [lower,upper].\ntemplate<class CostFunction>\n\
    std::optional<Solution> solve(const std::vector<long long>& supply,\n        \
    \                      const std::vector<Arc>& edges, CostFunction cost) {\n \
    \   using detail::Wide;\n    using Value = std::remove_cvref_t<std::invoke_result_t<CostFunction&,int,long\
    \ long>>;\n    static_assert(std::is_integral_v<Value> && std::is_signed_v<Value>\
    \ &&\n                  sizeof(Value) <= sizeof(long long), \"signed 64-bit or\
    \ narrower costs required\");\n    constexpr unsigned limit = 1u << 24;\n    if\
    \ (supply.size() > limit || edges.size() > limit)\n        throw std::length_error(\"\
    network too large\");\n    int n = int(supply.size()), m = int(edges.size());\n\
    \    Wide balance = 0, budget = 0;\n    for (long long b : supply) {\n       \
    \ balance += b;\n        budget += b < 0 ? -Wide(b) : Wide(b);\n    }\n    for\
    \ (auto [u,v,l,h] : edges) {\n        if (u < 0 || u >= n || v < 0 || v >= n)\n\
    \            throw std::out_of_range(\"invalid endpoint\");\n        if (l < 0\
    \ || h < l) throw std::invalid_argument(\"invalid bounds\");\n        budget +=\
    \ l;\n    }\n    if (budget > std::numeric_limits<long long>::max())\n       \
    \ throw std::overflow_error(\"supply/lower budget exceeded\");\n    if (balance\
    \ != 0) return std::nullopt;\n\n    std::vector<long long> need(supply), x;\n\
    \    x.reserve(m);\n    for (auto [u,v,l,h] : edges) {\n        x.push_back(l);\n\
    \        need[u] -= l;\n        need[v] += l;\n    }\n    // Phase I: keep divergence\
    \ fixed while minimizing artificial flow.\n    if (std::any_of(need.begin(),need.end(),[](long\
    \ long b) { return b != 0; })) {\n        auto star = edges;\n        for (int\
    \ i = 0; i < n; ++i) if (need[i] != 0) {\n            Arc a = need[i] > 0 ? Arc{i,n,0,need[i]}\
    \ : Arc{n,i,0,-need[i]};\n            star.push_back(a);\n            x.push_back(a.upper);\n\
    \        }\n        detail::optimize(n+1,star,x,[m](int i,long long f) { return\
    \ i < m ? 0LL : f; });\n        for (int i = m; i < int(x.size()); ++i) if (x[i])\
    \ return std::nullopt;\n        x.resize(m);\n    }\n    detail::optimize(n,edges,x,std::ref(cost));\n\
    \    Wide answer = 0;\n    for (int i = 0; i < m; ++i) answer += cost(i,x[i]);\n\
    \    return Solution{answer,std::move(x)};\n}\n} // namespace eez::fast::convex_flow\n"
  dependsOn: []
  isVerificationFile: false
  path: fast/optimization/ConvexCostFlow.hpp
  requiredBy:
  - fast/optimization/DifferenceProgram.hpp
  - tests/difference_program.cpp
  - tests/convex_cost_flow.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-graph/yosupo-min-cost-b-flow-difference-program.test.cpp
documentation_of: fast/optimization/ConvexCostFlow.hpp
layout: document
title: "\u96E2\u6563\u51F8\u8CBB\u7528\u306E\u6700\u5C0F\u8CBB\u7528\u6D41"
---

有向グラフで各辺の整数流量を選び、頂点ごとの供給・需要を満たす
最小費用流を求めます。辺ごとに異なる**離散凸の総費用**を指定できます。
容量ぶんの辺を展開しないため、輸送量に比例して費用が増え続けるような
混雑や逓増料金も、容量が大きいまま扱えます。

## API

ヘッダー: `fast/optimization/ConvexCostFlow.hpp`。名前空間: `eez::fast::convex_flow`。

- `solve(supply, edges, cost) -> std::optional<Solution>`:
  `supply` は頂点ごとの `long long` の配列で、**流出 − 流入**です。
  正は供給、負は需要です。頂点番号は 0 始まりです。
- `edges` は `std::vector<Arc>`。各辺は `Arc{from,to,lower,upper}` で、
  `0 <= lower <= upper`。並行辺、自己ループ、上下限が同じ固定辺も扱えます。
- `cost(id,x)` は、辺 id に整数流量 x を流すときの**総費用**を返します。
  限界費用ではありません。戻り値は 64 bit 以下の符号付き整数型で、
  同じ引数には同じ結果を返す必要があります。問い合わせる x はその辺の上下限内です。
  ライブラリが拡張するのは返された値なので、コールバック内部の途中計算も
  オーバーフローしないようにしてください。
  `cost(id,x+1)-cost(id,x)` が非減少、すなわち離散凸であることが前提です。
  費用・限界費用の負値は許され、`cost(id,0)` が 0 である必要もありません。
- `Solution.cost` は最小総費用（`__int128_t`）、
  `Solution.flow` は入力辺順の流量（`std::vector<long long>`）です。

全供給の和が 0 でない場合や、全辺の範囲で需給を満たせない場合は `nullopt` です。
頂点・辺数がそれぞれ `2^24` を超える場合は `std::length_error`、
端点が範囲外なら `std::out_of_range`、上下限が不正なら
`std::invalid_argument` です。
`Σ |supply[v]| + Σ lower[e] <= LLONG_MAX` が必要で、超過時は
`std::overflow_error` です。
離散凸性は入力の契約で、全域の単調性検査は行いません。
走査中に矛盾を見つけて例外を送出する場合はありますが、
例外がないことを凸性の証明としては使えません。

## 使用例

2 本の道路で荷物を送り、交通量に応じて増える混雑費用を最小化します。

```cpp
#include "fast/optimization/ConvexCostFlow.hpp"
#include <cassert>

int main() {
    using namespace eez::fast::convex_flow;
    const std::vector<long long> supply = {6, -6};
    const std::vector<Arc> roads = { {0, 1, 1, 6}, {0, 1, 0, 6} };
    const auto result = solve(supply, roads, [](int road, long long x) {
        return (road == 0 ? 1LL : 2LL) * x * x;
    });
    assert(result && result->cost == 24);
    assert(result->flow == std::vector<long long>({4, 2}));
}
```

## 仕組みと計算量

まず下限ぶんの流れを固定し、残りの需給のずれを埋める補助頂点と補助辺を追加します。
元の辺の費用を 0、補助辺の費用を流量とし、補助流を最小化します。
すべての補助流を 0 にできた場合だけ、元の問題の実行可能流が得られます。

実行可能流から、流量を Δ ずつ変更できる残余グラフを作ります。
大きな 2 の冪から Δ=1 へ半減し、各段で縮約費用がすべて非負になるようにします。
2Δ 段のポテンシャルを 2 で割って切り下げると、
同じ向きの隣り合う 2 個の Δ ブロックの縮約費用の和は、
2Δ の縮約費用と比べて高々 1 小さくなるだけなので、−1 以上です。
費用は整数なので、同じ辺に負のブロックが連続することはなく、逆向きとの和も凸性で非負です。
従って各辺で高々 1 ブロック押し流せば、全残余辺を非負にできます。

この操作で生じた需給差は、非負の残余グラフで Dijkstra 法を使って補正します。
各辺の変更を逆向きにたどれば、この段の開始時の実行可能流へ戻せます。
その差分は現在の残余グラフ上の整数ブロック流であり、任意の余剰頂点から
いずれかの不足頂点へ向かう残余路が、途中の補正状態でも必ず存在します。

余剰頂点から最寄りの不足頂点までの距離を D として、
ポテンシャルに `min(dist[v],D)−D` を加えます。D 未満で確定した頂点からの辺は
緩和済みで、未確定頂点の切り詰め後の距離は D です。
よって全残余辺で切り詰め後も三角不等式が成り立ち、縮約費用は非負のままです。
選んだ補正路上の縮約費用は 0 になります。そこへ 1 ブロック送った後も、
逆辺の縮約費用は 0、同方向の次の限界費用は
凸性で減らないので、残余グラフの非負性を維持できます。
各段の補正回数はブロック単位で辺数以下です。
最後の Δ=1 では負閉路が存在せず、整数の実行可能流は最小費用です。

辺費用差は符号付き 128 bit に変換してから引き算します。
補助問題も頂点数・辺数はそれぞれ `n+1`、`m+n` 以下です。
更新する頂点の新ポテンシャルは、補正先の旧ポテンシャルに
始点からの二つの経路の元費用差を足した値です。
その差の絶対値は `2(n+1)·2^64` 以下です。補助段階と本問題ではポテンシャルを別々に管理し、
それぞれの補正回数は
高々 `63(n+m)` です。
128 bit の距離・総費用はこの範囲で正確に扱えます。

補助辺を含む最大容量幅を U とし、コールバック評価を O(1) とすると、
時間は `O((n+m)^2 log(n+m) log U)`、
領域は `O(n+m)` です。これは一般の上界で、各コールバックの実装時間は別途かかります。

## ローカル計測

Linux、GCC C++20 `-O3 -mno-avx -mno-avx2`、3 シードの中央値です。
同じ需給・辺・費用で照合し、返された流量と費用も独立に検査しました。

| 輸送網・費用 | この実装 | 比較 |
| --- | ---: | --- |
| 112 頂点・504 辺、二次費用・容量 64 | 約 2.72 ms | 1 単位ずつ線形辺に展開した最小費用流は約 0.318 秒 |
| 同じ規模の二次費用・容量 192 | 約 3.46 ms | 1 単位ずつ展開した版は約 2.74 秒 |
| 100 頂点・450 辺、二段階の限界費用・容量 1 億 | 約 2.80 ms | 2 本の線形辺で厳密に表せる版は約 1.18 ms |
| 96 頂点・432 辺、二次費用・容量 1 億 | 約 18.6 ms | 解析的に埋め込んだ唯一の最適流と全辺一致 |

容量の単位展開より大幅に速いケースがある一方、少数の線形区間で表せる費用なら、
専用の線形最小費用流の方が速い場合があります。大容量でも大規模グラフの
実行時間を保証するものではありません。
