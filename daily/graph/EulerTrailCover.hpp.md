---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: daily/algorithm/PermutationExactReordering.hpp
    title: "\u533A\u9593\u4EA4\u63DB\u30FB\u9806\u4F4D\u69CB\u6210\u30FB\u6307\u5B9A\
      \u6574\u5217\u30D7\u30ED\u30BB\u30B9"
  - icon: ':warning:'
    path: daily/algorithm/PermutationRankPlacement.hpp
    title: "\u5358\u4E00\u30B5\u30A4\u30AF\u30EB\u5272\u5F53\u30FB\u5C0F\u898F\u6A21\
      \u9806\u4F4D\u5DEE\u5206\u914D\u7F6E"
  - icon: ':warning:'
    path: daily/algorithm/StarSwapPlan.hpp
    title: "\u56FA\u5B9A\u6DFB\u5B57\u3068\u306E\u4EA4\u63DB\u3060\u3051\u3067\u5217\
      \u3092\u5909\u63DB\u3059\u308B\u6700\u5C0F\u56DE\u6570\uFF08\u91CD\u8907\u53EF\
      \uFF09"
  - icon: ':heavy_check_mark:'
    path: daily/graph/GraphAlgorithms.hpp
    title: "\u5171\u901A\u30B0\u30E9\u30D5\u306E\u63A2\u7D22\u30FB\u7D4C\u8DEF\u5FA9\
      \u5143\u30FB\u9023\u7D50\u6210\u5206\u30FB\u5168\u57DF\u68EE"
  - icon: ':warning:'
    path: tests/daily_star_swap_plan.cpp
    title: tests/daily_star_swap_plan.cpp
  - icon: ':warning:'
    path: tests/euler_trail_cover.cpp
    title: tests/euler_trail_cover.cpp
  - icon: ':warning:'
    path: tests/graph_template.cpp
    title: tests/graph_template.cpp
  - icon: ':warning:'
    path: tests/sequence_perm2_10.cpp
    title: tests/sequence_perm2_10.cpp
  - icon: ':warning:'
    path: tests/sequence_perm2_10_samples.cpp
    title: tests/sequence_perm2_10_samples.cpp
  - icon: ':warning:'
    path: tests/sequence_perm2_11.cpp
    title: tests/sequence_perm2_11.cpp
  - icon: ':warning:'
    path: tests/sequence_perm2_11_samples.cpp
    title: tests/sequence_perm2_11_samples.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-graph/yosupo-eulerian-trail-directed.test.cpp
    title: verify/verify-yosupo-graph/yosupo-eulerian-trail-directed.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-graph/yosupo-eulerian-trail-undirected.test.cpp
    title: verify/verify-yosupo-graph/yosupo-eulerian-trail-undirected.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-graph/yosupo-graph-template-minimum-spanning-tree.test.cpp
    title: verify/verify-yosupo-graph/yosupo-graph-template-minimum-spanning-tree.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-graph/yosupo-graph-template-scc.test.cpp
    title: verify/verify-yosupo-graph/yosupo-graph-template-scc.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-graph/yosupo-graph-template-shortest-path.test.cpp
    title: verify/verify-yosupo-graph/yosupo-graph-template-shortest-path.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/graph/EulerTrailCover.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/graph/EulerTrailCover.hpp
  bundledCode: "#line 2 \"daily/graph/EulerTrailCover.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/EulerTrailCover.hpp.html\n\
    #include <cstddef>\n#include <limits>\n#include <span>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\nenum class\
    \ EulerGraph { directed, undirected };\n\nstruct EulerTrail {\n    std::vector<int>\
    \ vertices;\n    std::vector<std::size_t> edges;\n};\n\ninline std::vector<EulerTrail>\
    \ minimum_euler_trail_cover(\n    int n, std::span<const std::pair<int, int>>\
    \ edges, EulerGraph graph) {\n    using Size = std::size_t;\n    if (n < 0) throw\
    \ std::invalid_argument(\"negative Euler trail graph size\");\n    const int super\
    \ = n;\n    const bool directed = graph == EulerGraph::directed;\n    std::vector<std::vector<Size>>\
    \ adj(Size(n) + 1);\n    std::vector<Size> indegree(directed ? n : 0);\n    for\
    \ (Size id = 0; id < edges.size(); ++id) {\n        const auto [u, v] = edges[id];\n\
    \        if (u < 0 || u >= n || v < 0 || v >= n)\n            throw std::out_of_range(\"\
    Euler trail vertex outside graph\");\n        adj[u].push_back(id);\n        if\
    \ (directed) ++indegree[v];\n        else adj[v].push_back(id);\n    }\n    if\
    \ (edges.empty()) return {};\n\n    std::vector<std::pair<int, int>> dummy;\n\
    \    const auto append = [&](int u, int v) {\n        if (dummy.size() >= std::numeric_limits<Size>::max()\
    \ - edges.size())\n            throw std::length_error(\"too many Euler trail\
    \ edges\");\n        const Size id = edges.size() + dummy.size();\n        dummy.emplace_back(u,\
    \ v);\n        adj[u].push_back(id);\n        if (!directed) adj[v].push_back(id);\n\
    \    };\n    for (int v = 0; v < n; ++v) {\n        const Size out = adj[v].size();\n\
    \        if (directed) {\n            if (out > indegree[v])\n               \
    \ for (Size k = indegree[v]; k < out; ++k) append(super, v);\n            else\n\
    \                for (Size k = out; k < indegree[v]; ++k) append(v, super);\n\
    \        } else if (out % 2) append(super, v);\n    }\n    std::vector<Size> cursor(Size(n)\
    \ + 1);\n    std::vector<bool> used(edges.size() + dummy.size());\n    std::vector<EulerTrail>\
    \ result;\n    struct Frame { int vertex; Size incoming; };\n    std::vector<Frame>\
    \ stack, reverse;\n    const auto has_next = [&](int u) {\n        while (cursor[u]\
    \ < adj[u].size() && used[adj[u][cursor[u]]]) ++cursor[u];\n        return cursor[u]\
    \ < adj[u].size();\n    };\n    const auto walk = [&](int start) {\n        stack.push_back({start,\
    \ 0});\n        while (!stack.empty()) {\n            const int u = stack.back().vertex;\n\
    \            if (!has_next(u)) {\n                reverse.push_back(stack.back());\n\
    \                stack.pop_back();\n                continue;\n            }\n\
    \            const Size id = adj[u][cursor[u]++];\n            used[id] = true;\n\
    \            const auto [a, b] = id < edges.size() ? edges[id] : dummy[id - edges.size()];\n\
    \            stack.push_back({a == u ? b : a, id});\n        }\n        EulerTrail\
    \ trail;\n        int prev = start;\n        reverse.pop_back(); // Initial frame\
    \ has no incoming edge.\n        for (auto it = reverse.rbegin(); it != reverse.rend();\
    \ ++it) {\n            if (it->incoming < edges.size()) {\n                if\
    \ (trail.edges.empty()) trail.vertices.push_back(prev);\n                trail.vertices.push_back(it->vertex);\n\
    \                trail.edges.push_back(it->incoming);\n            } else if (!trail.edges.empty())\
    \ {\n                result.push_back(std::move(trail));\n                trail\
    \ = EulerTrail{};\n            }\n            prev = it->vertex;\n        }\n\
    \        if (!trail.edges.empty()) result.push_back(std::move(trail));\n     \
    \   reverse.clear();\n    };\n    if (has_next(super)) walk(super);\n    for (int\
    \ v = 0; v < n; ++v)\n        if (has_next(v)) walk(v);\n    return result;\n\
    }\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/EulerTrailCover.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/graph/EulerTrailCover.hpp.html\n#include\
    \ <cstddef>\n#include <limits>\n#include <span>\n#include <stdexcept>\n#include\
    \ <utility>\n#include <vector>\n\nnamespace eez::daily {\n\nenum class EulerGraph\
    \ { directed, undirected };\n\nstruct EulerTrail {\n    std::vector<int> vertices;\n\
    \    std::vector<std::size_t> edges;\n};\n\ninline std::vector<EulerTrail> minimum_euler_trail_cover(\n\
    \    int n, std::span<const std::pair<int, int>> edges, EulerGraph graph) {\n\
    \    using Size = std::size_t;\n    if (n < 0) throw std::invalid_argument(\"\
    negative Euler trail graph size\");\n    const int super = n;\n    const bool\
    \ directed = graph == EulerGraph::directed;\n    std::vector<std::vector<Size>>\
    \ adj(Size(n) + 1);\n    std::vector<Size> indegree(directed ? n : 0);\n    for\
    \ (Size id = 0; id < edges.size(); ++id) {\n        const auto [u, v] = edges[id];\n\
    \        if (u < 0 || u >= n || v < 0 || v >= n)\n            throw std::out_of_range(\"\
    Euler trail vertex outside graph\");\n        adj[u].push_back(id);\n        if\
    \ (directed) ++indegree[v];\n        else adj[v].push_back(id);\n    }\n    if\
    \ (edges.empty()) return {};\n\n    std::vector<std::pair<int, int>> dummy;\n\
    \    const auto append = [&](int u, int v) {\n        if (dummy.size() >= std::numeric_limits<Size>::max()\
    \ - edges.size())\n            throw std::length_error(\"too many Euler trail\
    \ edges\");\n        const Size id = edges.size() + dummy.size();\n        dummy.emplace_back(u,\
    \ v);\n        adj[u].push_back(id);\n        if (!directed) adj[v].push_back(id);\n\
    \    };\n    for (int v = 0; v < n; ++v) {\n        const Size out = adj[v].size();\n\
    \        if (directed) {\n            if (out > indegree[v])\n               \
    \ for (Size k = indegree[v]; k < out; ++k) append(super, v);\n            else\n\
    \                for (Size k = out; k < indegree[v]; ++k) append(v, super);\n\
    \        } else if (out % 2) append(super, v);\n    }\n    std::vector<Size> cursor(Size(n)\
    \ + 1);\n    std::vector<bool> used(edges.size() + dummy.size());\n    std::vector<EulerTrail>\
    \ result;\n    struct Frame { int vertex; Size incoming; };\n    std::vector<Frame>\
    \ stack, reverse;\n    const auto has_next = [&](int u) {\n        while (cursor[u]\
    \ < adj[u].size() && used[adj[u][cursor[u]]]) ++cursor[u];\n        return cursor[u]\
    \ < adj[u].size();\n    };\n    const auto walk = [&](int start) {\n        stack.push_back({start,\
    \ 0});\n        while (!stack.empty()) {\n            const int u = stack.back().vertex;\n\
    \            if (!has_next(u)) {\n                reverse.push_back(stack.back());\n\
    \                stack.pop_back();\n                continue;\n            }\n\
    \            const Size id = adj[u][cursor[u]++];\n            used[id] = true;\n\
    \            const auto [a, b] = id < edges.size() ? edges[id] : dummy[id - edges.size()];\n\
    \            stack.push_back({a == u ? b : a, id});\n        }\n        EulerTrail\
    \ trail;\n        int prev = start;\n        reverse.pop_back(); // Initial frame\
    \ has no incoming edge.\n        for (auto it = reverse.rbegin(); it != reverse.rend();\
    \ ++it) {\n            if (it->incoming < edges.size()) {\n                if\
    \ (trail.edges.empty()) trail.vertices.push_back(prev);\n                trail.vertices.push_back(it->vertex);\n\
    \                trail.edges.push_back(it->incoming);\n            } else if (!trail.edges.empty())\
    \ {\n                result.push_back(std::move(trail));\n                trail\
    \ = EulerTrail{};\n            }\n            prev = it->vertex;\n        }\n\
    \        if (!trail.edges.empty()) result.push_back(std::move(trail));\n     \
    \   reverse.clear();\n    };\n    if (has_next(super)) walk(super);\n    for (int\
    \ v = 0; v < n; ++v)\n        if (has_next(v)) walk(v);\n    return result;\n\
    }\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/graph/EulerTrailCover.hpp
  requiredBy:
  - daily/algorithm/PermutationExactReordering.hpp
  - daily/algorithm/PermutationRankPlacement.hpp
  - daily/algorithm/StarSwapPlan.hpp
  - daily/graph/GraphAlgorithms.hpp
  - tests/daily_star_swap_plan.cpp
  - tests/graph_template.cpp
  - tests/sequence_perm2_11_samples.cpp
  - tests/sequence_perm2_10.cpp
  - tests/euler_trail_cover.cpp
  - tests/sequence_perm2_11.cpp
  - tests/sequence_perm2_10_samples.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-graph/yosupo-eulerian-trail-directed.test.cpp
  - verify/verify-yosupo-graph/yosupo-eulerian-trail-undirected.test.cpp
  - verify/verify-yosupo-graph/yosupo-graph-template-minimum-spanning-tree.test.cpp
  - verify/verify-yosupo-graph/yosupo-graph-template-scc.test.cpp
  - verify/verify-yosupo-graph/yosupo-graph-template-shortest-path.test.cpp
