---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/graph/SteinerIndex.hpp
    title: "\u6839\u3068\u7AEF\u70B9\u96C6\u5408\u3092\u9078\u3079\u308B\u6709\u5411\
      \u30B7\u30E5\u30BF\u30A4\u30CA\u30FC\u6728"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://judge.yosupo.jp/problem/minimum_steiner_tree
    links:
    - https://judge.yosupo.jp/problem/minimum_steiner_tree
  bundledCode: "#line 1 \"verify/verify-yosupo-graph/yosupo-minimum-steiner-tree.test.cpp\"\
    \n#define PROBLEM \"https://judge.yosupo.jp/problem/minimum_steiner_tree\"\n#line\
    \ 2 \"daily/graph/SteinerIndex.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/SteinerIndex.hpp.html\n\
    #include <bit>\n#include <cstddef>\n#include <cstdint>\n#include <functional>\n\
    #include <limits>\n#include <optional>\n#include <queue>\n#include <span>\n#include\
    \ <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\
    \nclass SteinerIndex {\npublic:\n    using Mask = std::size_t;\n    using Cost\
    \ = __uint128_t;\n    struct Arc { int from, to; std::uint64_t weight; };\n  \
    \  struct Tree { Cost cost; std::vector<std::size_t> edges; };\n\nprivate:\n \
    \   using Size = std::size_t;\n    static constexpr Cost inf = ~Cost(0);\n   \
    \ int n_;\n    Mask masks_ = 1;\n    std::vector<Arc> arcs_;\n    std::vector<Cost>\
    \ distance_;\n    std::vector<Size> choice_; // 0=terminal seed; 1..m=arc+1; greater=split+m+1.\n\
    \n    Size slot(Mask mask, int v) const { return mask * static_cast<Size>(n_)\
    \ + v; }\n    void vertex(int v) const {\n        if (v < 0 || v >= n_) throw\
    \ std::out_of_range(\"Steiner vertex outside graph\");\n    }\n    void query(int\
    \ root, Mask mask) const {\n        vertex(root);\n        if (mask >= masks_)\
    \ throw std::out_of_range(\"Steiner terminal mask outside index\");\n    }\n\n\
    public:\n    SteinerIndex(int n, std::span<const Arc> arcs, std::span<const int>\
    \ terminals,\n                 Size max_states = 4'000'000) : n_(n) {\n      \
    \  if (n < 0) throw std::invalid_argument(\"negative Steiner graph size\");\n\
    \        if (terminals.size() >= std::numeric_limits<Mask>::digits)\n        \
    \    throw std::length_error(\"too many Steiner terminals\");\n        masks_\
    \ = Mask(1) << terminals.size();\n        if ((n && masks_ > max_states / static_cast<Size>(n))\
    \ ||\n            arcs.size() > std::numeric_limits<Size>::max() - masks_)\n \
    \           throw std::length_error(\"Steiner state budget exceeded\");\n    \
    \    const Size states = masks_ * static_cast<Size>(n);\n        if (states >\
    \ distance_.max_size() || states > choice_.max_size())\n            throw std::length_error(\"\
    Steiner table too large\");\n        std::vector<bool> is_terminal(n);\n     \
    \   for (int v : terminals) {\n            vertex(v);\n            if (is_terminal[v])\
    \ throw std::invalid_argument(\"Steiner terminals must be distinct\");\n     \
    \       is_terminal[v] = true;\n        }\n        std::vector<std::vector<Size>>\
    \ incoming(n);\n        for (Size i = 0; i < arcs.size(); ++i) {\n           \
    \ vertex(arcs[i].from); vertex(arcs[i].to);\n            incoming[arcs[i].to].push_back(i);\n\
    \        }\n        arcs_.assign(arcs.begin(), arcs.end());\n        distance_.assign(states,\
    \ inf);\n        choice_.resize(states);\n        for (Size i = 0; i < terminals.size();\
    \ ++i) distance_[slot(Mask(1) << i, terminals[i])] = 0;\n\n        using Entry\
    \ = std::pair<Cost, int>;\n        for (Mask mask = 1; mask < masks_; ++mask)\
    \ {\n            const Mask low = mask & -mask;\n            const Size offset\
    \ = slot(mask, 0);\n            for (Mask part = (mask - 1) & mask; part; part\
    \ = (part - 1) & mask) {\n                if (!(part & low)) continue;\n     \
    \           const Size a = slot(part, 0), b = slot(mask ^ part, 0);\n        \
    \        for (int v = 0; v < n; ++v) {\n                    const Cost x = distance_[a\
    \ + v], y = distance_[b + v];\n                    if (x == inf || y == inf ||\
    \ x + y >= distance_[offset + v]) continue;\n                    distance_[offset\
    \ + v] = x + y;\n                    choice_[offset + v] = arcs_.size() + 1 +\
    \ part;\n                }\n            }\n            std::vector<Entry> seeds;\n\
    \            for (int v = 0; v < n; ++v)\n                if (distance_[offset\
    \ + v] != inf) seeds.emplace_back(distance_[offset + v], v);\n            std::priority_queue<Entry,\
    \ std::vector<Entry>, std::greater<Entry>> pq(std::greater<Entry>(), std::move(seeds));\n\
    \            while (!pq.empty()) {\n                const auto [cost, v] = pq.top();\n\
    \                pq.pop();\n                if (cost != distance_[offset + v])\
    \ continue;\n                for (Size i : incoming[v]) {\n                  \
    \  const auto& e = arcs_[i];\n                    const Cost next = cost + e.weight;\n\
    \                    if (next >= distance_[offset + e.from]) continue;\n     \
    \               distance_[offset + e.from] = next;\n                    choice_[offset\
    \ + e.from] = i + 1;\n                    pq.emplace(next, e.from);\n        \
    \        }\n            }\n        }\n    }\n\n    Mask full_mask() const { return\
    \ masks_ - 1; }\n\n    std::optional<Cost> cost(int root, Mask mask) const {\n\
    \        query(root, mask);\n        if (!mask) return Cost(0);\n        const\
    \ Cost d = distance_[slot(mask, root)];\n        return d == inf ? std::nullopt\
    \ : std::optional<Cost>(d);\n    }\n\n    std::optional<Tree> tree(int root, Mask\
    \ mask) const {\n        const auto d = cost(root, mask);\n        if (!d) return\
    \ std::nullopt;\n        Tree result{*d, {}};\n        if (!mask) return result;\n\
    \        std::vector<bool> seen_state(distance_.size()), used_arc(arcs_.size()),\
    \ seen_vertex(n_);\n        std::vector<std::vector<Size>> outgoing(n_);\n   \
    \     std::vector<std::pair<Mask, int>> pending{{mask, root}};\n        while\
    \ (!pending.empty()) {\n            const auto [s, v] = pending.back();\n    \
    \        pending.pop_back();\n            const Size i = slot(s, v);\n       \
    \     if (seen_state[i]) continue;\n            seen_state[i] = true;\n      \
    \      const Size step = choice_[i];\n            if (!step) continue;\n     \
    \       if (step > arcs_.size()) {\n                const Mask a = step - arcs_.size()\
    \ - 1;\n                pending.emplace_back(s ^ a, v);\n                pending.emplace_back(a,\
    \ v);\n            } else {\n                const Size a = step - 1;\n      \
    \          if (!used_arc[a]) {\n                    used_arc[a] = true;\n    \
    \                outgoing[v].push_back(a);\n                }\n              \
    \  pending.emplace_back(s, arcs_[a].to);\n            }\n        }\n        //\
    \ Discover an arborescence inside the union of the saved derivations.\n      \
    \  std::vector<int> order{root};\n        seen_vertex[root] = true;\n        for\
    \ (Size i = 0; i < order.size(); ++i)\n            for (Size a : outgoing[order[i]])\
    \ {\n                const int v = arcs_[a].to;\n                if (seen_vertex[v])\
    \ continue;\n                seen_vertex[v] = true;\n                order.push_back(v);\n\
    \                result.edges.push_back(a);\n            }\n        return result;\n\
    \    }\n};\n\n} // namespace eez::daily\n#line 4 \"verify/verify-yosupo-graph/yosupo-minimum-steiner-tree.test.cpp\"\
    \n#include <iostream>\n#line 6 \"verify/verify-yosupo-graph/yosupo-minimum-steiner-tree.test.cpp\"\
    \n\nint main() {\n    std::ios::sync_with_stdio(false);\n    std::cin.tie(nullptr);\n\
    \    int n, m;\n    if (!(std::cin >> n >> m)) return 0;\n    using eez::daily::SteinerIndex;\n\
    \    std::vector<SteinerIndex::Arc> arcs;\n    arcs.reserve(std::size_t(m) * 2);\n\
    \    for (int i = 0; i < m; ++i) {\n        int u, v;\n        std::uint64_t w;\n\
    \        std::cin >> u >> v >> w;\n        arcs.push_back({u, v, w});\n      \
    \  arcs.push_back({v, u, w});\n    }\n    int k;\n    std::cin >> k;\n    std::vector<int>\
    \ terminals(k);\n    for (int& v : terminals) std::cin >> v;\n    const SteinerIndex\
    \ index(n, arcs, terminals);\n    const auto tree = index.tree(terminals.front(),\
    \ index.full_mask()).value();\n    // This verifier's constraints guarantee that\
    \ the optimal cost fits in uint64_t.\n    std::cout << static_cast<std::uint64_t>(tree.cost)\
    \ << ' ' << tree.edges.size() << '\\n';\n    for (std::size_t i = 0; i < tree.edges.size();\
    \ ++i)\n        std::cout << tree.edges[i] / 2 << (i + 1 == tree.edges.size()\
    \ ? '\\n' : ' ');\n    if (tree.edges.empty()) std::cout << '\\n';\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/minimum_steiner_tree\"\n\
    #include \"../../daily/graph/SteinerIndex.hpp\"\n#include <cstdint>\n#include\
    \ <iostream>\n#include <vector>\n\nint main() {\n    std::ios::sync_with_stdio(false);\n\
    \    std::cin.tie(nullptr);\n    int n, m;\n    if (!(std::cin >> n >> m)) return\
    \ 0;\n    using eez::daily::SteinerIndex;\n    std::vector<SteinerIndex::Arc>\
    \ arcs;\n    arcs.reserve(std::size_t(m) * 2);\n    for (int i = 0; i < m; ++i)\
    \ {\n        int u, v;\n        std::uint64_t w;\n        std::cin >> u >> v >>\
    \ w;\n        arcs.push_back({u, v, w});\n        arcs.push_back({v, u, w});\n\
    \    }\n    int k;\n    std::cin >> k;\n    std::vector<int> terminals(k);\n \
    \   for (int& v : terminals) std::cin >> v;\n    const SteinerIndex index(n, arcs,\
    \ terminals);\n    const auto tree = index.tree(terminals.front(), index.full_mask()).value();\n\
    \    // This verifier's constraints guarantee that the optimal cost fits in uint64_t.\n\
    \    std::cout << static_cast<std::uint64_t>(tree.cost) << ' ' << tree.edges.size()\
    \ << '\\n';\n    for (std::size_t i = 0; i < tree.edges.size(); ++i)\n       \
    \ std::cout << tree.edges[i] / 2 << (i + 1 == tree.edges.size() ? '\\n' : ' ');\n\
    \    if (tree.edges.empty()) std::cout << '\\n';\n}\n"
  dependsOn:
  - daily/graph/SteinerIndex.hpp
  isVerificationFile: true
  path: verify/verify-yosupo-graph/yosupo-minimum-steiner-tree.test.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/verify-yosupo-graph/yosupo-minimum-steiner-tree.test.cpp
layout: document
redirect_from:
- /verify/verify/verify-yosupo-graph/yosupo-minimum-steiner-tree.test.cpp
- /verify/verify/verify-yosupo-graph/yosupo-minimum-steiner-tree.test.cpp.html
title: verify/verify-yosupo-graph/yosupo-minimum-steiner-tree.test.cpp
---
