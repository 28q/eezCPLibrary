---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/graph/BlockCutForest.hpp
    title: "\u4E8C\u91CD\u9023\u7D50\u6210\u5206\u30FB\u95A2\u7BC0\u70B9\u30FB1\u9802\
      \u70B9\u524A\u9664\u5F8C\u306E\u9023\u7D50\u6027"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_cactus_independent_set.cpp
    title: tests/daily_cactus_independent_set.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/graph/CactusIndependentSet.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/graph/CactusIndependentSet.hpp
  bundledCode: "#line 2 \"daily/graph/CactusIndependentSet.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/CactusIndependentSet.hpp.html\n\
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
    \        return out;\n    }\n};\n\n} // namespace eez::daily\n#line 5 \"daily/graph/CactusIndependentSet.hpp\"\
    \n#include <array>\n#line 8 \"daily/graph/CactusIndependentSet.hpp\"\n#include\
    \ <optional>\n#line 13 \"daily/graph/CactusIndependentSet.hpp\"\n\nnamespace eez::daily\
    \ {\n\nstruct CactusIndependentSet { long long weight = 0; std::vector<int> vertices;\
    \ };\n\n// A pin is -1 (free), 0 (excluded), or 1 (selected).\ninline std::optional<CactusIndependentSet>\
    \ maximum_cactus_independent_set(\n    std::span<const long long> weights,std::span<const\
    \ std::pair<int,int>> edges,\n    std::span<const int> pins = {}) {\n    using\
    \ I = long long;\n    using U = unsigned long long;\n    using Id = std::size_t;\n\
    \    using Pair = std::array<I,2>;\n    constexpr I absent = std::numeric_limits<I>::min();\n\
    \    constexpr U limit = static_cast<U>(std::numeric_limits<I>::max());\n    if\
    \ (weights.size() > static_cast<Id>(std::numeric_limits<int>::max()))\n      \
    \  throw std::length_error(\"cactus independent set size\");\n    if (!pins.empty()\
    \ && pins.size() != weights.size())\n        throw std::invalid_argument(\"cactus\
    \ independent set pins size\");\n    const int n = static_cast<int>(weights.size());\n\
    \    std::vector<bool> loop(n);\n    std::vector<std::pair<int,int>> nonloop;\n\
    \    for (auto [u,v] : edges) {\n        if (u < 0 || u >= n || v < 0 || v >=\
    \ n) throw std::out_of_range(\"cactus independent set vertex\");\n        if (u\
    \ == v) loop[u] = true;\n        else nonloop.emplace_back(u,v);\n    }\n    U\
    \ absolute = 0;\n    std::vector<Pair> dp(n);\n    for (int v = 0; v < n; ++v)\
    \ {\n        const I w = weights[v];\n        const U mag = w < 0 ? U{0}-static_cast<U>(w)\
    \ : static_cast<U>(w);\n        if (mag > limit-absolute) throw std::overflow_error(\"\
    sum of absolute cactus weights\");\n        absolute += mag;\n        const int\
    \ pin = pins.empty() ? -1 : pins[v];\n        if (pin < -1 || pin > 1) throw std::invalid_argument(\"\
    invalid cactus independent set pin\");\n        dp[v] = {pin == 1 ? absent : 0,\
    \ pin == 0 || loop[v] ? absent : w};\n    }\n\n    const BlockCutForest cut(n,nonloop);\n\
    \    const auto& blocks = cut.blocks();\n    std::vector<std::vector<int>> block_edges(blocks.size());\n\
    \    for (Id e = 0; e < nonloop.size(); ++e)\n        block_edges[cut.edge_blocks()[e]].push_back(static_cast<int>(e));\n\
    \    std::vector<std::vector<Id>> incident(n);\n    for (Id b = 0; b < blocks.size();\
    \ ++b) if (!block_edges[b].empty())\n        for (int v : blocks[b]) incident[v].push_back(b);\n\
    \    std::vector<std::vector<int>> child(blocks.size());\n    std::vector<int>\
    \ parent(blocks.size(),-1), order, roots;\n    std::vector<std::array<int,2>>\
    \ adjacent(n);\n    std::vector<int> degree(n);\n    std::vector<bool> seen(n);\n\
    \    auto other = [&](int e,int v) {\n        const auto [u,w] = nonloop[e]; return\
    \ v == u ? w : u;\n    };\n    auto bad = [] { throw std::invalid_argument(\"\
    expected a cactus graph\"); };\n\n    for (int r = 0; r < n; ++r) if (!seen[r])\
    \ {\n        Id i = order.size();\n        roots.push_back(r); order.push_back(r);\
    \ seen[r] = true;\n        while (i < order.size()) {\n            const int u\
    \ = order[i++];\n            for (Id b : incident[u]) if (parent[b] < 0) {\n \
    \               parent[b] = u;\n                if (block_edges[b].size() == 1)\
    \ child[b].push_back(other(block_edges[b][0],u));\n                else {\n  \
    \                  if (blocks[b].size() != block_edges[b].size()) bad();\n   \
    \                 for (int v : blocks[b]) degree[v] = 0;\n                   \
    \ for (int e : block_edges[b]) {\n                        auto [x,y] = nonloop[e];\n\
    \                        for (int v : {x,y}) {\n                            if\
    \ (degree[v] == 2) bad();\n                            adjacent[v][degree[v]++]\
    \ = e;\n                        }\n                    }\n                   \
    \ for (int v : blocks[b]) if (degree[v] != 2) bad();\n                    int\
    \ v = u,prev = -1;\n                    do {\n                        const int\
    \ e = adjacent[v][adjacent[v][0] == prev];\n                        v = other(e,v);\
    \ prev = e;\n                        if (v != u) child[b].push_back(v);\n    \
    \                } while (v != u);\n                    if (child[b].size()+1\
    \ != blocks[b].size()) bad();\n                }\n                for (int v :\
    \ child[b]) {\n                    if (seen[v]) bad();\n                    seen[v]\
    \ = true; order.push_back(v);\n                }\n            }\n        }\n \
    \   }\n\n    auto add = [&](I a,I b) { return a == absent || b == absent ? absent\
    \ : a+b; };\n    std::vector<bool> best_prev;\n    auto solve_block = [&](Id b,int\
    \ fixed,std::vector<int>* chosen) {\n        Pair row{absent,absent};\n      \
    \  row[fixed] = 0;\n        if (chosen) best_prev.clear();\n        for (int v\
    \ : child[b]) {\n            const bool prior = row[1] > row[0];\n           \
    \ if (chosen) best_prev.push_back(prior);\n            row = {add(row[prior],dp[v][0]),add(row[0],dp[v][1])};\n\
    \        }\n        int use = !fixed && row[1] > row[0];\n        const I result\
    \ = row[use];\n        if (chosen) {\n            chosen->resize(child[b].size());\n\
    \            for (Id i = child[b].size(); i-- > 0;) {\n                (*chosen)[i]\
    \ = use;\n                use = use ? 0 : best_prev[i];\n            }\n     \
    \   }\n        return result;\n    };\n    for (auto i = order.rbegin(); i !=\
    \ order.rend(); ++i) {\n        const int u = *i;\n        for (Id b : incident[u])\
    \ if (parent[b] == u)\n            for (int use = 0; use < 2; ++use)\n       \
    \         dp[u][use] = add(dp[u][use],solve_block(b,use,nullptr));\n    }\n\n\
    \    CactusIndependentSet ans;\n    std::vector<std::pair<int,int>> todo;\n  \
    \  for (int r : roots) {\n        const int use = dp[r][1] > dp[r][0];\n     \
    \   if (dp[r][use] == absent) return std::nullopt;\n        ans.weight += dp[r][use];\
    \ todo.emplace_back(r,use);\n    }\n    std::vector<int> chosen;\n    while (!todo.empty())\
    \ {\n        const auto [u,use] = todo.back(); todo.pop_back();\n        if (use)\
    \ ans.vertices.push_back(u);\n        for (Id b : incident[u]) if (parent[b] ==\
    \ u) {\n            solve_block(b,use,&chosen);\n            for (Id i = 0; i\
    \ < child[b].size(); ++i) todo.emplace_back(child[b][i],chosen[i]);\n        }\n\
    \    }\n    return ans;\n}\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/CactusIndependentSet.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/graph/CactusIndependentSet.hpp.html\n\
    #include \"BlockCutForest.hpp\"\n#include <algorithm>\n#include <array>\n#include\
    \ <cstddef>\n#include <limits>\n#include <optional>\n#include <span>\n#include\
    \ <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\
    \nstruct CactusIndependentSet { long long weight = 0; std::vector<int> vertices;\
    \ };\n\n// A pin is -1 (free), 0 (excluded), or 1 (selected).\ninline std::optional<CactusIndependentSet>\
    \ maximum_cactus_independent_set(\n    std::span<const long long> weights,std::span<const\
    \ std::pair<int,int>> edges,\n    std::span<const int> pins = {}) {\n    using\
    \ I = long long;\n    using U = unsigned long long;\n    using Id = std::size_t;\n\
    \    using Pair = std::array<I,2>;\n    constexpr I absent = std::numeric_limits<I>::min();\n\
    \    constexpr U limit = static_cast<U>(std::numeric_limits<I>::max());\n    if\
    \ (weights.size() > static_cast<Id>(std::numeric_limits<int>::max()))\n      \
    \  throw std::length_error(\"cactus independent set size\");\n    if (!pins.empty()\
    \ && pins.size() != weights.size())\n        throw std::invalid_argument(\"cactus\
    \ independent set pins size\");\n    const int n = static_cast<int>(weights.size());\n\
    \    std::vector<bool> loop(n);\n    std::vector<std::pair<int,int>> nonloop;\n\
    \    for (auto [u,v] : edges) {\n        if (u < 0 || u >= n || v < 0 || v >=\
    \ n) throw std::out_of_range(\"cactus independent set vertex\");\n        if (u\
    \ == v) loop[u] = true;\n        else nonloop.emplace_back(u,v);\n    }\n    U\
    \ absolute = 0;\n    std::vector<Pair> dp(n);\n    for (int v = 0; v < n; ++v)\
    \ {\n        const I w = weights[v];\n        const U mag = w < 0 ? U{0}-static_cast<U>(w)\
    \ : static_cast<U>(w);\n        if (mag > limit-absolute) throw std::overflow_error(\"\
    sum of absolute cactus weights\");\n        absolute += mag;\n        const int\
    \ pin = pins.empty() ? -1 : pins[v];\n        if (pin < -1 || pin > 1) throw std::invalid_argument(\"\
    invalid cactus independent set pin\");\n        dp[v] = {pin == 1 ? absent : 0,\
    \ pin == 0 || loop[v] ? absent : w};\n    }\n\n    const BlockCutForest cut(n,nonloop);\n\
    \    const auto& blocks = cut.blocks();\n    std::vector<std::vector<int>> block_edges(blocks.size());\n\
    \    for (Id e = 0; e < nonloop.size(); ++e)\n        block_edges[cut.edge_blocks()[e]].push_back(static_cast<int>(e));\n\
    \    std::vector<std::vector<Id>> incident(n);\n    for (Id b = 0; b < blocks.size();\
    \ ++b) if (!block_edges[b].empty())\n        for (int v : blocks[b]) incident[v].push_back(b);\n\
    \    std::vector<std::vector<int>> child(blocks.size());\n    std::vector<int>\
    \ parent(blocks.size(),-1), order, roots;\n    std::vector<std::array<int,2>>\
    \ adjacent(n);\n    std::vector<int> degree(n);\n    std::vector<bool> seen(n);\n\
    \    auto other = [&](int e,int v) {\n        const auto [u,w] = nonloop[e]; return\
    \ v == u ? w : u;\n    };\n    auto bad = [] { throw std::invalid_argument(\"\
    expected a cactus graph\"); };\n\n    for (int r = 0; r < n; ++r) if (!seen[r])\
    \ {\n        Id i = order.size();\n        roots.push_back(r); order.push_back(r);\
    \ seen[r] = true;\n        while (i < order.size()) {\n            const int u\
    \ = order[i++];\n            for (Id b : incident[u]) if (parent[b] < 0) {\n \
    \               parent[b] = u;\n                if (block_edges[b].size() == 1)\
    \ child[b].push_back(other(block_edges[b][0],u));\n                else {\n  \
    \                  if (blocks[b].size() != block_edges[b].size()) bad();\n   \
    \                 for (int v : blocks[b]) degree[v] = 0;\n                   \
    \ for (int e : block_edges[b]) {\n                        auto [x,y] = nonloop[e];\n\
    \                        for (int v : {x,y}) {\n                            if\
    \ (degree[v] == 2) bad();\n                            adjacent[v][degree[v]++]\
    \ = e;\n                        }\n                    }\n                   \
    \ for (int v : blocks[b]) if (degree[v] != 2) bad();\n                    int\
    \ v = u,prev = -1;\n                    do {\n                        const int\
    \ e = adjacent[v][adjacent[v][0] == prev];\n                        v = other(e,v);\
    \ prev = e;\n                        if (v != u) child[b].push_back(v);\n    \
    \                } while (v != u);\n                    if (child[b].size()+1\
    \ != blocks[b].size()) bad();\n                }\n                for (int v :\
    \ child[b]) {\n                    if (seen[v]) bad();\n                    seen[v]\
    \ = true; order.push_back(v);\n                }\n            }\n        }\n \
    \   }\n\n    auto add = [&](I a,I b) { return a == absent || b == absent ? absent\
    \ : a+b; };\n    std::vector<bool> best_prev;\n    auto solve_block = [&](Id b,int\
    \ fixed,std::vector<int>* chosen) {\n        Pair row{absent,absent};\n      \
    \  row[fixed] = 0;\n        if (chosen) best_prev.clear();\n        for (int v\
    \ : child[b]) {\n            const bool prior = row[1] > row[0];\n           \
    \ if (chosen) best_prev.push_back(prior);\n            row = {add(row[prior],dp[v][0]),add(row[0],dp[v][1])};\n\
    \        }\n        int use = !fixed && row[1] > row[0];\n        const I result\
    \ = row[use];\n        if (chosen) {\n            chosen->resize(child[b].size());\n\
    \            for (Id i = child[b].size(); i-- > 0;) {\n                (*chosen)[i]\
    \ = use;\n                use = use ? 0 : best_prev[i];\n            }\n     \
    \   }\n        return result;\n    };\n    for (auto i = order.rbegin(); i !=\
    \ order.rend(); ++i) {\n        const int u = *i;\n        for (Id b : incident[u])\
    \ if (parent[b] == u)\n            for (int use = 0; use < 2; ++use)\n       \
    \         dp[u][use] = add(dp[u][use],solve_block(b,use,nullptr));\n    }\n\n\
    \    CactusIndependentSet ans;\n    std::vector<std::pair<int,int>> todo;\n  \
    \  for (int r : roots) {\n        const int use = dp[r][1] > dp[r][0];\n     \
    \   if (dp[r][use] == absent) return std::nullopt;\n        ans.weight += dp[r][use];\
    \ todo.emplace_back(r,use);\n    }\n    std::vector<int> chosen;\n    while (!todo.empty())\
    \ {\n        const auto [u,use] = todo.back(); todo.pop_back();\n        if (use)\
    \ ans.vertices.push_back(u);\n        for (Id b : incident[u]) if (parent[b] ==\
    \ u) {\n            solve_block(b,use,&chosen);\n            for (Id i = 0; i\
    \ < child[b].size(); ++i) todo.emplace_back(child[b][i],chosen[i]);\n        }\n\
    \    }\n    return ans;\n}\n\n} // namespace eez::daily\n"
  dependsOn:
  - daily/graph/BlockCutForest.hpp
  isVerificationFile: false
  path: daily/graph/CactusIndependentSet.hpp
  requiredBy:
  - tests/daily_cactus_independent_set.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/graph/CactusIndependentSet.hpp
layout: document
title: "\u30AB\u30AF\u30BF\u30B9\u30B0\u30E9\u30D5\u306E\u6700\u5927\u91CD\u307F\u72EC\
  \u7ACB\u96C6\u5408 (CactusIndependentSet)"
---

各頂点に重みが付いたカクタスグラフが与えられる。辺で隣接する二頂点を同時に選ばず、指定した頂点の採用・不採用条件を満たす集合の最大重みを求める。

## 問題例

木に、辺を共有しない閉路が加わったグラフから、互いに隣接しない地点を選ぶ。一部の地点は最初から採用または不採用が指定されている。

## API

- `maximum_cactus_independent_set(weights,edges,pins={})`: 符号付き頂点重みと無向辺、頂点ごとの条件を渡す。条件は `-1` が自由、`0` が不採用、`1` が採用。配列が空なら全頂点自由。空でない条件列は頂点数と同じ長さが必要で、不正な長さ・条件値は `std::invalid_argument`。
- 解があれば `weight` と選んだ `vertices`、条件が両立しなければ `nullopt`。非連結な入力と空集合を許す。負の重みでも採用指定された頂点を除外できない。頂点列の昇順や同重みの解の選び方は保証しない。
- 自己ループの頂点は選べない。平行二辺は長さ 2 の閉路として扱う。自己ループを持つ頂点の採用指定は条件不成立。自己ループを取り除いたグラフがカクタスでなければ `std::invalid_argument`。辺の端点が範囲外なら `std::out_of_range`。
- 選ばない頂点を含め、重みの絶対値の合計は `LLONG_MAX` 以下。超過は `std::overflow_error`。

## 計算量

時間 $O(N+M)$、領域 $O(N+M)$。
$N$ は頂点数、$M$ は入力辺数。 C++20、AVX2 不要です。

二重連結成分は橋一本または一つの閉路になる。ブロック木の関節点を選ぶかどうかの二状態を持ち、閉路の内部をパス DP で処理する。

```cpp
#include "daily/graph/CactusIndependentSet.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
        const std::vector<long long> values{8,3,4,5};
        const std::vector<std::pair<int,int>> edges{ {0,1}, {1,2}, {2,0}, {2,3} };
        const auto a = maximum_cactus_independent_set(values,edges);
        assert(a && a->weight == 13);
}
```