documentation_of: daily/graph/EulerTrailCover.hpp
layout: document
title: "\u8FBA\u3092\u5168\u3066\u901A\u308B\u30C8\u30EC\u30A4\u30EB\u3078\u306E\u6700\
  \u5C0F\u5206\u89E3"
---

有向・無向グラフに対して、各辺をちょうど一度使うようなトレイルへの分解を求める。
トレイルは辺が連続する列で、頂点の再訪は可。トレイルの本数が最小になる分解を返す。

## API

`eez::daily::minimum_euler_trail_cover(n, edges, graph)` を呼び出します。
`edges` は元の辺の `std::span<const std::pair<int,int>>`、頂点番号は 0-index です。
`graph` には `EulerGraph::directed` または `EulerGraph::undirected` を指定します。

戻り値は `std::vector<EulerTrail>` です。各要素は走査順の辺番号列 `edges` と、
その向きに沿う頂点列 `vertices` を持ちます。辺番号は入力時の $0$ 始まりの番号ですが、出力で昇順とは限りません。
どのトレイルも 1 辺以上を含む。頂点列は辺番号列より 1 要素長く、閉じたトレイルでは末尾に先頭が現れる。出力されたトレイルの並び順は規定しない。
自己ループ・並行辺・孤立点も扱います。辺のないグラフでは空の分解を返します。
頂点数が負なら `std::invalid_argument`、端点が範囲外なら `std::out_of_range` です。

