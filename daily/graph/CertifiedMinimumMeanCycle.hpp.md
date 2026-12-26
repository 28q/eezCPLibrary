---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/certified_minimum_mean_cycle.cpp
    title: tests/certified_minimum_mean_cycle.cpp
  - icon: ':warning:'
    path: verify/custom/certified_minimum_mean_cycle.cpp
    title: verify/custom/certified_minimum_mean_cycle.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/graph/CertifiedMinimumMeanCycle.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/graph/CertifiedMinimumMeanCycle.hpp
  bundledCode: "#line 2 \"daily/graph/CertifiedMinimumMeanCycle.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/CertifiedMinimumMeanCycle.hpp.html\n\
    \n#include <algorithm>\n#include <cstdint>\n#include <limits>\n#include <numeric>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\nstruct MeanCycleEdge {\n    int\
    \ from, to;\n    std::int64_t weight;\n};\n\nstruct MinimumMeanCycleCertificate\
    \ {\n    __int128 numerator;\n    int denominator;\n    std::vector<int> cycle;\
    \  // Original directed edge IDs, in traversal order.\n    std::vector<__int128>\
    \ potential;\n};\n\ninline std::optional<MinimumMeanCycleCertificate> certified_minimum_mean_cycle(\n\
    \    int n, std::span<const MeanCycleEdge> edges,\n    std::uint64_t max_relaxation_work\
    \ = std::numeric_limits<std::uint64_t>::max()) {\n    using Wide = __int128;\n\
    \    if (n < 0 || edges.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()))\n\
    \        throw std::invalid_argument(\"invalid mean-cycle graph size\");\n   \
    \ const int m = static_cast<int>(edges.size());\n    std::vector<std::vector<int>>\
    \ out(n), in(n);\n    for (int i = 0; i < m; ++i) {\n        const auto [u, v,\
    \ w] = edges[i];\n        if (u < 0 || v < 0 || u >= n || v >= n)\n          \
    \  throw std::out_of_range(\"invalid mean-cycle edge endpoint\");\n        out[u].push_back(i);\n\
    \        in[v].push_back(i);\n    }\n    std::vector<int> order;\n    std::vector<unsigned\
    \ char> seen(n);\n    std::vector<std::pair<int, std::size_t>> stack;\n    for\
    \ (int s = 0; s < n; ++s) if (!seen[s]) {\n        seen[s] = 1;\n        stack.emplace_back(s,\
    \ 0);\n        while (!stack.empty()) {\n            auto& [u, next] = stack.back();\n\
    \            if (next == out[u].size()) {\n                order.push_back(u);\n\
    \                stack.pop_back();\n            } else {\n                const\
    \ int v = edges[out[u][next++]].to;\n                if (!seen[v]) {\n       \
    \             seen[v] = 1;\n                    stack.emplace_back(v, 0);\n  \
    \              }\n            }\n        }\n    }\n\n    // Kosaraju enumerates\
    \ SCCs in topological order.\n    struct Component { std::vector<int> vertices,\
    \ internal; };\n    std::vector<Component> components;\n    std::vector<int> comp(n,\
    \ -1);\n    std::vector<int> todo;\n    for (auto s = order.rbegin(); s != order.rend();\
    \ ++s) if (comp[*s] < 0) {\n        const int c = static_cast<int>(components.size());\n\
    \        auto& part = components.emplace_back();\n        comp[*s] = c;\n    \
    \    todo.push_back(*s);\n        while (!todo.empty()) {\n            const int\
    \ v = todo.back();\n            todo.pop_back();\n            part.vertices.push_back(v);\n\
    \            for (int e : in[v]) {\n                const int u = edges[e].from;\n\
    \                if (comp[u] < 0) {\n                    comp[u] = c;\n      \
    \              todo.push_back(u);\n                }\n                if (comp[u]\
    \ == c) part.internal.push_back(e);\n            }\n        }\n    }\n\n    struct\
    \ Rational { Wide p; int q; };\n    const auto less = [](Rational a, Rational\
    \ b) { return a.p * b.q < b.p * a.q; };\n    std::optional<Rational> best;\n \
    \   int best_comp = -1;\n    std::vector<Wide> dp(n), next(n), final(n);\n   \
    \ std::vector<Rational> maxima(n);\n    // No sentinel is needed: every vertex\
    \ in a cyclic SCC has an internal predecessor.\n    std::vector<int> first_in(n,\
    \ -1);\n    for (int c = 0; c < static_cast<int>(components.size()); ++c) {\n\
    \        const auto& [vertices, internal] = components[c];\n        if (internal.empty())\
    \ continue;\n        const auto w = edges[internal.front()].weight;\n        Rational\
    \ value{w, 1};\n        if (!std::all_of(internal.begin(), internal.end(), [&](int\
    \ e) { return edges[e].weight == w; })) {\n            const int k = static_cast<int>(vertices.size());\n\
    \            const auto work = static_cast<__uint128_t>(5) * k * internal.size();\n\
    \            if (work > max_relaxation_work) throw std::length_error(\"mean-cycle\
    \ work budget exceeded\");\n            max_relaxation_work -= static_cast<std::uint64_t>(work);\n\
    \            for (int e : internal) first_in[edges[e].to] = e;\n            const\
    \ auto advance = [&] {\n                for (int v : vertices) {\n           \
    \         const auto& e = edges[first_in[v]];\n                    next[v] = dp[e.from]\
    \ + e.weight;\n                }\n                for (int id : internal) {\n\
    \                    const auto& e = edges[id];\n                    next[e.to]\
    \ = std::min(next[e.to], dp[e.from] + e.weight);\n                }\n        \
    \        dp.swap(next);\n            };\n            for (int v : vertices) dp[v]\
    \ = 0;\n            for (int j = 0; j < k; ++j) advance();\n            for (int\
    \ v : vertices) {\n                final[v] = dp[v];\n                maxima[v]\
    \ = {dp[v], k};\n                dp[v] = 0;\n            }\n            for (int\
    \ j = 1; j < k; ++j) {\n                advance();\n                for (int v\
    \ : vertices) {\n                    const Rational x{final[v] - dp[v], k - j};\n\
    \                    if (less(maxima[v], x)) maxima[v] = x;\n                }\n\
    \            }\n            value = maxima[vertices.front()];\n            for\
    \ (int v : vertices) if (less(maxima[v], value)) value = maxima[v];\n        }\n\
    \        if (!best || less(value, *best)) {\n            best = value;\n     \
    \       best_comp = c;\n        }\n    }\n    if (!best) return std::nullopt;\n\
    \    auto [p, q] = *best;\n    const int g = std::gcd(static_cast<int>(p % q),\
    \ q);\n    p /= g;\n    q /= g;\n    const auto reduced = [&](int id) { return\
    \ Wide(q) * edges[id].weight - p; };\n\n    std::vector<Wide> potential(n), shift(components.size());\n\
    \    // Local shortest distances from a zero-cost source reaching every SCC vertex.\n\
    \    for (const auto& [vertices, internal] : components) {\n        if (std::all_of(internal.begin(),\
    \ internal.end(), [&](int e) { return reduced(e) >= 0; }))\n            continue;\n\
    \        for (std::size_t j = 1; j < vertices.size(); ++j) {\n            bool\
    \ changed = false;\n            for (int id : internal) {\n                const\
    \ auto& e = edges[id];\n                const Wide candidate = potential[e.from]\
    \ + reduced(id);\n                if (candidate < potential[e.to]) {\n       \
    \             potential[e.to] = candidate;\n                    changed = true;\n\
    \                }\n            }\n            if (!changed) break;\n        }\n\
    \    }\n    for (int c = 0; c < static_cast<int>(components.size()); ++c) {\n\
    \        for (int u : components[c].vertices) {\n            potential[u] += shift[c];\n\
    \            for (int id : out[u]) {\n                const int v = edges[id].to;\n\
    \                if (comp[v] != c)\n                    shift[comp[v]] = std::min(shift[comp[v]],\
    \ potential[u] + reduced(id) - potential[v]);\n            }\n        }\n    }\n\
    \n    std::fill(seen.begin(), seen.end(), 0);\n    std::vector<int> parent_edge(n,\
    \ -1);\n    for (int s : components[best_comp].vertices) if (!seen[s]) {\n   \
    \     seen[s] = 1;\n        stack.emplace_back(s, 0);\n        while (!stack.empty())\
    \ {\n            auto& [u, i] = stack.back();\n            if (i == out[u].size())\
    \ {\n                seen[u] = 2;\n                stack.pop_back();\n       \
    \         continue;\n            }\n            const int id = out[u][i++];\n\
    \            const int v = edges[id].to;\n            if (comp[v] != best_comp\
    \ || potential[v] != potential[u] + reduced(id)) continue;\n            if (seen[v]\
    \ == 1) {\n                std::vector<int> cycle{id};\n                for (int\
    \ x = u; x != v; x = edges[parent_edge[x]].from)\n                    cycle.push_back(parent_edge[x]);\n\
    \                std::reverse(cycle.begin(), cycle.end());\n                return\
    \ MinimumMeanCycleCertificate{p, q, std::move(cycle), std::move(potential)};\n\
    \            }\n            if (!seen[v]) {\n                seen[v] = 1;\n  \
    \              parent_edge[v] = id;\n                stack.emplace_back(v, 0);\n\
    \            }\n        }\n    }\n    throw std::logic_error(\"minimum mean cycle\
    \ has no tight witness\");\n}\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/CertifiedMinimumMeanCycle.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/graph/CertifiedMinimumMeanCycle.hpp.html\n\
    \n#include <algorithm>\n#include <cstdint>\n#include <limits>\n#include <numeric>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\nstruct MeanCycleEdge {\n    int\
    \ from, to;\n    std::int64_t weight;\n};\n\nstruct MinimumMeanCycleCertificate\
    \ {\n    __int128 numerator;\n    int denominator;\n    std::vector<int> cycle;\
    \  // Original directed edge IDs, in traversal order.\n    std::vector<__int128>\
    \ potential;\n};\n\ninline std::optional<MinimumMeanCycleCertificate> certified_minimum_mean_cycle(\n\
    \    int n, std::span<const MeanCycleEdge> edges,\n    std::uint64_t max_relaxation_work\
    \ = std::numeric_limits<std::uint64_t>::max()) {\n    using Wide = __int128;\n\
    \    if (n < 0 || edges.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()))\n\
    \        throw std::invalid_argument(\"invalid mean-cycle graph size\");\n   \
    \ const int m = static_cast<int>(edges.size());\n    std::vector<std::vector<int>>\
    \ out(n), in(n);\n    for (int i = 0; i < m; ++i) {\n        const auto [u, v,\
    \ w] = edges[i];\n        if (u < 0 || v < 0 || u >= n || v >= n)\n          \
    \  throw std::out_of_range(\"invalid mean-cycle edge endpoint\");\n        out[u].push_back(i);\n\
    \        in[v].push_back(i);\n    }\n    std::vector<int> order;\n    std::vector<unsigned\
    \ char> seen(n);\n    std::vector<std::pair<int, std::size_t>> stack;\n    for\
    \ (int s = 0; s < n; ++s) if (!seen[s]) {\n        seen[s] = 1;\n        stack.emplace_back(s,\
    \ 0);\n        while (!stack.empty()) {\n            auto& [u, next] = stack.back();\n\
    \            if (next == out[u].size()) {\n                order.push_back(u);\n\
    \                stack.pop_back();\n            } else {\n                const\
    \ int v = edges[out[u][next++]].to;\n                if (!seen[v]) {\n       \
    \             seen[v] = 1;\n                    stack.emplace_back(v, 0);\n  \
    \              }\n            }\n        }\n    }\n\n    // Kosaraju enumerates\
    \ SCCs in topological order.\n    struct Component { std::vector<int> vertices,\
    \ internal; };\n    std::vector<Component> components;\n    std::vector<int> comp(n,\
    \ -1);\n    std::vector<int> todo;\n    for (auto s = order.rbegin(); s != order.rend();\
    \ ++s) if (comp[*s] < 0) {\n        const int c = static_cast<int>(components.size());\n\
    \        auto& part = components.emplace_back();\n        comp[*s] = c;\n    \
    \    todo.push_back(*s);\n        while (!todo.empty()) {\n            const int\
    \ v = todo.back();\n            todo.pop_back();\n            part.vertices.push_back(v);\n\
    \            for (int e : in[v]) {\n                const int u = edges[e].from;\n\
    \                if (comp[u] < 0) {\n                    comp[u] = c;\n      \
    \              todo.push_back(u);\n                }\n                if (comp[u]\
    \ == c) part.internal.push_back(e);\n            }\n        }\n    }\n\n    struct\
    \ Rational { Wide p; int q; };\n    const auto less = [](Rational a, Rational\
    \ b) { return a.p * b.q < b.p * a.q; };\n    std::optional<Rational> best;\n \
    \   int best_comp = -1;\n    std::vector<Wide> dp(n), next(n), final(n);\n   \
    \ std::vector<Rational> maxima(n);\n    // No sentinel is needed: every vertex\
    \ in a cyclic SCC has an internal predecessor.\n    std::vector<int> first_in(n,\
    \ -1);\n    for (int c = 0; c < static_cast<int>(components.size()); ++c) {\n\
    \        const auto& [vertices, internal] = components[c];\n        if (internal.empty())\
    \ continue;\n        const auto w = edges[internal.front()].weight;\n        Rational\
    \ value{w, 1};\n        if (!std::all_of(internal.begin(), internal.end(), [&](int\
    \ e) { return edges[e].weight == w; })) {\n            const int k = static_cast<int>(vertices.size());\n\
    \            const auto work = static_cast<__uint128_t>(5) * k * internal.size();\n\
    \            if (work > max_relaxation_work) throw std::length_error(\"mean-cycle\
    \ work budget exceeded\");\n            max_relaxation_work -= static_cast<std::uint64_t>(work);\n\
    \            for (int e : internal) first_in[edges[e].to] = e;\n            const\
    \ auto advance = [&] {\n                for (int v : vertices) {\n           \
    \         const auto& e = edges[first_in[v]];\n                    next[v] = dp[e.from]\
    \ + e.weight;\n                }\n                for (int id : internal) {\n\
    \                    const auto& e = edges[id];\n                    next[e.to]\
    \ = std::min(next[e.to], dp[e.from] + e.weight);\n                }\n        \
    \        dp.swap(next);\n            };\n            for (int v : vertices) dp[v]\
    \ = 0;\n            for (int j = 0; j < k; ++j) advance();\n            for (int\
    \ v : vertices) {\n                final[v] = dp[v];\n                maxima[v]\
    \ = {dp[v], k};\n                dp[v] = 0;\n            }\n            for (int\
    \ j = 1; j < k; ++j) {\n                advance();\n                for (int v\
    \ : vertices) {\n                    const Rational x{final[v] - dp[v], k - j};\n\
    \                    if (less(maxima[v], x)) maxima[v] = x;\n                }\n\
    \            }\n            value = maxima[vertices.front()];\n            for\
    \ (int v : vertices) if (less(maxima[v], value)) value = maxima[v];\n        }\n\
    \        if (!best || less(value, *best)) {\n            best = value;\n     \
    \       best_comp = c;\n        }\n    }\n    if (!best) return std::nullopt;\n\
    \    auto [p, q] = *best;\n    const int g = std::gcd(static_cast<int>(p % q),\
    \ q);\n    p /= g;\n    q /= g;\n    const auto reduced = [&](int id) { return\
    \ Wide(q) * edges[id].weight - p; };\n\n    std::vector<Wide> potential(n), shift(components.size());\n\
    \    // Local shortest distances from a zero-cost source reaching every SCC vertex.\n\
    \    for (const auto& [vertices, internal] : components) {\n        if (std::all_of(internal.begin(),\
    \ internal.end(), [&](int e) { return reduced(e) >= 0; }))\n            continue;\n\
    \        for (std::size_t j = 1; j < vertices.size(); ++j) {\n            bool\
    \ changed = false;\n            for (int id : internal) {\n                const\
    \ auto& e = edges[id];\n                const Wide candidate = potential[e.from]\
    \ + reduced(id);\n                if (candidate < potential[e.to]) {\n       \
    \             potential[e.to] = candidate;\n                    changed = true;\n\
    \                }\n            }\n            if (!changed) break;\n        }\n\
    \    }\n    for (int c = 0; c < static_cast<int>(components.size()); ++c) {\n\
    \        for (int u : components[c].vertices) {\n            potential[u] += shift[c];\n\
    \            for (int id : out[u]) {\n                const int v = edges[id].to;\n\
    \                if (comp[v] != c)\n                    shift[comp[v]] = std::min(shift[comp[v]],\
    \ potential[u] + reduced(id) - potential[v]);\n            }\n        }\n    }\n\
    \n    std::fill(seen.begin(), seen.end(), 0);\n    std::vector<int> parent_edge(n,\
    \ -1);\n    for (int s : components[best_comp].vertices) if (!seen[s]) {\n   \
    \     seen[s] = 1;\n        stack.emplace_back(s, 0);\n        while (!stack.empty())\
    \ {\n            auto& [u, i] = stack.back();\n            if (i == out[u].size())\
    \ {\n                seen[u] = 2;\n                stack.pop_back();\n       \
    \         continue;\n            }\n            const int id = out[u][i++];\n\
    \            const int v = edges[id].to;\n            if (comp[v] != best_comp\
    \ || potential[v] != potential[u] + reduced(id)) continue;\n            if (seen[v]\
    \ == 1) {\n                std::vector<int> cycle{id};\n                for (int\
    \ x = u; x != v; x = edges[parent_edge[x]].from)\n                    cycle.push_back(parent_edge[x]);\n\
    \                std::reverse(cycle.begin(), cycle.end());\n                return\
    \ MinimumMeanCycleCertificate{p, q, std::move(cycle), std::move(potential)};\n\
    \            }\n            if (!seen[v]) {\n                seen[v] = 1;\n  \
    \              parent_edge[v] = id;\n                stack.emplace_back(v, 0);\n\
    \            }\n        }\n    }\n    throw std::logic_error(\"minimum mean cycle\
    \ has no tight witness\");\n}\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/graph/CertifiedMinimumMeanCycle.hpp
  requiredBy:
  - verify/custom/certified_minimum_mean_cycle.cpp
  - tests/certified_minimum_mean_cycle.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/graph/CertifiedMinimumMeanCycle.hpp
