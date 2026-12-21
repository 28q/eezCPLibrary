---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/tree/TreeTerminalMulticut.hpp
    title: "\u68EE\u306E\u30E9\u30D9\u30EB\u4ED8\u304D\u7AEF\u70B9\u3092\u5206\u96E2\
      \u3059\u308B\u6700\u5C0F\u8FBA\u30AB\u30C3\u30C8 (TreeTerminalMulticut)"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/tree/TreeTerminalMulticut.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/tree/TreeTerminalMulticut.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <limits>\n#include <map>\n\
    #include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n\nstruct TerminalMulticutEdge { int u, v; long long\
    \ cost; };\nstruct TerminalMulticut { long long cost = 0; std::vector<std::size_t>\
    \ removed_edges; };\n\n// A label of -1 denotes a nonterminal. Terminals of one\
    \ label need not be connected.\ninline TerminalMulticut minimum_tree_terminal_multicut(\n\
    \    std::span<const int> labels, std::span<const TerminalMulticutEdge> edges)\
    \ {\n    if (labels.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()))\n\
    \        throw std::length_error(\"tree terminal multicut too large\");\n    const\
    \ int n = static_cast<int>(labels.size());\n    const long long inf = std::numeric_limits<long\
    \ long>::max();\n    long long total = 0;\n    std::vector<std::vector<std::pair<int,std::size_t>>>\
    \ neighbors(n);\n    for (std::size_t e = 0; e < edges.size(); ++e) {\n      \
    \  const auto [u,v,w] = edges[e];\n        if (u < 0 || u >= n || v < 0 || v >=\
    \ n)\n            throw std::out_of_range(\"tree terminal multicut endpoint\"\
    );\n        if (w < 0) throw std::invalid_argument(\"negative tree terminal multicut\
    \ cost\");\n        if (w >= inf - total) throw std::overflow_error(\"tree terminal\
    \ multicut cost sum\");\n        total += w;\n        neighbors[u].emplace_back(v,e);\n\
    \        neighbors[v].emplace_back(u,e);\n    }\n    std::map<int,int> distinct;\n\
    \    std::vector<int> label(n,-1), parent(n,-2), order, roots;\n    for (int v\
    \ = 0; v < n; ++v) {\n        const int x = labels[v];\n        if (x < -1) throw\
    \ std::invalid_argument(\"invalid tree terminal multicut label\");\n        if\
    \ (x >= 0) label[v] = distinct.try_emplace(x,static_cast<int>(distinct.size())).first->second;\n\
    \    }\n    const int k = static_cast<int>(std::max<std::size_t>(1,distinct.size()));\n\
    \    const auto width = static_cast<std::size_t>(k);\n    if (labels.size() >\
    \ std::vector<long long>().max_size()/width)\n        throw std::length_error(\"\
    tree terminal multicut table too large\");\n    std::vector<std::size_t> incoming(n,edges.size());\n\
    \    for (int root = 0; root < n; ++root) if (parent[root] == -2) {\n        parent[root]\
    \ = -1;\n        roots.push_back(root);\n        std::size_t i = order.size();\n\
    \        order.push_back(root);\n        while (i < order.size()) {\n        \
    \    const int u = order[i++];\n            for (auto [v,e] : neighbors[u]) if\
    \ (e != incoming[u]) {\n                if (parent[v] != -2) throw std::invalid_argument(\"\
    expected a forest\");\n                parent[v] = u;\n                incoming[v]\
    \ = e;\n                order.push_back(v);\n            }\n        }\n    }\n\
    \n    std::vector<long long> table(labels.size()*width), best(n);\n    std::vector<int>\
    \ best_label(n), chosen(n);\n    auto dp = [&](int u,int c) -> long long& { return\
    \ table[static_cast<std::size_t>(u)*width+c]; };\n    for (auto it = order.rbegin();\
    \ it != order.rend(); ++it) {\n        const int u = *it;\n        best[u] = inf;\n\
    \        for (int c = 0; c < k; ++c) {\n            long long value = label[u]\
    \ >= 0 && c != label[u] ? inf : 0;\n            if (value != inf) for (auto [v,e]\
    \ : neighbors[u]) if (parent[v] == u)\n                value += std::min(dp(v,c),best[v]+edges[e].cost);\n\
    \            dp(u,c) = value;\n            if (value < best[u]) { best[u] = value;\
    \ best_label[u] = c; }\n        }\n    }\n\n    TerminalMulticut answer;\n   \
    \ for (int v : roots) { answer.cost += best[v]; chosen[v] = best_label[v]; }\n\
    \    for (int v : order) if (parent[v] != -1) {\n        const int c = chosen[parent[v]];\n\
    \        const auto e = incoming[v];\n        if (dp(v,c) > best[v]+edges[e].cost)\
    \ {\n            chosen[v] = best_label[v];\n            answer.removed_edges.push_back(e);\n\
    \        } else {\n            chosen[v] = c;\n        }\n    }\n    return answer;\n\
    }\n\n} // namespace eez::daily\n#line 2 \"tests/daily_tree_terminal_multicut.cpp\"\
    \n#include <cassert>\n#include <random>\n\nusing namespace eez::daily;\nint main()\
    \ {\n    std::mt19937 rng(90848);\n    for (int trial = 0; trial < 5400; ++trial)\
    \ {\n        int n = rng()%12;\n        std::vector<int> labels(n);\n        std::vector<TerminalMulticutEdge>\
    \ edges;\n        for (int u = 0; u < n; ++u) {\n            labels[u] = static_cast<int>(rng()%5)-1;\n\
    \            if (u && rng()%6) edges.push_back({u,static_cast<int>(rng()%u),static_cast<long\
    \ long>(rng()%20)});\n        }\n        std::shuffle(edges.begin(),edges.end(),rng);\n\
    \        auto evaluate = [&](int cut) -> long long {\n            long long sum\
    \ = 0;\n            std::vector<std::vector<int>> g(n);\n            for (std::size_t\
    \ e = 0; e < edges.size(); ++e) {\n                auto [u,v,w] = edges[e];\n\
    \                if (cut>>e&1) sum += w;\n                else { g[u].push_back(v);\
    \ g[v].push_back(u); }\n            }\n            std::vector<bool> seen(n);\n\
    \            for (int v = 0; v < n; ++v) if (!seen[v]) {\n                int\
    \ known = -1;\n                std::vector<int> todo{v}; seen[v] = true;\n   \
    \             while (!todo.empty()) {\n                    int u = todo.back();\
    \ todo.pop_back();\n                    if (labels[u] >= 0) {\n              \
    \          if (known >= 0 && known != labels[u]) return -1;\n                \
    \        known = labels[u];\n                    }\n                    for (int\
    \ w : g[u]) if (!seen[w]) { seen[w] = true; todo.push_back(w); }\n           \
    \     }\n            }\n            return sum;\n        };\n        long long\
    \ best = 999;\n        for (int cut = 0; cut < (1<<edges.size()); ++cut) {\n \
    \           const auto v = evaluate(cut);\n            if (v >= 0) best = std::min(best,v);\n\
    \        }\n        const auto a = minimum_tree_terminal_multicut(labels,edges);\n\
    \        int mask = 0;\n        for (auto e : a.removed_edges) {\n           \
    \ assert(e < edges.size() && !(mask>>e&1));\n            mask |= 1<<e;\n     \
    \   }\n        assert(a.cost == best && evaluate(mask) == best);\n    }\n    constexpr\
    \ int n = 170001;\n    std::vector<int> label(n,-1);\n    label[0] = 23; label[n-1]\
    \ = 900;\n    std::vector<TerminalMulticutEdge> chain;\n    for (int i = 1; i\
    \ < n; ++i) chain.push_back({i-1,i,i == n/2 ? 1 : 15});\n    const auto a = minimum_tree_terminal_multicut(label,chain);\n\
    \    assert(a.cost == 1 && a.removed_edges == std::vector<std::size_t>{n/2-1});\n\
    \    const auto max = std::numeric_limits<long long>::max();\n    const std::vector<int>\
    \ colors{0,1};\n    assert(minimum_tree_terminal_multicut(colors,std::vector<TerminalMulticutEdge>{\
    \ {0,1,max-1} }).cost == max-1);\n    try {\n        (void)minimum_tree_terminal_multicut(colors,std::vector<TerminalMulticutEdge>{\
    \ {0,1,1}, {1,0,1} });\n        assert(false);\n    } catch (const std::invalid_argument&)\
    \ {}\n}\n"
  code: "#include \"../daily/tree/TreeTerminalMulticut.hpp\"\n#include <cassert>\n\
    #include <random>\n\nusing namespace eez::daily;\nint main() {\n    std::mt19937\
    \ rng(90848);\n    for (int trial = 0; trial < 5400; ++trial) {\n        int n\
    \ = rng()%12;\n        std::vector<int> labels(n);\n        std::vector<TerminalMulticutEdge>\
    \ edges;\n        for (int u = 0; u < n; ++u) {\n            labels[u] = static_cast<int>(rng()%5)-1;\n\
    \            if (u && rng()%6) edges.push_back({u,static_cast<int>(rng()%u),static_cast<long\
    \ long>(rng()%20)});\n        }\n        std::shuffle(edges.begin(),edges.end(),rng);\n\
    \        auto evaluate = [&](int cut) -> long long {\n            long long sum\
    \ = 0;\n            std::vector<std::vector<int>> g(n);\n            for (std::size_t\
    \ e = 0; e < edges.size(); ++e) {\n                auto [u,v,w] = edges[e];\n\
    \                if (cut>>e&1) sum += w;\n                else { g[u].push_back(v);\
    \ g[v].push_back(u); }\n            }\n            std::vector<bool> seen(n);\n\
    \            for (int v = 0; v < n; ++v) if (!seen[v]) {\n                int\
    \ known = -1;\n                std::vector<int> todo{v}; seen[v] = true;\n   \
    \             while (!todo.empty()) {\n                    int u = todo.back();\
    \ todo.pop_back();\n                    if (labels[u] >= 0) {\n              \
    \          if (known >= 0 && known != labels[u]) return -1;\n                \
    \        known = labels[u];\n                    }\n                    for (int\
    \ w : g[u]) if (!seen[w]) { seen[w] = true; todo.push_back(w); }\n           \
    \     }\n            }\n            return sum;\n        };\n        long long\
    \ best = 999;\n        for (int cut = 0; cut < (1<<edges.size()); ++cut) {\n \
    \           const auto v = evaluate(cut);\n            if (v >= 0) best = std::min(best,v);\n\
    \        }\n        const auto a = minimum_tree_terminal_multicut(labels,edges);\n\
    \        int mask = 0;\n        for (auto e : a.removed_edges) {\n           \
    \ assert(e < edges.size() && !(mask>>e&1));\n            mask |= 1<<e;\n     \
    \   }\n        assert(a.cost == best && evaluate(mask) == best);\n    }\n    constexpr\
    \ int n = 170001;\n    std::vector<int> label(n,-1);\n    label[0] = 23; label[n-1]\
    \ = 900;\n    std::vector<TerminalMulticutEdge> chain;\n    for (int i = 1; i\
    \ < n; ++i) chain.push_back({i-1,i,i == n/2 ? 1 : 15});\n    const auto a = minimum_tree_terminal_multicut(label,chain);\n\
    \    assert(a.cost == 1 && a.removed_edges == std::vector<std::size_t>{n/2-1});\n\
    \    const auto max = std::numeric_limits<long long>::max();\n    const std::vector<int>\
    \ colors{0,1};\n    assert(minimum_tree_terminal_multicut(colors,std::vector<TerminalMulticutEdge>{\
    \ {0,1,max-1} }).cost == max-1);\n    try {\n        (void)minimum_tree_terminal_multicut(colors,std::vector<TerminalMulticutEdge>{\
    \ {0,1,1}, {1,0,1} });\n        assert(false);\n    } catch (const std::invalid_argument&)\
    \ {}\n}\n"
  dependsOn:
  - daily/tree/TreeTerminalMulticut.hpp
  isVerificationFile: false
  path: tests/daily_tree_terminal_multicut.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_tree_terminal_multicut.cpp
layout: document
redirect_from:
- /library/tests/daily_tree_terminal_multicut.cpp
- /library/tests/daily_tree_terminal_multicut.cpp.html
title: tests/daily_tree_terminal_multicut.cpp
---
