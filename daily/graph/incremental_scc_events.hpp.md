---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/incremental_scc_events.cpp
    title: tests/incremental_scc_events.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-graph/yosupo-incremental-scc.test.cpp
    title: verify/verify-yosupo-graph/yosupo-incremental-scc.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/graph/incremental_scc_events.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/graph/incremental_scc_events.hpp
  bundledCode: "#line 2 \"daily/graph/incremental_scc_events.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/incremental_scc_events.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <limits>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\nstruct IncrementalSccEvent\
    \ {\n    int prefix, u, v;\n};\n\nnamespace incremental_scc_detail {\nstruct Arc\
    \ { int u, v, time; };\n\nclass Solver {\n    std::vector<int> index_;\n    std::vector<IncrementalSccEvent>\
    \ events_;\n\n    std::pair<std::vector<Arc>, std::vector<Arc>>\n    split(std::vector<Arc>&\
    \ arcs, int mid, bool leaf) {\n        std::vector<int> label;\n        auto compact\
    \ = [&](int u) {\n            if (index_[u] < 0) {\n                index_[u]\
    \ = static_cast<int>(label.size());\n                label.push_back(u);\n   \
    \         }\n            return index_[u];\n        };\n        for (auto& e :\
    \ arcs) {\n            e.u = compact(e.u);\n            e.v = compact(e.v);\n\
    \        }\n        const int n = static_cast<int>(label.size()), m = static_cast<int>(arcs.size());\n\
    \        std::vector<int> out(n, -1), in(n, -1), next_out(m), next_in(m);\n  \
    \      for (int i = 0; i < m; ++i) if (arcs[i].time <= mid) {\n            const\
    \ auto [u, v, time] = arcs[i];\n            next_out[i] = std::exchange(out[u],\
    \ i);\n            next_in[i] = std::exchange(in[v], i);\n        }\n        for\
    \ (int u : label) index_[u] = -1;\n\n        // Iterative Kosaraju, consuming\
    \ forward adjacency cursors.\n        std::vector<unsigned char> seen(n);\n  \
    \      std::vector<int> stack, order;\n        order.reserve(n);\n        for\
    \ (int i = 0; i < n; ++i) if (!seen[i]) {\n            seen[i] = 1;\n        \
    \    stack.push_back(i);\n            while (!stack.empty()) {\n             \
    \   const int v = stack.back(), j = out[v];\n                if (j < 0) {\n  \
    \                  order.push_back(v);\n                    stack.pop_back();\n\
    \                } else {\n                    out[v] = next_out[j];\n       \
    \             const int u = arcs[j].v;\n                    if (!seen[u]) {\n\
    \                        seen[u] = 1;\n                        stack.push_back(u);\n\
    \                    }\n                }\n            }\n        }\n        std::vector<int>\
    \ comp(n, -1), rep;\n        for (auto it = order.rbegin(); it != order.rend();\
    \ ++it) if (comp[*it] < 0) {\n            const int c = static_cast<int>(rep.size());\n\
    \            int smallest = label[*it];\n            comp[*it] = c;\n        \
    \    stack.push_back(*it);\n            while (!stack.empty()) {\n           \
    \     const int v = stack.back();\n                stack.pop_back();\n       \
    \         smallest = std::min(smallest, label[v]);\n                for (int j\
    \ = in[v]; j >= 0; j = next_in[j]) {\n                    const int u = arcs[j].u;\n\
    \                    if (comp[u] < 0) {\n                        comp[u] = c;\n\
    \                        stack.push_back(u);\n                    }\n        \
    \        }\n            }\n            rep.push_back(smallest);\n        }\n\n\
    \        if (leaf) {\n            for (int v = 0; v < n; ++v)\n              \
    \  if (label[v] != rep[comp[v]]) events_.push_back({mid, rep[comp[v]], label[v]});\n\
    \            return {};\n        }\n        std::pair<std::vector<Arc>, std::vector<Arc>>\
    \ parts;\n        auto& [left, right] = parts;\n        for (auto [u, v, time]\
    \ : arcs) {\n            if (comp[u] != comp[v]) right.push_back({rep[comp[u]],\
    \ rep[comp[v]], time});\n            else if (time <= mid) left.push_back({label[u],\
    \ label[v], time});\n            // Later arcs internal to an already contracted\
    \ SCC are irrelevant.\n        }\n        return parts;\n    }\n\n    void divide(std::vector<Arc>\
    \ arcs, int lo, int hi) {\n        if (arcs.empty()) return;\n        const int\
    \ mid = lo + (hi - lo) / 2;\n        auto [left, right] = split(arcs, mid, lo\
    \ == hi);\n        if (lo == hi) return;\n        // Release the parent partition\
    \ before recursion; siblings are disjoint.\n        std::vector<Arc>().swap(arcs);\n\
    \        divide(std::move(left), lo, mid);\n        divide(std::move(right), mid\
    \ + 1, hi);\n    }\n\npublic:\n    explicit Solver(int n) : index_(n, -1) {}\n\
    \n    std::vector<IncrementalSccEvent> run(const std::vector<std::pair<int, int>>&\
    \ edges) {\n        const int n = static_cast<int>(index_.size()), m = static_cast<int>(edges.size());\n\
    \        std::vector<Arc> arcs;\n        arcs.reserve(edges.size());\n       \
    \ for (int i = 0; i < m; ++i) {\n            const auto [u, v] = edges[i];\n \
    \           if (u < 0 || u >= n || v < 0 || v >= n) throw std::out_of_range(\"\
    edge endpoint\");\n            if (u != v) arcs.push_back({u, v, i + 1});\n  \
    \      }\n        if (m) divide(std::move(arcs), 1, m);\n        return std::move(events_);\n\
    \    }\n};\n} // namespace incremental_scc_detail\n\n// Replay with a DSU. After\
    \ consuming ALL events with prefix <= p, the\n// partition is the SCC partition\
    \ after inserting edges[0:p].\n// Each event joins different DSU components; intermediate\
    \ equal-time\n// partitions have no graph meaning.\ninline std::vector<IncrementalSccEvent>\
    \ incremental_scc_events(\n    int vertices, const std::vector<std::pair<int,\
    \ int>>& edges) {\n    if (vertices < 0) throw std::invalid_argument(\"negative\
    \ vertex count\");\n    if (edges.size() > std::size_t(std::numeric_limits<int>::max()))\n\
    \        throw std::length_error(\"too many edge insertions\");\n    return incremental_scc_detail::Solver(vertices).run(edges);\n\
    }\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/incremental_scc_events.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/graph/incremental_scc_events.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <limits>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\nstruct IncrementalSccEvent\
    \ {\n    int prefix, u, v;\n};\n\nnamespace incremental_scc_detail {\nstruct Arc\
    \ { int u, v, time; };\n\nclass Solver {\n    std::vector<int> index_;\n    std::vector<IncrementalSccEvent>\
    \ events_;\n\n    std::pair<std::vector<Arc>, std::vector<Arc>>\n    split(std::vector<Arc>&\
    \ arcs, int mid, bool leaf) {\n        std::vector<int> label;\n        auto compact\
    \ = [&](int u) {\n            if (index_[u] < 0) {\n                index_[u]\
    \ = static_cast<int>(label.size());\n                label.push_back(u);\n   \
    \         }\n            return index_[u];\n        };\n        for (auto& e :\
    \ arcs) {\n            e.u = compact(e.u);\n            e.v = compact(e.v);\n\
    \        }\n        const int n = static_cast<int>(label.size()), m = static_cast<int>(arcs.size());\n\
    \        std::vector<int> out(n, -1), in(n, -1), next_out(m), next_in(m);\n  \
    \      for (int i = 0; i < m; ++i) if (arcs[i].time <= mid) {\n            const\
    \ auto [u, v, time] = arcs[i];\n            next_out[i] = std::exchange(out[u],\
    \ i);\n            next_in[i] = std::exchange(in[v], i);\n        }\n        for\
    \ (int u : label) index_[u] = -1;\n\n        // Iterative Kosaraju, consuming\
    \ forward adjacency cursors.\n        std::vector<unsigned char> seen(n);\n  \
    \      std::vector<int> stack, order;\n        order.reserve(n);\n        for\
    \ (int i = 0; i < n; ++i) if (!seen[i]) {\n            seen[i] = 1;\n        \
    \    stack.push_back(i);\n            while (!stack.empty()) {\n             \
    \   const int v = stack.back(), j = out[v];\n                if (j < 0) {\n  \
    \                  order.push_back(v);\n                    stack.pop_back();\n\
    \                } else {\n                    out[v] = next_out[j];\n       \
    \             const int u = arcs[j].v;\n                    if (!seen[u]) {\n\
    \                        seen[u] = 1;\n                        stack.push_back(u);\n\
    \                    }\n                }\n            }\n        }\n        std::vector<int>\
    \ comp(n, -1), rep;\n        for (auto it = order.rbegin(); it != order.rend();\
    \ ++it) if (comp[*it] < 0) {\n            const int c = static_cast<int>(rep.size());\n\
    \            int smallest = label[*it];\n            comp[*it] = c;\n        \
    \    stack.push_back(*it);\n            while (!stack.empty()) {\n           \
    \     const int v = stack.back();\n                stack.pop_back();\n       \
    \         smallest = std::min(smallest, label[v]);\n                for (int j\
    \ = in[v]; j >= 0; j = next_in[j]) {\n                    const int u = arcs[j].u;\n\
    \                    if (comp[u] < 0) {\n                        comp[u] = c;\n\
    \                        stack.push_back(u);\n                    }\n        \
    \        }\n            }\n            rep.push_back(smallest);\n        }\n\n\
    \        if (leaf) {\n            for (int v = 0; v < n; ++v)\n              \
    \  if (label[v] != rep[comp[v]]) events_.push_back({mid, rep[comp[v]], label[v]});\n\
    \            return {};\n        }\n        std::pair<std::vector<Arc>, std::vector<Arc>>\
    \ parts;\n        auto& [left, right] = parts;\n        for (auto [u, v, time]\
    \ : arcs) {\n            if (comp[u] != comp[v]) right.push_back({rep[comp[u]],\
    \ rep[comp[v]], time});\n            else if (time <= mid) left.push_back({label[u],\
    \ label[v], time});\n            // Later arcs internal to an already contracted\
    \ SCC are irrelevant.\n        }\n        return parts;\n    }\n\n    void divide(std::vector<Arc>\
    \ arcs, int lo, int hi) {\n        if (arcs.empty()) return;\n        const int\
    \ mid = lo + (hi - lo) / 2;\n        auto [left, right] = split(arcs, mid, lo\
    \ == hi);\n        if (lo == hi) return;\n        // Release the parent partition\
    \ before recursion; siblings are disjoint.\n        std::vector<Arc>().swap(arcs);\n\
    \        divide(std::move(left), lo, mid);\n        divide(std::move(right), mid\
    \ + 1, hi);\n    }\n\npublic:\n    explicit Solver(int n) : index_(n, -1) {}\n\
    \n    std::vector<IncrementalSccEvent> run(const std::vector<std::pair<int, int>>&\
    \ edges) {\n        const int n = static_cast<int>(index_.size()), m = static_cast<int>(edges.size());\n\
    \        std::vector<Arc> arcs;\n        arcs.reserve(edges.size());\n       \
    \ for (int i = 0; i < m; ++i) {\n            const auto [u, v] = edges[i];\n \
    \           if (u < 0 || u >= n || v < 0 || v >= n) throw std::out_of_range(\"\
    edge endpoint\");\n            if (u != v) arcs.push_back({u, v, i + 1});\n  \
    \      }\n        if (m) divide(std::move(arcs), 1, m);\n        return std::move(events_);\n\
    \    }\n};\n} // namespace incremental_scc_detail\n\n// Replay with a DSU. After\
    \ consuming ALL events with prefix <= p, the\n// partition is the SCC partition\
    \ after inserting edges[0:p].\n// Each event joins different DSU components; intermediate\
    \ equal-time\n// partitions have no graph meaning.\ninline std::vector<IncrementalSccEvent>\
    \ incremental_scc_events(\n    int vertices, const std::vector<std::pair<int,\
    \ int>>& edges) {\n    if (vertices < 0) throw std::invalid_argument(\"negative\
    \ vertex count\");\n    if (edges.size() > std::size_t(std::numeric_limits<int>::max()))\n\
    \        throw std::length_error(\"too many edge insertions\");\n    return incremental_scc_detail::Solver(vertices).run(edges);\n\
    }\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/graph/incremental_scc_events.hpp
  requiredBy:
  - tests/incremental_scc_events.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-graph/yosupo-incremental-scc.test.cpp