layout: document
title: "\u6700\u5C0F\u5E73\u5747\u6709\u5411\u30B5\u30A4\u30AF\u30EB\u3068\u6700\u9069\
  \u6027\u8A3C\u660E"
---

符号付き辺重みを持つ有向グラフに対し、閉路の辺重みの総和を辺数で割った値の最小値を厳密に求める。
例えば、遷移を繰り返すときの定常的な平均コストを最小化したり、
重みを一律シフトすると負閉路が生じる境界を求めたりできます。

## API

- `MeanCycleEdge{from, to, weight}`：0 始まりの端点と符号付き 64 ビット重み。
  自己ループ・多重辺・非連結なグラフも可。辺 ID は入力順。
- `certified_minimum_mean_cycle(n, edges, max_relaxation_work)`：
  閉路がなければ `std::nullopt`、あれば既約分数 `numerator/denominator`
  （分母は正）、最適単純閉路の辺 ID 列 `cycle`、全頂点の `potential` を返す。
  辺列は巡回順で、各辺の終点は次の辺の始点と一致する（最後と最初も）。負・0・正の平均すべてを扱い、自己ループは辺 1 本。
  分子とポテンシャルは符号付き `__int128`。最適閉路が複数ある場合はその一つを返し、
  辺 ID 列の辞書順最小性は保証しません。
