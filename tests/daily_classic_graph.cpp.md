---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/graph/BellmanFord.hpp
    title: "\u8CA0\u8FBA\u3092\u542B\u3080\u5358\u4E00\u59CB\u70B9\u6700\u77ED\u8DEF"
  - icon: ':heavy_check_mark:'
    path: daily/graph/Lowlink.hpp
    title: "\u6A4B\u30FB\u95A2\u7BC0\u70B9\u30FB\u4E8C\u8FBA\u9023\u7D50\u6210\u5206"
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
  bundledCode: "#line 2 \"daily/graph/BellmanFord.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/BellmanFord.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <limits>\n#include <span>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\n\nstruct BellmanFordEdge\
    \ { int from, to; long long cost; };\n\nstruct BellmanFordResult {\n    enum class\
    \ State { unreachable, finite, negative_infinity };\n    int source;\n    std::vector<State>\
    \ state;\n    std::vector<long long> distance;\n    std::vector<int> parent;\n\
    \    std::vector<std::size_t> parent_edge;\n\n    // Empty for a nonfinite target\
    \ or the empty path to the source.\n    std::vector<std::size_t> edge_path(int\
    \ target) const {\n        if (state.at(target) != State::finite) return {};\n\
    \        std::vector<std::size_t> p;\n        for (int v = target; v != source;\
    \ v = parent[v]) p.push_back(parent_edge[v]);\n        std::reverse(p.begin(),\
    \ p.end());\n        return p;\n    }\n};\n\ninline BellmanFordResult bellman_ford(int\
    \ n, std::span<const BellmanFordEdge> edges, int source) {\n    using State =\
    \ BellmanFordResult::State;\n    if (n < 0 || source < 0 || source >= n) throw\
    \ std::invalid_argument(\"invalid graph size or source\");\n    const auto check\
    \ = [&](int v) {\n        if (v < 0 || v >= n) throw std::out_of_range(\"Bellman-Ford\
    \ vertex\");\n    };\n    std::vector<std::vector<int>> adj(n);\n    for (auto\
    \ [u, v, w] : edges) {\n        check(u); check(v);\n        adj[u].push_back(v);\n\
    \    }\n    BellmanFordResult res{source, std::vector<State>(n), std::vector<long\
    \ long>(n),\n                          std::vector<int>(n, -1), std::vector<std::size_t>(n,\
    \ edges.size())};\n    res.state[source] = State::finite;\n    std::vector<int>\
    \ affected;\n    for (int k = 0; k < n; ++k) {\n        bool changed = false;\n\
    \        for (std::size_t i = 0; i < edges.size(); ++i) {\n            auto [u,\
    \ v, w] = edges[i];\n            if (res.state[u] != State::finite || res.state[v]\
    \ == State::negative_infinity) continue;\n            auto d = res.distance[u];\n\
    \            if ((w > 0 && d > std::numeric_limits<long long>::max() - w) ||\n\
    \                (w < 0 && d < std::numeric_limits<long long>::min() - w))\n \
    \               throw std::overflow_error(\"Bellman-Ford relaxation overflow\"\
    );\n            d += w;\n            if (res.state[v] == State::unreachable ||\
    \ d < res.distance[v]) {\n                changed = true;\n                if\
    \ (k == n - 1) {\n                    // Mark on enqueue, including during this\
    \ scan, so a\n                    // vertex with many relaxable incoming edges\
    \ is visited once.\n                    res.state[v] = State::negative_infinity;\n\
    \                    affected.push_back(v);\n                } else {\n      \
    \              res.state[v] = State::finite;\n                    res.distance[v]\
    \ = d; res.parent[v] = u; res.parent_edge[v] = i;\n                }\n       \
    \     }\n        }\n        if (!changed) return res;\n    }\n    for (std::size_t\
    \ i = 0; i < affected.size(); ++i)\n        for (int v : adj[affected[i]])\n \
    \           if (res.state[v] != State::negative_infinity) {\n                res.state[v]\
    \ = State::negative_infinity;\n                affected.push_back(v);\n      \
    \      }\n    return res;\n}\n\n} // namespace eez::daily\n#line 2 \"daily/graph/Lowlink.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/graph/Lowlink.hpp.html\n#line 7\
    \ \"daily/graph/Lowlink.hpp\"\n#include <utility>\n#line 9 \"daily/graph/Lowlink.hpp\"\
    \n\nnamespace eez::daily {\n\nstruct Lowlink {\n    struct Bridge { int from_component,\
    \ to_component; std::size_t edge_id; };\n    std::vector<int> order, low, component;\n\
    \    std::vector<bool> articulation, is_bridge;\n    std::vector<std::vector<int>>\
    \ groups;\n    std::vector<Bridge> bridge_forest;\n\n    Lowlink(int n, std::span<const\
    \ std::pair<int, int>> edges) {\n        if (n < 0) throw std::invalid_argument(\"\
    negative graph size\");\n        using Size = std::size_t;\n        const Size\
    \ no_edge = edges.size();\n        std::vector<std::vector<Size>> adj(n);\n  \
    \      for (Size i = 0; i < edges.size(); ++i) {\n            auto [u, v] = edges[i];\n\
    \            if (u < 0 || u >= n || v < 0 || v >= n) throw std::out_of_range(\"\
    lowlink vertex\");\n            adj[u].push_back(i); adj[v].push_back(i);\n  \
    \      }\n        const auto other = [&](int v, Size i) {\n            auto [a,\
    \ b] = edges[i];\n            return v == a ? b : a;\n        };\n        order.assign(n,\
    \ -1); low.resize(n);\n        articulation.resize(n); is_bridge.resize(edges.size());\n\
    \        struct Frame { int v; Size incoming, next = 0; };\n        std::vector<Frame>\
    \ dfs;\n        int timer = 0;\n        for (int r = 0; r < n; ++r) {\n      \
    \      if (order[r] != -1) continue;\n            dfs.push_back({r, no_edge});\n\
    \            order[r] = low[r] = timer++;\n            int root_children = 0;\n\
    \            while (!dfs.empty()) {\n                auto& f = dfs.back();\n \
    \               int v = f.v;\n                if (f.next < adj[v].size()) {\n\
    \                    Size i = adj[v][f.next++];\n                    if (i ==\
    \ f.incoming) continue;\n                    int w = other(v, i);\n          \
    \          if (order[w] == -1) {\n                        if (v == r) ++root_children;\n\
    \                        order[w] = low[w] = timer++;\n                      \
    \  dfs.push_back({w, i});\n                    } else low[v] = std::min(low[v],\
    \ order[w]);\n                } else {\n                    const Size i = f.incoming;\n\
    \                    dfs.pop_back();\n                    if (i == no_edge) break;\n\
    \                    int p = dfs.back().v;\n                    low[p] = std::min(low[p],\
    \ low[v]);\n                    is_bridge[i] = low[v] > order[p];\n          \
    \          if (p != r && low[v] >= order[p]) articulation[p] = true;\n       \
    \         }\n            }\n            articulation[r] = root_children > 1;\n\
    \        }\n        component.assign(n, -1);\n        for (int r = 0; r < n; ++r)\
    \ {\n            if (component[r] != -1) continue;\n            int c = static_cast<int>(groups.size());\n\
    \            groups.push_back({r}); component[r] = c;\n            auto& group\
    \ = groups.back();\n            for (Size j = 0; j < group.size(); ++j) {\n  \
    \              int v = group[j];\n                for (auto i : adj[v]) {\n  \
    \                  int w = other(v, i);\n                    if (!is_bridge[i]\
    \ && component[w] == -1) {\n                        component[w] = c;\n      \
    \                  group.push_back(w);\n                    }\n              \
    \  }\n            }\n        }\n        for (Size i = 0; i < edges.size(); ++i)\
    \ {\n            if (!is_bridge[i]) continue;\n            auto [u, v] = edges[i];\n\
    \            bridge_forest.push_back({component[u], component[v], i});\n     \
    \   }\n    }\n};\n\n} // namespace eez::daily\n#line 2 \"daily/graph/MaxFlow.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/graph/MaxFlow.hpp.html\n#line 6\
    \ \"daily/graph/MaxFlow.hpp\"\n#include <queue>\n#line 9 \"daily/graph/MaxFlow.hpp\"\
    \n\nnamespace eez::daily {\n\n// Dinic's algorithm with an explicit DFS stack.\n\
    class MaxFlow {\n    struct Arc { int to; long long cap; };\n    std::vector<std::vector<std::size_t>>\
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
    };\n\n} // namespace eez::daily\n#line 4 \"tests/daily_classic_graph.cpp\"\n#include\
    \ <cassert>\n#include <random>\n\nusing namespace eez::daily;\nusing Pair = std::pair<int,\
    \ int>;\n\nstd::vector<int> labels(int n, const std::vector<Pair>& es, int removed,\n\
    \                        const std::vector<bool>& skip) {\n    std::vector<int>\
    \ p(n, -1);\n    for (int r = 0; r < n; ++r) if (r != removed && p[r] == -1) {\n\
    \        p[r] = r;\n        bool changed;\n        do {\n            changed =\
    \ false;\n            for (std::size_t i = 0; i < es.size(); ++i) if (!skip[i])\
    \ {\n                auto [u,v] = es[i];\n                if (u == removed ||\
    \ v == removed) continue;\n                if (p[v] == r) std::swap(u,v);\n  \
    \              if (p[u] == r && p[v] == -1) {\n                    p[v] = r; changed\
    \ = true;\n                }\n            }\n        } while (changed);\n    }\n\
    \    return p;\n}\n\nint main() {\n    std::mt19937 rng(129087);\n    auto sample\
    \ = [&](int n) { return int(rng() % n); };\n    for (int z = 0; z < 2400; ++z)\
    \ {\n        int n = 1 + sample(9), m = sample(25);\n        std::vector<Pair>\
    \ es(m);\n        for (auto& [u,v] : es) { u = sample(n); v = sample(n); }\n \
    \       Lowlink g(n, es);\n        std::vector<bool> skip(m);\n        const auto\
    \ count = [&](const auto& p) {\n            int c = 0; for (int i = 0; i < n;\
    \ ++i) c += p[i] == i; return c;\n        };\n        int c = count(labels(n,\
    \ es, -1, skip));\n        for (int e = 0; e < m; ++e) {\n            skip[e]\
    \ = true;\n            assert((count(labels(n, es, -1, skip)) > c) == g.is_bridge[e]);\n\
    \            skip[e] = false;\n        }\n        for (int v = 0; v < n; ++v)\n\
    \            assert((count(labels(n, es, v, skip)) > c) == g.articulation[v]);\n\
    \        auto p = labels(n, es, -1, g.is_bridge);\n        assert(count(p) ==\
    \ static_cast<int>(g.groups.size()));\n        for (int i = 0; i < n; ++i) for\
    \ (int j = 0; j < n; ++j)\n            assert((p[i] == p[j]) == (g.component[i]\
    \ == g.component[j]));\n        assert(g.bridge_forest.size() == static_cast<std::size_t>(count(p)\
    \ - c));\n        for (auto [a,b,e] : g.bridge_forest) {\n            assert(g.is_bridge[e]);\n\
    \            assert(a == g.component[es[e].first] && b == g.component[es[e].second]);\n\
    \        }\n    }\n    for (int z = 0; z < 2000; ++z) {\n        int n = 2 + sample(7),\
    \ m = sample(30), s = sample(n), t = sample(n - 1);\n        t += t >= s;\n  \
    \      MaxFlow g(n);\n        for (int e = 0; e < m; ++e) {\n            int u\
    \ = sample(n), v = sample(n), c = sample(20);\n            assert(g.add_edge(u,v,c)\
    \ == static_cast<std::size_t>(e));\n        }\n        long long want = 1000000;\n\
    \        for (int mask = 0; mask < (1<<n); ++mask) {\n            if (!(mask>>s&1)\
    \ || (mask>>t&1)) continue;\n            long long c = 0;\n            for (int\
    \ e = 0; e < m; ++e) {\n                auto [u,v,cap,f] = g.edge(e);\n      \
    \          assert(f == 0);\n                if ((mask>>u&1) && !(mask>>v&1)) c\
    \ += cap;\n            }\n            want = std::min(want,c);\n        }\n  \
    \      const int limit = sample(30);\n        const auto a = g.flow(s,t,limit),\
    \ b = g.flow(s,t);\n        assert(a == std::min<long long>(limit,want) && a+b\
    \ == want && g.flow(s,t) == 0);\n        auto src = g.min_cut(s);\n        assert(src[s]\
    \ && !src[t]);\n        long long cut = 0;\n        std::vector<long long> net(n);\n\
    \        for (int e = 0; e < m; ++e) {\n            auto [u,v,cap,f] = g.edge(e);\n\
    \            assert(0 <= f && f <= cap);\n            net[u] += f; net[v] -= f;\n\
    \            if (src[u] && !src[v]) cut += cap;\n        }\n        assert(cut\
    \ == want);\n        for (int u = 0; u < n; ++u) assert(net[u] == (u == s ? want\
    \ : u == t ? -want : 0));\n    }\n    using State = BellmanFordResult::State;\n\
    \    for (int z = 0; z < 3500; ++z) {\n        constexpr int inf = 100000000;\n\
    \        const int n = 1 + sample(9), m = sample(30), s = sample(n);\n       \
    \ std::vector<BellmanFordEdge> es;\n        std::vector d(n, std::vector(n, inf));\n\
    \        for (int u = 0; u < n; ++u) d[u][u] = 0;\n        for (int i = 0; i <\
    \ m; ++i) {\n            int u = sample(n), v = sample(n), w = sample(17)-6;\n\
    \            es.push_back({u,v,w});\n            d[u][v] = std::min(d[u][v],w);\n\
    \        }\n        for (int k = 0; k < n; ++k) for (int u = 0; u < n; ++u) for\
    \ (int v = 0; v < n; ++v)\n            if (d[u][k] != inf && d[k][v] != inf) d[u][v]\
    \ = std::min(d[u][v], d[u][k]+d[k][v]);\n        auto r = bellman_ford(n, es,\
    \ s);\n        for (int t = 0; t < n; ++t) {\n            bool affected = false;\n\
    \            for (int k = 0; k < n; ++k) affected |= d[s][k] != inf && d[k][k]\
    \ < 0 && d[k][t] != inf;\n            if (affected) assert(r.state[t] == State::negative_infinity);\n\
    \            else if (d[s][t] == inf) assert(r.state[t] == State::unreachable);\n\
    \            else {\n                assert(r.state[t] == State::finite && r.distance[t]\
    \ == d[s][t]);\n                long long cost = 0;\n                int u = s;\n\
    \                auto p = r.edge_path(t);\n                assert(p.size() < static_cast<std::size_t>(n));\n\
    \                for (auto i : p) {\n                    auto [a,b,w] = es[i];\n\
    \                    assert(a == u); u = b; cost += w;\n                }\n  \
    \              assert(u == t && cost == d[s][t]);\n            }\n        }\n\
    \    }\n    {\n        // During the final relaxation scan, every descending-cost\
    \ parallel\n        // edge qualifies before vertex 1 propagates its negative\
    \ infinity.\n        // Its large outgoing list must be visited only once.\n \
    \       constexpr int m = 100000;\n        std::vector<BellmanFordEdge> parallel;\n\
    \        for (int i = 0; i < m; ++i) parallel.push_back({0,1,-i});\n        for\
    \ (int i = 0; i < m; ++i) parallel.push_back({1,1,0});\n        parallel.push_back({0,0,-2LL*m});\n\
    \        auto r = bellman_ford(2, parallel, 0);\n        assert(r.state[0] ==\
    \ State::negative_infinity && r.state[1] == State::negative_infinity);\n    }\n\
    \    constexpr int n = 200000;\n    std::vector<Pair> chain;\n    MaxFlow flow(n);\n\
    \    for (int u = 1; u < n; ++u) { chain.emplace_back(u-1,u); flow.add_edge(u-1,u,3);\
    \ }\n    Lowlink g(n, chain);\n    assert(g.groups.size() == n && g.bridge_forest.size()\
    \ == n-1 && flow.flow(0,n-1) == 3);\n    assert(Lowlink(0, {}).groups.empty());\n\
    \    MaxFlow huge(2);\n    auto loop = huge.add_edge(0,0,7), edge = huge.add_edge(0,1,std::numeric_limits<long\
    \ long>::max());\n    assert(huge.flow(0,1) == std::numeric_limits<long long>::max());\n\
    \    assert(huge.edge(loop).flow == 0 && huge.edge(edge).flow == huge.edge(edge).capacity);\n\
    \    constexpr auto lo = std::numeric_limits<long long>::min();\n    constexpr\
    \ auto hi = std::numeric_limits<long long>::max();\n    std::vector<BellmanFordEdge>\
    \ exact{{0,1,lo},{0,2,hi}};\n    auto r = bellman_ford(3, exact, 0);\n    assert(r.distance[1]\
    \ == lo && r.distance[2] == hi);\n    exact.emplace_back(1,2,-1);\n    try { bellman_ford(3,\
    \ exact, 0); assert(false); } catch (const std::overflow_error&) {}\n}\n"
  code: "#include \"../daily/graph/BellmanFord.hpp\"\n#include \"../daily/graph/Lowlink.hpp\"\
    \n#include \"../daily/graph/MaxFlow.hpp\"\n#include <cassert>\n#include <random>\n\
    \nusing namespace eez::daily;\nusing Pair = std::pair<int, int>;\n\nstd::vector<int>\
    \ labels(int n, const std::vector<Pair>& es, int removed,\n                  \
    \      const std::vector<bool>& skip) {\n    std::vector<int> p(n, -1);\n    for\
    \ (int r = 0; r < n; ++r) if (r != removed && p[r] == -1) {\n        p[r] = r;\n\
    \        bool changed;\n        do {\n            changed = false;\n         \
    \   for (std::size_t i = 0; i < es.size(); ++i) if (!skip[i]) {\n            \
    \    auto [u,v] = es[i];\n                if (u == removed || v == removed) continue;\n\
    \                if (p[v] == r) std::swap(u,v);\n                if (p[u] == r\
    \ && p[v] == -1) {\n                    p[v] = r; changed = true;\n          \
    \      }\n            }\n        } while (changed);\n    }\n    return p;\n}\n\
    \nint main() {\n    std::mt19937 rng(129087);\n    auto sample = [&](int n) {\
    \ return int(rng() % n); };\n    for (int z = 0; z < 2400; ++z) {\n        int\
    \ n = 1 + sample(9), m = sample(25);\n        std::vector<Pair> es(m);\n     \
    \   for (auto& [u,v] : es) { u = sample(n); v = sample(n); }\n        Lowlink\
    \ g(n, es);\n        std::vector<bool> skip(m);\n        const auto count = [&](const\
    \ auto& p) {\n            int c = 0; for (int i = 0; i < n; ++i) c += p[i] ==\
    \ i; return c;\n        };\n        int c = count(labels(n, es, -1, skip));\n\
    \        for (int e = 0; e < m; ++e) {\n            skip[e] = true;\n        \
    \    assert((count(labels(n, es, -1, skip)) > c) == g.is_bridge[e]);\n       \
    \     skip[e] = false;\n        }\n        for (int v = 0; v < n; ++v)\n     \
    \       assert((count(labels(n, es, v, skip)) > c) == g.articulation[v]);\n  \
    \      auto p = labels(n, es, -1, g.is_bridge);\n        assert(count(p) == static_cast<int>(g.groups.size()));\n\
    \        for (int i = 0; i < n; ++i) for (int j = 0; j < n; ++j)\n           \
    \ assert((p[i] == p[j]) == (g.component[i] == g.component[j]));\n        assert(g.bridge_forest.size()\
    \ == static_cast<std::size_t>(count(p) - c));\n        for (auto [a,b,e] : g.bridge_forest)\
    \ {\n            assert(g.is_bridge[e]);\n            assert(a == g.component[es[e].first]\
    \ && b == g.component[es[e].second]);\n        }\n    }\n    for (int z = 0; z\
    \ < 2000; ++z) {\n        int n = 2 + sample(7), m = sample(30), s = sample(n),\
    \ t = sample(n - 1);\n        t += t >= s;\n        MaxFlow g(n);\n        for\
    \ (int e = 0; e < m; ++e) {\n            int u = sample(n), v = sample(n), c =\
    \ sample(20);\n            assert(g.add_edge(u,v,c) == static_cast<std::size_t>(e));\n\
    \        }\n        long long want = 1000000;\n        for (int mask = 0; mask\
    \ < (1<<n); ++mask) {\n            if (!(mask>>s&1) || (mask>>t&1)) continue;\n\
    \            long long c = 0;\n            for (int e = 0; e < m; ++e) {\n   \
    \             auto [u,v,cap,f] = g.edge(e);\n                assert(f == 0);\n\
    \                if ((mask>>u&1) && !(mask>>v&1)) c += cap;\n            }\n \
    \           want = std::min(want,c);\n        }\n        const int limit = sample(30);\n\
    \        const auto a = g.flow(s,t,limit), b = g.flow(s,t);\n        assert(a\
    \ == std::min<long long>(limit,want) && a+b == want && g.flow(s,t) == 0);\n  \
    \      auto src = g.min_cut(s);\n        assert(src[s] && !src[t]);\n        long\
    \ long cut = 0;\n        std::vector<long long> net(n);\n        for (int e =\
    \ 0; e < m; ++e) {\n            auto [u,v,cap,f] = g.edge(e);\n            assert(0\
    \ <= f && f <= cap);\n            net[u] += f; net[v] -= f;\n            if (src[u]\
    \ && !src[v]) cut += cap;\n        }\n        assert(cut == want);\n        for\
    \ (int u = 0; u < n; ++u) assert(net[u] == (u == s ? want : u == t ? -want : 0));\n\
    \    }\n    using State = BellmanFordResult::State;\n    for (int z = 0; z < 3500;\
    \ ++z) {\n        constexpr int inf = 100000000;\n        const int n = 1 + sample(9),\
    \ m = sample(30), s = sample(n);\n        std::vector<BellmanFordEdge> es;\n \
    \       std::vector d(n, std::vector(n, inf));\n        for (int u = 0; u < n;\
    \ ++u) d[u][u] = 0;\n        for (int i = 0; i < m; ++i) {\n            int u\
    \ = sample(n), v = sample(n), w = sample(17)-6;\n            es.push_back({u,v,w});\n\
    \            d[u][v] = std::min(d[u][v],w);\n        }\n        for (int k = 0;\
    \ k < n; ++k) for (int u = 0; u < n; ++u) for (int v = 0; v < n; ++v)\n      \
    \      if (d[u][k] != inf && d[k][v] != inf) d[u][v] = std::min(d[u][v], d[u][k]+d[k][v]);\n\
    \        auto r = bellman_ford(n, es, s);\n        for (int t = 0; t < n; ++t)\
    \ {\n            bool affected = false;\n            for (int k = 0; k < n; ++k)\
    \ affected |= d[s][k] != inf && d[k][k] < 0 && d[k][t] != inf;\n            if\
    \ (affected) assert(r.state[t] == State::negative_infinity);\n            else\
    \ if (d[s][t] == inf) assert(r.state[t] == State::unreachable);\n            else\
    \ {\n                assert(r.state[t] == State::finite && r.distance[t] == d[s][t]);\n\
    \                long long cost = 0;\n                int u = s;\n           \
    \     auto p = r.edge_path(t);\n                assert(p.size() < static_cast<std::size_t>(n));\n\
    \                for (auto i : p) {\n                    auto [a,b,w] = es[i];\n\
    \                    assert(a == u); u = b; cost += w;\n                }\n  \
    \              assert(u == t && cost == d[s][t]);\n            }\n        }\n\
    \    }\n    {\n        // During the final relaxation scan, every descending-cost\
    \ parallel\n        // edge qualifies before vertex 1 propagates its negative\
    \ infinity.\n        // Its large outgoing list must be visited only once.\n \
    \       constexpr int m = 100000;\n        std::vector<BellmanFordEdge> parallel;\n\
    \        for (int i = 0; i < m; ++i) parallel.push_back({0,1,-i});\n        for\
    \ (int i = 0; i < m; ++i) parallel.push_back({1,1,0});\n        parallel.push_back({0,0,-2LL*m});\n\
    \        auto r = bellman_ford(2, parallel, 0);\n        assert(r.state[0] ==\
    \ State::negative_infinity && r.state[1] == State::negative_infinity);\n    }\n\
    \    constexpr int n = 200000;\n    std::vector<Pair> chain;\n    MaxFlow flow(n);\n\
    \    for (int u = 1; u < n; ++u) { chain.emplace_back(u-1,u); flow.add_edge(u-1,u,3);\
    \ }\n    Lowlink g(n, chain);\n    assert(g.groups.size() == n && g.bridge_forest.size()\
    \ == n-1 && flow.flow(0,n-1) == 3);\n    assert(Lowlink(0, {}).groups.empty());\n\
    \    MaxFlow huge(2);\n    auto loop = huge.add_edge(0,0,7), edge = huge.add_edge(0,1,std::numeric_limits<long\
    \ long>::max());\n    assert(huge.flow(0,1) == std::numeric_limits<long long>::max());\n\
    \    assert(huge.edge(loop).flow == 0 && huge.edge(edge).flow == huge.edge(edge).capacity);\n\
    \    constexpr auto lo = std::numeric_limits<long long>::min();\n    constexpr\
    \ auto hi = std::numeric_limits<long long>::max();\n    std::vector<BellmanFordEdge>\
    \ exact{{0,1,lo},{0,2,hi}};\n    auto r = bellman_ford(3, exact, 0);\n    assert(r.distance[1]\
    \ == lo && r.distance[2] == hi);\n    exact.emplace_back(1,2,-1);\n    try { bellman_ford(3,\
    \ exact, 0); assert(false); } catch (const std::overflow_error&) {}\n}\n"
  dependsOn:
  - daily/graph/BellmanFord.hpp
  - daily/graph/Lowlink.hpp
  - daily/graph/MaxFlow.hpp
  isVerificationFile: false
  path: tests/daily_classic_graph.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_classic_graph.cpp
layout: document
redirect_from:
- /library/tests/daily_classic_graph.cpp
- /library/tests/daily_classic_graph.cpp.html
title: tests/daily_classic_graph.cpp
---