documentation_of: daily/graph/incremental_scc_events.hpp
layout: document
title: "\u8FBA\u8FFD\u52A0\u306B\u4F34\u3046\u5F37\u9023\u7D50\u6210\u5206\u306E\u4F75\
  \u5408\u30A4\u30D9\u30F3\u30C8"
---

有向辺を入力順に追加すると、強連結成分は合体するが分裂しない。
追加のたびに全成分を返す代わりに、成分が合体する時刻と頂点の組を列挙する。
Union-Find と併用して、成分ごとの集約値も更新できる。辺列は事前に全て渡す。

## API

- `incremental_scc_events(n, edges)`：
  頂点数 `n`、0 始まりの有向辺の `std::vector<std::pair<int,int>>` を受け取り、
  `std::vector<IncrementalSccEvent>` を返す。
- イベントは `{prefix, u, v}`。先頭 `prefix` 本を追加した時点で
  頂点 `u` と `v` の成分を結合する。
  `u,v` は元グラフの頂点番号だが、対応する直接の辺があるとは限らない。
- 最初は全頂点を別成分とし、先頭 `p` 本までの強連結成分が知りたければ、
  `prefix <= p` のイベントを全て適用する。
  イベントは時刻順。同時刻を適用し切るまでの途中状態には意味がない。
