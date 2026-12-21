---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/graph/incremental_scc_events.hpp
    title: "\u8FBA\u8FFD\u52A0\u306B\u4F34\u3046\u5F37\u9023\u7D50\u6210\u5206\u306E\
      \u4F75\u5408\u30A4\u30D9\u30F3\u30C8"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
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
    }\n} // namespace eez::daily\n#line 2 \"tests/incremental_scc_events.cpp\"\n#include\
    \ <cassert>\n#include <numeric>\n#include <random>\n\nusing eez::daily::incremental_scc_events;\n\
    using Edges = std::vector<std::pair<int, int>>;\n\nvoid check(int n, const Edges&\
    \ edges) {\n    const auto events = incremental_scc_events(n, edges);\n    const\
    \ int m = edges.size();\n    std::vector<int> id(n);\n    std::iota(id.begin(),\
    \ id.end(), 0);\n    std::vector<std::vector<bool>> graph(n, std::vector<bool>(n));\n\
    \    for (int i = 0; i < n; ++i) graph[i][i] = true;\n    std::size_t j = 0;\n\
    \    for (int p = 0; p <= m; ++p) {\n        if (p) graph[edges[p-1].first][edges[p-1].second]\
    \ = true;\n        while (j < events.size() && events[j].prefix == p) {\n    \
    \        assert(p > 0);\n            const auto e = events[j++];\n           \
    \ assert(e.u >= 0 && e.u < n && e.v >= 0 && e.v < n);\n            const int u\
    \ = id[e.u], v = id[e.v];\n            assert(u != v);\n            for (int&\
    \ x : id) if (x == v) x = u;\n        }\n        if (j < events.size()) assert(events[j].prefix\
    \ > p);\n        auto reach = graph;\n        for (int k = 0; k < n; ++k) for\
    \ (int x = 0; x < n; ++x)\n            for (int y = 0; y < n; ++y) if (reach[x][k]\
    \ && reach[k][y]) reach[x][y] = true;\n        for (int x = 0; x < n; ++x) for\
    \ (int y = 0; y < n; ++y)\n            assert((id[x] == id[y]) == (reach[x][y]\
    \ && reach[y][x]));\n    }\n    assert(j == events.size());\n}\n\nint main() {\n\
    \    check(0, {});\n    check(12, {});\n    check(4, {{0, 0}, {1, 1}, {2, 2},\
    \ {2, 2}});\n    check(5, {{0, 1}, {1, 2}, {2, 0}, {3, 0}, {2, 3}, {3, 0}, {2,\
    \ 0}});\n    check(8, {{0, 1}, {1, 0}, {1, 2}, {2, 3}, {3, 2}, {3, 4}, {4, 5},\
    \ {5, 4}, {5, 0}});\n\n    std::mt19937 rng(1192);\n    for (int t = 0; t < 3300;\
    \ ++t) {\n        const int n = 1 + rng() % 9;\n        Edges edges;\n       \
    \ for (int i = rng() % 40; i > 0; --i) edges.emplace_back(rng() % n, rng() % n);\n\
    \        check(n, edges);\n    }\n    for (int mask = 0; mask < (1 << 9); ++mask)\
    \ {\n        Edges edges;\n        for (int k = 0; k < 9; ++k) if ((mask >> k)\
    \ & 1) edges.emplace_back(k/3, k%3);\n        check(3, edges);\n        std::reverse(edges.begin(),\
    \ edges.end());\n        check(3, edges);\n    }\n\n    constexpr int n = 120000;\n\
    \    Edges chain;\n    for (int i = 1; i < n; ++i) chain.emplace_back(i - 1, i);\n\
    \    assert(incremental_scc_events(n, chain).empty());\n    chain.emplace_back(n\
    \ - 1, 0);\n    const auto one = incremental_scc_events(n, chain);\n    assert(static_cast<int>(one.size())\
    \ == n - 1);\n    for (auto e : one) assert(e.prefix == n);\n\n    try { incremental_scc_events(-1,\
    \ {}); assert(false); }\n    catch (const std::invalid_argument&) {}\n    try\
    \ { incremental_scc_events(0, {{0, 0}}); assert(false); }\n    catch (const std::out_of_range&)\
    \ {}\n}\n"
  code: "#include \"../daily/graph/incremental_scc_events.hpp\"\n#include <cassert>\n\
    #include <numeric>\n#include <random>\n\nusing eez::daily::incremental_scc_events;\n\
    using Edges = std::vector<std::pair<int, int>>;\n\nvoid check(int n, const Edges&\
    \ edges) {\n    const auto events = incremental_scc_events(n, edges);\n    const\
    \ int m = edges.size();\n    std::vector<int> id(n);\n    std::iota(id.begin(),\
    \ id.end(), 0);\n    std::vector<std::vector<bool>> graph(n, std::vector<bool>(n));\n\
    \    for (int i = 0; i < n; ++i) graph[i][i] = true;\n    std::size_t j = 0;\n\
    \    for (int p = 0; p <= m; ++p) {\n        if (p) graph[edges[p-1].first][edges[p-1].second]\
    \ = true;\n        while (j < events.size() && events[j].prefix == p) {\n    \
    \        assert(p > 0);\n            const auto e = events[j++];\n           \
    \ assert(e.u >= 0 && e.u < n && e.v >= 0 && e.v < n);\n            const int u\
    \ = id[e.u], v = id[e.v];\n            assert(u != v);\n            for (int&\
    \ x : id) if (x == v) x = u;\n        }\n        if (j < events.size()) assert(events[j].prefix\
    \ > p);\n        auto reach = graph;\n        for (int k = 0; k < n; ++k) for\
    \ (int x = 0; x < n; ++x)\n            for (int y = 0; y < n; ++y) if (reach[x][k]\
    \ && reach[k][y]) reach[x][y] = true;\n        for (int x = 0; x < n; ++x) for\
    \ (int y = 0; y < n; ++y)\n            assert((id[x] == id[y]) == (reach[x][y]\
    \ && reach[y][x]));\n    }\n    assert(j == events.size());\n}\n\nint main() {\n\
    \    check(0, {});\n    check(12, {});\n    check(4, {{0, 0}, {1, 1}, {2, 2},\
    \ {2, 2}});\n    check(5, {{0, 1}, {1, 2}, {2, 0}, {3, 0}, {2, 3}, {3, 0}, {2,\
    \ 0}});\n    check(8, {{0, 1}, {1, 0}, {1, 2}, {2, 3}, {3, 2}, {3, 4}, {4, 5},\
    \ {5, 4}, {5, 0}});\n\n    std::mt19937 rng(1192);\n    for (int t = 0; t < 3300;\
    \ ++t) {\n        const int n = 1 + rng() % 9;\n        Edges edges;\n       \
    \ for (int i = rng() % 40; i > 0; --i) edges.emplace_back(rng() % n, rng() % n);\n\
    \        check(n, edges);\n    }\n    for (int mask = 0; mask < (1 << 9); ++mask)\
    \ {\n        Edges edges;\n        for (int k = 0; k < 9; ++k) if ((mask >> k)\
    \ & 1) edges.emplace_back(k/3, k%3);\n        check(3, edges);\n        std::reverse(edges.begin(),\
    \ edges.end());\n        check(3, edges);\n    }\n\n    constexpr int n = 120000;\n\
    \    Edges chain;\n    for (int i = 1; i < n; ++i) chain.emplace_back(i - 1, i);\n\
    \    assert(incremental_scc_events(n, chain).empty());\n    chain.emplace_back(n\
    \ - 1, 0);\n    const auto one = incremental_scc_events(n, chain);\n    assert(static_cast<int>(one.size())\
    \ == n - 1);\n    for (auto e : one) assert(e.prefix == n);\n\n    try { incremental_scc_events(-1,\
    \ {}); assert(false); }\n    catch (const std::invalid_argument&) {}\n    try\
    \ { incremental_scc_events(0, {{0, 0}}); assert(false); }\n    catch (const std::out_of_range&)\
    \ {}\n}\n"
  dependsOn:
  - daily/graph/incremental_scc_events.hpp
  isVerificationFile: false
  path: tests/incremental_scc_events.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/incremental_scc_events.cpp
layout: document
redirect_from:
- /library/tests/incremental_scc_events.cpp
- /library/tests/incremental_scc_events.cpp.html
title: tests/incremental_scc_events.cpp
---