- `p/q` を返された最小値、`h` をポテンシャルとすると、全辺 `u -> v` で
  `h[v] <= h[u] + q*w - p`。返された閉路では全辺が等号です。
  どの閉路でもポテンシャル差の総和は 0 なので、不等式の総和から平均が `p/q` 以上と分かる。
  返却された閉路は全辺が等号なので下界を達成する。この二点を 128 ビットで検算できる。
  ポテンシャルの原点や正規化は保証しません。
- 頂点数・辺数は `INT_MAX` 以下。負の頂点数・大きすぎる辺数は
  `std::invalid_argument`、不正な端点は `std::out_of_range`。
  予算の既定値は `UINT64_MAX`。内部の重みが一様でない各強連結成分について
  `5*頂点数*内部辺数` を予算から差し引き、足りなければ
  `std::length_error`（部分結果は返しません）。閉路のある成分すべてを調べるので、より良い平均の閉路が別成分で既に見つかっていても、重みが混在する成分は課金する。線形処理・メモリそのものの上限ではない。

時間 $O(N+M+\sum_C N_CM_C)$、追加領域 $O(N+M)$。和は内部辺の重みが混在する強連結成分 $C$ に限り、$N_C,M_C$ はその成分の頂点数・内部辺数。
閉路のない成分と全内部辺が同じ重みの成分は線形に処理する。予算を 0 にしても、これらの線形処理は許される。
重みの異なる巨大な強連結成分では二次以上になり得ます。

強連結成分ごとに、仮想始点から各頂点へ重み 0 で入れる
[Karp の式](https://www2.eecs.berkeley.edu/Pubs/TechRpts/1977/Archive/ERL-m-77-47.pdf)
で最小値を出します。DP を二度走査し、全長の履歴は保存しません。
最小値 $p/q$ を求めたら、$qw-p$ を重みとして成分内最短距離を求めます。
成分間の辺も不等式を満たすよう縮約 DAG の順に各成分を定数だけ下げます。
平均が最小の閉路は全辺の余裕が 0 になるため、その辺だけで閉路を復元できます。

```cpp
#include "daily/graph/CertifiedMinimumMeanCycle.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    const std::vector<MeanCycleEdge> edges = { {0,1,-2}, {1,0,1}, {1,1,8} };
    auto ans = certified_minimum_mean_cycle(2, edges);
    assert(ans && ans->numerator == -1 && ans->denominator == 2);
}
```