- 自己ループや多重辺を渡せる。自己ループを含む全辺が時刻の数え方に入る。
  `n < 0` は `std::invalid_argument`、端点が不正なら `std::out_of_range`、
  辺数が `INT_MAX` を超えれば `std::length_error`。

```cpp
#include "daily/graph/incremental_scc_events.hpp"

int main() {
    const std::vector<std::pair<int, int>> edges{ {0, 1}, {1, 2}, {2, 0} };
    const auto events = eez::daily::incremental_scc_events(3, edges);
    // 3 本目で 3 頂点が一つの成分になるので、併合は同時刻に 2 回。
    return events.size() == 2 && events[0].prefix == 3
           && events[1].prefix == 3 ? 0 : 1;
}
```

### 原理と計算量

辺追加時刻を分割統治する。中点の強連結成分に対し、左側では
成分内で中点までに追加された辺だけを残す。右側では各成分を縮約し、
まだ追加していない辺を含め、成分間の辺だけを残す。
頂点番号は縮約前の代表を保持し、葉で実際に必要な併合を出力する。

$n$ 頂点、$m$ 辺として $O(n+m\log m)$ 時間、$O(n+m)$ 空間。
親の作業領域を子への再帰前に解放し、各辺は同じ深さの高々一つの問題に属する。
強連結成分探索は反復的で、時刻の分割統治の再帰深さは $O(\log m)$。
