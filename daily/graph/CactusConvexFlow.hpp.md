---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/graph/BlockCutForest.hpp
    title: "\u4E8C\u91CD\u9023\u7D50\u6210\u5206\u30FB\u95A2\u7BC0\u70B9\u30FB1\u9802\
      \u70B9\u524A\u9664\u5F8C\u306E\u9023\u7D50\u6027"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/cactus_convex_flow.cpp
    title: tests/cactus_convex_flow.cpp
  - icon: ':warning:'
    path: verify/custom/cactus_convex_flow.cpp
    title: verify/custom/cactus_convex_flow.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/graph/CactusConvexFlow.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/graph/CactusConvexFlow.hpp
  bundledCode: "#line 2 \"daily/graph/CactusConvexFlow.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/CactusConvexFlow.hpp.html\n\
    // Exact bounded convex-cost balances on a cactus multigraph.\n\n#include <algorithm>\n\
    #include <cstdint>\n#include <limits>\n#include <span>\n#include <stdexcept>\n\
    #include <utility>\n#include <variant>\n#include <vector>\n#line 2 \"daily/graph/BlockCutForest.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/graph/BlockCutForest.hpp.html\n\
    #line 4 \"daily/graph/BlockCutForest.hpp\"\n#include <cstddef>\n#line 10 \"daily/graph/BlockCutForest.hpp\"\
    \n\nnamespace eez::daily {\n\nclass BlockCutForest {\n    std::vector<std::vector<int>>\
    \ blocks_, cuts_;\n    std::vector<std::size_t> edge_block_;\n    std::vector<int>\
    \ tin_, tout_, component_;\n    int components_ = 0;\n\n    void check(int v)\
    \ const {\n        if (v < 0 || static_cast<std::size_t>(v) >= tin_.size())\n\
    \            throw std::out_of_range(\"block-cut forest vertex outside graph\"\
    );\n    }\n\n    int part(int v, int x) const {\n        const auto& children\
    \ = cuts_[x];\n        auto it = std::upper_bound(children.begin(), children.end(),\
    \ tin_[v],\n                                   [&](int time, int child) { return\
    \ time < tin_[child]; });\n        if (it != children.begin() && tin_[v] < tout_[*--it])\
    \ return *it;\n        return -1;\n    }\n\n    int local_parts(int x) const {\n\
    \        return static_cast<int>(cuts_[x].size()) + (component_[x] != x);\n  \
    \  }\n\npublic:\n    BlockCutForest(int n, std::span<const std::pair<int, int>>\
    \ edges) {\n        if (n < 0) throw std::invalid_argument(\"negative block-cut\
    \ forest size\");\n        if (edges.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()))\n\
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
    \        return out;\n    }\n};\n\n} // namespace eez::daily\n#line 14 \"daily/graph/CactusConvexFlow.hpp\"\
    \n\nnamespace eez::daily {\n\nusing CactusFlowWide = __int128_t;\nstruct CactusFlowHinge\
    \ { std::int64_t at, jump; };\nstruct CactusFlowEdge {\n    int u, v;\n    std::int64_t\
    \ lower, upper, left_slope;\n    std::span<const CactusFlowHinge> hinges;\n};\n\
    struct CactusFlowSolution {\n    CactusFlowWide cost;\n    std::vector<std::int64_t>\
    \ flow;\n};\nstruct CactusFlowFailure {\n    enum Kind { component_balance, bridge_bound,\
    \ cycle_bounds } kind;\n    // A root vertex, bridge edge, or lower-bound edge\
    \ of a cycle, respectively.\n    int first;\n    // Upper-bound edge of a cycle,\
    \ or -1 for the other two kinds.\n    int second;\n    // Component supply, required\
    \ bridge flow, or lower-minus-upper cycle gap.\n    CactusFlowWide discrepancy;\n\
    };\nusing CactusFlowResult = std::variant<CactusFlowSolution, CactusFlowFailure>;\n\
    \ninline CactusFlowResult cactus_convex_flow(std::span<const std::int64_t> supply,\n\
    \                                          std::span<const CactusFlowEdge> edges)\
    \ {\n    using W = CactusFlowWide;\n    using Failure = CactusFlowFailure;\n \
    \   const auto limit = std::size_t(std::numeric_limits<int>::max());\n    if (supply.size()\
    \ > limit || edges.size() > limit)\n        throw std::length_error(\"cactus flow\
    \ graph too large\");\n    const int n = int(supply.size()), m = int(edges.size());\n\
    \    const auto bad = [] { throw std::invalid_argument(\"graph is not a cactus\"\
    ); };\n    constexpr W slope_limit = W(1) << 30;\n    std::vector<std::pair<int,\
    \ int>> ends;\n    std::vector<W> right_slope;\n    ends.reserve(m);\n    right_slope.reserve(m);\n\
    \    for (const auto& e : edges) {\n        if (e.lower > e.upper || e.left_slope\
    \ < -slope_limit || e.left_slope > slope_limit)\n            throw std::invalid_argument(\"\
    invalid edge bounds or slope\");\n        W slope = e.left_slope;\n        std::int64_t\
    \ prev = std::numeric_limits<std::int64_t>::min();\n        for (const auto h\
    \ : e.hinges) {\n            if (h.at < prev || h.jump < 0 || (slope += h.jump)\
    \ > slope_limit)\n                throw std::invalid_argument(\"invalid convex\
    \ hinges or slope\");\n            prev = h.at;\n        }\n        right_slope.push_back(slope);\n\
    \        ends.emplace_back(e.u, e.v);\n    }\n    const BlockCutForest cut(n,\
    \ ends);\n    std::vector<std::vector<int>> block_edges(cut.blocks().size());\n\
    \    for (int i = 0; i < m; ++i) block_edges[cut.edge_blocks()[i]].push_back(i);\n\
    \    std::vector<std::pair<int, int>> local(n);\n    struct Arc { int id, sign;\
    \ }; // sign compared with the input orientation.\n    std::vector<Arc> arcs;\n\
    \    std::vector<std::size_t> cycle_end;\n    std::vector<bool> removed(m), in_cycle(m);\n\
    \    for (std::size_t b = 0; b < block_edges.size(); ++b) {\n        const auto&\
    \ ids = block_edges[b];\n        if (ids.size() <= 1) continue;\n        const\
    \ auto& vs = cut.blocks()[b];\n        if (ids.size() != vs.size()) bad();\n \
    \       for (int v : vs) local[v] = {-1,-1};\n        const auto add_edge = [&](int\
    \ v, int i) {\n            auto& [a, z] = local[v];\n            if (a == -1)\
    \ a = i;\n            else if (z == -1) z = i;\n            else bad();\n    \
    \    };\n        for (const int i : ids) {\n            add_edge(edges[i].u, i);\n\
    \            add_edge(edges[i].v, i);\n        }\n        int v = vs.front(),\
    \ prev = -1;\n        const auto start = arcs.size();\n        do {\n        \
    \    if (arcs.size() - start == ids.size() || local[v].second < 0) bad();\n  \
    \          const auto [a,z] = local[v];\n            const int i = a != prev ?\
    \ a : z;\n            const auto [u,w] = ends[i];\n            const int sign\
    \ = v == u ? 1 : -1;\n            arcs.push_back({i,sign});\n            in_cycle[i]\
    \ = true;\n            v = sign == 1 ? w : u;\n            prev = i;\n       \
    \ } while (v != vs.front());\n        if (arcs.size() - start != ids.size()) bad();\n\
    \        removed[prev] = true;\n        cycle_end.push_back(arcs.size());\n  \
    \  }\n\n    std::vector<std::vector<int>> tree(n);\n    for (int i = 0; i < m;\
    \ ++i) if (!removed[i]) {\n        const auto [u,v] = ends[i];\n        tree[u].push_back(i);\n\
    \        tree[v].push_back(i);\n    }\n    std::vector<int> parent(n,-2), parent_edge(n,-1),\
    \ order;\n    std::vector<W> sum(supply.begin(), supply.end()), base(m);\n   \
    \ order.reserve(n);\n    for (int root = 0; root < n; ++root) {\n        if (parent[root]\
    \ != -2) continue;\n        const auto begin = order.size();\n        parent[root]\
    \ = -1;\n        order.push_back(root);\n        for (auto j = begin; j < order.size();\
    \ ++j) {\n            const int u = order[j];\n            for (int i : tree[u])\
    \ if (i != parent_edge[u]) {\n                const auto [a,b] = ends[i];\n  \
    \              const int v = u == a ? b : a;\n                parent[v] = u;\n\
    \                parent_edge[v] = i;\n                order.push_back(v);\n  \
    \          }\n        }\n        for (auto j = order.size(); j > begin+1;) {\n\
    \            const int v = order[--j], i = parent_edge[v];\n            base[i]\
    \ = ends[i].first == v ? sum[v] : -sum[v];\n            sum[parent[v]] += sum[v];\n\
    \        }\n        if (sum[root]) return Failure{Failure::component_balance,root,-1,sum[root]};\n\
    \    }\n\n    CactusFlowSolution result{0, std::vector<std::int64_t>(m)};\n  \
    \  for (int i = 0; i < m; ++i) if (!in_cycle[i]) {\n        if (base[i] < edges[i].lower\
    \ || base[i] > edges[i].upper)\n            return Failure{Failure::bridge_bound,i,-1,base[i]};\n\
    \        result.flow[i] = std::int64_t(base[i]);\n    }\n    std::vector<std::pair<W,\
    \ W>> events;\n    std::size_t begin = 0;\n    for (auto end : cycle_end) {\n\
    \        W lo = 0, hi = 0;\n        int low_edge = -1, high_edge = -1;\n     \
    \   for (auto j = begin; j < end; ++j) {\n            const auto [i,s] = arcs[j];\n\
    \            const auto& e = edges[i];\n            const W l = (s > 0 ? W(e.lower)\
    \ : -W(e.upper)) - s*base[i];\n            const W r = (s > 0 ? W(e.upper) : -W(e.lower))\
    \ - s*base[i];\n            if (low_edge < 0 || l > lo) { lo = l; low_edge = i;\
    \ }\n            if (high_edge < 0 || r < hi) { hi = r; high_edge = i; }\n   \
    \     }\n        if (lo > hi) return Failure{Failure::cycle_bounds,low_edge,high_edge,lo-hi};\n\
    \n        W chosen = lo, slope = 0;\n        if (lo < hi) {\n            events.clear();\n\
    \            for (auto j = begin; j < end; ++j) {\n                const auto\
    \ [i,s] = arcs[j];\n                slope += s > 0 ? W(edges[i].left_slope) :\
    \ -right_slope[i];\n                for (const auto h : edges[i].hinges) {\n \
    \                   const W t = s*(W(h.at)-base[i]);\n                    if (t\
    \ <= lo) slope += h.jump;\n                    else if (t <= hi && h.jump) events.emplace_back(t,h.jump);\n\
    \                }\n            }\n            if (slope < 0) {\n            \
    \    chosen = hi;\n                std::sort(events.begin(), events.end());\n\
    \                for (const auto& [t,d] : events) {\n                    slope\
    \ += d;\n                    if (slope >= 0) { chosen = t; break; }\n        \
    \        }\n            }\n        }\n        for (auto j = begin; j < end; ++j)\
    \ {\n            const auto [i,s] = arcs[j];\n            result.flow[i] = std::int64_t(base[i]\
    \ + s*chosen);\n        }\n        begin = end;\n    }\n    const auto positive\
    \ = [](W x) { return x > 0 ? x : 0; };\n    for (int i = 0; i < m; ++i) {\n  \
    \      const auto& e = edges[i];\n        const W f = result.flow[i];\n      \
    \  result.cost += W(e.left_slope)*f;\n        for (const auto h : e.hinges)\n\
    \            result.cost += W(h.jump)*(positive(f-h.at)-positive(-W(h.at)));\n\
    \    }\n    return result;\n}\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/CactusConvexFlow.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/graph/CactusConvexFlow.hpp.html\n\
    // Exact bounded convex-cost balances on a cactus multigraph.\n\n#include <algorithm>\n\
    #include <cstdint>\n#include <limits>\n#include <span>\n#include <stdexcept>\n\
    #include <utility>\n#include <variant>\n#include <vector>\n#include \"BlockCutForest.hpp\"\
    \n\nnamespace eez::daily {\n\nusing CactusFlowWide = __int128_t;\nstruct CactusFlowHinge\
    \ { std::int64_t at, jump; };\nstruct CactusFlowEdge {\n    int u, v;\n    std::int64_t\
    \ lower, upper, left_slope;\n    std::span<const CactusFlowHinge> hinges;\n};\n\
    struct CactusFlowSolution {\n    CactusFlowWide cost;\n    std::vector<std::int64_t>\
    \ flow;\n};\nstruct CactusFlowFailure {\n    enum Kind { component_balance, bridge_bound,\
    \ cycle_bounds } kind;\n    // A root vertex, bridge edge, or lower-bound edge\
    \ of a cycle, respectively.\n    int first;\n    // Upper-bound edge of a cycle,\
    \ or -1 for the other two kinds.\n    int second;\n    // Component supply, required\
    \ bridge flow, or lower-minus-upper cycle gap.\n    CactusFlowWide discrepancy;\n\
    };\nusing CactusFlowResult = std::variant<CactusFlowSolution, CactusFlowFailure>;\n\
    \ninline CactusFlowResult cactus_convex_flow(std::span<const std::int64_t> supply,\n\
    \                                          std::span<const CactusFlowEdge> edges)\
    \ {\n    using W = CactusFlowWide;\n    using Failure = CactusFlowFailure;\n \
    \   const auto limit = std::size_t(std::numeric_limits<int>::max());\n    if (supply.size()\
    \ > limit || edges.size() > limit)\n        throw std::length_error(\"cactus flow\
    \ graph too large\");\n    const int n = int(supply.size()), m = int(edges.size());\n\
    \    const auto bad = [] { throw std::invalid_argument(\"graph is not a cactus\"\
    ); };\n    constexpr W slope_limit = W(1) << 30;\n    std::vector<std::pair<int,\
    \ int>> ends;\n    std::vector<W> right_slope;\n    ends.reserve(m);\n    right_slope.reserve(m);\n\
    \    for (const auto& e : edges) {\n        if (e.lower > e.upper || e.left_slope\
    \ < -slope_limit || e.left_slope > slope_limit)\n            throw std::invalid_argument(\"\
    invalid edge bounds or slope\");\n        W slope = e.left_slope;\n        std::int64_t\
    \ prev = std::numeric_limits<std::int64_t>::min();\n        for (const auto h\
    \ : e.hinges) {\n            if (h.at < prev || h.jump < 0 || (slope += h.jump)\
    \ > slope_limit)\n                throw std::invalid_argument(\"invalid convex\
    \ hinges or slope\");\n            prev = h.at;\n        }\n        right_slope.push_back(slope);\n\
    \        ends.emplace_back(e.u, e.v);\n    }\n    const BlockCutForest cut(n,\
    \ ends);\n    std::vector<std::vector<int>> block_edges(cut.blocks().size());\n\
    \    for (int i = 0; i < m; ++i) block_edges[cut.edge_blocks()[i]].push_back(i);\n\
    \    std::vector<std::pair<int, int>> local(n);\n    struct Arc { int id, sign;\
    \ }; // sign compared with the input orientation.\n    std::vector<Arc> arcs;\n\
    \    std::vector<std::size_t> cycle_end;\n    std::vector<bool> removed(m), in_cycle(m);\n\
    \    for (std::size_t b = 0; b < block_edges.size(); ++b) {\n        const auto&\
    \ ids = block_edges[b];\n        if (ids.size() <= 1) continue;\n        const\
    \ auto& vs = cut.blocks()[b];\n        if (ids.size() != vs.size()) bad();\n \
    \       for (int v : vs) local[v] = {-1,-1};\n        const auto add_edge = [&](int\
    \ v, int i) {\n            auto& [a, z] = local[v];\n            if (a == -1)\
    \ a = i;\n            else if (z == -1) z = i;\n            else bad();\n    \
    \    };\n        for (const int i : ids) {\n            add_edge(edges[i].u, i);\n\
    \            add_edge(edges[i].v, i);\n        }\n        int v = vs.front(),\
    \ prev = -1;\n        const auto start = arcs.size();\n        do {\n        \
    \    if (arcs.size() - start == ids.size() || local[v].second < 0) bad();\n  \
    \          const auto [a,z] = local[v];\n            const int i = a != prev ?\
    \ a : z;\n            const auto [u,w] = ends[i];\n            const int sign\
    \ = v == u ? 1 : -1;\n            arcs.push_back({i,sign});\n            in_cycle[i]\
    \ = true;\n            v = sign == 1 ? w : u;\n            prev = i;\n       \
    \ } while (v != vs.front());\n        if (arcs.size() - start != ids.size()) bad();\n\
    \        removed[prev] = true;\n        cycle_end.push_back(arcs.size());\n  \
    \  }\n\n    std::vector<std::vector<int>> tree(n);\n    for (int i = 0; i < m;\
    \ ++i) if (!removed[i]) {\n        const auto [u,v] = ends[i];\n        tree[u].push_back(i);\n\
    \        tree[v].push_back(i);\n    }\n    std::vector<int> parent(n,-2), parent_edge(n,-1),\
    \ order;\n    std::vector<W> sum(supply.begin(), supply.end()), base(m);\n   \
    \ order.reserve(n);\n    for (int root = 0; root < n; ++root) {\n        if (parent[root]\
    \ != -2) continue;\n        const auto begin = order.size();\n        parent[root]\
    \ = -1;\n        order.push_back(root);\n        for (auto j = begin; j < order.size();\
    \ ++j) {\n            const int u = order[j];\n            for (int i : tree[u])\
    \ if (i != parent_edge[u]) {\n                const auto [a,b] = ends[i];\n  \
    \              const int v = u == a ? b : a;\n                parent[v] = u;\n\
    \                parent_edge[v] = i;\n                order.push_back(v);\n  \
    \          }\n        }\n        for (auto j = order.size(); j > begin+1;) {\n\
    \            const int v = order[--j], i = parent_edge[v];\n            base[i]\
    \ = ends[i].first == v ? sum[v] : -sum[v];\n            sum[parent[v]] += sum[v];\n\
    \        }\n        if (sum[root]) return Failure{Failure::component_balance,root,-1,sum[root]};\n\
    \    }\n\n    CactusFlowSolution result{0, std::vector<std::int64_t>(m)};\n  \
    \  for (int i = 0; i < m; ++i) if (!in_cycle[i]) {\n        if (base[i] < edges[i].lower\
    \ || base[i] > edges[i].upper)\n            return Failure{Failure::bridge_bound,i,-1,base[i]};\n\
    \        result.flow[i] = std::int64_t(base[i]);\n    }\n    std::vector<std::pair<W,\
    \ W>> events;\n    std::size_t begin = 0;\n    for (auto end : cycle_end) {\n\
    \        W lo = 0, hi = 0;\n        int low_edge = -1, high_edge = -1;\n     \
    \   for (auto j = begin; j < end; ++j) {\n            const auto [i,s] = arcs[j];\n\
    \            const auto& e = edges[i];\n            const W l = (s > 0 ? W(e.lower)\
    \ : -W(e.upper)) - s*base[i];\n            const W r = (s > 0 ? W(e.upper) : -W(e.lower))\
    \ - s*base[i];\n            if (low_edge < 0 || l > lo) { lo = l; low_edge = i;\
    \ }\n            if (high_edge < 0 || r < hi) { hi = r; high_edge = i; }\n   \
    \     }\n        if (lo > hi) return Failure{Failure::cycle_bounds,low_edge,high_edge,lo-hi};\n\
    \n        W chosen = lo, slope = 0;\n        if (lo < hi) {\n            events.clear();\n\
    \            for (auto j = begin; j < end; ++j) {\n                const auto\
    \ [i,s] = arcs[j];\n                slope += s > 0 ? W(edges[i].left_slope) :\
    \ -right_slope[i];\n                for (const auto h : edges[i].hinges) {\n \
    \                   const W t = s*(W(h.at)-base[i]);\n                    if (t\
    \ <= lo) slope += h.jump;\n                    else if (t <= hi && h.jump) events.emplace_back(t,h.jump);\n\
    \                }\n            }\n            if (slope < 0) {\n            \
    \    chosen = hi;\n                std::sort(events.begin(), events.end());\n\
    \                for (const auto& [t,d] : events) {\n                    slope\
    \ += d;\n                    if (slope >= 0) { chosen = t; break; }\n        \
    \        }\n            }\n        }\n        for (auto j = begin; j < end; ++j)\
    \ {\n            const auto [i,s] = arcs[j];\n            result.flow[i] = std::int64_t(base[i]\
    \ + s*chosen);\n        }\n        begin = end;\n    }\n    const auto positive\
    \ = [](W x) { return x > 0 ? x : 0; };\n    for (int i = 0; i < m; ++i) {\n  \
    \      const auto& e = edges[i];\n        const W f = result.flow[i];\n      \
    \  result.cost += W(e.left_slope)*f;\n        for (const auto h : e.hinges)\n\
    \            result.cost += W(h.jump)*(positive(f-h.at)-positive(-W(h.at)));\n\
    \    }\n    return result;\n}\n\n} // namespace eez::daily\n"
  dependsOn:
  - daily/graph/BlockCutForest.hpp
  isVerificationFile: false
  path: daily/graph/CactusConvexFlow.hpp
  requiredBy:
  - tests/cactus_convex_flow.cpp
  - verify/custom/cactus_convex_flow.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/graph/CactusConvexFlow.hpp
layout: document
title: "\u30AB\u30AF\u30BF\u30B9\u4E0A\u306E\u51F8\u8CBB\u7528\u30D5\u30ED\u30FC"
---

各頂点の供給量、各辺の流量上下限と凸区分線形費用が与えられる。すべての流量制約を満たす整数フローのうち、費用が最小のものを求める。
グラフはカクタス森に限ります。橋・孤立点・平行2辺の閉路を許します。

## API

- `cactus_convex_flow(supply, edges)`：頂点ごとの `supply[v]` は
  流出 − 流入です。各 `CactusFlowEdge{u,v,lower,upper,left_slope,hinges}`
  の正の流量は u→v を表します。負の供給・流量を許します。
- `CactusFlowHinge{at,jump}`：整数 `at` の右側で傾きを `jump` 増やします。
  `at` は非減少順（同じ値も可）、`jump` は非負。
  費用は流量 $0$ で $0$ に正規化する。初期傾き $s$ と折点 $(a_i,j_i)$ に対し、流量 $f$ の費用は $sf+\sum_i j_i(\max(0,f-a_i)-\max(0,-a_i))$。容量下限での費用を $0$ にするわけではない。
  最初と最後の傾きは ±2^30 の範囲に制限します。
- 成功は `CactusFlowSolution{cost,flow}`。
  `cost` は符号付き128ビット、`flow` は入力順の符号付き64ビットです。
- 不能は `CactusFlowFailure{kind,first,second,discrepancy}`。
  `component_balance` は連結成分の頂点と供給和、
  `bridge_bound` は橋の辺IDと必要流量（いずれも `second=-1`）。
  `cycle_bounds` は閉路方向の共通流量の下限・上限を与える2辺のIDと正の差です。
  その2辺を削除すると得られるカットの供給和は、2辺の許容流量で実現できません。
- 逆転した上下限、不正な傾き、自己ループ、カクタスでないグラフは例外です。
  範囲外の端点は `std::out_of_range`。頂点数と辺数はそれぞれ `INT_MAX` 以下。空グラフは費用 $0$・空の流量列。

各閉路の辺を1本除いた森で基準流量を求めます。残る自由度は閉路ごとの循環だけです。
閉路ごとに容量の共通部分を取り、費用の傾きが負でなくなる最初の点を選びます。
時間 $O(N+M+K+\sum_{b:\,K_b\ge2} K_b\log K_b)$、領域 $O(N+M+K)$。$K$ は全折点数、$K_b$ は閉路 $b$ の折点数。橋の折点を含む全 $K$ 項は検査・費用計算に使い、ソートは閉路内の候補だけ。

```cpp
#include <cassert>
#include "daily/graph/CactusConvexFlow.hpp"

int main() {
    using namespace eez::daily;
    const std::int64_t supply[] = {3,-3};
    const CactusFlowHinge price[] = { {1,10} };
    const CactusFlowEdge edges[] = { {0,1,0,3,1,price}, {0,1,0,3,2,{}} };
    const auto answer = std::get<CactusFlowSolution>(cactus_convex_flow(supply,edges));
    assert(answer.cost==5 && answer.flow[0]==1 && answer.flow[1]==2);
}
```
