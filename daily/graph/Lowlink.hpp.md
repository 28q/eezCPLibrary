---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: daily/algorithm/IslandDisconnectPlan.hpp
    title: "\u5CF6\u304C\u4E00\u500B\u3067\u306A\u304F\u306A\u308B\u6700\u5C11\u524A\
      \u9664\u30BB\u30EB\u3092\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/LeastEdgeSimpleRoadCycle.hpp
    title: "\u6700\u3082\u8EFD\u3044\u8FBA\u3092\u542B\u3081\u3089\u308C\u308B\u5358\
      \u7D14\u5468\u56DE\u3092\u5FA9\u5143\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/MostUnavoidableRoadsBetweenStations.hpp
    title: "\u4E8C\u99C5\u9593\u3067\u907F\u3051\u3088\u3046\u306E\u306A\u3044\u9053\
      \u8DEF\u306E\u6700\u5927\u672C\u6570"
  - icon: ':warning:'
    path: daily/algorithm/SimultaneousDirectedTripDemands.hpp
    title: "\u5168\u3066\u306E\u6307\u5B9A\u65C5\u7A0B\u3092\u540C\u6642\u306B\u5B9F\
      \u73FE\u3059\u308B\u9053\u8DEF\u306E\u4E00\u65B9\u901A\u884C\u5316"
  - icon: ':warning:'
    path: daily/algorithm/SingleRoadBreakPairLoss.hpp
    title: "\u4E00\u672C\u9053\u8DEF\u306E\u901A\u884C\u6B62\u3081\u3067\u5206\u304B\
      \u308C\u308B\u99C5\u5BFE\u3092\u6700\u5927\u5316"
  - icon: ':warning:'
    path: daily/graph/BridgeAugmentation.hpp
    title: "\u6700\u5C11\u672C\u6570\u306E\u8FBA\u3067\u6A4B\u3092\u89E3\u6D88"
  - icon: ':warning:'
    path: daily/graph/EdgeFailureConnectivity.hpp
    title: "\u8FBA\u3092\u4E00\u672C\u9664\u3044\u305F\u3068\u304D\u306E\u9023\u7D50\
      \u6027"
  - icon: ':heavy_check_mark:'
    path: daily/graph/GraphAlgorithms.hpp
    title: "\u5171\u901A\u30B0\u30E9\u30D5\u304B\u3089\u63A2\u7D22\u30FB\u7D4C\u8DEF\
      \u5FA9\u5143\u30FB\u9023\u7D50\u6027\u30FB\u5168\u57DF\u68EE\u3092\u6C42\u3081\
      \u308B"
  - icon: ':warning:'
    path: daily/graph/StrongOrientation.hpp
    title: "\u7121\u5411\u30B0\u30E9\u30D5\u306E\u5F37\u9023\u7D50\u306A\u5411\u304D\
      \u4ED8\u3051"
  - icon: ':warning:'
    path: tests/daily_classic_graph.cpp
    title: tests/daily_classic_graph.cpp
  - icon: ':warning:'
    path: tests/daily_graph_queries_and_order.cpp
    title: tests/daily_graph_queries_and_order.cpp
  - icon: ':warning:'
    path: tests/daily_graph_witnesses.cpp
    title: tests/daily_graph_witnesses.cpp
  - icon: ':warning:'
    path: tests/graph_template.cpp
    title: tests/graph_template.cpp
  - icon: ':warning:'
    path: tests/sequence_grid_06.cpp
    title: tests/sequence_grid_06.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_22.cpp
    title: tests/sequence_transport/batch2_22.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_23.cpp
    title: tests/sequence_transport/batch2_23.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_27.cpp
    title: tests/sequence_transport/batch2_27.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_35.cpp
    title: tests/sequence_transport/batch2_35.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_22.cpp
    title: tests/sequence_transport/official2_22.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_23.cpp
    title: tests/sequence_transport/official2_23.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_27.cpp
    title: tests/sequence_transport/official2_27.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_35.cpp
    title: tests/sequence_transport/official2_35.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-graph/yosupo-graph-template-minimum-spanning-tree.test.cpp
    title: verify/verify-yosupo-graph/yosupo-graph-template-minimum-spanning-tree.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-graph/yosupo-graph-template-scc.test.cpp
    title: verify/verify-yosupo-graph/yosupo-graph-template-scc.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-graph/yosupo-graph-template-shortest-path.test.cpp
    title: verify/verify-yosupo-graph/yosupo-graph-template-shortest-path.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-graph/yosupo-two-edge-components-lowlink.test.cpp
    title: verify/verify-yosupo-graph/yosupo-two-edge-components-lowlink.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/graph/Lowlink.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/graph/Lowlink.hpp
  bundledCode: "#line 2 \"daily/graph/Lowlink.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/Lowlink.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <span>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\nstruct Lowlink\
    \ {\n    struct Bridge { int from_component, to_component; std::size_t edge_id;\
    \ };\n    std::vector<int> order, low, component;\n    std::vector<bool> articulation,\
    \ is_bridge;\n    std::vector<std::vector<int>> groups;\n    std::vector<Bridge>\
    \ bridge_forest;\n\n    Lowlink(int n, std::span<const std::pair<int, int>> edges)\
    \ {\n        if (n < 0) throw std::invalid_argument(\"negative graph size\");\n\
    \        using Size = std::size_t;\n        const Size no_edge = edges.size();\n\
    \        std::vector<std::vector<Size>> adj(n);\n        for (Size i = 0; i <\
    \ edges.size(); ++i) {\n            auto [u, v] = edges[i];\n            if (u\
    \ < 0 || u >= n || v < 0 || v >= n) throw std::out_of_range(\"lowlink vertex\"\
    );\n            adj[u].push_back(i); adj[v].push_back(i);\n        }\n       \
    \ const auto other = [&](int v, Size i) {\n            auto [a, b] = edges[i];\n\
    \            return v == a ? b : a;\n        };\n        order.assign(n, -1);\
    \ low.resize(n);\n        articulation.resize(n); is_bridge.resize(edges.size());\n\
    \        struct Frame { int v; Size incoming, next = 0; };\n        std::vector<Frame>\
    \ dfs;\n        int timer = 0;\n        for (int r = 0; r < n; ++r) {\n      \
    \      if (order[r] != -1) continue;\n            dfs.push_back({r, no_edge});\n\
    \            order[r] = low[r] = timer++;\n            int root_children = 0;\n\
    \            while (!dfs.empty()) {\n                auto& f = dfs.back();\n \
    \               int v = f.v;\n                if (f.next < adj[v].size()) {\n\
    \                    Size i = adj[v][f.next++];\n                    if (i ==\
    \ f.incoming) continue;\n                    int w = other(v, i);\n          \
    \          if (order[w] == -1) {\n                        if (v == r) ++root_children;\n\
    \                        order[w] = low[w] = timer++;\n                      \
    \  dfs.push_back({w, i});\n                    } else low[v] = std::min(low[v],\
    \ order[w]);\n                } else {\n                    const Size i = f.incoming;\n\
    \                    dfs.pop_back();\n                    if (i == no_edge) break;\n\
    \                    int p = dfs.back().v;\n                    low[p] = std::min(low[p],\
    \ low[v]);\n                    is_bridge[i] = low[v] > order[p];\n          \
    \          if (p != r && low[v] >= order[p]) articulation[p] = true;\n       \
    \         }\n            }\n            articulation[r] = root_children > 1;\n\
    \        }\n        component.assign(n, -1);\n        for (int r = 0; r < n; ++r)\
    \ {\n            if (component[r] != -1) continue;\n            int c = static_cast<int>(groups.size());\n\
    \            groups.push_back({r}); component[r] = c;\n            auto& group\
    \ = groups.back();\n            for (Size j = 0; j < group.size(); ++j) {\n  \
    \              int v = group[j];\n                for (auto i : adj[v]) {\n  \
    \                  int w = other(v, i);\n                    if (!is_bridge[i]\
    \ && component[w] == -1) {\n                        component[w] = c;\n      \
    \                  group.push_back(w);\n                    }\n              \
    \  }\n            }\n        }\n        for (Size i = 0; i < edges.size(); ++i)\
    \ {\n            if (!is_bridge[i]) continue;\n            auto [u, v] = edges[i];\n\
    \            bridge_forest.push_back({component[u], component[v], i});\n     \
    \   }\n    }\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/Lowlink.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/graph/Lowlink.hpp.html\n#include <algorithm>\n\
    #include <cstddef>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\nstruct Lowlink {\n    struct Bridge\
    \ { int from_component, to_component; std::size_t edge_id; };\n    std::vector<int>\
    \ order, low, component;\n    std::vector<bool> articulation, is_bridge;\n   \
    \ std::vector<std::vector<int>> groups;\n    std::vector<Bridge> bridge_forest;\n\
    \n    Lowlink(int n, std::span<const std::pair<int, int>> edges) {\n        if\
    \ (n < 0) throw std::invalid_argument(\"negative graph size\");\n        using\
    \ Size = std::size_t;\n        const Size no_edge = edges.size();\n        std::vector<std::vector<Size>>\
    \ adj(n);\n        for (Size i = 0; i < edges.size(); ++i) {\n            auto\
    \ [u, v] = edges[i];\n            if (u < 0 || u >= n || v < 0 || v >= n) throw\
    \ std::out_of_range(\"lowlink vertex\");\n            adj[u].push_back(i); adj[v].push_back(i);\n\
    \        }\n        const auto other = [&](int v, Size i) {\n            auto\
    \ [a, b] = edges[i];\n            return v == a ? b : a;\n        };\n       \
    \ order.assign(n, -1); low.resize(n);\n        articulation.resize(n); is_bridge.resize(edges.size());\n\
    \        struct Frame { int v; Size incoming, next = 0; };\n        std::vector<Frame>\
    \ dfs;\n        int timer = 0;\n        for (int r = 0; r < n; ++r) {\n      \
    \      if (order[r] != -1) continue;\n            dfs.push_back({r, no_edge});\n\
    \            order[r] = low[r] = timer++;\n            int root_children = 0;\n\
    \            while (!dfs.empty()) {\n                auto& f = dfs.back();\n \
    \               int v = f.v;\n                if (f.next < adj[v].size()) {\n\
    \                    Size i = adj[v][f.next++];\n                    if (i ==\
    \ f.incoming) continue;\n                    int w = other(v, i);\n          \
    \          if (order[w] == -1) {\n                        if (v == r) ++root_children;\n\
    \                        order[w] = low[w] = timer++;\n                      \
    \  dfs.push_back({w, i});\n                    } else low[v] = std::min(low[v],\
    \ order[w]);\n                } else {\n                    const Size i = f.incoming;\n\
    \                    dfs.pop_back();\n                    if (i == no_edge) break;\n\
    \                    int p = dfs.back().v;\n                    low[p] = std::min(low[p],\
    \ low[v]);\n                    is_bridge[i] = low[v] > order[p];\n          \
    \          if (p != r && low[v] >= order[p]) articulation[p] = true;\n       \
    \         }\n            }\n            articulation[r] = root_children > 1;\n\
    \        }\n        component.assign(n, -1);\n        for (int r = 0; r < n; ++r)\
    \ {\n            if (component[r] != -1) continue;\n            int c = static_cast<int>(groups.size());\n\
    \            groups.push_back({r}); component[r] = c;\n            auto& group\
    \ = groups.back();\n            for (Size j = 0; j < group.size(); ++j) {\n  \
    \              int v = group[j];\n                for (auto i : adj[v]) {\n  \
    \                  int w = other(v, i);\n                    if (!is_bridge[i]\
    \ && component[w] == -1) {\n                        component[w] = c;\n      \
    \                  group.push_back(w);\n                    }\n              \
    \  }\n            }\n        }\n        for (Size i = 0; i < edges.size(); ++i)\
    \ {\n            if (!is_bridge[i]) continue;\n            auto [u, v] = edges[i];\n\
    \            bridge_forest.push_back({component[u], component[v], i});\n     \
    \   }\n    }\n};\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/graph/Lowlink.hpp
  requiredBy:
  - daily/algorithm/SingleRoadBreakPairLoss.hpp
  - daily/algorithm/IslandDisconnectPlan.hpp
  - daily/algorithm/SimultaneousDirectedTripDemands.hpp
  - daily/algorithm/MostUnavoidableRoadsBetweenStations.hpp
  - daily/algorithm/LeastEdgeSimpleRoadCycle.hpp
  - daily/graph/BridgeAugmentation.hpp
  - daily/graph/EdgeFailureConnectivity.hpp
  - daily/graph/GraphAlgorithms.hpp
  - daily/graph/StrongOrientation.hpp
  - tests/graph_template.cpp
  - tests/sequence_grid_06.cpp
  - tests/daily_graph_witnesses.cpp
  - tests/daily_classic_graph.cpp
  - tests/daily_graph_queries_and_order.cpp
  - tests/sequence_transport/official2_35.cpp
  - tests/sequence_transport/official2_22.cpp
  - tests/sequence_transport/official2_23.cpp
  - tests/sequence_transport/batch2_22.cpp
  - tests/sequence_transport/batch2_23.cpp
  - tests/sequence_transport/batch2_35.cpp
  - tests/sequence_transport/batch2_27.cpp
  - tests/sequence_transport/official2_27.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-graph/yosupo-two-edge-components-lowlink.test.cpp
  - verify/verify-yosupo-graph/yosupo-graph-template-minimum-spanning-tree.test.cpp
  - verify/verify-yosupo-graph/yosupo-graph-template-scc.test.cpp
  - verify/verify-yosupo-graph/yosupo-graph-template-shortest-path.test.cpp
