---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/graph/CertifiedMinimumMeanCycle.hpp
    title: "\u6700\u5C0F\u5E73\u5747\u6709\u5411\u30B5\u30A4\u30AF\u30EB\u3068\u6700\
      \u9069\u6027\u8A3C\u660E"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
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
    \ has no tight witness\");\n}\n\n} // namespace eez::daily\n#line 2 \"verify/custom/certified_minimum_mean_cycle.cpp\"\
    \n\n#line 4 \"verify/custom/certified_minimum_mean_cycle.cpp\"\n#include <iostream>\n\
    #include <string>\n\nstatic std::string decimal(__int128 x) {\n    const bool\
    \ negative = x < 0;\n    auto v = static_cast<__uint128_t>(x);\n    if (negative)\
    \ v = -v;\n    std::string s;\n    do {\n        s.push_back(static_cast<char>('0'\
    \ + v % 10));\n        v /= 10;\n    } while (v);\n    if (negative) s.push_back('-');\n\
    \    std::reverse(s.begin(), s.end());\n    return s;\n}\n\nint main() {\n   \
    \ std::ios::sync_with_stdio(false);\n    std::cin.tie(nullptr);\n    int n, m;\n\
    \    while (std::cin >> n >> m) {\n        if (n < 0 || m < 0) return 1;\n   \
    \     std::vector<eez::daily::MeanCycleEdge> edges(m);\n        for (auto& [u,v,w]\
    \ : edges) if (!(std::cin >> u >> v >> w)) return 1;\n        const auto ans =\
    \ eez::daily::certified_minimum_mean_cycle(n, edges);\n        if (!ans) {\n \
    \           std::cout << \"acyclic\\n\";\n            continue;\n        }\n \
    \       std::cout << decimal(ans->numerator) << ' ' << ans->denominator << ' '\
    \ << ans->cycle.size();\n        for (int e : ans->cycle) std::cout << ' ' <<\
    \ e;\n        for (auto x : ans->potential) std::cout << ' ' << decimal(x);\n\
    \        std::cout << '\\n';\n    }\n}\n"
  code: "#include \"../../daily/graph/CertifiedMinimumMeanCycle.hpp\"\n\n#include\
    \ <algorithm>\n#include <iostream>\n#include <string>\n\nstatic std::string decimal(__int128\
    \ x) {\n    const bool negative = x < 0;\n    auto v = static_cast<__uint128_t>(x);\n\
    \    if (negative) v = -v;\n    std::string s;\n    do {\n        s.push_back(static_cast<char>('0'\
    \ + v % 10));\n        v /= 10;\n    } while (v);\n    if (negative) s.push_back('-');\n\
    \    std::reverse(s.begin(), s.end());\n    return s;\n}\n\nint main() {\n   \
    \ std::ios::sync_with_stdio(false);\n    std::cin.tie(nullptr);\n    int n, m;\n\
    \    while (std::cin >> n >> m) {\n        if (n < 0 || m < 0) return 1;\n   \
    \     std::vector<eez::daily::MeanCycleEdge> edges(m);\n        for (auto& [u,v,w]\
    \ : edges) if (!(std::cin >> u >> v >> w)) return 1;\n        const auto ans =\
    \ eez::daily::certified_minimum_mean_cycle(n, edges);\n        if (!ans) {\n \
    \           std::cout << \"acyclic\\n\";\n            continue;\n        }\n \
    \       std::cout << decimal(ans->numerator) << ' ' << ans->denominator << ' '\
    \ << ans->cycle.size();\n        for (int e : ans->cycle) std::cout << ' ' <<\
    \ e;\n        for (auto x : ans->potential) std::cout << ' ' << decimal(x);\n\
    \        std::cout << '\\n';\n    }\n}\n"
  dependsOn:
  - daily/graph/CertifiedMinimumMeanCycle.hpp
  isVerificationFile: false
  path: verify/custom/certified_minimum_mean_cycle.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: verify/custom/certified_minimum_mean_cycle.cpp
layout: document
redirect_from:
- /library/verify/custom/certified_minimum_mean_cycle.cpp
- /library/verify/custom/certified_minimum_mean_cycle.cpp.html
title: verify/custom/certified_minimum_mean_cycle.cpp
---
