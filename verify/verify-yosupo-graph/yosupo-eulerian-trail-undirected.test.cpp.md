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
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://judge.yosupo.jp/problem/eulerian_trail_undirected
    links:
    - https://judge.yosupo.jp/problem/eulerian_trail_undirected
  bundledCode: "#line 1 \"verify/verify-yosupo-graph/yosupo-eulerian-trail-undirected.test.cpp\"\
    \n#define PROBLEM \"https://judge.yosupo.jp/problem/eulerian_trail_undirected\"\
    \n#line 2 \"daily/graph/EulerTrailCover.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/EulerTrailCover.hpp.html\n\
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
    }\n\n} // namespace eez::daily\n#line 3 \"verify/verify-yosupo-graph/yosupo-eulerian-trail-undirected.test.cpp\"\
    \n#include <iostream>\n#line 6 \"verify/verify-yosupo-graph/yosupo-eulerian-trail-undirected.test.cpp\"\
    \n\nint main() {\n    std::ios::sync_with_stdio(false);\n    std::cin.tie(nullptr);\n\
    \    int t;\n    if (!(std::cin >> t)) return 0;\n    while (t--) {\n        int\
    \ n, m;\n        std::cin >> n >> m;\n        std::vector<std::pair<int, int>>\
    \ edges(m);\n        for (auto& [u, v] : edges) std::cin >> u >> v;\n        const\
    \ auto cover = eez::daily::minimum_euler_trail_cover(n, edges, eez::daily::EulerGraph::undirected);\n\
    \        if (cover.empty()) {\n            std::cout << \"Yes\\n0\\n\\n\";\n \
    \       } else if (cover.size() != 1) {\n            std::cout << \"No\\n\";\n\
    \        } else {\n            std::cout << \"Yes\\n\";\n            auto emit\
    \ = [](const auto& seq) {\n                for (std::size_t i = 0; i < seq.size();\
    \ ++i)\n                    std::cout << seq[i] << (i + 1 == seq.size() ? '\\\
    n' : ' ');\n            };\n            emit(cover[0].vertices);\n           \
    \ emit(cover[0].edges);\n        }\n    }\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/eulerian_trail_undirected\"\
    \n#include \"../../daily/graph/EulerTrailCover.hpp\"\n#include <iostream>\n#include\
    \ <utility>\n#include <vector>\n\nint main() {\n    std::ios::sync_with_stdio(false);\n\
    \    std::cin.tie(nullptr);\n    int t;\n    if (!(std::cin >> t)) return 0;\n\
    \    while (t--) {\n        int n, m;\n        std::cin >> n >> m;\n        std::vector<std::pair<int,\
    \ int>> edges(m);\n        for (auto& [u, v] : edges) std::cin >> u >> v;\n  \
    \      const auto cover = eez::daily::minimum_euler_trail_cover(n, edges, eez::daily::EulerGraph::undirected);\n\
    \        if (cover.empty()) {\n            std::cout << \"Yes\\n0\\n\\n\";\n \
    \       } else if (cover.size() != 1) {\n            std::cout << \"No\\n\";\n\
    \        } else {\n            std::cout << \"Yes\\n\";\n            auto emit\
    \ = [](const auto& seq) {\n                for (std::size_t i = 0; i < seq.size();\
    \ ++i)\n                    std::cout << seq[i] << (i + 1 == seq.size() ? '\\\
    n' : ' ');\n            };\n            emit(cover[0].vertices);\n           \
    \ emit(cover[0].edges);\n        }\n    }\n}\n"
  dependsOn:
  - daily/graph/EulerTrailCover.hpp
  isVerificationFile: true
  path: verify/verify-yosupo-graph/yosupo-eulerian-trail-undirected.test.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/verify-yosupo-graph/yosupo-eulerian-trail-undirected.test.cpp
layout: document
redirect_from:
- /verify/verify/verify-yosupo-graph/yosupo-eulerian-trail-undirected.test.cpp
- /verify/verify/verify-yosupo-graph/yosupo-eulerian-trail-undirected.test.cpp.html
title: verify/verify-yosupo-graph/yosupo-eulerian-trail-undirected.test.cpp
---
