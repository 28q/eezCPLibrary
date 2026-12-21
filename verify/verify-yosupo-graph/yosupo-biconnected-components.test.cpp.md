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
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://judge.yosupo.jp/problem/biconnected_components
    links:
    - https://judge.yosupo.jp/problem/biconnected_components
  bundledCode: "#line 1 \"verify/verify-yosupo-graph/yosupo-biconnected-components.test.cpp\"\
    \n#define PROBLEM \"https://judge.yosupo.jp/problem/biconnected_components\"\n\
    #line 2 \"daily/graph/BlockCutForest.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/BlockCutForest.hpp.html\n\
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
    \        return out;\n    }\n};\n\n} // namespace eez::daily\n#line 3 \"verify/verify-yosupo-graph/yosupo-biconnected-components.test.cpp\"\
    \n#include <iostream>\n#line 6 \"verify/verify-yosupo-graph/yosupo-biconnected-components.test.cpp\"\
    \n\nint main() {\n    std::ios::sync_with_stdio(false);\n    std::cin.tie(nullptr);\n\
    \    int n, m;\n    if (!(std::cin >> n >> m)) return 0;\n    std::vector<std::pair<int,\
    \ int>> edges(m);\n    for (auto& [u, v] : edges) std::cin >> u >> v;\n    const\
    \ eez::daily::BlockCutForest forest(n, edges);\n    std::cout << forest.blocks().size()\
    \ << '\\n';\n    for (const auto& block : forest.blocks()) {\n        std::cout\
    \ << block.size();\n        for (int v : block) std::cout << ' ' << v;\n     \
    \   std::cout << '\\n';\n    }\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/biconnected_components\"\
    \n#include \"../../daily/graph/BlockCutForest.hpp\"\n#include <iostream>\n#include\
    \ <utility>\n#include <vector>\n\nint main() {\n    std::ios::sync_with_stdio(false);\n\
    \    std::cin.tie(nullptr);\n    int n, m;\n    if (!(std::cin >> n >> m)) return\
    \ 0;\n    std::vector<std::pair<int, int>> edges(m);\n    for (auto& [u, v] :\
    \ edges) std::cin >> u >> v;\n    const eez::daily::BlockCutForest forest(n, edges);\n\
    \    std::cout << forest.blocks().size() << '\\n';\n    for (const auto& block\
    \ : forest.blocks()) {\n        std::cout << block.size();\n        for (int v\
    \ : block) std::cout << ' ' << v;\n        std::cout << '\\n';\n    }\n}\n"
  dependsOn:
  - daily/graph/BlockCutForest.hpp
  isVerificationFile: true
  path: verify/verify-yosupo-graph/yosupo-biconnected-components.test.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/verify-yosupo-graph/yosupo-biconnected-components.test.cpp
layout: document
redirect_from:
- /verify/verify/verify-yosupo-graph/yosupo-biconnected-components.test.cpp
- /verify/verify/verify-yosupo-graph/yosupo-biconnected-components.test.cpp.html
title: verify/verify-yosupo-graph/yosupo-biconnected-components.test.cpp
---
