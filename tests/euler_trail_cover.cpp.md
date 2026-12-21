---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/graph/EulerTrailCover.hpp
    title: "\u8FBA\u3092\u5168\u3066\u901A\u308B\u30C8\u30EC\u30A4\u30EB\u3078\u306E\
      \u6700\u5C0F\u5206\u89E3"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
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
    }\n\n} // namespace eez::daily\n#line 2 \"tests/euler_trail_cover.cpp\"\n#include\
    \ <algorithm>\n#include <cassert>\n#line 5 \"tests/euler_trail_cover.cpp\"\n#include\
    \ <random>\n#line 9 \"tests/euler_trail_cover.cpp\"\n\nusing namespace eez::daily;\n\
    using Edge = std::pair<int, int>;\n\nstatic int brute(int n, const std::vector<Edge>&\
    \ edges, bool directed) {\n    const int states = 1 << edges.size();\n    std::vector<unsigned>\
    \ endpoint(states);\n    endpoint[0] = (1U << n) - 1;\n    for (int mask = 0;\
    \ mask < states; ++mask)\n        for (unsigned i = 0; i < edges.size(); ++i)\
    \ {\n            if (mask & (1 << i)) continue;\n            const auto [a, b]\
    \ = edges[i];\n            if (endpoint[mask] & (1U << a)) endpoint[mask | (1\
    \ << i)] |= 1U << b;\n            if (!directed && (endpoint[mask] & (1U << b)))\
    \ endpoint[mask | (1 << i)] |= 1U << a;\n        }\n    std::vector<int> dp(states,\
    \ 100);\n    dp[0] = 0;\n    for (int s = 1; s < states; ++s)\n        for (int\
    \ t = s; t; t = (t - 1) & s)\n            if (endpoint[t]) dp[s] = std::min(dp[s],\
    \ 1 + dp[s ^ t]);\n    return dp.back();\n}\n\nstatic std::size_t certify(int\
    \ n, const std::vector<Edge>& edges, bool directed) {\n    const auto graph =\
    \ directed ? EulerGraph::directed : EulerGraph::undirected;\n    const auto cover\
    \ = minimum_euler_trail_cover(n, edges, graph);\n    std::vector<bool> seen(edges.size());\n\
    \    for (const auto& t : cover) {\n        assert(!t.edges.empty() && t.vertices.size()\
    \ == 1 + t.edges.size());\n        for (std::size_t j = 0; j < t.edges.size();\
    \ ++j) {\n            const auto id = t.edges[j];\n            assert(id < edges.size()\
    \ && !seen[id]);\n            seen[id] = true;\n            const Edge e{t.vertices[j],\
    \ t.vertices[j + 1]};\n            assert(e == edges[id] || (!directed && e ==\
    \ Edge(edges[id].second, edges[id].first)));\n        }\n    }\n    assert(std::all_of(seen.begin(),\
    \ seen.end(), [](bool b) { return b; }));\n    return cover.size();\n}\n\nint\
    \ main() {\n    std::mt19937 rng(118127);\n    for (bool directed : {true, false})\
    \ {\n        assert(certify(0, {}, directed) == 0);\n        assert(certify(5,\
    \ {}, directed) == 0);\n        assert(certify(4, {{0, 0}, {1, 2}, {1, 2}, {2,\
    \ 1}}, directed) == 2);\n        for (int i = 0; i < 5500; ++i) {\n          \
    \  const int n = 1 + rng() % 6;\n            const unsigned m = rng() % 10;\n\
    \            std::vector<Edge> e;\n            for (unsigned j = 0; j < m; ++j)\
    \ {\n                const auto a = rng() % n, b = rng() % n;\n              \
    \  e.emplace_back(a, b);\n            }\n            assert(certify(n, e, directed)\
    \ == static_cast<std::size_t>(brute(n, e, directed)));\n        }\n        constexpr\
    \ int n = 200001;\n        std::vector<Edge> e;\n        for (int v = 1; v < n;\
    \ ++v) e.emplace_back(v - 1, v);\n        assert(certify(n, e, directed) == 1);\n\
    \        for (auto& edge : e) edge.first = 0;\n        assert(certify(n, e, directed)\
    \ == (directed ? n - 1U : (n - 1U) / 2));\n    }\n    bool bad = false;\n    try\
    \ { (void)minimum_euler_trail_cover(-1, {}, EulerGraph::directed); }\n    catch\
    \ (const std::invalid_argument&) { bad = true; }\n    assert(bad);\n    bad =\
    \ false;\n    try { (void)minimum_euler_trail_cover(1, std::vector<Edge>{{0, 1}},\
    \ EulerGraph::undirected); }\n    catch (const std::out_of_range&) { bad = true;\
    \ }\n    assert(bad);\n}\n"
  code: "#include \"../daily/graph/EulerTrailCover.hpp\"\n#include <algorithm>\n#include\
    \ <cassert>\n#include <cstddef>\n#include <random>\n#include <stdexcept>\n#include\
    \ <utility>\n#include <vector>\n\nusing namespace eez::daily;\nusing Edge = std::pair<int,\
    \ int>;\n\nstatic int brute(int n, const std::vector<Edge>& edges, bool directed)\
    \ {\n    const int states = 1 << edges.size();\n    std::vector<unsigned> endpoint(states);\n\
    \    endpoint[0] = (1U << n) - 1;\n    for (int mask = 0; mask < states; ++mask)\n\
    \        for (unsigned i = 0; i < edges.size(); ++i) {\n            if (mask &\
    \ (1 << i)) continue;\n            const auto [a, b] = edges[i];\n           \
    \ if (endpoint[mask] & (1U << a)) endpoint[mask | (1 << i)] |= 1U << b;\n    \
    \        if (!directed && (endpoint[mask] & (1U << b))) endpoint[mask | (1 <<\
    \ i)] |= 1U << a;\n        }\n    std::vector<int> dp(states, 100);\n    dp[0]\
    \ = 0;\n    for (int s = 1; s < states; ++s)\n        for (int t = s; t; t = (t\
    \ - 1) & s)\n            if (endpoint[t]) dp[s] = std::min(dp[s], 1 + dp[s ^ t]);\n\
    \    return dp.back();\n}\n\nstatic std::size_t certify(int n, const std::vector<Edge>&\
    \ edges, bool directed) {\n    const auto graph = directed ? EulerGraph::directed\
    \ : EulerGraph::undirected;\n    const auto cover = minimum_euler_trail_cover(n,\
    \ edges, graph);\n    std::vector<bool> seen(edges.size());\n    for (const auto&\
    \ t : cover) {\n        assert(!t.edges.empty() && t.vertices.size() == 1 + t.edges.size());\n\
    \        for (std::size_t j = 0; j < t.edges.size(); ++j) {\n            const\
    \ auto id = t.edges[j];\n            assert(id < edges.size() && !seen[id]);\n\
    \            seen[id] = true;\n            const Edge e{t.vertices[j], t.vertices[j\
    \ + 1]};\n            assert(e == edges[id] || (!directed && e == Edge(edges[id].second,\
    \ edges[id].first)));\n        }\n    }\n    assert(std::all_of(seen.begin(),\
    \ seen.end(), [](bool b) { return b; }));\n    return cover.size();\n}\n\nint\
    \ main() {\n    std::mt19937 rng(118127);\n    for (bool directed : {true, false})\
    \ {\n        assert(certify(0, {}, directed) == 0);\n        assert(certify(5,\
    \ {}, directed) == 0);\n        assert(certify(4, {{0, 0}, {1, 2}, {1, 2}, {2,\
    \ 1}}, directed) == 2);\n        for (int i = 0; i < 5500; ++i) {\n          \
    \  const int n = 1 + rng() % 6;\n            const unsigned m = rng() % 10;\n\
    \            std::vector<Edge> e;\n            for (unsigned j = 0; j < m; ++j)\
    \ {\n                const auto a = rng() % n, b = rng() % n;\n              \
    \  e.emplace_back(a, b);\n            }\n            assert(certify(n, e, directed)\
    \ == static_cast<std::size_t>(brute(n, e, directed)));\n        }\n        constexpr\
    \ int n = 200001;\n        std::vector<Edge> e;\n        for (int v = 1; v < n;\
    \ ++v) e.emplace_back(v - 1, v);\n        assert(certify(n, e, directed) == 1);\n\
    \        for (auto& edge : e) edge.first = 0;\n        assert(certify(n, e, directed)\
    \ == (directed ? n - 1U : (n - 1U) / 2));\n    }\n    bool bad = false;\n    try\
    \ { (void)minimum_euler_trail_cover(-1, {}, EulerGraph::directed); }\n    catch\
    \ (const std::invalid_argument&) { bad = true; }\n    assert(bad);\n    bad =\
    \ false;\n    try { (void)minimum_euler_trail_cover(1, std::vector<Edge>{{0, 1}},\
    \ EulerGraph::undirected); }\n    catch (const std::out_of_range&) { bad = true;\
    \ }\n    assert(bad);\n}\n"
  dependsOn:
  - daily/graph/EulerTrailCover.hpp
  isVerificationFile: false
  path: tests/euler_trail_cover.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/euler_trail_cover.cpp
layout: document
redirect_from:
- /library/tests/euler_trail_cover.cpp
- /library/tests/euler_trail_cover.cpp.html
title: tests/euler_trail_cover.cpp
---
