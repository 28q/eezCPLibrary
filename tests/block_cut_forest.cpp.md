---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/graph/BlockCutForest.hpp
    title: "\u4E8C\u91CD\u9023\u7D50\u6210\u5206\u30FB\u95A2\u7BC0\u70B9\u30FB1\u9802\
      \u70B9\u524A\u9664\u5F8C\u306E\u9023\u7D50\u6027"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/graph/BlockCutForest.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/BlockCutForest.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <limits>\n#include <span>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\nclass BlockCutForest {\n    std::vector<std::vector<int>> blocks_, cuts_;\n\
    \    std::vector<std::size_t> edge_block_;\n    std::vector<int> tin_, tout_,\
    \ component_;\n    int components_ = 0;\n\n    void check(int v) const {\n   \
    \     if (v < 0 || static_cast<std::size_t>(v) >= tin_.size())\n            throw\
    \ std::out_of_range(\"block-cut forest vertex outside graph\");\n    }\n\n   \
    \ int part(int v, int x) const {\n        const auto& children = cuts_[x];\n \
    \       auto it = std::upper_bound(children.begin(), children.end(), tin_[v],\n\
    \                                   [&](int time, int child) { return time < tin_[child];\
    \ });\n        if (it != children.begin() && tin_[v] < tout_[*--it]) return *it;\n\
    \        return -1;\n    }\n\n    int local_parts(int x) const {\n        return\
    \ static_cast<int>(cuts_[x].size()) + (component_[x] != x);\n    }\n\npublic:\n\
    \    BlockCutForest(int n, std::span<const std::pair<int, int>> edges) {\n   \
    \     if (n < 0) throw std::invalid_argument(\"negative block-cut forest size\"\
    );\n        if (edges.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()))\n\
    \            throw std::length_error(\"too many block-cut forest edges\");\n \
    \       tin_.assign(n, -1);\n        tout_.resize(n);\n        component_.resize(n);\n\
    \        cuts_.resize(n);\n        edge_block_.resize(edges.size());\n\n     \
    \   std::vector<std::vector<int>> adjacency(n);\n        for (int i = 0; i < static_cast<int>(edges.size());\
    \ ++i) {\n            const auto [u, v] = edges[i];\n            check(u); check(v);\n\
    \            if (u == v) throw std::invalid_argument(\"block-cut forest does not\
    \ accept self-loops\");\n            adjacency[u].push_back(i);\n            adjacency[v].push_back(i);\n\
    \        }\n        // An edge stack stores exactly the discovered edges not yet\
    \ assigned to a block.\n        struct Frame { int v, parent_edge; std::size_t\
    \ next = 0; };\n        std::vector<Frame> dfs;\n        std::vector<int> pending,\
    \ low(n), stamp(n, -1);\n        int timer = 0;\n        for (int root = 0; root\
    \ < n; ++root) {\n            if (tin_[root] != -1) continue;\n            ++components_;\n\
    \            tin_[root] = low[root] = timer++;\n            component_[root] =\
    \ root;\n            if (adjacency[root].empty()) {\n                blocks_.push_back({root});\n\
    \                tout_[root] = timer;\n                continue;\n           \
    \ }\n            dfs.push_back({root, -1});\n            while (!dfs.empty())\
    \ {\n                const int v = dfs.back().v, parent_edge = dfs.back().parent_edge;\n\
    \                if (dfs.back().next < adjacency[v].size()) {\n              \
    \      const int e = adjacency[v][dfs.back().next++];\n                    if\
    \ (e == parent_edge) continue;\n                    const auto [a, b] = edges[e];\n\
    \                    const int w = a == v ? b : a;\n                    if (tin_[w]\
    \ == -1) {\n                        pending.push_back(e);\n                  \
    \      tin_[w] = low[w] = timer++;\n                        component_[w] = root;\n\
    \                        dfs.push_back({w, e});\n                    } else if\
    \ (tin_[w] < tin_[v]) {\n                        pending.push_back(e);\n     \
    \                   low[v] = std::min(low[v], tin_[w]);\n                    }\n\
    \                    continue;\n                }\n\n                tout_[v]\
    \ = timer;\n                dfs.pop_back();\n                if (parent_edge ==\
    \ -1) continue;\n                const int parent = dfs.back().v;\n          \
    \      low[parent] = std::min(low[parent], low[v]);\n                if (low[v]\
    \ < tin_[parent]) continue;\n                cuts_[parent].push_back(v);\n   \
    \             // Use the triggering edge ID as a unique stamp, even with singleton\
    \ blocks.\n                const auto id = blocks_.size();\n                blocks_.emplace_back();\n\
    \                auto& block = blocks_.back();\n                for (int e = -1;\
    \ e != parent_edge;) {\n                    e = pending.back();\n            \
    \        pending.pop_back();\n                    edge_block_[e] = id;\n     \
    \               const auto [a, b] = edges[e];\n                    for (int x\
    \ : {a, b})\n                        if (stamp[x] != parent_edge) {\n        \
    \                    stamp[x] = parent_edge;\n                            block.push_back(x);\n\
    \                        }\n                }\n            }\n        }\n    }\n\
    \n    const std::vector<std::vector<int>>& blocks() const { return blocks_; }\n\
    \    const std::vector<std::size_t>& edge_blocks() const { return edge_block_;\
    \ }\n    int components() const { return components_; }\n\n    bool is_articulation(int\
    \ v) const { check(v); return local_parts(v) > 1; }\n\n    int components_without(int\
    \ v) const { check(v); return components_ - 1 + local_parts(v); }\n\n    bool\
    \ connected_without(int u, int v, int removed) const {\n        check(u); check(v);\
    \ check(removed);\n        if (u == removed || v == removed || component_[u] !=\
    \ component_[v]) return false;\n        return component_[u] != component_[removed]\
    \ || part(u, removed) == part(v, removed);\n    }\n\n    std::vector<std::pair<std::size_t,\
    \ std::size_t>> incidence_edges() const {\n        std::vector<std::pair<std::size_t,\
    \ std::size_t>> out;\n        for (std::size_t i = 0; i < blocks_.size(); ++i)\n\
    \            for (int v : blocks_[i]) out.emplace_back(v, tin_.size() + i);\n\
    \        return out;\n    }\n};\n\n} // namespace eez::daily\n#line 3 \"tests/block_cut_forest.cpp\"\
    \n#include <bit>\n#include <cassert>\n#line 6 \"tests/block_cut_forest.cpp\"\n\
    #include <numeric>\n#include <random>\n#line 11 \"tests/block_cut_forest.cpp\"\
    \n\nusing eez::daily::BlockCutForest;\nusing Edge = std::pair<int, int>;\n\nstatic\
    \ void check(int n, const std::vector<Edge>& edges) {\n    const unsigned all\
    \ = (1U << n) - 1;\n    std::vector<unsigned> adj(n);\n    for (auto [u, v] :\
    \ edges) { adj[u] |= 1U << v; adj[v] |= 1U << u; }\n    const auto reach = [&](unsigned\
    \ mask, int x) {\n        unsigned seen = 0, pending = 1U << x;\n        while\
    \ (pending) {\n            const auto v = std::countr_zero(pending);\n       \
    \     seen |= 1U << v;\n            pending = (pending | (adj[v] & mask)) & ~seen;\n\
    \        }\n        return seen;\n    };\n    const auto connected = [&](unsigned\
    \ mask) {\n        return !mask || reach(mask, std::countr_zero(mask)) == mask;\n\
    \    };\n    std::vector<unsigned> expected;\n    for (unsigned s = all; s; --s)\
    \ {\n        if (!connected(s)) continue;\n        bool block = true;\n      \
    \  for (unsigned t = s; t; t &= t - 1)\n            if (!connected(s ^ (t & -t)))\
    \ { block = false; break; }\n        if (block && std::none_of(expected.begin(),\
    \ expected.end(), [&](unsigned t) {\n            return (s & t) == s;\n      \
    \  })) expected.push_back(s);\n    }\n    const BlockCutForest forest(n, edges);\n\
    \    std::vector<unsigned> actual;\n    for (const auto& b : forest.blocks())\
    \ {\n        unsigned mask = 0;\n        for (int v : b) {\n            assert(0\
    \ <= v && v < n && !(mask & (1U << v)));\n            mask |= 1U << v;\n     \
    \   }\n        actual.push_back(mask);\n    }\n    assert(forest.edge_blocks().size()\
    \ == edges.size());\n    for (std::size_t i = 0; i < edges.size(); ++i) {\n  \
    \      const auto [u, v] = edges[i];\n        const auto id = forest.edge_blocks()[i];\n\
    \        const auto uv = (1U << u) | (1U << v);\n        assert(id < actual.size()\
    \ && (actual[id] & uv) == uv);\n        assert(std::count_if(actual.begin(), actual.end(),\n\
    \                             [&](unsigned b) { return (b & uv) == uv; }) == 1);\n\
    \    }\n    std::sort(actual.begin(), actual.end());\n    std::sort(expected.begin(),\
    \ expected.end());\n    assert(actual == expected);\n\n    const auto parts =\
    \ [&](unsigned mask) {\n        int count = 0;\n        for (unsigned missing\
    \ = mask; missing;) {\n            const auto r = reach(mask, std::countr_zero(missing));\n\
    \            missing &= ~r;\n            ++count;\n        }\n        return count;\n\
    \    };\n    assert(forest.components() == parts(all));\n    for (int x = 0; x\
    \ < n; ++x) {\n        const unsigned mask = all ^ (1U << x);\n        const int\
    \ c = parts(mask);\n        assert(forest.components_without(x) == c && forest.is_articulation(x)\
    \ == (c > parts(all)));\n        for (int u = 0; u < n; ++u)\n            for\
    \ (int v = 0; v < n; ++v) {\n                const bool expected_connected = u\
    \ != x && v != x && (reach(mask, u) & (1U << v));\n                assert(forest.connected_without(u,\
    \ v, x) == expected_connected);\n            }\n    }\n    const auto incidence\
    \ = forest.incidence_edges();\n    std::vector<std::size_t> parent(n + forest.blocks().size());\n\
    \    std::iota(parent.begin(), parent.end(), std::size_t(0));\n    const auto\
    \ find = [&](std::size_t x) { while (parent[x] != x) x = parent[x]; return x;\
    \ };\n    for (auto [u, b] : incidence) {\n        assert(u < static_cast<unsigned>(n)\
    \ && b >= static_cast<unsigned>(n) && b < parent.size());\n        assert(find(u)\
    \ != find(b));\n        parent[find(u)] = find(b);\n    }\n    assert(incidence.size()\
    \ + static_cast<std::size_t>(forest.components()) == parent.size());\n}\n\nint\
    \ main() {\n    std::mt19937 rng(498051);\n    check(0, {});\n    check(1, {});\n\
    \    check(5, {{0, 1}, {0, 1}, {0, 1}, {1, 2}, {2, 0}, {2, 3}});\n    for (int\
    \ t = 0; t < 4600; ++t) {\n        const int n = 1 + rng() % 9;\n        const\
    \ int m = n > 1 ? rng() % 25 : 0;\n        std::vector<Edge> e;\n        for (int\
    \ i = 0; i < m; ++i) {\n            int v = rng() % n, u = rng() % (n - 1);\n\
    \            if (u >= v) ++u;\n            e.emplace_back(v, u);\n        }\n\
    \        check(n, e);\n    }\n    constexpr int n = 500000;\n    std::vector<Edge>\
    \ edges;\n    for (int i = 1; i < n; ++i) edges.emplace_back(i - 1, i);\n    {\n\
    \        const BlockCutForest path(n, edges);\n        assert(path.components()\
    \ == 1 && path.blocks().size() == n - 1);\n        assert(!path.connected_without(0,\
    \ n - 1, n / 2) && path.connected_without(0, 3, 4));\n        assert(path.components_without(n\
    \ - 1) == 1 && path.components_without(n / 2) == 2);\n    }\n    for (auto& e\
    \ : edges) e.first = 0;\n    {\n        const BlockCutForest star(n, edges);\n\
    \        assert(star.components_without(0) == n - 1 && star.is_articulation(0));\n\
    \        assert(!star.connected_without(1, n - 1, 0) && star.connected_without(1,\
    \ n - 1, 2));\n    }\n    bool bad = false;\n    try { (void)BlockCutForest(1,\
    \ std::vector<Edge>{{0, 0}}); }\n    catch (const std::invalid_argument&) { bad\
    \ = true; }\n    assert(bad);\n    bad = false;\n    try { (void)BlockCutForest(1,\
    \ std::vector<Edge>{{0, 1}}); }\n    catch (const std::out_of_range&) { bad =\
    \ true; }\n    assert(bad);\n}\n"
  code: "#include \"../daily/graph/BlockCutForest.hpp\"\n#include <algorithm>\n#include\
    \ <bit>\n#include <cassert>\n#include <cstddef>\n#include <numeric>\n#include\
    \ <random>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\nusing\
    \ eez::daily::BlockCutForest;\nusing Edge = std::pair<int, int>;\n\nstatic void\
    \ check(int n, const std::vector<Edge>& edges) {\n    const unsigned all = (1U\
    \ << n) - 1;\n    std::vector<unsigned> adj(n);\n    for (auto [u, v] : edges)\
    \ { adj[u] |= 1U << v; adj[v] |= 1U << u; }\n    const auto reach = [&](unsigned\
    \ mask, int x) {\n        unsigned seen = 0, pending = 1U << x;\n        while\
    \ (pending) {\n            const auto v = std::countr_zero(pending);\n       \
    \     seen |= 1U << v;\n            pending = (pending | (adj[v] & mask)) & ~seen;\n\
    \        }\n        return seen;\n    };\n    const auto connected = [&](unsigned\
    \ mask) {\n        return !mask || reach(mask, std::countr_zero(mask)) == mask;\n\
    \    };\n    std::vector<unsigned> expected;\n    for (unsigned s = all; s; --s)\
    \ {\n        if (!connected(s)) continue;\n        bool block = true;\n      \
    \  for (unsigned t = s; t; t &= t - 1)\n            if (!connected(s ^ (t & -t)))\
    \ { block = false; break; }\n        if (block && std::none_of(expected.begin(),\
    \ expected.end(), [&](unsigned t) {\n            return (s & t) == s;\n      \
    \  })) expected.push_back(s);\n    }\n    const BlockCutForest forest(n, edges);\n\
    \    std::vector<unsigned> actual;\n    for (const auto& b : forest.blocks())\
    \ {\n        unsigned mask = 0;\n        for (int v : b) {\n            assert(0\
    \ <= v && v < n && !(mask & (1U << v)));\n            mask |= 1U << v;\n     \
    \   }\n        actual.push_back(mask);\n    }\n    assert(forest.edge_blocks().size()\
    \ == edges.size());\n    for (std::size_t i = 0; i < edges.size(); ++i) {\n  \
    \      const auto [u, v] = edges[i];\n        const auto id = forest.edge_blocks()[i];\n\
    \        const auto uv = (1U << u) | (1U << v);\n        assert(id < actual.size()\
    \ && (actual[id] & uv) == uv);\n        assert(std::count_if(actual.begin(), actual.end(),\n\
    \                             [&](unsigned b) { return (b & uv) == uv; }) == 1);\n\
    \    }\n    std::sort(actual.begin(), actual.end());\n    std::sort(expected.begin(),\
    \ expected.end());\n    assert(actual == expected);\n\n    const auto parts =\
    \ [&](unsigned mask) {\n        int count = 0;\n        for (unsigned missing\
    \ = mask; missing;) {\n            const auto r = reach(mask, std::countr_zero(missing));\n\
    \            missing &= ~r;\n            ++count;\n        }\n        return count;\n\
    \    };\n    assert(forest.components() == parts(all));\n    for (int x = 0; x\
    \ < n; ++x) {\n        const unsigned mask = all ^ (1U << x);\n        const int\
    \ c = parts(mask);\n        assert(forest.components_without(x) == c && forest.is_articulation(x)\
    \ == (c > parts(all)));\n        for (int u = 0; u < n; ++u)\n            for\
    \ (int v = 0; v < n; ++v) {\n                const bool expected_connected = u\
    \ != x && v != x && (reach(mask, u) & (1U << v));\n                assert(forest.connected_without(u,\
    \ v, x) == expected_connected);\n            }\n    }\n    const auto incidence\
    \ = forest.incidence_edges();\n    std::vector<std::size_t> parent(n + forest.blocks().size());\n\
    \    std::iota(parent.begin(), parent.end(), std::size_t(0));\n    const auto\
    \ find = [&](std::size_t x) { while (parent[x] != x) x = parent[x]; return x;\
    \ };\n    for (auto [u, b] : incidence) {\n        assert(u < static_cast<unsigned>(n)\
    \ && b >= static_cast<unsigned>(n) && b < parent.size());\n        assert(find(u)\
    \ != find(b));\n        parent[find(u)] = find(b);\n    }\n    assert(incidence.size()\
    \ + static_cast<std::size_t>(forest.components()) == parent.size());\n}\n\nint\
    \ main() {\n    std::mt19937 rng(498051);\n    check(0, {});\n    check(1, {});\n\
    \    check(5, {{0, 1}, {0, 1}, {0, 1}, {1, 2}, {2, 0}, {2, 3}});\n    for (int\
    \ t = 0; t < 4600; ++t) {\n        const int n = 1 + rng() % 9;\n        const\
    \ int m = n > 1 ? rng() % 25 : 0;\n        std::vector<Edge> e;\n        for (int\
    \ i = 0; i < m; ++i) {\n            int v = rng() % n, u = rng() % (n - 1);\n\
    \            if (u >= v) ++u;\n            e.emplace_back(v, u);\n        }\n\
    \        check(n, e);\n    }\n    constexpr int n = 500000;\n    std::vector<Edge>\
    \ edges;\n    for (int i = 1; i < n; ++i) edges.emplace_back(i - 1, i);\n    {\n\
    \        const BlockCutForest path(n, edges);\n        assert(path.components()\
    \ == 1 && path.blocks().size() == n - 1);\n        assert(!path.connected_without(0,\
    \ n - 1, n / 2) && path.connected_without(0, 3, 4));\n        assert(path.components_without(n\
    \ - 1) == 1 && path.components_without(n / 2) == 2);\n    }\n    for (auto& e\
    \ : edges) e.first = 0;\n    {\n        const BlockCutForest star(n, edges);\n\
    \        assert(star.components_without(0) == n - 1 && star.is_articulation(0));\n\
    \        assert(!star.connected_without(1, n - 1, 0) && star.connected_without(1,\
    \ n - 1, 2));\n    }\n    bool bad = false;\n    try { (void)BlockCutForest(1,\
    \ std::vector<Edge>{{0, 0}}); }\n    catch (const std::invalid_argument&) { bad\
    \ = true; }\n    assert(bad);\n    bad = false;\n    try { (void)BlockCutForest(1,\
    \ std::vector<Edge>{{0, 1}}); }\n    catch (const std::out_of_range&) { bad =\
    \ true; }\n    assert(bad);\n}\n"
  dependsOn:
  - daily/graph/BlockCutForest.hpp
  isVerificationFile: false
  path: tests/block_cut_forest.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/block_cut_forest.cpp
layout: document
redirect_from:
- /library/tests/block_cut_forest.cpp
- /library/tests/block_cut_forest.cpp.html
title: tests/block_cut_forest.cpp
---