documentation_of: daily/graph/Lowlink.hpp
layout: document
title: "\u6A4B\u30FB\u95A2\u7BC0\u70B9\u30FB\u4E8C\u8FBA\u9023\u7D50\u6210\u5206"
---

無向グラフに対し、削除すると連結成分数が増える辺と頂点、および橋をすべて除いたあとの連結成分を求める。

孤立点・非連結グラフ・平行辺・自己ループを扱う。頂点と入力辺の番号は 0 始まり。入力辺の端点が範囲外なら `std::out_of_range`、負の頂点数は `std::invalid_argument`。空グラフでは全ての出力列が空です。

## API

`Lowlink(n, edges)` の結果フィールド:

- `is_bridge[i]`、`articulation[v]`: 辺 $i$ が橋か、頂点 $v$ が関節点か。
- `component[v]`、`groups[c]`: 頂点 $v$ が属する二辺連結成分の番号と、成分 $c$ の頂点列。
- `bridge_forest`：橋でない辺でつながる成分を縮約した森の辺列。
  `from_component` と `to_component` は成分番号で、その並びは入力辺の端点順です。ただし森の辺は無向です。`edge_id` は元の入力辺番号。
- `order[v]`、`low[v]`: 深さ優先探索の発見順と、部分木内を進んでから後退辺を高々 1 本通って戻れる最小発見順。

成分内の頂点順は任意。橋森の辺は入力順。並行辺が二本以上ある端点対を結ぶ辺や、自己ループは橋になりません。
頂点二重連結成分が必要なら `BlockCutForest`、指定した一辺の除去後の連結性なら `EdgeFailureConnectivity` を使います。

## 計算量

頂点数 $N$、辺数 $M$ として、構築時間・領域ともに $O(N+M)$。
深さ優先探索は再帰せず、直前の頂点ではなく直前の辺を飛ばすので、平行辺があっても判定できる。

```cpp
#include "daily/graph/Lowlink.hpp"
int main() {
    std::vector<std::pair<int,int>> edges = { {0, 1}, {0, 1}, {1, 2} };
    eez::daily::Lowlink g(3, edges);
    return !(g.is_bridge[2] && !g.is_bridge[0] && g.articulation[1] && g.groups.size() == 2);
}
```
