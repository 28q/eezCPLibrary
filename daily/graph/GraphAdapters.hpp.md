---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/graph/BellmanFord.hpp
    title: "\u8CA0\u8FBA\u3092\u542B\u3080\u5358\u4E00\u59CB\u70B9\u6700\u77ED\u8DEF"
  - icon: ':warning:'
    path: daily/graph/FloydWarshall.hpp
    title: "\u5168\u70B9\u5BFE\u6700\u77ED\u8DEF\u30FB\u8CA0\u9589\u8DEF\u5224\u5B9A"
  - icon: ':heavy_check_mark:'
    path: daily/graph/Graph.hpp
    title: "\u8FBA ID \u3068\u91CD\u307F\u3092\u4E00\u5143\u7BA1\u7406\u3059\u308B\
      \u30B0\u30E9\u30D5\u30C6\u30F3\u30D7\u30EC\u30FC\u30C8"
  - icon: ':heavy_check_mark:'
    path: daily/graph/MaxFlow.hpp
    title: "\u6700\u5927\u6D41\u30FB\u6700\u5C0F\u30AB\u30C3\u30C8"
  - icon: ':warning:'
    path: daily/graph/MinCostFlow.hpp
    title: "\u6700\u5C0F\u8CBB\u7528\u6D41\u30FB\u8CBB\u7528\u306E\u6298\u308C\u7DDA"
  - icon: ':heavy_check_mark:'
    path: daily/graph/ShortestPath.hpp
    title: "\u975E\u8CA0\u8FBA\u306E\u6700\u77ED\u8DEF\uFF1ABFS\u30FB0\u20131 BFS\u30FB\
      Dijkstra"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/graph_template.cpp
    title: tests/graph_template.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/graph/GraphAdapters.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/graph/GraphAdapters.hpp
  bundledCode: "#line 2 \"daily/graph/GraphAdapters.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/GraphAdapters.hpp.html\n\
    #line 2 \"daily/graph/Graph.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/Graph.hpp.html\n\
    #include <cstddef>\n#include <istream>\n#include <limits>\n#include <span>\n#include\
    \ <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\
    \n// Each logical edge has one stable ID and one authoritative cost.\n// An undirected\
    \ self-loop has two adjacency entries, both with the same ID.\ntemplate<class\
    \ Cost = long long, bool Directed = false>\nclass Graph {\npublic:\n    using\
    \ cost_type = Cost;\n    static constexpr bool directed = Directed;\n    struct\
    \ Edge { int from, to; Cost cost; int id; };\n    struct Arc { int to, id; };\n\
    \nprivate:\n    std::vector<Edge> edges_;\n    std::vector<std::vector<Arc>> adj_;\n\
    \n    void check(int v) const {\n        if (v < 0 || v >= size()) throw std::out_of_range(\"\
    Graph vertex\");\n    }\n\npublic:\n    explicit Graph(int n = 0) {\n        if\
    \ (n < 0) throw std::invalid_argument(\"negative Graph size\");\n        adj_.resize(n);\n\
    \    }\n    int size() const { return static_cast<int>(adj_.size()); }\n    int\
    \ edge_count() const { return static_cast<int>(edges_.size()); }\n    const std::vector<Arc>&\
    \ operator[](int v) const { check(v); return adj_[v]; }\n    const std::vector<Edge>&\
    \ edges() const { return edges_; }\n    const Edge& edge(int id) const { return\
    \ edges_.at(id); }\n    const Cost& cost(const Arc& a) const { return edge(a.id).cost;\
    \ }\n    void set_cost(int id, const Cost& cost) { edges_.at(id).cost = cost;\
    \ }\n    void reserve_edges(int m) {\n        if (m < 0) throw std::invalid_argument(\"\
    negative edge reservation\");\n        edges_.reserve(m);\n    }\n    int add_vertex()\
    \ {\n        if (size() == std::numeric_limits<int>::max()) throw std::length_error(\"\
    Graph size\");\n        adj_.emplace_back();\n        return size() - 1;\n   \
    \ }\n    int add_edge(int u, int v, const Cost& cost = Cost{1}) {\n        check(u);\
    \ check(v);\n        if (edge_count() == std::numeric_limits<int>::max()) throw\
    \ std::length_error(\"Graph edges\");\n        int id = edge_count();\n      \
    \  // Roll back appended entries if an allocation or a Cost copy throws.\n   \
    \     edges_.push_back({u, v, cost, id});\n        try {\n            adj_[u].push_back({v,\
    \ id});\n            if constexpr (!Directed) {\n                try { adj_[v].push_back({u,\
    \ id}); }\n                catch (...) { adj_[u].pop_back(); throw; }\n      \
    \      }\n        } catch (...) { edges_.pop_back(); throw; }\n        return\
    \ id;\n    }\n    std::vector<std::size_t> out_degrees() const {\n        std::vector<std::size_t>\
    \ d(size());\n        for (int v = 0; v < size(); ++v) d[v] = adj_[v].size();\n\
    \        return d;\n    }\n    std::vector<std::size_t> in_degrees() const {\n\
    \        if constexpr (!Directed) return out_degrees();\n        std::vector<std::size_t>\
    \ d(size());\n        for (const auto& e : edges_) ++d[e.to];\n        return\
    \ d;\n    }\n    std::vector<std::pair<int, int>> endpoints() const {\n      \
    \  std::vector<std::pair<int, int>> result;\n        result.reserve(edges_.size());\n\
    \        for (const auto& e : edges_) result.emplace_back(e.from, e.to);\n   \
    \     return result;\n    }\n    std::vector<std::vector<int>> adjacency() const\
    \ {\n        std::vector<std::vector<int>> result(size());\n        for (int v\
    \ = 0; v < size(); ++v) {\n            result[v].reserve(adj_[v].size());\n  \
    \          for (auto a : adj_[v]) result[v].push_back(a.to);\n        }\n    \
    \    return result;\n    }\n    std::vector<std::vector<std::pair<int, Cost>>>\
    \ weighted_adjacency() const {\n        std::vector<std::vector<std::pair<int,\
    \ Cost>>> result(size());\n        for (int v = 0; v < size(); ++v) {\n      \
    \      result[v].reserve(adj_[v].size());\n            for (auto a : adj_[v])\
    \ result[v].emplace_back(a.to, cost(a));\n        }\n        return result;\n\
    \    }\n    // CSR is an independent snapshot. Iterate csr[v] just like g[v].\n\
    \    struct CSR {\n        std::vector<std::size_t> offsets;\n        std::vector<Arc>\
    \ arcs;\n        int size() const { return static_cast<int>(offsets.size()) -\
    \ 1; }\n        std::span<const Arc> operator[](int v) const {\n            if\
    \ (v < 0 || v >= size()) throw std::out_of_range(\"CSR vertex\");\n          \
    \  return std::span<const Arc>(arcs).subspan(offsets[v], offsets[v+1]-offsets[v]);\n\
    \        }\n    };\n    CSR csr() const {\n        CSR result;\n        result.offsets.push_back(0);\n\
    \        for (const auto& row : adj_) result.offsets.push_back(result.offsets.back()\
    \ + row.size());\n        result.arcs.reserve(result.offsets.back());\n      \
    \  for (const auto& row : adj_) result.arcs.insert(result.arcs.end(), row.begin(),\
    \ row.end());\n        return result;\n    }\n    // Reversal and forgetting directions\
    \ preserve logical edge IDs.\n    Graph reversed() const {\n        if constexpr\
    \ (!Directed) return *this;\n        Graph result(size()); result.reserve_edges(edge_count());\n\
    \        for (const auto& e : edges_) result.add_edge(e.to, e.from, e.cost);\n\
    \        return result;\n    }\n    Graph<Cost, false> as_undirected() const {\n\
    \        Graph<Cost, false> result(size()); result.reserve_edges(edge_count());\n\
    \        for (const auto& e : edges_) result.add_edge(e.from, e.to, e.cost);\n\
    \        return result;\n    }\n    // The new vertex i corresponds to vertices[i].\
    \ New edge i maps to edge_ids[i].\n    // Duplicate vertices are rejected; edge\
    \ order follows the original IDs.\n    Graph induced(std::span<const int> vertices,\
    \ std::vector<int>& edge_ids) const {\n        std::vector<int> index(size(),\
    \ -1), mapping;\n        for (std::size_t i = 0; i < vertices.size(); ++i) {\n\
    \            int v = vertices[i]; check(v);\n            if (index[v] != -1) throw\
    \ std::invalid_argument(\"duplicate induced vertex\");\n            index[v] =\
    \ static_cast<int>(i);\n        }\n        Graph result(static_cast<int>(vertices.size()));\n\
    \        for (const auto& e : edges_) if (index[e.from] >= 0 && index[e.to] >=\
    \ 0) {\n            result.add_edge(index[e.from], index[e.to], e.cost);\n   \
    \         mapping.push_back(e.id);\n        }\n        edge_ids = std::move(mapping);\n\
    \        return result;\n    }\n    // Reads exactly m edges; base is 0 or 1.\
    \ Failure throws, with no partial graph returned.\n    static Graph read(std::istream&\
    \ in, int n, int m, bool weighted = false, int base = 1) {\n        if (m < 0\
    \ || (base != 0 && base != 1)) throw std::invalid_argument(\"Graph input options\"\
    );\n        Graph result(n); result.reserve_edges(m);\n        for (int i = 0;\
    \ i < m; ++i) {\n            long long u, v;\n            Cost w{1};\n       \
    \     if (!(in >> u >> v) || (weighted && !(in >> w))) throw std::runtime_error(\"\
    Graph input\");\n            if (u < base || v < base || u - base >= n || v -\
    \ base >= n)\n                throw std::out_of_range(\"Graph input vertex\");\n\
    \            result.add_edge(static_cast<int>(u - base), static_cast<int>(v -\
    \ base), w);\n        }\n        return result;\n    }\n};\n\ntemplate<class Cost\
    \ = long long> using DirectedGraph = Graph<Cost, true>;\ntemplate<class Cost =\
    \ long long> using UndirectedGraph = Graph<Cost, false>;\n\n} // namespace eez::daily\n\
    #line 2 \"daily/graph/BellmanFord.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/BellmanFord.hpp.html\n\
    #include <algorithm>\n#line 9 \"daily/graph/BellmanFord.hpp\"\n\nnamespace eez::daily\
    \ {\n\nstruct BellmanFordEdge { int from, to; long long cost; };\n\nstruct BellmanFordResult\
    \ {\n    enum class State { unreachable, finite, negative_infinity };\n    int\
    \ source;\n    std::vector<State> state;\n    std::vector<long long> distance;\n\
    \    std::vector<int> parent;\n    std::vector<std::size_t> parent_edge;\n\n \
    \   // Empty for a nonfinite target or the empty path to the source.\n    std::vector<std::size_t>\
    \ edge_path(int target) const {\n        if (state.at(target) != State::finite)\
    \ return {};\n        std::vector<std::size_t> p;\n        for (int v = target;\
    \ v != source; v = parent[v]) p.push_back(parent_edge[v]);\n        std::reverse(p.begin(),\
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
    \      }\n    return res;\n}\n\n} // namespace eez::daily\n#line 2 \"daily/graph/FloydWarshall.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/graph/FloydWarshall.hpp.html\n#line\
    \ 5 \"daily/graph/FloydWarshall.hpp\"\n#include <optional>\n#line 9 \"daily/graph/FloydWarshall.hpp\"\
    \n\nnamespace eez::daily {\n\nclass FloydWarshall {\npublic:\n    struct Edge\
    \ { int from, to; long long cost; };\n    enum class State { unreachable, finite,\
    \ negative_infinity };\n\nprivate:\n    std::vector<std::vector<std::optional<long\
    \ long>>> dist_;\n    std::vector<std::vector<int>> next_;\n    void check(int\
    \ u, int v) const {\n        if (u < 0 || v < 0 || u >= size() || v >= size())\n\
    \            throw std::out_of_range(\"Floyd-Warshall vertex\");\n    }\n    static\
    \ long long add(long long x,long long y) {\n        if ((y > 0 && x > std::numeric_limits<long\
    \ long>::max()-y) ||\n            (y < 0 && x < std::numeric_limits<long long>::min()-y))\n\
    \            throw std::overflow_error(\"Floyd-Warshall distance overflow\");\n\
    \        return x+y;\n    }\n\npublic:\n    FloydWarshall(int n, std::span<const\
    \ Edge> edges) {\n        if (n < 0) throw std::invalid_argument(\"negative graph\
    \ size\");\n        dist_.assign(n, std::vector<std::optional<long long>>(n));\n\
    \        next_.assign(n, std::vector<int>(n,-1));\n        for (int i=0;i<n;++i)\
    \ { dist_[i][i]=0; next_[i][i]=i; }\n        for (auto [u,v,w]:edges) {\n    \
    \        check(u,v);\n            if (!dist_[u][v] || w < *dist_[u][v]) {\n  \
    \              dist_[u][v]=w; next_[u][v]=v;\n            }\n        }\n     \
    \   std::vector<std::vector<int>> adj(n), rev(n);\n        for (int u=0;u<n;++u)\
    \ for (int v=0;v<n;++v) if (u!=v && dist_[u][v]) {\n            adj[u].push_back(v);\
    \ rev[v].push_back(u);\n        }\n        std::vector<int> bad;\n        for\
    \ (int k=0;k<n;++k) {\n            // Do not use a negative closed walk as an\
    \ intermediate pivot:\n            // repeatedly reusing it would amplify distances\
    \ spuriously.\n            if (*dist_[k][k]<0) { bad.push_back(k); continue; }\n\
    \            for (int u=0;u<n;++u) if (dist_[u][k]) {\n                const auto\
    \ a=*dist_[u][k];\n                for (int v=0;v<n;++v) if (dist_[k][v]) {\n\
    \                    auto d=add(a,*dist_[k][v]);\n                    if (!dist_[u][v]\
    \ || d < *dist_[u][v]) {\n                        dist_[u][v]=d; next_[u][v]=next_[u][k];\n\
    \                    }\n                }\n            }\n        }\n        const\
    \ auto reachable=[&](int s,const auto& g) {\n            std::vector<bool> seen(n);\n\
    \            std::vector<int> queue{s};\n            seen[s]=true;\n         \
    \   for (std::size_t i=0;i<queue.size();++i)\n                for (int v:g[queue[i]])\
    \ if (!seen[v]) {\n                    seen[v]=true; queue.push_back(v);\n   \
    \             }\n            return seen;\n        };\n        for (int k:bad)\
    \ {\n            auto from=reachable(k,adj), to=reachable(k,rev);\n          \
    \  for (int u=0;u<n;++u) if (to[u])\n                for (int v=0;v<n;++v) if\
    \ (from[v]) next_[u][v]=-2;\n        }\n    }\n\n    int size() const { return\
    \ int(dist_.size()); }\n\n    State state(int u,int v) const {\n        check(u,v);\n\
    \        return next_[u][v]==-2 ? State::negative_infinity :\n               next_[u][v]==-1\
    \ ? State::unreachable : State::finite;\n    }\n\n    std::optional<long long>\
    \ distance(int u,int v) const {\n        return state(u,v)==State::finite ? dist_[u][v]\
    \ : std::nullopt;\n    }\n\n    std::vector<int> path(int u,int v) const {\n \
    \       if (state(u,v)!=State::finite) return {};\n        std::vector<int> p{u};\n\
    \        while (u!=v) { u=next_[u][v]; p.push_back(u); }\n        return p;\n\
    \    }\n};\n\n} // namespace eez::daily\n#line 2 \"daily/graph/MaxFlow.hpp\"\n\
    // https://28q.github.io/eezCPLibrary/daily/graph/MaxFlow.hpp.html\n#line 6 \"\
    daily/graph/MaxFlow.hpp\"\n#include <queue>\n#line 9 \"daily/graph/MaxFlow.hpp\"\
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
    };\n\n} // namespace eez::daily\n#line 2 \"daily/graph/MinCostFlow.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/MinCostFlow.hpp.html\n\
    #line 5 \"daily/graph/MinCostFlow.hpp\"\n#include <functional>\n#line 12 \"daily/graph/MinCostFlow.hpp\"\
    \n\nnamespace eez::daily {\n\nclass MinCostFlow {\n    using Int = long long;\n\
    \    using Id = std::size_t;\n    static constexpr Int lo=std::numeric_limits<Int>::min(),\
    \ hi=std::numeric_limits<Int>::max();\n    struct Arc { int to; Int cap,cost;\
    \ };\n    std::vector<std::vector<Id>> adj_;\n    std::vector<Arc> arc_;\n\n \
    \   void check(int v) const {\n        if (v<0 || Id(v)>=adj_.size()) throw std::out_of_range(\"\
    min-cost flow vertex\");\n    }\n    static Int add(Int a,Int b) {\n        if\
    \ ((b>0 && a>hi-b) || (b<0 && a<lo-b))\n            throw std::overflow_error(\"\
    min-cost flow addition overflow\");\n        return a+b;\n    }\n    static Int\
    \ subtract(Int a,Int b) {\n        if ((b>0 && a<lo+b) || (b<0 && a>hi+b))\n \
    \           throw std::overflow_error(\"min-cost flow difference overflow\");\n\
    \        return a-b;\n    }\n    // Evaluate a+b-c without rejecting cancellable\
    \ intermediate overflow.\n    static Int reweight(Int a,Int b,Int c) {\n     \
    \   if ((a<0)==(b<0) && (a<0)==(c<0))\n            return add(subtract(a,c),b);\n\
    \        return subtract(add(a,b),c);\n    }\n    static Int product(Int d,Int\
    \ n) {\n        if (d<lo/n || d>hi/n) throw std::overflow_error(\"min-cost flow\
    \ product overflow\");\n        return d*n;\n    }\n\npublic:\n    struct Edge\
    \ { int from,to; Int capacity,flow,cost; };\n    struct Point { Int flow,cost;\
    \ };\n\n    explicit MinCostFlow(int n) {\n        if (n<0) throw std::invalid_argument(\"\
    negative graph size\");\n        adj_.resize(n);\n    }\n\n    Id add_edge(int\
    \ u,int v,Int cap,Int cost) {\n        check(u); check(v);\n        if (cap<0\
    \ || cost==lo) throw std::invalid_argument(\"invalid capacity or cost\");\n  \
    \      Id i=arc_.size();\n        adj_[u].push_back(i); adj_[v].push_back(i+1);\n\
    \        arc_.push_back({v,cap,cost}); arc_.push_back({u,0,-cost});\n        return\
    \ i/2;\n    }\n\n    Id edge_count() const { return arc_.size()/2; }\n    Edge\
    \ edge(Id i) const {\n        if (i>=edge_count()) throw std::out_of_range(\"\
    min-cost flow edge\");\n        const auto& a=arc_[2*i]; const auto& b=arc_[2*i+1];\n\
    \        return {b.to,a.to,a.cap+b.cap,b.cap,a.cost};\n    }\n\n    // Additional\
    \ flow/cost from the current residual graph. Consecutive\n    // augmentations\
    \ of equal marginal cost are coalesced into one segment.\n    std::vector<Point>\
    \ slope(int s,int t,Int limit) {\n        check(s); check(t);\n        if (s==t\
    \ || limit<0) throw std::invalid_argument(\"invalid terminals or limit\");\n \
    \       std::vector<Point> curve{{0,0}};\n        if (limit==0) return curve;\n\
    \        const int n=int(adj_.size());\n        std::vector<Int> h(n);\n     \
    \   if (std::any_of(arc_.begin(),arc_.end(),[](Arc a) { return a.cap>0 && a.cost<0;\
    \ })) {\n            // Shortest distances from an implicit super-source to all\
    \ vertices.\n            for (int step=0;step<n;++step) {\n                bool\
    \ changed=false;\n                for (Id i=0;i<arc_.size();++i) {\n         \
    \           int u=arc_[i^1].to;\n                    auto [v,c,w]=arc_[i];\n \
    \                   if (c==0) continue;\n                    Int candidate=add(h[u],w);\n\
    \                    if (candidate<h[v]) {\n                        if (step==n-1)\
    \ throw std::invalid_argument(\"negative residual cycle\");\n                \
    \        h[v]=candidate; changed=true;\n                    }\n              \
    \  }\n                if (!changed) break;\n            }\n        }\n       \
    \ std::vector<std::optional<Int>> d(n);\n        std::vector<Id> prev(n);\n  \
    \      std::optional<Int> last;\n        Int f=0,cost=0;\n        while (f<limit)\
    \ {\n            std::fill(d.begin(),d.end(),std::nullopt);\n            using\
    \ Node=std::pair<Int,int>;\n            std::priority_queue<Node,std::vector<Node>,std::greater<Node>>\
    \ q;\n            d[s]=0; q.emplace(0,s);\n            while (!q.empty()) {\n\
    \                auto [du,u]=q.top(); q.pop();\n                if (du!=*d[u])\
    \ continue;\n                for (Id i:adj_[u]) {\n                    auto [v,c,w]=arc_[i];\n\
    \                    if (c==0) continue;\n                    Int nd=add(du,reweight(w,h[u],h[v]));\n\
    \                    if (!d[v] || nd<*d[v]) { d[v]=nd; prev[v]=i; q.emplace(nd,v);\
    \ }\n                }\n            }\n            if (!d[t]) break;\n       \
    \     for (int v=0;v<n;++v) if (d[v]) h[v]=add(h[v],*d[v]);\n            Int send=limit-f;\n\
    \            for (int v=t;v!=s;v=arc_[prev[v]^1].to) send=std::min(send,arc_[prev[v]].cap);\n\
    \            Int marginal=subtract(h[t],h[s]);\n            cost=add(cost,product(marginal,send));\n\
    \            for (int v=t;v!=s;v=arc_[prev[v]^1].to) {\n                arc_[prev[v]].cap-=send;\
    \ arc_[prev[v]^1].cap+=send;\n            }\n            f+=send;\n          \
    \  if (last && *last==marginal) curve.pop_back();\n            curve.push_back({f,cost});\n\
    \            last=marginal;\n        }\n        return curve;\n    }\n\n    Point\
    \ flow(int s,int t,Int limit) { return slope(s,t,limit).back(); }\n};\n\n} //\
    \ namespace eez::daily\n#line 2 \"daily/graph/ShortestPath.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/ShortestPath.hpp.html\n\
    #line 5 \"daily/graph/ShortestPath.hpp\"\n#include <cstdint>\n#include <deque>\n\
    #line 14 \"daily/graph/ShortestPath.hpp\"\n\nnamespace eez::daily {\nstruct WeightedArc\
    \ { int to; std::int64_t cost; };\nusing WeightedDigraph = std::vector<std::vector<WeightedArc>>;\n\
    struct ShortestPaths {\n    std::vector<std::optional<std::int64_t>> dist;\n \
    \   std::vector<int> parent; // -1 at sources and unreachable vertices\n    std::vector<int>\
    \ path(int to) const {\n        if (!dist.at(to)) return {};\n        std::vector<int>\
    \ vs;\n        for (int v = to; v != -1; v = parent[v]) vs.push_back(v);\n   \
    \     std::reverse(vs.begin(), vs.end()); return vs;\n    }\n};\n\ninline ShortestPaths\
    \ bfs(const std::vector<std::vector<int>>& g, const std::vector<int>& sources)\
    \ {\n    ShortestPaths r; r.dist.resize(g.size()); r.parent.assign(g.size(), -1);\n\
    \    std::queue<int> q;\n    for (int s : sources) if (!r.dist.at(s)) { r.dist[s]\
    \ = 0; q.push(s); }\n    while (!q.empty()) {\n        int v = q.front(); q.pop();\n\
    \        for (int u : g[v]) if (!r.dist.at(u)) {\n            r.dist[u] = *r.dist[v]+1;\
    \ r.parent[u] = v; q.push(u);\n        }\n    }\n    return r;\n}\ninline ShortestPaths\
    \ bfs(const std::vector<std::vector<int>>& g, int source) {\n    return bfs(g,\
    \ std::vector<int>{source});\n}\n\nnamespace shortest_path_detail {\nusing Item\
    \ = std::pair<std::int64_t,int>;\ntemplate<class Push, class Pop, class Empty>\n\
    ShortestPaths search(const WeightedDigraph& g, const std::vector<int>& sources,\n\
    \                     bool binary, Push push, Pop pop, Empty empty) {\n    ShortestPaths\
    \ r; r.dist.resize(g.size()); r.parent.assign(g.size(), -1);\n    for (int s :\
    \ sources) if (!r.dist.at(s)) { r.dist[s] = 0; push(Item{0,s}, 0); }\n    while\
    \ (!empty()) {\n        auto [d,v] = pop();\n        if (d != *r.dist[v]) continue;\n\
    \        for (auto [w,c] : g[v]) {\n            auto& best = r.dist.at(w);\n \
    \           if (c < 0 || (binary && c > 1)) throw std::invalid_argument(\"edge\
    \ cost\");\n            if (c > std::numeric_limits<std::int64_t>::max() - d)\
    \ continue;\n            if (!best || d+c < *best) {\n                best = d+c;\
    \ r.parent[w] = v; push(Item{*best,w}, c);\n            }\n        }\n    }\n\
    \    return r;\n}\n} // namespace shortest_path_detail\n\ninline ShortestPaths\
    \ dijkstra(const WeightedDigraph& g, const std::vector<int>& sources) {\n    using\
    \ namespace shortest_path_detail;\n    std::priority_queue<Item,std::vector<Item>,std::greater<Item>>\
    \ q;\n    return search(g, sources, false, [&](Item x, auto){q.push(x);},\n  \
    \                [&]{auto x = q.top(); q.pop(); return x;}, [&]{return q.empty();});\n\
    }\ninline ShortestPaths dijkstra(const WeightedDigraph& g, int source) {\n   \
    \ return dijkstra(g, std::vector<int>{source});\n}\ninline ShortestPaths zero_one_bfs(const\
    \ WeightedDigraph& g, const std::vector<int>& sources) {\n    using namespace\
    \ shortest_path_detail;\n    std::deque<Item> q;\n    return search(g, sources,\
    \ true, [&](Item x, auto c){if (c) q.push_back(x); else q.push_front(x);},\n \
    \                 [&]{auto x = q.front(); q.pop_front(); return x;}, [&]{return\
    \ q.empty();});\n}\ninline ShortestPaths zero_one_bfs(const WeightedDigraph& g,\
    \ int source) {\n    return zero_one_bfs(g, std::vector<int>{source});\n}\n} //\
    \ namespace eez::daily\n#line 9 \"daily/graph/GraphAdapters.hpp\"\n#include <concepts>\n\
    #include <type_traits>\n#line 12 \"daily/graph/GraphAdapters.hpp\"\n\nnamespace\
    \ eez::daily {\n\nnamespace graph_detail {\ntemplate<std::integral C> long long\
    \ int64_cost(C c) {\n    static_assert(!std::is_same_v<C,bool>, \"integer costs\
    \ required\");\n    if (!std::in_range<long long>(c)) throw std::overflow_error(\"\
    Graph cost exceeds int64\");\n    return static_cast<long long>(c);\n}\ntemplate<class\
    \ E, std::integral C, bool D>\nstd::vector<E> weighted_edges(const Graph<C,D>&\
    \ g) {\n    std::vector<E> edges;\n    for (const auto& e : g.edges()) {\n   \
    \     auto w = int64_cost(e.cost);\n        edges.push_back({e.from, e.to, w});\n\
    \        if constexpr (!D) edges.push_back({e.to, e.from, w});\n    }\n    return\
    \ edges;\n}\n} // namespace graph_detail\n\n// Lossless adapters for existing\
    \ signed-64-bit graph algorithms.\ntemplate<std::integral C, bool D> WeightedDigraph\
    \ weighted_digraph(const Graph<C,D>& g) {\n    WeightedDigraph result(g.size());\n\
    \    for (int v = 0; v < g.size(); ++v) {\n        result[v].reserve(g[v].size());\n\
    \        for (auto a : g[v]) result[v].push_back({a.to, graph_detail::int64_cost(g.cost(a))});\n\
    \    }\n    return result;\n}\ntemplate<std::integral C, bool D>\nBellmanFordResult\
    \ bellman_ford(const Graph<C,D>& g, int source) {\n    auto edges = graph_detail::weighted_edges<BellmanFordEdge>(g);\n\
    \    auto r = bellman_ford(g.size(), edges, source);\n    // Restore logical IDs,\
    \ including the reverse arcs of undirected edges.\n    for (auto& id : r.parent_edge)\
    \ {\n        if (id == edges.size()) id = g.edge_count();\n        else if constexpr\
    \ (!D) id /= 2;\n    }\n    return r;\n}\ntemplate<std::integral C, bool D> FloydWarshall\
    \ floyd_warshall(const Graph<C,D>& g) {\n    auto edges = graph_detail::weighted_edges<FloydWarshall::Edge>(g);\n\
    \    return FloydWarshall(g.size(), edges);\n}\n// Each directed edge cost is\
    \ its capacity; IDs are preserved in the network.\ntemplate<std::integral C> MaxFlow\
    \ max_flow_network(const Graph<C,true>& g) {\n    MaxFlow result(g.size());\n\
    \    for (const auto& e : g.edges()) result.add_edge(e.from, e.to, graph_detail::int64_cost(e.cost));\n\
    \    return result;\n}\n// cost is the per-unit cost; capacity(edge_id) supplies\
    \ an integral capacity.\ntemplate<std::integral C, class Capacity>\nMinCostFlow\
    \ min_cost_flow_network(const Graph<C,true>& g, Capacity capacity) {\n    MinCostFlow\
    \ result(g.size());\n    for (const auto& e : g.edges())\n        result.add_edge(e.from,\
    \ e.to, graph_detail::int64_cost(capacity(e.id)),\n                        graph_detail::int64_cost(e.cost));\n\
    \    return result;\n}\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/GraphAdapters.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/graph/GraphAdapters.hpp.html\n#include\
    \ \"Graph.hpp\"\n#include \"BellmanFord.hpp\"\n#include \"FloydWarshall.hpp\"\n\
    #include \"MaxFlow.hpp\"\n#include \"MinCostFlow.hpp\"\n#include \"ShortestPath.hpp\"\
    \n#include <concepts>\n#include <type_traits>\n#include <utility>\n\nnamespace\
    \ eez::daily {\n\nnamespace graph_detail {\ntemplate<std::integral C> long long\
    \ int64_cost(C c) {\n    static_assert(!std::is_same_v<C,bool>, \"integer costs\
    \ required\");\n    if (!std::in_range<long long>(c)) throw std::overflow_error(\"\
    Graph cost exceeds int64\");\n    return static_cast<long long>(c);\n}\ntemplate<class\
    \ E, std::integral C, bool D>\nstd::vector<E> weighted_edges(const Graph<C,D>&\
    \ g) {\n    std::vector<E> edges;\n    for (const auto& e : g.edges()) {\n   \
    \     auto w = int64_cost(e.cost);\n        edges.push_back({e.from, e.to, w});\n\
    \        if constexpr (!D) edges.push_back({e.to, e.from, w});\n    }\n    return\
    \ edges;\n}\n} // namespace graph_detail\n\n// Lossless adapters for existing\
    \ signed-64-bit graph algorithms.\ntemplate<std::integral C, bool D> WeightedDigraph\
    \ weighted_digraph(const Graph<C,D>& g) {\n    WeightedDigraph result(g.size());\n\
    \    for (int v = 0; v < g.size(); ++v) {\n        result[v].reserve(g[v].size());\n\
    \        for (auto a : g[v]) result[v].push_back({a.to, graph_detail::int64_cost(g.cost(a))});\n\
    \    }\n    return result;\n}\ntemplate<std::integral C, bool D>\nBellmanFordResult\
    \ bellman_ford(const Graph<C,D>& g, int source) {\n    auto edges = graph_detail::weighted_edges<BellmanFordEdge>(g);\n\
    \    auto r = bellman_ford(g.size(), edges, source);\n    // Restore logical IDs,\
    \ including the reverse arcs of undirected edges.\n    for (auto& id : r.parent_edge)\
    \ {\n        if (id == edges.size()) id = g.edge_count();\n        else if constexpr\
    \ (!D) id /= 2;\n    }\n    return r;\n}\ntemplate<std::integral C, bool D> FloydWarshall\
    \ floyd_warshall(const Graph<C,D>& g) {\n    auto edges = graph_detail::weighted_edges<FloydWarshall::Edge>(g);\n\
    \    return FloydWarshall(g.size(), edges);\n}\n// Each directed edge cost is\
    \ its capacity; IDs are preserved in the network.\ntemplate<std::integral C> MaxFlow\
    \ max_flow_network(const Graph<C,true>& g) {\n    MaxFlow result(g.size());\n\
    \    for (const auto& e : g.edges()) result.add_edge(e.from, e.to, graph_detail::int64_cost(e.cost));\n\
    \    return result;\n}\n// cost is the per-unit cost; capacity(edge_id) supplies\
    \ an integral capacity.\ntemplate<std::integral C, class Capacity>\nMinCostFlow\
    \ min_cost_flow_network(const Graph<C,true>& g, Capacity capacity) {\n    MinCostFlow\
    \ result(g.size());\n    for (const auto& e : g.edges())\n        result.add_edge(e.from,\
    \ e.to, graph_detail::int64_cost(capacity(e.id)),\n                        graph_detail::int64_cost(e.cost));\n\
    \    return result;\n}\n\n} // namespace eez::daily\n"
  dependsOn:
  - daily/graph/Graph.hpp
  - daily/graph/BellmanFord.hpp
  - daily/graph/FloydWarshall.hpp
  - daily/graph/MaxFlow.hpp
  - daily/graph/MinCostFlow.hpp
  - daily/graph/ShortestPath.hpp
  isVerificationFile: false
  path: daily/graph/GraphAdapters.hpp
  requiredBy:
  - tests/graph_template.cpp
  timestamp: '2026-12-27 01:42:57+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/graph/GraphAdapters.hpp
layout: document
title: "\u5171\u901A\u30B0\u30E9\u30D5\u306E\u8CA0\u8FBA\u6700\u77ED\u8DEF\u30FB\u5168\
  \u70B9\u5BFE\u6700\u77ED\u8DEF\u30FB\u30D5\u30ED\u30FC\u7528\u30A2\u30C0\u30D7\u30BF"
---

整数重みの `Graph` を既存の 64 ビット実装に渡す。
入力と辺の保存は共通化し、負辺や負閉路、最大流・最小費用流ではそれぞれの専用実装を使う。

## API

| API | 結果 |
| --- | --- |
| `weighted_digraph(g)` | 既存の `WeightedDigraph`。最短路・Johnson 等に渡せる。 |
| `bellman_ford(g,source)` | `BellmanFordResult`。到達不能・有限・負の無限大を区別する。 |
| `floyd_warshall(g)` | `FloydWarshall`。全点対の状態・距離・頂点経路を問い合わせる。 |
| `max_flow_network(g)` | 有向専用。辺の重みを容量とした独立した `MaxFlow`。 |
| `min_cost_flow_network(g,capacity)` | 有向専用。重みを単位費用、`capacity(id)` を容量とした独立した `MinCostFlow`。 |

重みと容量には標準の整数型（`int`・`long long`・対応する符号なし型など）を使う。
`long long` に収まらない値は切り捨てず `overflow_error`。
負の容量など、アルゴリズム固有の不正条件は元の実装に従って例外になる。
浮動小数点の暗黙変換は提供しない。

無向グラフの最短路では、各論理辺を双方向の 2 本として渡す。
Bellman–Ford の `parent_edge` と `edge_path` は元の論理辺 ID に戻して返す。
親辺がない場合の `parent_edge` は `g.edge_count()`。`state` が有限の頂点だけで復元を使う。
負の無向辺は往復で負閉路になる。

フローのネットワークでは入力 ID とネットワークの辺 ID が一致する。
返したネットワークと元の `Graph` は独立している。
無向の容量は問題に応じた定義が必要なため、無向グラフからのフロー変換は提供しない。
非負容量の逆向き辺が必要なら、有向グラフに明示的に 2 辺追加する。

## 計算量と制約

変換自体は O(N+M) 時間・追加領域。
Bellman–Ford は O(NM)、Floyd–Warshall は O(N^3) 時間・O(N^2+M) 追加領域。
最短路計算中の符号付き 64 ビット加算が範囲外になる場合は例外になる。
負閉路の判定・復元・フロー計算の条件と計算量は
[BellmanFord](https://28q.github.io/eezCPLibrary/daily/graph/BellmanFord.hpp.html)、[FloydWarshall](https://28q.github.io/eezCPLibrary/daily/graph/FloydWarshall.hpp.html)、
[MaxFlow](https://28q.github.io/eezCPLibrary/daily/graph/MaxFlow.hpp.html)、[MinCostFlow](https://28q.github.io/eezCPLibrary/daily/graph/MinCostFlow.hpp.html) を参照。
`MinCostFlow` は負辺に対応するが、初期残余グラフの負閉路には対応しない。

## 使用例

```cpp
#include "daily/graph/GraphAdapters.hpp"
#include <cassert>
using namespace eez::daily;
int main() {
    DirectedGraph<> g(3);
    g.add_edge(0, 1, 2);
    g.add_edge(1, 2, -1);
    g.add_edge(0, 2, 5);
    auto paths = bellman_ford(g, 0);
    assert(paths.distance[2] == 1);
    assert((paths.edge_path(2) == std::vector<std::size_t>{0, 1}));
    auto all = floyd_warshall(g);
    assert(all.distance(0, 2) == 1);
    std::vector<int> capacity{2, 2, 1};
    auto network = min_cost_flow_network(g, [&](int id){ return capacity[id]; });
    auto r = network.flow(0, 2, 3);
    assert(r.flow == 3 && r.cost == 7);
    DirectedGraph<> caps(2);
    caps.add_edge(0, 1, 8);
    auto maxflow = max_flow_network(caps);
    assert(maxflow.flow(0, 1) == 8);
}
```