```cpp
#include "daily/graph/EulerTrailCover.hpp"
#include <cassert>
#include <utility>
#include <vector>

int main() {
    using namespace eez::daily;
    const std::vector<std::pair<int, int>> edges{ {0, 1}, {0, 2}, {1, 1} };
    const auto directed = minimum_euler_trail_cover(3, edges, EulerGraph::directed);
    const auto undirected = minimum_euler_trail_cover(3, edges, EulerGraph::undirected);
    assert(directed.size() == 2);
    assert(undirected.size() == 1 && undirected[0].edges.size() == 3);
}
```

## アルゴリズムと計算量

辺を持つ各成分の最小本数は、有向なら弱連結成分内の $\max(1,\sum_v\max(0,d^+(v)-d^-(v)))$、無向なら連結成分内の $\max(1,o/2)$（$o$ は奇数次数の頂点数）。孤立点は $0$ 本。全体の最小本数はこれらの和。

仮頂点を1つ加え、出入次数の差または次数の奇偶を補います。仮頂点のある成分のオイラー閉路を
追加辺で分割すると、下界と同じ本数のトレイルが得られます。追加辺が不要な成分は1本の閉路になります。
自己ループは無向の次数に2、有向の入次数と出次数に各1を数えます。
Hierholzer 法をスタックで実行するため、構築・出力を合わせて時間・領域 $O(N+M)$（頂点数 $N$、辺数 $M$）。

参考：[Hierholzer の原論文](https://zenodo.org/records/1447429)。
検証：[有向オイラー路](https://judge.yosupo.jp/problem/eulerian_trail_directed)、
[無向オイラー路](https://judge.yosupo.jp/problem/eulerian_trail_undirected)（1本で覆える場合のみ）。
一般の最小本数と全辺の被覆は独立した部分集合 DP で照合します。
