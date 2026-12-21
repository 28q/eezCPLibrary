---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/graph/MaxFlow.hpp
    title: "\u6700\u5927\u6D41\u30FB\u6700\u5C0F\u30AB\u30C3\u30C8"
  - icon: ':warning:'
    path: daily/graph/MinimumWeightVertexSeparator.hpp
    title: "\u6700\u5C0F\u91CD\u307F\u9802\u70B9\u5206\u96E2\u96C6\u5408 (MinimumWeightVertexSeparator)"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/graph/MinimumWeightVertexSeparator.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/MinimumWeightVertexSeparator.hpp.html\n\
    #line 2 \"daily/graph/MaxFlow.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/MaxFlow.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <limits>\n#include <queue>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\n\n// Dinic's\
    \ algorithm with an explicit DFS stack.\nclass MaxFlow {\n    struct Arc { int\
    \ to; long long cap; };\n    std::vector<std::vector<std::size_t>> adj_;\n   \
    \ std::vector<Arc> arcs_;\n\n    void check(int v) const {\n        if (v < 0\
    \ || static_cast<std::size_t>(v) >= adj_.size())\n            throw std::out_of_range(\"\
    max-flow vertex\");\n    }\n\npublic:\n    struct Edge { int from, to; long long\
    \ capacity, flow; };\n\n    explicit MaxFlow(int n) {\n        if (n < 0) throw\
    \ std::invalid_argument(\"negative graph size\");\n        adj_.resize(n);\n \
    \   }\n\n    std::size_t add_edge(int u, int v, long long cap) {\n        check(u);\
    \ check(v);\n        if (cap < 0) throw std::invalid_argument(\"negative capacity\"\
    );\n        const auto i = arcs_.size();\n        adj_[u].push_back(i); adj_[v].push_back(i\
    \ + 1);\n        arcs_.push_back({v, cap}); arcs_.push_back({u, 0});\n       \
    \ return i / 2;\n    }\n\n    std::size_t edge_count() const { return arcs_.size()\
    \ / 2; }\n    Edge edge(std::size_t i) const {\n        if (i >= edge_count())\
    \ throw std::out_of_range(\"max-flow edge\");\n        const auto &a = arcs_[2\
    \ * i], &b = arcs_[2 * i + 1];\n        return {b.to, a.to, a.cap + b.cap, b.cap};\n\
    \    }\n\n    // Returns the additional flow, up to limit, in the current residual\
    \ network.\n    long long flow(int s, int t, long long limit = std::numeric_limits<long\
    \ long>::max()) {\n        check(s); check(t);\n        if (s == t || limit <\
    \ 0) throw std::invalid_argument(\"invalid max-flow terminals or limit\");\n \
    \       std::vector<int> level(adj_.size());\n        std::vector<std::size_t>\
    \ next(adj_.size()), path;\n        std::vector<long long> cap;\n        long\
    \ long sent = 0;\n        while (sent < limit) {\n            std::fill(level.begin(),\
    \ level.end(), -1);\n            std::queue<int> q;\n            q.push(s); level[s]\
    \ = 0;\n            while (!q.empty()) {\n                const int u = q.front();\
    \ q.pop();\n                for (auto i : adj_[u]) {\n                    auto\
    \ [v, c] = arcs_[i];\n                    if (c > 0 && level[v] == -1) {\n   \
    \                     level[v] = level[u] + 1;\n                        q.push(v);\n\
    \                    }\n                }\n            }\n            if (level[t]\
    \ == -1) break;\n            std::fill(next.begin(), next.end(), 0);\n       \
    \     while (sent < limit) {\n                path.clear(); cap.clear(); cap.push_back(limit\
    \ - sent);\n                int u = s;\n                while (u != t) {\n   \
    \                 auto& p = next[u];\n                    while (p < adj_[u].size())\
    \ {\n                        auto [v, c] = arcs_[adj_[u][p]];\n              \
    \          if (c > 0 && level[v] == level[u] + 1) break;\n                   \
    \     ++p;\n                    }\n                    if (p == adj_[u].size())\
    \ {\n                        if (path.empty()) break;\n                      \
    \  u = arcs_[path.back() ^ 1].to;\n                        path.pop_back(); cap.pop_back();\n\
    \                        ++next[u];\n                    } else {\n          \
    \              auto i = adj_[u][p];\n                        path.push_back(i);\n\
    \                        cap.push_back(std::min(cap.back(), arcs_[i].cap));\n\
    \                        u = arcs_[i].to;\n                    }\n           \
    \     }\n                if (u != t) break;\n                const auto f = cap.back();\n\
    \                for (auto i : path) {\n                    arcs_[i].cap -= f;\n\
    \                    arcs_[i ^ 1].cap += f;\n                }\n             \
    \   sent += f;\n            }\n        }\n        return sent;\n    }\n\n    //\
    \ Source-side reachability in the current residual graph.\n    std::vector<bool>\
    \ min_cut(int s) const {\n        check(s);\n        std::vector<bool> reachable(adj_.size());\n\
    \        std::queue<int> q;\n        q.push(s); reachable[s] = true;\n       \
    \ while (!q.empty()) {\n            int u = q.front(); q.pop();\n            for\
    \ (auto i : adj_[u]) {\n                auto [v, c] = arcs_[i];\n            \
    \    if (c > 0 && !reachable[v]) {\n                    reachable[v] = true;\n\
    \                    q.push(v);\n                }\n            }\n        }\n\
    \        return reachable;\n    }\n};\n\n} // namespace eez::daily\n#line 6 \"\
    daily/graph/MinimumWeightVertexSeparator.hpp\"\n#include <optional>\n#line 8 \"\
    daily/graph/MinimumWeightVertexSeparator.hpp\"\n#include <span>\n#line 10 \"daily/graph/MinimumWeightVertexSeparator.hpp\"\
    \n#include <utility>\n#line 12 \"daily/graph/MinimumWeightVertexSeparator.hpp\"\
    \n\nnamespace eez::daily {\n\nstruct VertexSeparator {\n    long long cost = 0;\n\
    \    std::vector<int> removed;\n    std::vector<bool> reachable;\n    // Empty\
    \ for feasible instances; otherwise an S-to-T path with protected vertices only.\n\
    \    std::vector<int> protected_path;\n    bool feasible() const { return protected_path.empty();\
    \ }\n};\n\ninline VertexSeparator minimum_weight_vertex_separator(\n    std::span<const\
    \ std::optional<long long>> weights,\n    std::span<const std::pair<int, int>>\
    \ arcs,\n    std::span<const int> sources, std::span<const int> sinks) {\n   \
    \ if (weights.size() > (std::numeric_limits<int>::max() - 2u) / 2u)\n        throw\
    \ std::length_error(\"vertex separator graph too large\");\n    const int n =\
    \ static_cast<int>(weights.size());\n    auto check = [&](int v) {\n        if\
    \ (v < 0 || v >= n) throw std::out_of_range(\"vertex separator endpoint\");\n\
    \    };\n    std::vector<bool> source(n), sink(n), removable(n);\n    for (int\
    \ v : sources) { check(v); source[v] = true; }\n    for (int v : sinks) { check(v);\
    \ sink[v] = true; }\n    for (int v = 0; v < n; ++v) {\n        if (weights[v]\
    \ && *weights[v] < 0)\n            throw std::invalid_argument(\"negative vertex\
    \ separator cost\");\n        removable[v] = weights[v].has_value() && !source[v]\
    \ && !sink[v];\n    }\n    std::vector<std::vector<int>> graph(n);\n    for (auto\
    \ [u, v] : arcs) { check(u); check(v); graph[u].push_back(v); }\n    auto bfs\
    \ = [&](const std::vector<bool>& blocked) {\n        std::vector<int> parent(n,\
    \ -1);\n        std::queue<int> todo;\n        for (int v = 0; v < n; ++v) if\
    \ (source[v]) {\n            parent[v] = v; todo.push(v);\n        }\n       \
    \ while (!todo.empty()) {\n            const int u = todo.front(); todo.pop();\n\
    \            for (int v : graph[u]) if (!blocked[v] && parent[v] == -1) {\n  \
    \              parent[v] = u; todo.push(v);\n            }\n        }\n      \
    \  return parent;\n    };\n    VertexSeparator result;\n    const auto protected_parent\
    \ = bfs(removable);\n    for (int v = 0; v < n; ++v) if (sink[v] && protected_parent[v]\
    \ != -1) {\n        while (true) {\n            result.protected_path.push_back(v);\n\
    \            if (protected_parent[v] == v) break;\n            v = protected_parent[v];\n\
    \        }\n        std::reverse(result.protected_path.begin(), result.protected_path.end());\n\
    \        return result;\n    }\n\n    long long fixed = 1;\n    for (int v = 0;\
    \ v < n; ++v) if (removable[v]) {\n        if (*weights[v] > std::numeric_limits<long\
    \ long>::max() - fixed)\n            throw std::overflow_error(\"sum of removable\
    \ vertex costs too large\");\n        fixed += *weights[v];\n    }\n    MaxFlow\
    \ flow(2 * n + 2);\n    const int s = 2 * n, t = s + 1;\n    for (int v = 0; v\
    \ < n; ++v) {\n        flow.add_edge(2 * v, 2 * v + 1, removable[v] ? *weights[v]\
    \ : fixed);\n        if (source[v]) flow.add_edge(s, 2 * v, fixed);\n        if\
    \ (sink[v]) flow.add_edge(2 * v + 1, t, fixed);\n    }\n    for (auto [u, v] :\
    \ arcs) if (u != v) flow.add_edge(2 * u + 1, 2 * v, fixed);\n    result.cost =\
    \ flow.flow(s, t, fixed);\n    const auto side = flow.min_cut(s);\n    std::vector<bool>\
    \ removed(n);\n    for (int v = 0; v < n; ++v) if (removable[v] && side[2*v] &&\
    \ !side[2*v+1]) {\n        removed[v] = true;\n        result.removed.push_back(v);\n\
    \    }\n    const auto parent = bfs(removed);\n    result.reachable.resize(n);\n\
    \    for (int v = 0; v < n; ++v) result.reachable[v] = parent[v] != -1;\n    return\
    \ result;\n}\n\n} // namespace eez::daily\n#line 2 \"tests/daily_minimum_weight_vertex_separator.cpp\"\
    \n#include <cassert>\n#include <random>\n\nusing namespace eez::daily;\nusing\
    \ Weights = std::vector<std::optional<long long>>;\nusing Edges = std::vector<std::pair<int,int>>;\n\
    \nint main() {\n    std::mt19937 rng(309247);\n    for (int trial = 0; trial <\
    \ 5100; ++trial) {\n        int n = rng()%9, sources = 0, sinks = 0, removable\
    \ = 0;\n        Weights weights(n);\n        Edges arcs;\n        std::vector<int>\
    \ start, stop;\n        for (int i = 0; i < n; ++i) {\n            if (rng()%4\
    \ == 0) { sources |= 1<<i; start.push_back(i); }\n            if (rng()%4 == 0)\
    \ { sinks |= 1<<i; stop.push_back(i); }\n            if (rng()%4 != 0) weights[i]\
    \ = rng()%12;\n            if (weights[i] && !((sources|sinks)>>i&1)) removable\
    \ |= 1<<i;\n        }\n        for (int j = n ? rng()%32 : 0; j; --j) arcs.emplace_back(rng()%n,rng()%n);\n\
    \        auto reach = [&](int mask) {\n            int reached = sources;\n  \
    \          for (int j = 0; j < n; ++j)\n                for (auto [u,v] : arcs)\n\
    \                    if ((reached>>u&1) && !(mask>>v&1)) reached |= 1<<v;\n  \
    \          return reached;\n        };\n        long long best = 999;\n      \
    \  for (int mask = removable; ; mask = (mask-1)&removable) {\n            if (!(reach(mask)&sinks))\
    \ {\n                long long price = 0;\n                for (int i = 0; i <\
    \ n; ++i) if (mask>>i&1) price += *weights[i];\n                best = std::min(best,price);\n\
    \            }\n            if (mask == 0) break;\n        }\n        const auto\
    \ got = minimum_weight_vertex_separator(weights, arcs, start, stop);\n       \
    \ assert(got.feasible() == (best < 999));\n        if (got.feasible()) {\n   \
    \         assert(got.cost == best);\n            int mask = 0;\n            long\
    \ long cost = 0;\n            for (int v : got.removed) {\n                assert((removable>>v&1)\
    \ && !(mask>>v&1));\n                mask |= 1<<v; cost += *weights[v];\n    \
    \        }\n            assert(cost == best && !(reach(mask)&sinks));\n      \
    \      for (int v = 0; v < n; ++v) assert(got.reachable[v] == bool(reach(mask)>>v&1));\n\
    \        } else {\n            assert(got.reachable.empty() && got.removed.empty());\n\
    \            const auto& p = got.protected_path;\n            assert((sources>>p.front()&1)\
    \ && (sinks>>p.back()&1));\n            for (int v : p) assert(!(removable>>v&1));\n\
    \            for (std::size_t i = 1; i < p.size(); ++i)\n                assert(std::find(arcs.begin(),arcs.end(),std::pair{p[i-1],p[i]})\
    \ != arcs.end());\n        }\n    }\n    constexpr int n = 140000;\n    Edges\
    \ chain;\n    Weights costs(n, 4);\n    for (int i = 1; i < n; ++i) chain.emplace_back(i-1,i);\n\
    \    costs[n/2] = 1;\n    const std::vector<int> s{0}, t{n-1};\n    const auto\
    \ a = minimum_weight_vertex_separator(costs,chain,s,t);\n    assert(a.cost ==\
    \ 1 && a.removed == std::vector{n/2} && a.reachable[n/2-1] && !a.reachable[n/2]);\n\
    \    const Edges p{ {0,1}, {1,2} };\n    const std::vector<int> t2{2};\n    const\
    \ auto max = std::numeric_limits<long long>::max();\n    assert(minimum_weight_vertex_separator(Weights{0,max-1,0},p,s,t2).cost\
    \ == max-1);\n    try {\n        (void)minimum_weight_vertex_separator(Weights{0,max,0},p,s,t2);\n\
    \        assert(false);\n    } catch (const std::overflow_error&) {}\n}\n"
  code: "#include \"../daily/graph/MinimumWeightVertexSeparator.hpp\"\n#include <cassert>\n\
    #include <random>\n\nusing namespace eez::daily;\nusing Weights = std::vector<std::optional<long\
    \ long>>;\nusing Edges = std::vector<std::pair<int,int>>;\n\nint main() {\n  \
    \  std::mt19937 rng(309247);\n    for (int trial = 0; trial < 5100; ++trial) {\n\
    \        int n = rng()%9, sources = 0, sinks = 0, removable = 0;\n        Weights\
    \ weights(n);\n        Edges arcs;\n        std::vector<int> start, stop;\n  \
    \      for (int i = 0; i < n; ++i) {\n            if (rng()%4 == 0) { sources\
    \ |= 1<<i; start.push_back(i); }\n            if (rng()%4 == 0) { sinks |= 1<<i;\
    \ stop.push_back(i); }\n            if (rng()%4 != 0) weights[i] = rng()%12;\n\
    \            if (weights[i] && !((sources|sinks)>>i&1)) removable |= 1<<i;\n \
    \       }\n        for (int j = n ? rng()%32 : 0; j; --j) arcs.emplace_back(rng()%n,rng()%n);\n\
    \        auto reach = [&](int mask) {\n            int reached = sources;\n  \
    \          for (int j = 0; j < n; ++j)\n                for (auto [u,v] : arcs)\n\
    \                    if ((reached>>u&1) && !(mask>>v&1)) reached |= 1<<v;\n  \
    \          return reached;\n        };\n        long long best = 999;\n      \
    \  for (int mask = removable; ; mask = (mask-1)&removable) {\n            if (!(reach(mask)&sinks))\
    \ {\n                long long price = 0;\n                for (int i = 0; i <\
    \ n; ++i) if (mask>>i&1) price += *weights[i];\n                best = std::min(best,price);\n\
    \            }\n            if (mask == 0) break;\n        }\n        const auto\
    \ got = minimum_weight_vertex_separator(weights, arcs, start, stop);\n       \
    \ assert(got.feasible() == (best < 999));\n        if (got.feasible()) {\n   \
    \         assert(got.cost == best);\n            int mask = 0;\n            long\
    \ long cost = 0;\n            for (int v : got.removed) {\n                assert((removable>>v&1)\
    \ && !(mask>>v&1));\n                mask |= 1<<v; cost += *weights[v];\n    \
    \        }\n            assert(cost == best && !(reach(mask)&sinks));\n      \
    \      for (int v = 0; v < n; ++v) assert(got.reachable[v] == bool(reach(mask)>>v&1));\n\
    \        } else {\n            assert(got.reachable.empty() && got.removed.empty());\n\
    \            const auto& p = got.protected_path;\n            assert((sources>>p.front()&1)\
    \ && (sinks>>p.back()&1));\n            for (int v : p) assert(!(removable>>v&1));\n\
    \            for (std::size_t i = 1; i < p.size(); ++i)\n                assert(std::find(arcs.begin(),arcs.end(),std::pair{p[i-1],p[i]})\
    \ != arcs.end());\n        }\n    }\n    constexpr int n = 140000;\n    Edges\
    \ chain;\n    Weights costs(n, 4);\n    for (int i = 1; i < n; ++i) chain.emplace_back(i-1,i);\n\
    \    costs[n/2] = 1;\n    const std::vector<int> s{0}, t{n-1};\n    const auto\
    \ a = minimum_weight_vertex_separator(costs,chain,s,t);\n    assert(a.cost ==\
    \ 1 && a.removed == std::vector{n/2} && a.reachable[n/2-1] && !a.reachable[n/2]);\n\
    \    const Edges p{ {0,1}, {1,2} };\n    const std::vector<int> t2{2};\n    const\
    \ auto max = std::numeric_limits<long long>::max();\n    assert(minimum_weight_vertex_separator(Weights{0,max-1,0},p,s,t2).cost\
    \ == max-1);\n    try {\n        (void)minimum_weight_vertex_separator(Weights{0,max,0},p,s,t2);\n\
    \        assert(false);\n    } catch (const std::overflow_error&) {}\n}\n"
  dependsOn:
  - daily/graph/MinimumWeightVertexSeparator.hpp
  - daily/graph/MaxFlow.hpp
  isVerificationFile: false
  path: tests/daily_minimum_weight_vertex_separator.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_minimum_weight_vertex_separator.cpp
layout: document
redirect_from:
- /library/tests/daily_minimum_weight_vertex_separator.cpp
- /library/tests/daily_minimum_weight_vertex_separator.cpp.html
title: tests/daily_minimum_weight_vertex_separator.cpp
---
