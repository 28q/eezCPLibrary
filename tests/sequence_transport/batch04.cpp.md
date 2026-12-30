---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/AnonymousDeadlineRouting.hpp
    title: "\u533F\u540D\u30C8\u30FC\u30AF\u30F3\u306E\u540C\u6642\u79FB\u52D5\u3068\
      \u885D\u7A81\u30FB\u9006\u8D70\u7981\u6B62\u306B\u3088\u308B\u6307\u5B9A\u6642\
      \u523B\u914D\u7F6E\u5909\u63DB"
  - icon: ':warning:'
    path: daily/algorithm/DepotParcelPickup.hpp
    title: "\u4E00\u6B21\u5143\u70B9\u306E\u5BB9\u91CF\u4ED8\u304D\u539F\u70B9\u5F80\
      \u5FA9\u5DE1\u56DE\uFF08\u6700\u5F8C\u306E\u307F\u5E30\u9084\u4E0D\u8981\uFF09"
  - icon: ':warning:'
    path: daily/algorithm/DirectedCycleReorientation.hpp
    title: "\u6709\u5411\u9589\u8DEF\u3060\u3051\u3092\u53CD\u8EE2\u3057\u3066\u8FBA\
      \u5411\u304D\u3092\u5408\u308F\u305B\u308B"
  - icon: ':warning:'
    path: daily/algorithm/DistinctColorPairWalk.hpp
    title: "\u6709\u5411\u30B0\u30E9\u30D5\u4E0A\u306E\u4E8C\u70B9\u540C\u6642\u79FB\
      \u52D5\u3068\u5230\u7740\u30E9\u30D9\u30EB\u4E0D\u4E00\u81F4\u5236\u7D04\u306E\
      \u6700\u77ED\u8DEF"
  - icon: ':warning:'
    path: daily/algorithm/LinePickupLatency.hpp
    title: "\u4E00\u6B21\u5143\u70B9\u8A2A\u554F\u9806\u306B\u3088\u308B\u91CD\u307F\
      \u4ED8\u304D\u521D\u56DE\u5230\u7740\u6642\u523B\u548C\u6700\u5C0F\u5316"
  - icon: ':warning:'
    path: daily/algorithm/MinimumSettlementTransfers.hpp
    title: "\u4EFB\u610F\u4E8C\u8981\u7D20\u9593\u306E\u79FB\u9001\u306B\u3088\u308B\
      \u5168\u6B8B\u9AD8\u96F6\u5316\u306E\u6700\u5C11\u64CD\u4F5C\u6570"
  - icon: ':warning:'
    path: daily/algorithm/RoadRefuelStops.hpp
    title: "\u76F4\u7DDA\u4E0A\u306E\u4E00\u5EA6\u9650\u308A\u306E\u6B8B\u91CF\u52A0\
      \u7B97\u306E\u6700\u5C11\u4F7F\u7528\u6570"
  - icon: ':warning:'
    path: daily/algorithm/SafeBankCrossing.hpp
    title: "\u4E8C\u7A2E\u306E\u500B\u6570\u4E0D\u7B49\u5F0F\u3092\u4FDD\u3064\u5BB9\
      \u91CF\u4ED8\u304D\u4E8C\u7FA4\u9593\u79FB\u9001\u306E\u6700\u5C11\u56DE\u6570"
  - icon: ':warning:'
    path: daily/algorithm/SingleRoundStockDelivery.hpp
    title: "\u4E2D\u7D99\u306A\u3057\u306E\u5BB9\u91CF\u4ED8\u304D\u8FBA\u79FB\u9001\
      \u3067\u4E8C\u5206\u5E03\u3092\u4E00\u81F4\u3055\u305B\u308B\u53EF\u5426"
  - icon: ':warning:'
    path: daily/algorithm/TwoJugTransfer.hpp
    title: "\u4E8C\u5909\u6570\u306E\u5BB9\u91CF\u8A2D\u5B9A\u30FB\u96F6\u5316\u30FB\
      \u6700\u5927\u79FB\u9001\u306B\u3088\u308B\u6700\u77ED\u72B6\u614B\u5909\u63DB"
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  - icon: ':heavy_check_mark:'
    path: daily/graph/MaxFlow.hpp
    title: "\u6700\u5927\u6D41\u30FB\u6700\u5C0F\u30AB\u30C3\u30C8"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/algorithm/SingleRoundStockDelivery.hpp\"\n       \
    \      // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SingleRoundStockDelivery.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/SingleRoundStockDelivery.hpp.html\n\
    #line 2 \"daily/algorithm/detail/TransportTree.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/detail/TransportTree.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <limits>\n#include <span>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily::transport_detail\
    \ {\nusing U = std::uint64_t;\ninline U add(U a,U b) {\n    if (b>std::numeric_limits<U>::max()-a)\
    \ throw std::overflow_error(\"transport total\");\n    return a+b;\n}\ninline\
    \ int size(std::size_t n) {\n    if (n>static_cast<std::size_t>(std::numeric_limits<int>::max()))\
    \ throw std::length_error(\"transport size\");\n    return static_cast<int>(n);\n\
    }\ninline void check(bool ok) { if (!ok) throw std::invalid_argument(\"invalid\
    \ transport input\"); }\ninline void bits(std::span<const int> a) { for(int x:a)\
    \ check(x==0 || x==1); }\nstruct Tree {\n    int root=-1,n;\n    std::vector<std::vector<int>>\
    \ child;\n    std::vector<int> order,depth;\n    explicit Tree(std::span<const\
    \ int> p):n(size(p.size())),child(n),depth(n) {\n        for(int v=0;v<n;++v)\
    \ {\n            if(p[v]==-1) {check(root==-1);root=v;}\n            else {check(0<=p[v]\
    \ && p[v]<n && v!=p[v]);child[p[v]].push_back(v);}\n        }\n        check(root>=0);\
    \ order.push_back(root);\n        for(std::size_t i=0;i<order.size();++i) for(int\
    \ u:child[order[i]]) {\n            depth[u]=depth[order[i]]+1; order.push_back(u);\n\
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 2 \"daily/graph/MaxFlow.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/graph/MaxFlow.hpp.html\n#line 4\
    \ \"daily/graph/MaxFlow.hpp\"\n#include <cstddef>\n#line 6 \"daily/graph/MaxFlow.hpp\"\
    \n#include <queue>\n#line 9 \"daily/graph/MaxFlow.hpp\"\n\nnamespace eez::daily\
    \ {\n\n// Dinic's algorithm with an explicit DFS stack.\nclass MaxFlow {\n   \
    \ struct Arc { int to; long long cap; };\n    std::vector<std::vector<std::size_t>>\
    \ adj_;\n    std::vector<Arc> arcs_;\n\n    void check(int v) const {\n      \
    \  if (v < 0 || static_cast<std::size_t>(v) >= adj_.size())\n            throw\
    \ std::out_of_range(\"max-flow vertex\");\n    }\n\npublic:\n    struct Edge {\
    \ int from, to; long long capacity, flow; };\n\n    explicit MaxFlow(int n) {\n\
    \        if (n < 0) throw std::invalid_argument(\"negative graph size\");\n  \
    \      adj_.resize(n);\n    }\n\n    std::size_t add_edge(int u, int v, long long\
    \ cap) {\n        check(u); check(v);\n        if (cap < 0) throw std::invalid_argument(\"\
    negative capacity\");\n        const auto i = arcs_.size();\n        adj_[u].push_back(i);\
    \ adj_[v].push_back(i + 1);\n        arcs_.push_back({v, cap}); arcs_.push_back({u,\
    \ 0});\n        return i / 2;\n    }\n\n    std::size_t edge_count() const { return\
    \ arcs_.size() / 2; }\n    Edge edge(std::size_t i) const {\n        if (i >=\
    \ edge_count()) throw std::out_of_range(\"max-flow edge\");\n        const auto\
    \ &a = arcs_[2 * i], &b = arcs_[2 * i + 1];\n        return {b.to, a.to, a.cap\
    \ + b.cap, b.cap};\n    }\n\n    // Returns the additional flow, up to limit,\
    \ in the current residual network.\n    long long flow(int s, int t, long long\
    \ limit = std::numeric_limits<long long>::max()) {\n        check(s); check(t);\n\
    \        if (s == t || limit < 0) throw std::invalid_argument(\"invalid max-flow\
    \ terminals or limit\");\n        std::vector<int> level(adj_.size());\n     \
    \   std::vector<std::size_t> next(adj_.size()), path;\n        std::vector<long\
    \ long> cap;\n        long long sent = 0;\n        while (sent < limit) {\n  \
    \          std::fill(level.begin(), level.end(), -1);\n            std::queue<int>\
    \ q;\n            q.push(s); level[s] = 0;\n            while (!q.empty()) {\n\
    \                const int u = q.front(); q.pop();\n                for (auto\
    \ i : adj_[u]) {\n                    auto [v, c] = arcs_[i];\n              \
    \      if (c > 0 && level[v] == -1) {\n                        level[v] = level[u]\
    \ + 1;\n                        q.push(v);\n                    }\n          \
    \      }\n            }\n            if (level[t] == -1) break;\n            std::fill(next.begin(),\
    \ next.end(), 0);\n            while (sent < limit) {\n                path.clear();\
    \ cap.clear(); cap.push_back(limit - sent);\n                int u = s;\n    \
    \            while (u != t) {\n                    auto& p = next[u];\n      \
    \              while (p < adj_[u].size()) {\n                        auto [v,\
    \ c] = arcs_[adj_[u][p]];\n                        if (c > 0 && level[v] == level[u]\
    \ + 1) break;\n                        ++p;\n                    }\n         \
    \           if (p == adj_[u].size()) {\n                        if (path.empty())\
    \ break;\n                        u = arcs_[path.back() ^ 1].to;\n           \
    \             path.pop_back(); cap.pop_back();\n                        ++next[u];\n\
    \                    } else {\n                        auto i = adj_[u][p];\n\
    \                        path.push_back(i);\n                        cap.push_back(std::min(cap.back(),\
    \ arcs_[i].cap));\n                        u = arcs_[i].to;\n                \
    \    }\n                }\n                if (u != t) break;\n              \
    \  const auto f = cap.back();\n                for (auto i : path) {\n       \
    \             arcs_[i].cap -= f;\n                    arcs_[i ^ 1].cap += f;\n\
    \                }\n                sent += f;\n            }\n        }\n   \
    \     return sent;\n    }\n\n    // Source-side reachability in the current residual\
    \ graph.\n    std::vector<bool> min_cut(int s) const {\n        check(s);\n  \
    \      std::vector<bool> reachable(adj_.size());\n        std::queue<int> q;\n\
    \        q.push(s); reachable[s] = true;\n        while (!q.empty()) {\n     \
    \       int u = q.front(); q.pop();\n            for (auto i : adj_[u]) {\n  \
    \              auto [v, c] = arcs_[i];\n                if (c > 0 && !reachable[v])\
    \ {\n                    reachable[v] = true;\n                    q.push(v);\n\
    \                }\n            }\n        }\n        return reachable;\n    }\n\
    };\n\n} // namespace eez::daily\n#line 6 \"daily/algorithm/SingleRoundStockDelivery.hpp\"\
    \n#include <optional>\nnamespace eez::daily {\nstruct StockShippingArc {\n   \
    \ int from, to;\n    std::uint32_t capacity;\n};\n// Each unit may stay or take\
    \ one named directed link (no same-round forwarding).\ninline std::optional<std::vector<std::uint32_t>>\n\
    single_round_stock_delivery(std::span<const std::uint32_t> p, std::span<const\
    \ std::uint32_t> q,\n                            std::span<const StockShippingArc>\
    \ arcs) {\n    using namespace transport_detail;\n    check(p.size() == q.size());\n\
    \    int n = size(p.size());\n    if (n > (std::numeric_limits<int>::max() - 2)\
    \ / 2)\n        throw std::length_error(\"stock split graph\");\n    int s = 2\
    \ * n, t = s + 1;\n    MaxFlow g(t + 1);\n    long long supply = 0, demand = 0;\n\
    \    for (int i = 0; i < n; ++i) {\n        g.add_edge(s, i, p[i]);\n        g.add_edge(i\
    \ + n, t, q[i]);\n        g.add_edge(i, i + n, p[i]);\n        supply += p[i];\n\
    \        demand += q[i];\n    }\n    std::vector<std::size_t> id;\n    for (auto\
    \ [u, v, c] : arcs) {\n        check(u >= 0 && u < n && v >= 0 && v < n);\n  \
    \      id.push_back(g.add_edge(u, n + v, c));\n    }\n    if (supply != demand\
    \ || g.flow(s, t, supply) != supply)\n        return std::nullopt;\n    std::vector<std::uint32_t>\
    \ ans;\n    for (auto i : id)\n        ans.push_back(static_cast<std::uint32_t>(g.edge(i).flow));\n\
    \    return ans;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/AnonymousDeadlineRouting.hpp\"\
    \n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AnonymousDeadlineRouting.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/AnonymousDeadlineRouting.hpp.html\n\
    #line 7 \"daily/algorithm/AnonymousDeadlineRouting.hpp\"\n#include <utility>\n\
    namespace eez::daily {\nusing AnonymousMoves = std::vector<std::vector<std::pair<int,\
    \ int>>>;\n// Wait or move by one undirected edge; no shared destination and no\
    \ head-on swap.\ninline std::optional<AnonymousMoves>\nanonymous_deadline_routing(std::span<const\
    \ int> p, std::span<const int> q,\n                           std::span<const\
    \ std::pair<int, int>> edges, int rounds,\n                           std::size_t\
    \ max_cells = 100000) {\n    using namespace transport_detail;\n    check(p.size()\
    \ == q.size() && rounds >= 0);\n    int n = size(p.size());\n    bits(p);\n  \
    \  bits(q);\n    for (auto [u, v] : edges)\n        check(u >= 0 && u < n && v\
    \ >= 0 && v < n && u != v);\n    const auto layer_count = std::size_t(rounds)\
    \ + 1;\n    if (layer_count > max_cells || (n && layer_count > max_cells / std::size_t(n))\
    \ ||\n        (n && layer_count > std::size_t(std::numeric_limits<int>::max()\
    \ - 2) / 2 / std::size_t(n)))\n        throw std::length_error(\"routing time\
    \ grid\");\n    int agents = 0, goals = 0;\n    for (int i = 0; i < n; ++i) {\n\
    \        agents += p[i];\n        goals += q[i];\n    }\n    if (agents != goals)\n\
    \        return std::nullopt;\n    AnonymousMoves ans(rounds);\n    if (!agents)\n\
    \        return ans;\n    int s = 2 * int(layer_count * std::size_t(n)), t = s\
    \ + 1;\n    MaxFlow net(t + 1);\n    auto vin = [n](int h, int v) { return 2 *\
    \ (h * n + v); };\n    struct Step {\n        int round, u, v;\n        std::size_t\
    \ id;\n    };\n    std::vector<Step> tr;\n    for (int h = 0; h <= rounds; ++h)\
    \ {\n        for (int v = 0; v < n; ++v) {\n            int z = vin(h, v);\n \
    \           net.add_edge(z, z + 1, 1);\n            if (!h && p[v])\n        \
    \        net.add_edge(s, z, 1);\n            if (h == rounds && q[v])\n      \
    \          net.add_edge(z + 1, t, 1);\n            if (h < rounds)\n         \
    \       net.add_edge(z + 1, vin(h + 1, v), 1);\n        }\n        if (h < rounds)\n\
    \            for (auto [u, v] : edges) {\n                auto a = net.add_edge(vin(h,\
    \ u) + 1, vin(h + 1, v), 1),\n                     b = net.add_edge(vin(h, v)\
    \ + 1, vin(h + 1, u), 1);\n                tr.push_back({h, u, v, a});\n     \
    \           tr.push_back({h, v, u, b});\n            }\n    }\n    if (net.flow(s,\
    \ t, agents) != agents)\n        return std::nullopt;\n    std::vector<int> to(n,\
    \ -1), touched;\n    std::size_t j = 0;\n    for (int h = 0; h < rounds; ++h)\
    \ {\n        while (j < tr.size() && tr[j].round == h) {\n            auto [when,\
    \ u, v, id] = tr[j++];\n            (void)when;\n            if (net.edge(id).flow)\
    \ {\n                to[u] = v;\n                touched.push_back(u);\n     \
    \       }\n        }\n        for (int u : touched)\n            if (to[to[u]]\
    \ != u)\n                ans[h].emplace_back(u, to[u]);\n        for (int u :\
    \ touched)\n            to[u] = -1;\n        touched.clear();\n    }\n    return\
    \ ans;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/DistinctColorPairWalk.hpp\"\
    \n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DistinctColorPairWalk.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/DistinctColorPairWalk.hpp.html\n\
    #line 7 \"daily/algorithm/DistinctColorPairWalk.hpp\"\nnamespace eez::daily {\n\
    // Both walkers MUST move. After every move the two destination colors must differ.\n\
    inline std::optional<std::vector<std::pair<int, int>>>\ndistinct_color_pair_walk(std::span<const\
    \ int> colors, std::span<const std::pair<int, int>> arcs,\n                  \
    \       std::pair<int, int> start, std::pair<int, int> goal,\n               \
    \          std::size_t max_states = 4000000) {\n    using namespace transport_detail;\n\
    \    int n = size(colors.size());\n    auto valid = [&](int v) { return v >= 0\
    \ && v < n; };\n    check(valid(start.first) && valid(start.second) && valid(goal.first)\
    \ && valid(goal.second));\n    if (std::size_t(n) >\n        std::min(max_states,\
    \ std::size_t(std::numeric_limits<int>::max())) / std::size_t(n))\n        throw\
    \ std::length_error(\"pair walk states\");\n    std::vector<std::vector<int>>\
    \ g(n);\n    for (auto [u, v] : arcs) {\n        check(valid(u) && valid(v));\n\
    \        g[u].push_back(v);\n    }\n    auto id = [n](int a, int b) { return a\
    \ * n + b; };\n    int root = id(start.first, start.second), end = id(goal.first,\
    \ goal.second);\n    std::vector<int> queue{root}, parent(n * n, -1);\n    parent[root]\
    \ = root;\n    for (std::size_t j = 0; j < queue.size() && parent[end] < 0; ++j)\
    \ {\n        int z = queue[j], u = z / n, v = z % n;\n        for (int a : g[u])\n\
    \            for (int b : g[v])\n                if (colors[a] != colors[b]) {\n\
    \                    int y = id(a, b);\n                    if (parent[y] < 0)\
    \ {\n                        parent[y] = z;\n                        queue.push_back(y);\n\
    \                    }\n                }\n    }\n    if (parent[end] < 0)\n \
    \       return std::nullopt;\n    std::vector<std::pair<int, int>> path;\n   \
    \ for (int z = end;; z = parent[z]) {\n        path.emplace_back(z / n, z % n);\n\
    \        if (z == root)\n            break;\n    }\n    std::reverse(path.begin(),\
    \ path.end());\n    return path;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/DirectedCycleReorientation.hpp\"\
    \n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DirectedCycleReorientation.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/DirectedCycleReorientation.hpp.html\n\
    #line 7 \"daily/algorithm/DirectedCycleReorientation.hpp\"\nnamespace eez::daily\
    \ {\n// Reverse all arcs of a currently directed simple cycle. Parallel-edge 2-cycles\
    \ allowed.\ninline std::optional<std::vector<std::vector<int>>>\ndirected_cycle_reorient(int\
    \ n, std::span<const std::pair<int, int>> arcs,\n                        std::span<const\
    \ int> reverse) {\n    using namespace transport_detail;\n    check(n >= 0 &&\
    \ arcs.size() == reverse.size());\n    int m = size(arcs.size());\n    bits(reverse);\n\
    \    std::vector<std::vector<int>> out(n), cycles;\n    std::vector<int> imbalance(n),\
    \ at(n, -1);\n    for (int i = 0; i < m; ++i) {\n        auto [u, v] = arcs[i];\n\
    \        check(0 <= u && u < n && 0 <= v && v < n && u != v);\n        if (reverse[i])\
    \ {\n            out[u].push_back(i);\n            ++imbalance[u];\n         \
    \   --imbalance[v];\n        }\n    }\n    for (int x : imbalance)\n        if\
    \ (x != 0)\n            return std::nullopt;\n    for (int start = 0; start <\
    \ n; ++start)\n        if (!out[start].empty()) {\n            std::vector<int>\
    \ verts{start}, path;\n            at[start] = 0;\n            while (!out[verts.back()].empty())\
    \ {\n                int u = verts.back(), id = out[u].back();\n             \
    \   out[u].pop_back();\n                int v = arcs[id].second;\n           \
    \     path.push_back(id);\n                if (at[v] < 0) {\n                \
    \    at[v] = static_cast<int>(verts.size());\n                    verts.push_back(v);\n\
    \                    continue;\n                }\n                const auto\
    \ cut = std::size_t(at[v]);\n                cycles.emplace_back(path.begin()\
    \ + at[v], path.end());\n                path.resize(cut);\n                while\
    \ (verts.size() > cut + 1) {\n                    at[verts.back()] = -1;\n   \
    \                 verts.pop_back();\n                }\n            }\n      \
    \      at[start] = -1;\n        }\n    return cycles;\n}\n} // namespace eez::daily\n\
    #line 2 \"daily/algorithm/MinimumSettlementTransfers.hpp\"\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MinimumSettlementTransfers.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/MinimumSettlementTransfers.hpp.html\n\
    #line 6 \"daily/algorithm/MinimumSettlementTransfers.hpp\"\n#include <bit>\nnamespace\
    \ eez::daily {\nstruct SettlementTransfer {\n    int from, to;\n    std::uint32_t\
    \ amount;\n};\n// Transfer any positive amount from one nonnegative account to\
    \ another; minimize transfer count.\ninline std::optional<std::vector<SettlementTransfer>>\n\
    minimum_settlement_transfers(std::span<const std::uint32_t> p, std::span<const\
    \ std::uint32_t> q) {\n    using namespace transport_detail;\n    check(p.size()\
    \ == q.size());\n    const int n = size(p.size());\n    using I = std::int64_t;\n\
    \    std::vector<I> d;\n    std::vector<int> ids;\n    I total = 0;\n    for (int\
    \ i = 0; i < n; ++i)\n        if (p[i] != q[i]) {\n            d.push_back(I(p[i])\
    \ - q[i]);\n            ids.push_back(i);\n            total += d.back();\n  \
    \      }\n    if (total)\n        return std::nullopt;\n    if (d.size() > 20)\n\
    \        throw std::length_error(\"settlement: more than 20 nonzero balances\"\
    );\n    unsigned bound = 1U << d.size();\n    std::vector<I> sum(bound);\n   \
    \ std::vector<unsigned char> dp(bound), pick(bound);\n    for (unsigned s = 1;\
    \ s < bound; ++s) {\n        unsigned low = s & -s;\n        sum[s] = sum[s -\
    \ low] + d[std::countr_zero(low)];\n        int best = -1;\n        for (unsigned\
    \ v = s; v; v &= v - 1) {\n            int j = std::countr_zero(v);\n        \
    \    int score = dp[s ^ (1U << j)];\n            if (score > best) {\n       \
    \         best = score;\n                pick[s] = static_cast<unsigned char>(j);\n\
    \            }\n        }\n        dp[s] = static_cast<unsigned char>(best + (sum[s]\
    \ == 0));\n    }\n    std::vector<int> order;\n    for (unsigned s = bound - 1;\
    \ s;) {\n        int i = pick[s];\n        order.push_back(i);\n        s ^= 1U\
    \ << i;\n    }\n    std::reverse(order.begin(), order.end());\n    std::vector<int>\
    \ pos, neg;\n    std::vector<SettlementTransfer> ans;\n    I bal = 0;\n    for\
    \ (int v : order) {\n        bal += d[v];\n        (d[v] > 0 ? pos : neg).push_back(v);\n\
    \        if (bal)\n            continue;\n        while (!pos.empty()) {\n   \
    \         int a = pos.back(), b = neg.back();\n            I x = std::min(d[a],\
    \ -d[b]);\n            ans.push_back({ids[a], ids[b], static_cast<std::uint32_t>(x)});\n\
    \            d[a] -= x;\n            d[b] += x;\n            if (!d[a])\n    \
    \            pos.pop_back();\n            if (!d[b])\n                neg.pop_back();\n\
    \        }\n    }\n    return ans;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/TwoJugTransfer.hpp\"\
    \n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoJugTransfer.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/TwoJugTransfer.hpp.html\n\
    #line 6 \"daily/algorithm/TwoJugTransfer.hpp\"\n#include <map>\n#line 8 \"daily/algorithm/TwoJugTransfer.hpp\"\
    \n#include <array>\nnamespace eez::daily {\nenum class JugMove { fill_a, fill_b,\
    \ empty_a, empty_b, pour_a_b, pour_b_a };\n// Fill/empty one jug or pour until\
    \ its source empties or the recipient fills.\ninline std::optional<std::vector<JugMove>>\n\
    two_jug_transfer(std::pair<std::uint32_t, std::uint32_t> capacity,\n         \
    \        std::pair<std::uint32_t, std::uint32_t> from,\n                 std::pair<std::uint32_t,\
    \ std::uint32_t> to, std::size_t max_states = 200000) {\n    using namespace transport_detail;\n\
    \    using P = decltype(from);\n    auto [a, b] = capacity;\n    check(from.first\
    \ <= a && from.second <= b && to.first <= a && to.second <= b && max_states >\
    \ 0);\n    struct Node {\n        P water;\n        std::size_t prev;\n      \
    \  JugMove how;\n    };\n    std::vector<Node> queue{{from, 0, JugMove::fill_a}};\n\
    \    std::map<P, std::size_t> seen{{from, 0}};\n    for (std::size_t i = 0; i\
    \ < queue.size(); ++i) {\n        auto [x, y] = queue[i].water;\n        if (queue[i].water\
    \ == to) {\n            std::vector<JugMove> ans;\n            for (auto j = i;\
    \ j; j = queue[j].prev)\n                ans.push_back(queue[j].how);\n      \
    \      std::reverse(ans.begin(), ans.end());\n            return ans;\n      \
    \  }\n        auto ab = std::min(x, b - y), ba = std::min(y, a - x);\n       \
    \ std::array<P, 6> moves{P{a, y}, P{x, b},           P{0, y},\n              \
    \                 P{x, 0}, P{x - ab, y + ab}, P{x + ba, y - ba}};\n        for\
    \ (int h = 0; h < 6; ++h)\n            if (!seen.count(moves[h])) {\n        \
    \        if (queue.size() == max_states)\n                    throw std::length_error(\"\
    jug transfer state budget\");\n                seen.emplace(moves[h], queue.size());\n\
    \                queue.push_back({moves[h], i, static_cast<JugMove>(h)});\n  \
    \          }\n    }\n    return std::nullopt;\n}\n} // namespace eez::daily\n\
    #line 2 \"daily/algorithm/SafeBankCrossing.hpp\"\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SafeBankCrossing.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/SafeBankCrossing.hpp.html\n\
    #line 7 \"daily/algorithm/SafeBankCrossing.hpp\"\nnamespace eez::daily {\n// Ferry\
    \ two species: a bank is safe if A is absent or A>=B. Both banks must remain safe.\n\
    inline std::optional<std::vector<std::pair<int, int>>>\nsafe_bank_crossing(int\
    \ a, int b, int capacity, std::size_t max_states = 200000) {\n    using namespace\
    \ transport_detail;\n    check(a >= 0 && b >= 0 && capacity >= 0);\n    using\
    \ V = std::vector<std::pair<int, int>>;\n    if (a && a < b)\n        return std::nullopt;\n\
    \    if (!a && !b)\n        return V{};\n    if (!capacity)\n        return std::nullopt;\n\
    \    if (std::int64_t(a) + b <= capacity)\n        return V{{a, b}};\n    const\
    \ auto width = std::size_t(b) + 1, height = std::size_t(a) + 1;\n    if (height\
    \ > max_states / 2 / width ||\n        height > std::size_t(std::numeric_limits<int>::max())\
    \ / 2 / width)\n        throw std::length_error(\"bank states\");\n    const auto\
    \ states = 2 * height * width;\n    auto safe = [](int x, int y) { return x ==\
    \ 0 || x >= y; };\n    auto id = [&](int x, int y, int side) { return int(2 *\
    \ (std::size_t(x) * width + y) + side); };\n    int s = id(a, b, 0), goal = id(0,\
    \ 0, 1);\n    std::vector<int> queue{s}, par(states, -1);\n    par[s] = s;\n \
    \   while (!queue.empty() && par[goal] < 0) {\n        std::vector<int> next;\n\
    \        for (int z : queue) {\n            int side = z % 2, x = int(std::size_t(z\
    \ / 2) / width), y = int(std::size_t(z / 2) % width);\n            for (int i\
    \ = 0; i <= std::min(capacity, side ? a - x : x); ++i)\n                for (int\
    \ j = int(i == 0); j <= std::min(capacity - i, side ? b - y : y); ++j) {\n   \
    \                 int nx = side ? x + i : x - i, ny = side ? y + j : y - j, nz\
    \ = id(nx, ny, 1 - side);\n                    if (par[nz] >= 0 || !safe(nx, ny)\
    \ || !safe(a - nx, b - ny))\n                        continue;\n             \
    \       par[nz] = z;\n                    next.push_back(nz);\n              \
    \  }\n        }\n        queue.swap(next);\n    }\n    if (par[goal] < 0)\n  \
    \      return std::nullopt;\n    V ans;\n    for (int z = goal; z != s; z = par[z])\
    \ {\n        std::size_t u = std::size_t(z / 2), v = std::size_t(par[z] / 2);\n\
    \        auto diff = [](int x, int y) { return std::max(x - y, y - x); };\n  \
    \      ans.emplace_back(diff(int(u / width), int(v / width)), diff(int(u % width),\
    \ int(v % width)));\n    }\n    std::reverse(ans.begin(), ans.end());\n    return\
    \ ans;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/DepotParcelPickup.hpp\"\
    \n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DepotParcelPickup.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/DepotParcelPickup.hpp.html\n\
    #line 7 \"daily/algorithm/DepotParcelPickup.hpp\"\nnamespace eez::daily {\nstruct\
    \ DepotParcelPlan {\n    std::uint64_t distance;\n    std::vector<std::vector<int>>\
    \ trips;\n};\n// Deliver at most K parcels on each run from 0; only the final\
    \ run may end away from 0.\ninline std::optional<DepotParcelPlan> depot_parcel_delivery(std::span<const\
    \ std::int32_t> addresses,\n                                                 \
    \           int capacity) {\n    using namespace transport_detail;\n    check(capacity\
    \ >= 0);\n    const int n = size(addresses.size());\n    std::vector<std::pair<U,\
    \ int>> a[2];\n    DepotParcelPlan ans{0, {}};\n    for (int i = 0; i < n; ++i)\n\
    \        if (addresses[i]) {\n            std::int64_t x = addresses[i];\n   \
    \         a[x > 0].emplace_back(U(x > 0 ? x : -x), i);\n        }\n    if (!capacity)\n\
    \        return a[0].empty() && a[1].empty() ? std::optional{ans} : std::nullopt;\n\
    \    U longest = 0;\n    std::size_t open = 0;\n    for (auto &side : a) {\n \
    \       std::sort(side.rbegin(), side.rend());\n        for (std::size_t i = 0;\
    \ i < side.size();) {\n            const U far = side[i].first;\n            if\
    \ (far > longest) {\n                longest = far;\n                open = ans.trips.size();\n\
    \            }\n            ans.distance += 2 * far;\n            auto &run =\
    \ ans.trips.emplace_back();\n            auto end = std::min(side.size(), i +\
    \ std::size_t(capacity));\n            while (i < end)\n                run.push_back(side[i++].second);\n\
    \            std::reverse(run.begin(), run.end());\n        }\n    }\n    if (longest)\
    \ {\n        ans.distance -= longest;\n        std::swap(ans.trips[open], ans.trips.back());\n\
    \    }\n    return ans;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/LinePickupLatency.hpp\"\
    \n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LinePickupLatency.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/LinePickupLatency.hpp.html\n\
    #line 8 \"daily/algorithm/LinePickupLatency.hpp\"\nnamespace eez::daily {\n//\
    \ Pay one waiting charge w per time unit until first visiting each location.\n\
    inline std::uint64_t line_pickup_latency(std::int32_t start, std::span<const std::int32_t>\
    \ pos,\n                                         std::span<const std::uint32_t>\
    \ weights,\n                                         std::size_t max_locations\
    \ = 6000) {\n    using namespace transport_detail;\n    check(pos.size() == weights.size());\n\
    \    size(pos.size());\n    std::map<std::int32_t, U> mass;\n    mass[start] =\
    \ 0;\n    for (std::size_t i = 0; i < pos.size(); ++i)\n        mass[pos[i]] +=\
    \ weights[i];\n    if (mass.size() > max_locations)\n        throw std::length_error(\"\
    line pickup latency: too many locations\");\n    const int n = size(mass.size());\n\
    \    int s = 0;\n    std::vector<std::int64_t> x;\n    std::vector<U> pref{0};\n\
    \    for (auto [p, w] : mass) {\n        if (p == start)\n            s = int(x.size());\n\
    \        x.push_back(p);\n        pref.push_back(pref.back() + w);\n    }\n  \
    \  using O = std::optional<U>;\n    struct Pair {\n        O l, r;\n    };\n \
    \   std::vector<Pair> dp(n), next(n);\n    dp[s] = {U(0), U(0)};\n    auto put\
    \ = [](O &best, O cost, U d, U w) {\n        if (!cost || (w && d > (std::numeric_limits<U>::max()\
    \ - *cost) / w))\n            return;\n        U v = *cost + d * w;\n        if\
    \ (!best || *best > v)\n            best = v;\n    };\n    for (int k = 1; k <\
    \ n; ++k) {\n        std::fill(next.begin(), next.end(), Pair{});\n        for\
    \ (int l = std::max(0, s - k + 1); l <= std::min(s, n - k); ++l) {\n         \
    \   int r = l + k - 1;\n            U w = pref.back() - (pref[r + 1] - pref[l]);\n\
    \            if (l > 0) {\n                put(next[l - 1].l, dp[l].l, x[l] -\
    \ x[l - 1], w);\n                put(next[l - 1].l, dp[l].r, x[r] - x[l - 1],\
    \ w);\n            }\n            if (r + 1 < n) {\n                put(next[l].r,\
    \ dp[l].l, x[r + 1] - x[l], w);\n                put(next[l].r, dp[l].r, x[r +\
    \ 1] - x[r], w);\n            }\n        }\n        dp.swap(next);\n    }\n  \
    \  auto a = dp[0].l, b = dp[0].r;\n    if (!a && !b)\n        throw std::overflow_error(\"\
    line pickup latency\");\n    if (!b)\n        return *a;\n    if (!a)\n      \
    \  return *b;\n    return std::min(*a, *b);\n}\n} // namespace eez::daily\n#line\
    \ 2 \"daily/algorithm/RoadRefuelStops.hpp\"\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RoadRefuelStops.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/RoadRefuelStops.hpp.html\n\
    #line 7 \"daily/algorithm/RoadRefuelStops.hpp\"\n#include <tuple>\nnamespace eez::daily\
    \ {\n// Unlimited tank, one unit of fuel per distance. Every used station transfers\
    \ its entire supply once.\ninline std::optional<std::vector<int>>\nroad_refuel_stops(std::uint32_t\
    \ goal, std::uint32_t initial,\n                  std::span<const std::pair<std::uint32_t,\
    \ std::uint32_t>> stations) {\n    using namespace transport_detail;\n    int\
    \ n = size(stations.size());\n    std::vector<std::tuple<unsigned, unsigned, int>>\
    \ s;\n    for (int i = 0; i < n; ++i) {\n        auto [p, f] = stations[i];\n\
    \        check(p <= goal);\n        s.emplace_back(p, f, i);\n    }\n    std::sort(s.begin(),\
    \ s.end());\n    std::priority_queue<std::pair<unsigned, int>> pool;\n    U reach\
    \ = initial;\n    std::size_t j = 0;\n    std::vector<int> ans;\n    while (reach\
    \ < goal) {\n        while (j < s.size() && std::get<0>(s[j]) <= reach) {\n  \
    \          auto [p, f, id] = s[j++];\n            (void)p;\n            if (f)\n\
    \                pool.emplace(f, id);\n        }\n        if (pool.empty())\n\
    \            return std::nullopt;\n        auto [fuel, id] = pool.top();\n   \
    \     pool.pop();\n        reach += fuel;\n        ans.push_back(id);\n    }\n\
    \    std::sort(ans.begin(), ans.end(), [&](int u, int v) {\n        return std::pair{stations[u].first,\
    \ u} < std::pair{stations[v].first, v};\n    });\n    return ans;\n}\n} // namespace\
    \ eez::daily\n#line 11 \"tests/sequence_transport/batch04.cpp\"\n#include <iostream>\n\
    #line 13 \"tests/sequence_transport/batch04.cpp\"\n#include <set>\n#line 15 \"\
    tests/sequence_transport/batch04.cpp\"\n#include <random>\n#include <numeric>\n\
    #include <cstdlib>\nusing namespace std;\nusing namespace eez::daily;\nusing V\
    \ = vector<int>;\nusing W = vector<uint32_t>;\nusing U = uint64_t;\nusing P =\
    \ pair<int, int>;\nusing E = vector<P>;\nint checks = 0;\nvoid ck(bool x) {\n\
    \    ++checks;\n    if (!x) {\n        cerr << \"check: \" << checks << '\\n';\n\
    \        abort();\n    }\n}\ntemplate <class S, class F> map<S, int> bfs(S s,\
    \ F gen) {\n    map<S, int> d;\n    queue<S> q;\n    d[s] = 0;\n    q.push(s);\n\
    \    while (!q.empty()) {\n        auto x = q.front();\n        q.pop();\n   \
    \     gen(x, [&](const S &y) {\n            if (d.emplace(y, d[x] + 1).second)\n\
    \                q.push(y);\n        });\n    }\n    return d;\n}\nV bits(int\
    \ n, int mask) {\n    V a(n);\n    for (int i = 0; i < n; ++i)\n        a[i] =\
    \ mask >> i & 1;\n    return a;\n}\nvoid stock(mt19937 &r) {\n    for (int z =\
    \ 0; z < 900; ++z) {\n        int n = 1 + r() % 5, m = r() % 6;\n        W p(n);\n\
    \        for (auto &x : p)\n            x = r() % 4;\n        vector<StockShippingArc>\
    \ arcs;\n        for (int i = 0; i < m; ++i)\n            arcs.push_back({int(r()\
    \ % n), int(r() % n), uint32_t(r() % 4U)});\n        W rem = p, delta(n);\n  \
    \      set<W> feasible;\n        auto rec = [&](auto &&self, int i) -> void {\n\
    \            if (i == m) {\n                W q(n);\n                for (int\
    \ v = 0; v < n; ++v)\n                    q[v] = rem[v] + delta[v];\n        \
    \        feasible.insert(q);\n                return;\n            }\n       \
    \     auto [u, v, cap] = arcs[i];\n            auto avail = min(rem[u], cap);\n\
    \            for (unsigned f = 0; f <= avail; ++f) {\n                rem[u] -=\
    \ f;\n                delta[v] += f;\n                self(self, i + 1);\n   \
    \             rem[u] += f;\n                delta[v] -= f;\n            }\n  \
    \      };\n        rec(rec, 0);\n        vector<W> qs(feasible.begin(), feasible.end());\n\
    \        for (int j = 0; j < 5; ++j) {\n            W q(n);\n            for (auto\
    \ &x : q)\n                x = r() % 5;\n            qs.push_back(q);\n      \
    \  }\n        for (auto &q : qs) {\n            auto plan = single_round_stock_delivery(p,\
    \ q, arcs);\n            ck(bool(plan) == feasible.count(q));\n            if\
    \ (!plan)\n                continue;\n            W out(n), in(n);\n         \
    \   for (int i = 0; i < m; ++i) {\n                auto [u, v, c] = arcs[i];\n\
    \                auto x = (*plan)[i];\n                ck(x <= c);\n         \
    \       out[u] += x;\n                in[v] += x;\n            }\n           \
    \ for (int i = 0; i < n; ++i)\n                ck(out[i] <= p[i] && p[i] - out[i]\
    \ + in[i] == q[i]);\n        }\n    }\n}\nvoid anonymous(mt19937 &r) {\n    for\
    \ (int z = 0; z < 240; ++z) {\n        int n = 1 + r() % 5, rounds = r() % 4,\
    \ s = int(r() % (1 << n));\n        E e;\n        vector<V> g(n);\n        for\
    \ (int u = 0; u < n; ++u)\n            for (int v = 0; v < u; ++v)\n         \
    \       if (r() % 2) {\n                    e.emplace_back(u, v);\n          \
    \          g[u].push_back(v);\n                    g[v].push_back(u);\n      \
    \          }\n        set<int> cur{s};\n        for (int h = 0; h < rounds; ++h)\
    \ {\n            set<int> next;\n            for (int x : cur) {\n           \
    \     V to(n, -1);\n                auto go = [&](auto &&self, int i, int occ)\
    \ -> void {\n                    if (i == n) {\n                        next.insert(occ);\n\
    \                        return;\n                    }\n                    if\
    \ (!(x >> i & 1)) {\n                        self(self, i + 1, occ);\n       \
    \                 return;\n                    }\n                    auto move\
    \ = [&](int v) {\n                        if ((occ >> v & 1) || (i != v && to[v]\
    \ == i))\n                            return;\n                        to[i] =\
    \ v;\n                        self(self, i + 1, occ | 1 << v);\n             \
    \           to[i] = -1;\n                    };\n                    move(i);\n\
    \                    for (int v : g[i])\n                        move(v);\n  \
    \              };\n                go(go, 0, 0);\n            }\n            cur.swap(next);\n\
    \        }\n        for (int goal = 0; goal < (1 << n); ++goal) {\n          \
    \  auto plan = anonymous_deadline_routing(bits(n, s), bits(n, goal), e, rounds);\n\
    \            ck(bool(plan) == cur.count(goal));\n            if (!plan)\n    \
    \            continue;\n            int x = s;\n            for (auto &day : *plan)\
    \ {\n                int src = 0, dest = 0;\n                set<P> moves(day.begin(),\
    \ day.end());\n                for (auto [u, v] : day) {\n                   \
    \ ck((x >> u & 1) && !(src >> u & 1) && !(dest >> v & 1) && !moves.count({v, u})\
    \ &&\n                       find(g[u].begin(), g[u].end(), v) != g[u].end());\n\
    \                    src |= 1 << u;\n                    dest |= 1 << v;\n   \
    \             }\n                ck(!(dest & (x ^ src)));\n                x =\
    \ (x ^ src) | dest;\n            }\n            ck(x == goal);\n        }\n  \
    \  }\n}\nvoid pairwalk(mt19937 &r) {\n    for (int z = 0; z < 240; ++z) {\n  \
    \      int n = 1 + r() % 5;\n        V col(n);\n        for (auto &x : col)\n\
    \            x = r() % 3;\n        E e;\n        set<P> allowed;\n        for\
    \ (int i = 0; i < n; ++i)\n            for (int j = 0; j < n; ++j)\n         \
    \       if (r() % 2) {\n                    e.emplace_back(i, j);\n          \
    \          allowed.insert({i, j});\n                }\n        P start{r() % n,\
    \ r() % n};\n        auto dist = bfs(start, [&](P x, auto add) {\n           \
    \ for (int a = 0; a < n; ++a)\n                for (int b = 0; b < n; ++b)\n \
    \                   if (col[a] != col[b] && allowed.count({x.first, a}) && allowed.count({x.second,\
    \ b}))\n                        add(P{a, b});\n        });\n        for (int u\
    \ = 0; u < n; ++u)\n            for (int v = 0; v < n; ++v) {\n              \
    \  P goal{u, v};\n                auto plan = distinct_color_pair_walk(col, e,\
    \ start, goal);\n                ck(bool(plan) == dist.count(goal));\n       \
    \         if (!plan)\n                    continue;\n                ck(int(plan->size())\
    \ == 1 + dist[goal] && plan->front() == start &&\n                   plan->back()\
    \ == goal);\n                for (size_t k = 1; k < plan->size(); ++k) {\n   \
    \                 auto [a, b] = (*plan)[k - 1];\n                    auto [c,\
    \ d] = (*plan)[k];\n                    ck(col[c] != col[d] && allowed.count({a,\
    \ c}) && allowed.count({b, d}));\n                }\n            }\n    }\n}\n\
    void cycles(mt19937 &r) {\n    for (int z = 0; z < 300; ++z) {\n        int n\
    \ = 2 + r() % 4, m = r() % 8;\n        E arcs;\n        for (int i = 0; i < m;\
    \ ++i) {\n            int u = r() % n, v = r() % (n - 1);\n            if (v >=\
    \ u)\n                ++v;\n            arcs.emplace_back(u, v);\n        }\n\
    \        auto dist = bfs(0, [&](int s, auto add) {\n            E cur = arcs;\n\
    \            for (int i = 0; i < m; ++i)\n                if (s >> i & 1)\n  \
    \                  swap(cur[i].first, cur[i].second);\n            for (int root\
    \ = 0; root < n; ++root) {\n                auto path = [&](auto &&self, int u,\
    \ int seen, int mask) -> void {\n                    for (int i = 0; i < m; ++i)\n\
    \                        if (cur[i].first == u) {\n                          \
    \  int v = cur[i].second;\n                            if (v == root)\n      \
    \                          add(s ^ mask ^ (1 << i));\n                       \
    \     else if (!(seen >> v & 1))\n                                self(self, v,\
    \ seen | 1 << v, mask | 1 << i);\n                        }\n                };\n\
    \                path(path, root, 1 << root, 0);\n            }\n        });\n\
    \        for (int t = 0; t < (1 << m); ++t) {\n            auto s = directed_cycle_reorient(n,\
    \ arcs, bits(m, t));\n            ck(bool(s) == dist.count(t));\n            if\
    \ (!s)\n                continue;\n            E cur = arcs;\n            int\
    \ mask = 0;\n            for (auto &cy : *s) {\n                set<int> used;\n\
    \                for (size_t j = 0; j < cy.size(); ++j) {\n                  \
    \  auto [u, v] = cur[cy[j]];\n                    ck(used.insert(u).second &&\
    \ v == cur[cy[(j + 1) % cy.size()]].first);\n                }\n             \
    \   for (int i : cy) {\n                    swap(cur[i].first, cur[i].second);\n\
    \                    mask ^= 1 << i;\n                }\n            }\n     \
    \       ck(mask == t);\n        }\n    }\n}\nvoid settlement(mt19937 &r) {\n \
    \   for (int rep = 0; rep < 180; ++rep) {\n        int n = 1 + r() % 5;\n    \
    \    W p(n);\n        for (int j = 0; j < 4; ++j)\n            ++p[r() % n];\n\
    \        auto all = bfs(p, [&](W x, auto add) {\n            for (int i = 0; i\
    \ < n; ++i)\n                for (int j = 0; j < n; ++j)\n                   \
    \ if (i != j) {\n                        unsigned avail = x[i];\n            \
    \            for (unsigned k = 1; k <= avail; ++k) {\n                       \
    \     x[i] -= k;\n                            x[j] += k;\n                   \
    \         add(x);\n                            x[j] -= k;\n                  \
    \          x[i] += k;\n                        }\n                    }\n    \
    \    });\n        for (auto &[q, minimum] : all) {\n            auto plan = minimum_settlement_transfers(p,\
    \ q);\n            ck(plan && int(plan->size()) == minimum);\n            auto\
    \ x = p;\n            for (auto [from, to, amt] : *plan) {\n                ck(amt\
    \ > 0 && amt <= x[from] && from != to);\n                x[from] -= amt;\n   \
    \             x[to] += amt;\n            }\n            ck(x == q);\n        }\n\
    \    }\n}\nvoid jugs() {\n    using S = pair<unsigned, unsigned>;\n    for (unsigned\
    \ A = 0; A < 6; ++A)\n        for (unsigned B = 0; B < 6; ++B)\n            for\
    \ (unsigned x = 0; x <= A; ++x)\n                for (unsigned y = 0; y <= B;\
    \ ++y) {\n                    auto act = [&](S p, int k) -> S {\n            \
    \            if (k == 0)\n                            p.first = A;\n         \
    \               else if (k == 1)\n                            p.second = B;\n\
    \                        else if (k == 2)\n                            p.first\
    \ = 0;\n                        else if (k == 3)\n                           \
    \ p.second = 0;\n                        else if (k == 4) {\n                \
    \            while (p.first && p.second < B) {\n                             \
    \   --p.first;\n                                ++p.second;\n                \
    \            }\n                        } else {\n                           \
    \ while (p.second && p.first < A) {\n                                --p.second;\n\
    \                                ++p.first;\n                            }\n \
    \                       }\n                        return p;\n               \
    \     };\n                    S start{x, y};\n                    auto dist =\
    \ bfs(start, [&](S p, auto add) {\n                        for (int k = 0; k <\
    \ 6; ++k)\n                            add(act(p, k));\n                    });\n\
    \                    for (unsigned u = 0; u <= A; ++u)\n                     \
    \   for (unsigned v = 0; v <= B; ++v) {\n                            S t{u, v};\n\
    \                            auto ans = two_jug_transfer({A, B}, start, t);\n\
    \                            ck(bool(ans) == dist.count(t));\n               \
    \             if (ans) {\n                                ck(int(ans->size())\
    \ == dist[t]);\n                                auto cur = start;\n          \
    \                      for (auto k : *ans)\n                                 \
    \   cur = act(cur, int(k));\n                                ck(cur == t);\n \
    \                           }\n                        }\n                }\n\
    }\nvoid banks() {\n    for (int a = 0; a < 6; ++a)\n        for (int b = 0; b\
    \ < 6; ++b)\n            for (int k = 0; k < 5; ++k) {\n                if (a\
    \ + b > 8)\n                    continue;\n                auto result = safe_bank_crossing(a,\
    \ b, k);\n                if (a && a < b) {\n                    ck(!result);\n\
    \                    continue;\n                }\n                if (!a && !b)\
    \ {\n                    ck(result && result->empty());\n                    continue;\n\
    \                }\n                int n = a + b, all = (1 << n) - 1;\n     \
    \           auto counts = [&](int s) {\n                    return P{popcount(unsigned(s\
    \ & ((1 << a) - 1))), popcount(unsigned(s >> a))};\n                };\n     \
    \           auto good = [&](int s) {\n                    auto [x, y] = counts(s);\n\
    \                    return !x || x >= y;\n                };\n              \
    \  auto dist = bfs(P{0, 0}, [&](P s, auto add) {\n                    int avail\
    \ = s.second ? s.first : (all ^ s.first);\n                    for (int sub =\
    \ avail; sub; sub = (sub - 1) & avail)\n                        if (popcount(unsigned(sub))\
    \ <= k) {\n                            int out = s.first ^ sub;\n            \
    \                if (good(out) && good(all ^ out))\n                         \
    \       add(P{out, 1 - s.second});\n                        }\n              \
    \  });\n                P goal{all, 1};\n                ck(bool(result) == dist.count(goal));\n\
    \                if (result) {\n                    ck(int(result->size()) ==\
    \ dist[goal]);\n                    int x = a, y = b, side = 0;\n            \
    \        for (auto [u, v] : *result) {\n                        ck(u + v > 0 &&\
    \ u + v <= k);\n                        x += side ? u : -u;\n                \
    \        y += side ? v : -v;\n                        ck(0 <= x && x <= a && 0\
    \ <= y && y <= b && (!x || x >= y) &&\n                           (a == x || a\
    \ - x >= b - y));\n                        side ^= 1;\n                    }\n\
    \                    ck(!x && !y);\n                }\n            }\n}\nvoid\
    \ depot(mt19937 &r) {\n    for (int z = 0; z < 900; ++z) {\n        int n = r()\
    \ % 9, k = r() % 5;\n        V a(n);\n        for (auto &x : a)\n            x\
    \ = int(r() % 13) - 6;\n        V nz;\n        for (int x : a)\n            if\
    \ (x)\n                nz.push_back(x);\n        int m = int(nz.size());\n   \
    \     int full = (1 << m) - 1, inf = 100000;\n        V closed(1 << m, inf), open(1\
    \ << m, inf);\n        closed[0] = open[0] = 0;\n        for (int s = 1; s <=\
    \ full; ++s)\n            for (int t = s; t; t = (t - 1) & s) {\n            \
    \    if (popcount(unsigned(t)) > k)\n                    continue;\n         \
    \       int l = 0, u = 0;\n                for (int j = 0; j < m; ++j)\n     \
    \               if (t >> j & 1) {\n                        l = min(l, nz[j]);\n\
    \                        u = max(u, nz[j]);\n                    }\n         \
    \       int c = 2 * (u - l), o = (u - l) + min(u, -l);\n                closed[s]\
    \ = min(closed[s], closed[s ^ t] + c);\n                open[s] = min(open[s],\
    \ closed[s ^ t] + o);\n            }\n        auto sol = depot_parcel_delivery(a,\
    \ k);\n        ck(bool(sol) == (open[full] < inf));\n        if (sol) {\n    \
    \        ck(sol->distance == U(open[full]));\n            V seen(n);\n       \
    \     int dist = 0;\n            for (size_t j = 0; j < sol->trips.size(); ++j)\
    \ {\n                auto &tr = sol->trips[j];\n                ck(int(tr.size())\
    \ <= k);\n                int cur = 0;\n                for (int id : tr) {\n\
    \                    ck(!seen[id]++);\n                    dist += abs(cur - a[id]);\n\
    \                    cur = a[id];\n                }\n                if (j +\
    \ 1 < sol->trips.size())\n                    dist += abs(cur);\n            }\n\
    \            ck(dist == open[full]);\n            for (int i = 0; i < n; ++i)\n\
    \                ck((a[i] != 0) == (seen[i] != 0));\n        }\n    }\n}\nvoid\
    \ road(mt19937 &r) {\n    for (int z = 0; z < 1200; ++z) {\n        int n = r()\
    \ % 8;\n        V p(n), per(n);\n        W w(n);\n        for (int i = 0; i <\
    \ n; ++i) {\n            p[i] = int(r() % 11) - 5;\n            w[i] = r() % 8;\n\
    \        }\n        iota(per.begin(), per.end(), 0);\n        int start = int(r()\
    \ % 11) - 5, best = 99999;\n        do {\n            int cost = 0, time = 0,\
    \ cur = start;\n            for (int id : per) {\n                time += abs(p[id]\
    \ - cur);\n                cost += time * int(w[id]);\n                cur = p[id];\n\
    \            }\n            best = min(best, cost);\n        } while (next_permutation(per.begin(),\
    \ per.end()));\n        ck(line_pickup_latency(start, p, w) == U(best));\n   \
    \     unsigned dest = r() % 20, init = r() % 15;\n        vector<pair<unsigned,\
    \ unsigned>> s;\n        for (int i = 0; i < n; ++i)\n            s.emplace_back(r()\
    \ % (dest + 1), r() % 14);\n        best = 9999;\n        for (int m = 0; m <\
    \ (1 << n); ++m) {\n            vector<pair<unsigned, unsigned>> chosen;\n   \
    \         for (int i = 0; i < n; ++i)\n                if (m >> i & 1)\n     \
    \               chosen.push_back(s[i]);\n            sort(chosen.begin(), chosen.end());\n\
    \            unsigned reach = init;\n            bool ok = true;\n           \
    \ for (auto [x, f] : chosen) {\n                if (x > reach)\n             \
    \       ok = false;\n                reach += f;\n            }\n            if\
    \ (ok && reach >= dest)\n                best = min(best, int(chosen.size()));\n\
    \        }\n        auto plan = road_refuel_stops(dest, init, s);\n        ck(bool(plan)\
    \ == (best < 9999));\n        if (plan) {\n            ck(int(plan->size()) ==\
    \ best);\n            unsigned reach = init;\n            for (int i : *plan)\
    \ {\n                ck(s[i].first <= reach);\n                reach += s[i].second;\n\
    \            }\n            ck(reach >= dest);\n        }\n    }\n}\nint main()\
    \ {\n    mt19937 r(20261225);\n    stock(r);\n    anonymous(r);\n    pairwalk(r);\n\
    \    cycles(r);\n    settlement(r);\n    jugs();\n    banks();\n    depot(r);\n\
    \    road(r);\n    ck(!minimum_settlement_transfers(W{1}, W{2}));\n    ck(!single_round_stock_delivery(W{0,\
    \ 0, 1}, W{1, 0, 0},\n                                    vector<StockShippingArc>{{2,\
    \ 1, 1}, {1, 0, 1}}));\n    ck(line_pickup_latency(INT32_MIN, V{INT32_MAX}, W{UINT32_MAX})\
    \ == U(UINT32_MAX) * UINT32_MAX);\n    cout << \"graph transport: \" << checks\
    \ << \" checks\\n\";\n}\n"
  code: "#include \"../../daily/algorithm/SingleRoundStockDelivery.hpp\"\n#include\
    \ \"../../daily/algorithm/AnonymousDeadlineRouting.hpp\"\n#include \"../../daily/algorithm/DistinctColorPairWalk.hpp\"\
    \n#include \"../../daily/algorithm/DirectedCycleReorientation.hpp\"\n#include\
    \ \"../../daily/algorithm/MinimumSettlementTransfers.hpp\"\n#include \"../../daily/algorithm/TwoJugTransfer.hpp\"\
    \n#include \"../../daily/algorithm/SafeBankCrossing.hpp\"\n#include \"../../daily/algorithm/DepotParcelPickup.hpp\"\
    \n#include \"../../daily/algorithm/LinePickupLatency.hpp\"\n#include \"../../daily/algorithm/RoadRefuelStops.hpp\"\
    \n#include <iostream>\n#include <queue>\n#include <set>\n#include <map>\n#include\
    \ <random>\n#include <numeric>\n#include <cstdlib>\nusing namespace std;\nusing\
    \ namespace eez::daily;\nusing V = vector<int>;\nusing W = vector<uint32_t>;\n\
    using U = uint64_t;\nusing P = pair<int, int>;\nusing E = vector<P>;\nint checks\
    \ = 0;\nvoid ck(bool x) {\n    ++checks;\n    if (!x) {\n        cerr << \"check:\
    \ \" << checks << '\\n';\n        abort();\n    }\n}\ntemplate <class S, class\
    \ F> map<S, int> bfs(S s, F gen) {\n    map<S, int> d;\n    queue<S> q;\n    d[s]\
    \ = 0;\n    q.push(s);\n    while (!q.empty()) {\n        auto x = q.front();\n\
    \        q.pop();\n        gen(x, [&](const S &y) {\n            if (d.emplace(y,\
    \ d[x] + 1).second)\n                q.push(y);\n        });\n    }\n    return\
    \ d;\n}\nV bits(int n, int mask) {\n    V a(n);\n    for (int i = 0; i < n; ++i)\n\
    \        a[i] = mask >> i & 1;\n    return a;\n}\nvoid stock(mt19937 &r) {\n \
    \   for (int z = 0; z < 900; ++z) {\n        int n = 1 + r() % 5, m = r() % 6;\n\
    \        W p(n);\n        for (auto &x : p)\n            x = r() % 4;\n      \
    \  vector<StockShippingArc> arcs;\n        for (int i = 0; i < m; ++i)\n     \
    \       arcs.push_back({int(r() % n), int(r() % n), uint32_t(r() % 4U)});\n  \
    \      W rem = p, delta(n);\n        set<W> feasible;\n        auto rec = [&](auto\
    \ &&self, int i) -> void {\n            if (i == m) {\n                W q(n);\n\
    \                for (int v = 0; v < n; ++v)\n                    q[v] = rem[v]\
    \ + delta[v];\n                feasible.insert(q);\n                return;\n\
    \            }\n            auto [u, v, cap] = arcs[i];\n            auto avail\
    \ = min(rem[u], cap);\n            for (unsigned f = 0; f <= avail; ++f) {\n \
    \               rem[u] -= f;\n                delta[v] += f;\n               \
    \ self(self, i + 1);\n                rem[u] += f;\n                delta[v] -=\
    \ f;\n            }\n        };\n        rec(rec, 0);\n        vector<W> qs(feasible.begin(),\
    \ feasible.end());\n        for (int j = 0; j < 5; ++j) {\n            W q(n);\n\
    \            for (auto &x : q)\n                x = r() % 5;\n            qs.push_back(q);\n\
    \        }\n        for (auto &q : qs) {\n            auto plan = single_round_stock_delivery(p,\
    \ q, arcs);\n            ck(bool(plan) == feasible.count(q));\n            if\
    \ (!plan)\n                continue;\n            W out(n), in(n);\n         \
    \   for (int i = 0; i < m; ++i) {\n                auto [u, v, c] = arcs[i];\n\
    \                auto x = (*plan)[i];\n                ck(x <= c);\n         \
    \       out[u] += x;\n                in[v] += x;\n            }\n           \
    \ for (int i = 0; i < n; ++i)\n                ck(out[i] <= p[i] && p[i] - out[i]\
    \ + in[i] == q[i]);\n        }\n    }\n}\nvoid anonymous(mt19937 &r) {\n    for\
    \ (int z = 0; z < 240; ++z) {\n        int n = 1 + r() % 5, rounds = r() % 4,\
    \ s = int(r() % (1 << n));\n        E e;\n        vector<V> g(n);\n        for\
    \ (int u = 0; u < n; ++u)\n            for (int v = 0; v < u; ++v)\n         \
    \       if (r() % 2) {\n                    e.emplace_back(u, v);\n          \
    \          g[u].push_back(v);\n                    g[v].push_back(u);\n      \
    \          }\n        set<int> cur{s};\n        for (int h = 0; h < rounds; ++h)\
    \ {\n            set<int> next;\n            for (int x : cur) {\n           \
    \     V to(n, -1);\n                auto go = [&](auto &&self, int i, int occ)\
    \ -> void {\n                    if (i == n) {\n                        next.insert(occ);\n\
    \                        return;\n                    }\n                    if\
    \ (!(x >> i & 1)) {\n                        self(self, i + 1, occ);\n       \
    \                 return;\n                    }\n                    auto move\
    \ = [&](int v) {\n                        if ((occ >> v & 1) || (i != v && to[v]\
    \ == i))\n                            return;\n                        to[i] =\
    \ v;\n                        self(self, i + 1, occ | 1 << v);\n             \
    \           to[i] = -1;\n                    };\n                    move(i);\n\
    \                    for (int v : g[i])\n                        move(v);\n  \
    \              };\n                go(go, 0, 0);\n            }\n            cur.swap(next);\n\
    \        }\n        for (int goal = 0; goal < (1 << n); ++goal) {\n          \
    \  auto plan = anonymous_deadline_routing(bits(n, s), bits(n, goal), e, rounds);\n\
    \            ck(bool(plan) == cur.count(goal));\n            if (!plan)\n    \
    \            continue;\n            int x = s;\n            for (auto &day : *plan)\
    \ {\n                int src = 0, dest = 0;\n                set<P> moves(day.begin(),\
    \ day.end());\n                for (auto [u, v] : day) {\n                   \
    \ ck((x >> u & 1) && !(src >> u & 1) && !(dest >> v & 1) && !moves.count({v, u})\
    \ &&\n                       find(g[u].begin(), g[u].end(), v) != g[u].end());\n\
    \                    src |= 1 << u;\n                    dest |= 1 << v;\n   \
    \             }\n                ck(!(dest & (x ^ src)));\n                x =\
    \ (x ^ src) | dest;\n            }\n            ck(x == goal);\n        }\n  \
    \  }\n}\nvoid pairwalk(mt19937 &r) {\n    for (int z = 0; z < 240; ++z) {\n  \
    \      int n = 1 + r() % 5;\n        V col(n);\n        for (auto &x : col)\n\
    \            x = r() % 3;\n        E e;\n        set<P> allowed;\n        for\
    \ (int i = 0; i < n; ++i)\n            for (int j = 0; j < n; ++j)\n         \
    \       if (r() % 2) {\n                    e.emplace_back(i, j);\n          \
    \          allowed.insert({i, j});\n                }\n        P start{r() % n,\
    \ r() % n};\n        auto dist = bfs(start, [&](P x, auto add) {\n           \
    \ for (int a = 0; a < n; ++a)\n                for (int b = 0; b < n; ++b)\n \
    \                   if (col[a] != col[b] && allowed.count({x.first, a}) && allowed.count({x.second,\
    \ b}))\n                        add(P{a, b});\n        });\n        for (int u\
    \ = 0; u < n; ++u)\n            for (int v = 0; v < n; ++v) {\n              \
    \  P goal{u, v};\n                auto plan = distinct_color_pair_walk(col, e,\
    \ start, goal);\n                ck(bool(plan) == dist.count(goal));\n       \
    \         if (!plan)\n                    continue;\n                ck(int(plan->size())\
    \ == 1 + dist[goal] && plan->front() == start &&\n                   plan->back()\
    \ == goal);\n                for (size_t k = 1; k < plan->size(); ++k) {\n   \
    \                 auto [a, b] = (*plan)[k - 1];\n                    auto [c,\
    \ d] = (*plan)[k];\n                    ck(col[c] != col[d] && allowed.count({a,\
    \ c}) && allowed.count({b, d}));\n                }\n            }\n    }\n}\n\
    void cycles(mt19937 &r) {\n    for (int z = 0; z < 300; ++z) {\n        int n\
    \ = 2 + r() % 4, m = r() % 8;\n        E arcs;\n        for (int i = 0; i < m;\
    \ ++i) {\n            int u = r() % n, v = r() % (n - 1);\n            if (v >=\
    \ u)\n                ++v;\n            arcs.emplace_back(u, v);\n        }\n\
    \        auto dist = bfs(0, [&](int s, auto add) {\n            E cur = arcs;\n\
    \            for (int i = 0; i < m; ++i)\n                if (s >> i & 1)\n  \
    \                  swap(cur[i].first, cur[i].second);\n            for (int root\
    \ = 0; root < n; ++root) {\n                auto path = [&](auto &&self, int u,\
    \ int seen, int mask) -> void {\n                    for (int i = 0; i < m; ++i)\n\
    \                        if (cur[i].first == u) {\n                          \
    \  int v = cur[i].second;\n                            if (v == root)\n      \
    \                          add(s ^ mask ^ (1 << i));\n                       \
    \     else if (!(seen >> v & 1))\n                                self(self, v,\
    \ seen | 1 << v, mask | 1 << i);\n                        }\n                };\n\
    \                path(path, root, 1 << root, 0);\n            }\n        });\n\
    \        for (int t = 0; t < (1 << m); ++t) {\n            auto s = directed_cycle_reorient(n,\
    \ arcs, bits(m, t));\n            ck(bool(s) == dist.count(t));\n            if\
    \ (!s)\n                continue;\n            E cur = arcs;\n            int\
    \ mask = 0;\n            for (auto &cy : *s) {\n                set<int> used;\n\
    \                for (size_t j = 0; j < cy.size(); ++j) {\n                  \
    \  auto [u, v] = cur[cy[j]];\n                    ck(used.insert(u).second &&\
    \ v == cur[cy[(j + 1) % cy.size()]].first);\n                }\n             \
    \   for (int i : cy) {\n                    swap(cur[i].first, cur[i].second);\n\
    \                    mask ^= 1 << i;\n                }\n            }\n     \
    \       ck(mask == t);\n        }\n    }\n}\nvoid settlement(mt19937 &r) {\n \
    \   for (int rep = 0; rep < 180; ++rep) {\n        int n = 1 + r() % 5;\n    \
    \    W p(n);\n        for (int j = 0; j < 4; ++j)\n            ++p[r() % n];\n\
    \        auto all = bfs(p, [&](W x, auto add) {\n            for (int i = 0; i\
    \ < n; ++i)\n                for (int j = 0; j < n; ++j)\n                   \
    \ if (i != j) {\n                        unsigned avail = x[i];\n            \
    \            for (unsigned k = 1; k <= avail; ++k) {\n                       \
    \     x[i] -= k;\n                            x[j] += k;\n                   \
    \         add(x);\n                            x[j] -= k;\n                  \
    \          x[i] += k;\n                        }\n                    }\n    \
    \    });\n        for (auto &[q, minimum] : all) {\n            auto plan = minimum_settlement_transfers(p,\
    \ q);\n            ck(plan && int(plan->size()) == minimum);\n            auto\
    \ x = p;\n            for (auto [from, to, amt] : *plan) {\n                ck(amt\
    \ > 0 && amt <= x[from] && from != to);\n                x[from] -= amt;\n   \
    \             x[to] += amt;\n            }\n            ck(x == q);\n        }\n\
    \    }\n}\nvoid jugs() {\n    using S = pair<unsigned, unsigned>;\n    for (unsigned\
    \ A = 0; A < 6; ++A)\n        for (unsigned B = 0; B < 6; ++B)\n            for\
    \ (unsigned x = 0; x <= A; ++x)\n                for (unsigned y = 0; y <= B;\
    \ ++y) {\n                    auto act = [&](S p, int k) -> S {\n            \
    \            if (k == 0)\n                            p.first = A;\n         \
    \               else if (k == 1)\n                            p.second = B;\n\
    \                        else if (k == 2)\n                            p.first\
    \ = 0;\n                        else if (k == 3)\n                           \
    \ p.second = 0;\n                        else if (k == 4) {\n                \
    \            while (p.first && p.second < B) {\n                             \
    \   --p.first;\n                                ++p.second;\n                \
    \            }\n                        } else {\n                           \
    \ while (p.second && p.first < A) {\n                                --p.second;\n\
    \                                ++p.first;\n                            }\n \
    \                       }\n                        return p;\n               \
    \     };\n                    S start{x, y};\n                    auto dist =\
    \ bfs(start, [&](S p, auto add) {\n                        for (int k = 0; k <\
    \ 6; ++k)\n                            add(act(p, k));\n                    });\n\
    \                    for (unsigned u = 0; u <= A; ++u)\n                     \
    \   for (unsigned v = 0; v <= B; ++v) {\n                            S t{u, v};\n\
    \                            auto ans = two_jug_transfer({A, B}, start, t);\n\
    \                            ck(bool(ans) == dist.count(t));\n               \
    \             if (ans) {\n                                ck(int(ans->size())\
    \ == dist[t]);\n                                auto cur = start;\n          \
    \                      for (auto k : *ans)\n                                 \
    \   cur = act(cur, int(k));\n                                ck(cur == t);\n \
    \                           }\n                        }\n                }\n\
    }\nvoid banks() {\n    for (int a = 0; a < 6; ++a)\n        for (int b = 0; b\
    \ < 6; ++b)\n            for (int k = 0; k < 5; ++k) {\n                if (a\
    \ + b > 8)\n                    continue;\n                auto result = safe_bank_crossing(a,\
    \ b, k);\n                if (a && a < b) {\n                    ck(!result);\n\
    \                    continue;\n                }\n                if (!a && !b)\
    \ {\n                    ck(result && result->empty());\n                    continue;\n\
    \                }\n                int n = a + b, all = (1 << n) - 1;\n     \
    \           auto counts = [&](int s) {\n                    return P{popcount(unsigned(s\
    \ & ((1 << a) - 1))), popcount(unsigned(s >> a))};\n                };\n     \
    \           auto good = [&](int s) {\n                    auto [x, y] = counts(s);\n\
    \                    return !x || x >= y;\n                };\n              \
    \  auto dist = bfs(P{0, 0}, [&](P s, auto add) {\n                    int avail\
    \ = s.second ? s.first : (all ^ s.first);\n                    for (int sub =\
    \ avail; sub; sub = (sub - 1) & avail)\n                        if (popcount(unsigned(sub))\
    \ <= k) {\n                            int out = s.first ^ sub;\n            \
    \                if (good(out) && good(all ^ out))\n                         \
    \       add(P{out, 1 - s.second});\n                        }\n              \
    \  });\n                P goal{all, 1};\n                ck(bool(result) == dist.count(goal));\n\
    \                if (result) {\n                    ck(int(result->size()) ==\
    \ dist[goal]);\n                    int x = a, y = b, side = 0;\n            \
    \        for (auto [u, v] : *result) {\n                        ck(u + v > 0 &&\
    \ u + v <= k);\n                        x += side ? u : -u;\n                \
    \        y += side ? v : -v;\n                        ck(0 <= x && x <= a && 0\
    \ <= y && y <= b && (!x || x >= y) &&\n                           (a == x || a\
    \ - x >= b - y));\n                        side ^= 1;\n                    }\n\
    \                    ck(!x && !y);\n                }\n            }\n}\nvoid\
    \ depot(mt19937 &r) {\n    for (int z = 0; z < 900; ++z) {\n        int n = r()\
    \ % 9, k = r() % 5;\n        V a(n);\n        for (auto &x : a)\n            x\
    \ = int(r() % 13) - 6;\n        V nz;\n        for (int x : a)\n            if\
    \ (x)\n                nz.push_back(x);\n        int m = int(nz.size());\n   \
    \     int full = (1 << m) - 1, inf = 100000;\n        V closed(1 << m, inf), open(1\
    \ << m, inf);\n        closed[0] = open[0] = 0;\n        for (int s = 1; s <=\
    \ full; ++s)\n            for (int t = s; t; t = (t - 1) & s) {\n            \
    \    if (popcount(unsigned(t)) > k)\n                    continue;\n         \
    \       int l = 0, u = 0;\n                for (int j = 0; j < m; ++j)\n     \
    \               if (t >> j & 1) {\n                        l = min(l, nz[j]);\n\
    \                        u = max(u, nz[j]);\n                    }\n         \
    \       int c = 2 * (u - l), o = (u - l) + min(u, -l);\n                closed[s]\
    \ = min(closed[s], closed[s ^ t] + c);\n                open[s] = min(open[s],\
    \ closed[s ^ t] + o);\n            }\n        auto sol = depot_parcel_delivery(a,\
    \ k);\n        ck(bool(sol) == (open[full] < inf));\n        if (sol) {\n    \
    \        ck(sol->distance == U(open[full]));\n            V seen(n);\n       \
    \     int dist = 0;\n            for (size_t j = 0; j < sol->trips.size(); ++j)\
    \ {\n                auto &tr = sol->trips[j];\n                ck(int(tr.size())\
    \ <= k);\n                int cur = 0;\n                for (int id : tr) {\n\
    \                    ck(!seen[id]++);\n                    dist += abs(cur - a[id]);\n\
    \                    cur = a[id];\n                }\n                if (j +\
    \ 1 < sol->trips.size())\n                    dist += abs(cur);\n            }\n\
    \            ck(dist == open[full]);\n            for (int i = 0; i < n; ++i)\n\
    \                ck((a[i] != 0) == (seen[i] != 0));\n        }\n    }\n}\nvoid\
    \ road(mt19937 &r) {\n    for (int z = 0; z < 1200; ++z) {\n        int n = r()\
    \ % 8;\n        V p(n), per(n);\n        W w(n);\n        for (int i = 0; i <\
    \ n; ++i) {\n            p[i] = int(r() % 11) - 5;\n            w[i] = r() % 8;\n\
    \        }\n        iota(per.begin(), per.end(), 0);\n        int start = int(r()\
    \ % 11) - 5, best = 99999;\n        do {\n            int cost = 0, time = 0,\
    \ cur = start;\n            for (int id : per) {\n                time += abs(p[id]\
    \ - cur);\n                cost += time * int(w[id]);\n                cur = p[id];\n\
    \            }\n            best = min(best, cost);\n        } while (next_permutation(per.begin(),\
    \ per.end()));\n        ck(line_pickup_latency(start, p, w) == U(best));\n   \
    \     unsigned dest = r() % 20, init = r() % 15;\n        vector<pair<unsigned,\
    \ unsigned>> s;\n        for (int i = 0; i < n; ++i)\n            s.emplace_back(r()\
    \ % (dest + 1), r() % 14);\n        best = 9999;\n        for (int m = 0; m <\
    \ (1 << n); ++m) {\n            vector<pair<unsigned, unsigned>> chosen;\n   \
    \         for (int i = 0; i < n; ++i)\n                if (m >> i & 1)\n     \
    \               chosen.push_back(s[i]);\n            sort(chosen.begin(), chosen.end());\n\
    \            unsigned reach = init;\n            bool ok = true;\n           \
    \ for (auto [x, f] : chosen) {\n                if (x > reach)\n             \
    \       ok = false;\n                reach += f;\n            }\n            if\
    \ (ok && reach >= dest)\n                best = min(best, int(chosen.size()));\n\
    \        }\n        auto plan = road_refuel_stops(dest, init, s);\n        ck(bool(plan)\
    \ == (best < 9999));\n        if (plan) {\n            ck(int(plan->size()) ==\
    \ best);\n            unsigned reach = init;\n            for (int i : *plan)\
    \ {\n                ck(s[i].first <= reach);\n                reach += s[i].second;\n\
    \            }\n            ck(reach >= dest);\n        }\n    }\n}\nint main()\
    \ {\n    mt19937 r(20261225);\n    stock(r);\n    anonymous(r);\n    pairwalk(r);\n\
    \    cycles(r);\n    settlement(r);\n    jugs();\n    banks();\n    depot(r);\n\
    \    road(r);\n    ck(!minimum_settlement_transfers(W{1}, W{2}));\n    ck(!single_round_stock_delivery(W{0,\
    \ 0, 1}, W{1, 0, 0},\n                                    vector<StockShippingArc>{{2,\
    \ 1, 1}, {1, 0, 1}}));\n    ck(line_pickup_latency(INT32_MIN, V{INT32_MAX}, W{UINT32_MAX})\
    \ == U(UINT32_MAX) * UINT32_MAX);\n    cout << \"graph transport: \" << checks\
    \ << \" checks\\n\";\n}\n"
  dependsOn:
  - daily/algorithm/SingleRoundStockDelivery.hpp
  - daily/algorithm/detail/TransportTree.hpp
  - daily/graph/MaxFlow.hpp
  - daily/algorithm/AnonymousDeadlineRouting.hpp
  - daily/algorithm/DistinctColorPairWalk.hpp
  - daily/algorithm/DirectedCycleReorientation.hpp
  - daily/algorithm/MinimumSettlementTransfers.hpp
  - daily/algorithm/TwoJugTransfer.hpp
  - daily/algorithm/SafeBankCrossing.hpp
  - daily/algorithm/DepotParcelPickup.hpp
  - daily/algorithm/LinePickupLatency.hpp
  - daily/algorithm/RoadRefuelStops.hpp
  isVerificationFile: false
  path: tests/sequence_transport/batch04.cpp
  requiredBy: []
  timestamp: '2026-12-25 02:14:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_transport/batch04.cpp
layout: document
redirect_from:
- /library/tests/sequence_transport/batch04.cpp
- /library/tests/sequence_transport/batch04.cpp.html
title: tests/sequence_transport/batch04.cpp
---
