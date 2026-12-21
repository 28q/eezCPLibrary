---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/graph/BellmanFord.hpp
    title: "\u8CA0\u8FBA\u3092\u542B\u3080\u5358\u4E00\u59CB\u70B9\u6700\u77ED\u8DEF"
  - icon: ':heavy_check_mark:'
    path: daily/graph/BipartiteMatching.hpp
    title: "\u4E8C\u90E8\u6700\u5927\u30DE\u30C3\u30C1\u30F3\u30B0\u30FB\u6700\u5C0F\
      \u9802\u70B9\u88AB\u8986"
  - icon: ':heavy_check_mark:'
    path: daily/graph/ComplementGraph.hpp
    title: "\u88DC\u30B0\u30E9\u30D5\u306E BFS\u30FB\u9023\u7D50\u6210\u5206"
  - icon: ':warning:'
    path: daily/graph/FloydWarshall.hpp
    title: "\u5168\u70B9\u5BFE\u6700\u77ED\u8DEF\u30FB\u8CA0\u9589\u8DEF\u5224\u5B9A"
  - icon: ':warning:'
    path: daily/graph/GlobalMinCut.hpp
    title: "\u7121\u5411\u30B0\u30E9\u30D5\u306E\u5927\u57DF\u6700\u5C0F\u30AB\u30C3\
      \u30C8"
  - icon: ':warning:'
    path: daily/graph/MinCostFlow.hpp
    title: "\u6700\u5C0F\u8CBB\u7528\u6D41\u30FB\u8CBB\u7528\u306E\u6298\u308C\u7DDA"
  - icon: ':warning:'
    path: daily/tree/PruferCode.hpp
    title: "Pr\xFCfer \u7B26\u53F7\u306E\u5909\u63DB"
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
    \      }\n    return res;\n}\n\n} // namespace eez::daily\n#line 2 \"daily/graph/BipartiteMatching.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/graph/BipartiteMatching.hpp.html\n\
    \n#line 9 \"daily/graph/BipartiteMatching.hpp\"\n#include <utility>\n#line 11\
    \ \"daily/graph/BipartiteMatching.hpp\"\n\nnamespace eez::daily {\n\nstruct BipartiteMatching\
    \ {\n    // Edge ID at each vertex, or -1 if it is unmatched.\n    std::vector<int>\
    \ left_edge, right_edge;\n    std::vector<int> edge_ids, left_cover, right_cover;\n\
    };\n\ninline BipartiteMatching bipartite_matching(\n    int nl,int nr,std::span<const\
    \ std::pair<int,int>> edges) {\n    constexpr int inf=std::numeric_limits<int>::max();\n\
    \    if(nl<0 || nr<0) throw std::invalid_argument(\"negative bipartite size\"\
    );\n    if (nl==inf || edges.size()>std::size_t(inf))\n        throw std::length_error(\"\
    bipartite graph too large\");\n    std::vector<std::vector<int>> adj(nl);\n  \
    \  for(int id=0;id<int(edges.size());++id) {\n        auto [u,v]=edges[id];\n\
    \        if(u<0 || u>=nl || v<0 || v>=nr)\n            throw std::out_of_range(\"\
    invalid bipartite endpoint\");\n        adj[u].push_back(id);\n    }\n\n    std::vector<int>\
    \ left(nl,-1),right(nr,-1),dist(nl),queue,stack,path;\n    std::vector<std::size_t>\
    \ cursor(nl);\n    // Hopcroft-Karp; find the shortest augmenting length in left-vertex\
    \ layers.\n    for (;;) {\n        std::fill(dist.begin(),dist.end(),inf);\n \
    \       queue.clear();\n        for(int u=0;u<nl;++u) if(left[u]==-1) {dist[u]=0;queue.push_back(u);}\n\
    \        int limit=inf;\n        for(std::size_t i=0;i<queue.size();++i) {\n \
    \           int u=queue[i];\n            if(dist[u]>=limit) break;\n         \
    \   for(int id:adj[u]) {\n                int other=right[edges[id].second];\n\
    \                if(other==-1) limit=dist[u]+1;\n                else {\n    \
    \                int w=edges[other].first;\n                    if(dist[w]==inf)\
    \ {dist[w]=dist[u]+1;queue.push_back(w);}\n                }\n            }\n\
    \        }\n        if(limit==inf) break;\n        std::fill(cursor.begin(),cursor.end(),0);\n\
    \        for(int start=0;start<nl;++start) if(left[start]==-1 && dist[start]==0)\
    \ {\n            stack.clear(); path.clear(); stack.push_back(start);\n      \
    \      while(!stack.empty()) {\n                int u=stack.back();\n        \
    \        if(cursor[u]==adj[u].size()) {\n                    dist[u]=inf;\n  \
    \                  stack.pop_back();\n                    if(!path.empty()) path.pop_back();\n\
    \                    continue;\n                }\n                int id=adj[u][cursor[u]++],\
    \ other=right[edges[id].second];\n                if(other==-1) {\n          \
    \          if(dist[u]+1!=limit) continue;\n                    path.push_back(id);\n\
    \                    for(int e:path) {\n                        auto [a,b]=edges[e];\n\
    \                        left[a]=right[b]=e;\n                    }\n        \
    \            break;\n                }\n                const int w=edges[other].first;\n\
    \                if(dist[u]+1<limit && dist[w]==dist[u]+1) {\n               \
    \     path.push_back(id);\n                    stack.push_back(w);\n         \
    \       }\n            }\n        }\n    }\n\n    // From free left vertices,\
    \ traverse unmatched L->R and matched R->L arcs.\n    std::vector<bool> reach_l(nl),\
    \ reach_r(nr);\n    queue.clear();\n    for (int u=0;u<nl;++u) if (left[u]==-1)\
    \ {\n        reach_l[u]=true;\n        queue.push_back(u);\n    }\n    for (std::size_t\
    \ i=0;i<queue.size();++i) {\n        int u=queue[i];\n        for (int e:adj[u])\
    \ {\n            int v=edges[e].second;\n            if (e==left[u] || reach_r[v])\
    \ continue;\n            reach_r[v]=true;\n            if (right[v]!=-1) {\n \
    \               int w=edges[right[v]].first;\n                if (!reach_l[w])\
    \ { reach_l[w]=true; queue.push_back(w); }\n            }\n        }\n    }\n\
    \    BipartiteMatching result{std::move(left), std::move(right), {}, {}, {}};\n\
    \    for (int u=0;u<nl;++u) {\n        if (result.left_edge[u]!=-1) result.edge_ids.push_back(result.left_edge[u]);\n\
    \        if (!reach_l[u]) result.left_cover.push_back(u);\n    }\n    for (int\
    \ v=0;v<nr;++v) if (reach_r[v]) result.right_cover.push_back(v);\n    return result;\n\
    }\n\n} // namespace eez::daily\n#line 2 \"daily/graph/ComplementGraph.hpp\"\n\
    // https://28q.github.io/eezCPLibrary/daily/graph/ComplementGraph.hpp.html\n#line\
    \ 4 \"daily/graph/ComplementGraph.hpp\"\n#include <numeric>\n#line 9 \"daily/graph/ComplementGraph.hpp\"\
    \n\nnamespace eez::daily {\n\n// The input describes the original graph, not its\
    \ potentially dense complement.\nclass ComplementGraph {\n    std::vector<std::vector<int>>\
    \ adj_;\n    void check(int v) const {\n        if (v < 0 || std::size_t(v) >=\
    \ adj_.size()) throw std::out_of_range(\"complement graph vertex\");\n    }\n\n\
    \    std::vector<int> remaining() const {\n        std::vector<int> rest(adj_.size());\n\
    \        std::iota(rest.begin(), rest.end(), 0);\n        return rest;\n    }\n\
    \n    template<class Discover>\n    void scan(std::vector<int>& queue, std::vector<int>&\
    \ rest,\n              std::vector<int>& stamp, Discover discover) const {\n \
    \       for (std::size_t j = 0; j < queue.size(); ++j) {\n            int u =\
    \ queue[j];\n            for (int v : adj_[u]) stamp[v] = u;\n            for\
    \ (std::size_t i = 0; i < rest.size();) {\n                int v = rest[i];\n\
    \                if (stamp[v] == u) { ++i; continue; }\n                rest[i]\
    \ = rest.back(); rest.pop_back();\n                discover(u,v);\n          \
    \      queue.push_back(v);\n            }\n        }\n    }\n\npublic:\n    struct\
    \ Components {\n        std::vector<int> component;\n        std::vector<std::vector<int>>\
    \ groups;\n    };\n    struct BFS {\n        std::vector<int> distance, parent;\n\
    \    };\n\n    ComplementGraph(int n, std::span<const std::pair<int,int>> edges)\
    \ {\n        if (n < 0) throw std::invalid_argument(\"negative graph size\");\n\
    \        adj_.resize(n);\n        for (auto [u,v] : edges) {\n            check(u);\
    \ check(v);\n            if (u != v) { adj_[u].push_back(v); adj_[v].push_back(u);\
    \ }\n        }\n    }\n\n    Components components() const {\n        auto rest\
    \ = remaining();\n        std::vector<int> stamp(adj_.size(),-1), component(adj_.size());\n\
    \        Components c{std::move(component), {}};\n        while (!rest.empty())\
    \ {\n            int root = rest.back(); rest.pop_back();\n            int id\
    \ = int(c.groups.size());\n            c.component[root] = id;\n            c.groups.push_back({root});\n\
    \            scan(c.groups.back(), rest, stamp, [&](int, int v) { c.component[v]\
    \ = id; });\n        }\n        return c;\n    }\n\n    BFS bfs(int s) const {\n\
    \        check(s);\n        auto rest = remaining();\n        rest[s] = rest.back();\
    \ rest.pop_back();\n        std::vector<int> stamp(adj_.size(),-1), queue{s};\n\
    \        BFS b{std::vector<int>(adj_.size(),-1), std::vector<int>(adj_.size(),-1)};\n\
    \        b.distance[s] = 0;\n        scan(queue, rest, stamp, [&](int u, int v)\
    \ {\n            b.distance[v] = b.distance[u] + 1;\n            b.parent[v] =\
    \ u;\n        });\n        return b;\n    }\n};\n\n} // namespace eez::daily\n\
    #line 2 \"daily/graph/FloydWarshall.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/FloydWarshall.hpp.html\n\
    #line 5 \"daily/graph/FloydWarshall.hpp\"\n#include <optional>\n#line 9 \"daily/graph/FloydWarshall.hpp\"\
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
    \    }\n};\n\n} // namespace eez::daily\n#line 2 \"daily/graph/GlobalMinCut.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/graph/GlobalMinCut.hpp.html\n#line\
    \ 10 \"daily/graph/GlobalMinCut.hpp\"\n\nnamespace eez::daily {\n\nstruct GlobalCutEdge\
    \ { int a,b; long long weight; };\nstruct GlobalMinCut { long long weight; std::vector<bool>\
    \ side; };\n\n// Stoer-Wagner. Each phase contracts the last two vertices of a\
    \ maximum\n// adjacency search and checks the cut isolating the last one.\ninline\
    \ GlobalMinCut global_min_cut(int n,std::span<const GlobalCutEdge> edges) {\n\
    \    if (n<0) throw std::invalid_argument(\"negative graph size\");\n    std::vector<std::vector<long\
    \ long>> w(n,std::vector<long long>(n));\n    long long total=0;\n    for (auto\
    \ [u,v,x]:edges) {\n        if (u<0 || u>=n || v<0 || v>=n) throw std::out_of_range(\"\
    min-cut vertex\");\n        if (x<0) throw std::invalid_argument(\"negative cut\
    \ weight\");\n        if (u==v) continue;\n        if (x>std::numeric_limits<long\
    \ long>::max()-total)\n            throw std::overflow_error(\"total cut edge\
    \ weight overflow\");\n        total+=x;\n        w[u][v]+=x; w[v][u]+=x;\n  \
    \  }\n    if (n<2) return {0,std::vector<bool>(n,false)};\n    std::vector<int>\
    \ active(n);\n    std::iota(active.begin(),active.end(),0);\n    std::vector<std::vector<int>>\
    \ members(n);\n    for (int u=0;u<n;++u) members[u].push_back(u);\n    GlobalMinCut\
    \ best{total,std::vector<bool>(n,false)};\n    best.side[0]=true;\n    while (active.size()>1)\
    \ {\n        std::vector<long long> weight(n);\n        std::vector<bool> used(n);\n\
    \        int prev=-1;\n        for (std::size_t i=0;i<active.size();++i) {\n \
    \           int v=-1;\n            std::size_t pos=0;\n            for (std::size_t\
    \ j=0;j<active.size();++j) {\n                int u=active[j];\n             \
    \   if (!used[u] && (v<0 || weight[u]>weight[v])) { v=u; pos=j; }\n          \
    \  }\n            if (i+1==active.size()) {\n                if (weight[v]<best.weight)\
    \ {\n                    best={weight[v],std::vector<bool>(n,false)};\n      \
    \              for (int u:members[v]) best.side[u]=true;\n                }\n\
    \                for (int u:active) if (u!=prev && u!=v) {\n                 \
    \   w[prev][u]+=w[v][u];\n                    w[u][prev]=w[prev][u];\n       \
    \         }\n                members[prev].insert(members[prev].end(),members[v].begin(),members[v].end());\n\
    \                std::vector<int>().swap(members[v]);\n                active[pos]=active.back();\
    \ active.pop_back();\n                break;\n            }\n            used[v]=true;\
    \ prev=v;\n            for (int u:active) if (!used[u]) weight[u]+=w[v][u];\n\
    \        }\n    }\n    return best;\n}\n\n} // namespace eez::daily\n#line 2 \"\
    daily/graph/MinCostFlow.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/MinCostFlow.hpp.html\n\
    #line 5 \"daily/graph/MinCostFlow.hpp\"\n#include <functional>\n#line 8 \"daily/graph/MinCostFlow.hpp\"\
    \n#include <queue>\n#line 12 \"daily/graph/MinCostFlow.hpp\"\n\nnamespace eez::daily\
    \ {\n\nclass MinCostFlow {\n    using Int = long long;\n    using Id = std::size_t;\n\
    \    static constexpr Int lo=std::numeric_limits<Int>::min(), hi=std::numeric_limits<Int>::max();\n\
    \    struct Arc { int to; Int cap,cost; };\n    std::vector<std::vector<Id>> adj_;\n\
    \    std::vector<Arc> arc_;\n\n    void check(int v) const {\n        if (v<0\
    \ || Id(v)>=adj_.size()) throw std::out_of_range(\"min-cost flow vertex\");\n\
    \    }\n    static Int add(Int a,Int b) {\n        if ((b>0 && a>hi-b) || (b<0\
    \ && a<lo-b))\n            throw std::overflow_error(\"min-cost flow addition\
    \ overflow\");\n        return a+b;\n    }\n    static Int subtract(Int a,Int\
    \ b) {\n        if ((b>0 && a<lo+b) || (b<0 && a>hi+b))\n            throw std::overflow_error(\"\
    min-cost flow difference overflow\");\n        return a-b;\n    }\n    // Evaluate\
    \ a+b-c without rejecting cancellable intermediate overflow.\n    static Int reweight(Int\
    \ a,Int b,Int c) {\n        if ((a<0)==(b<0) && (a<0)==(c<0))\n            return\
    \ add(subtract(a,c),b);\n        return subtract(add(a,b),c);\n    }\n    static\
    \ Int product(Int d,Int n) {\n        if (d<lo/n || d>hi/n) throw std::overflow_error(\"\
    min-cost flow product overflow\");\n        return d*n;\n    }\n\npublic:\n  \
    \  struct Edge { int from,to; Int capacity,flow,cost; };\n    struct Point { Int\
    \ flow,cost; };\n\n    explicit MinCostFlow(int n) {\n        if (n<0) throw std::invalid_argument(\"\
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
    \ namespace eez::daily\n#line 2 \"daily/tree/PruferCode.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/tree/PruferCode.hpp.html\n\
    #line 11 \"daily/tree/PruferCode.hpp\"\n\nnamespace eez::daily {\n\n// Vertices\
    \ are 0 .. n-1. Trees with fewer than two vertices have no code here.\ninline\
    \ std::vector<int> encode_prufer(int n,std::span<const std::pair<int,int>> edges)\
    \ {\n    if (n<2 || edges.size()!=std::size_t(n-1)) throw std::invalid_argument(\"\
    invalid Prufer tree size\");\n    std::vector<std::vector<int>> adj(n);\n    std::vector<int>\
    \ degree(n);\n    for (auto [u,v]:edges) {\n        if (u<0 || u>=n || v<0 ||\
    \ v>=n || u==v) throw std::invalid_argument(\"invalid Prufer tree edge\");\n \
    \       adj[u].push_back(v); adj[v].push_back(u);\n        ++degree[u]; ++degree[v];\n\
    \    }\n    std::priority_queue<int,std::vector<int>,std::greater<int>> leaves;\n\
    \    for (int u=0;u<n;++u) if (degree[u]==1) leaves.push(u);\n    std::vector<int>\
    \ code;\n    code.reserve(n-2);\n    for (int i=0;i<n-2;++i) {\n        if (leaves.empty())\
    \ throw std::invalid_argument(\"Prufer input is not a tree\");\n        int u=leaves.top();\
    \ leaves.pop();\n        degree[u]=0;\n        for (int v:adj[u]) if (degree[v]>0)\
    \ {\n            code.push_back(v);\n            if (--degree[v]==1) leaves.push(v);\n\
    \            break;\n        }\n    }\n    if (leaves.size()!=2) throw std::invalid_argument(\"\
    Prufer input is not a tree\");\n    return code;\n}\n\ninline std::vector<std::pair<int,int>>\
    \ decode_prufer(std::span<const int> code) {\n    if (code.size()>std::size_t(std::numeric_limits<int>::max()-2))\n\
    \        throw std::length_error(\"Prufer code too large\");\n    const int n=int(code.size())+2;\n\
    \    std::vector<int> degree(n,1);\n    for (int v:code) {\n        if (v<0 ||\
    \ v>=n) throw std::out_of_range(\"invalid Prufer symbol\");\n        ++degree[v];\n\
    \    }\n    std::priority_queue<int,std::vector<int>,std::greater<int>> leaves;\n\
    \    for (int u=0;u<n;++u) if (degree[u]==1) leaves.push(u);\n    std::vector<std::pair<int,int>>\
    \ edges;\n    edges.reserve(n-1);\n    for (int v:code) {\n        int u=leaves.top();\
    \ leaves.pop();\n        edges.emplace_back(u,v);\n        if (--degree[v]==1)\
    \ leaves.push(v);\n    }\n    int u=leaves.top(); leaves.pop();\n    edges.emplace_back(u,leaves.top());\n\
    \    return edges;\n}\n\n} // namespace eez::daily\n#line 9 \"tests/daily_graph_toolbox.cpp\"\
    \n#include <cassert>\n#include <cstdlib>\n#line 14 \"tests/daily_graph_toolbox.cpp\"\
    \n#include <random>\n\nnamespace {\nusing namespace eez::daily;\nusing E=std::pair<int,int>;\n\
    using ll=long long;\nstd::mt19937 rng(938274);\nint pick(int n) { return int(rng()%n);\
    \ }\nconstexpr ll inf=std::numeric_limits<ll>::max();\n\nvoid matching() {\n \
    \   for (int z=0;z<2000;++z) {\n        int n=pick(8), m=pick(8), k=(n && m)?pick(30):0;\n\
    \        std::vector<E> e;\n        std::vector<std::vector<int>> g(n);\n    \
    \    for (int i=0;i<k;++i) {\n            int u=pick(n), v=pick(m);\n        \
    \    e.emplace_back(u,v); g[u].push_back(v);\n        }\n        std::vector<int>\
    \ states(1<<m,-1); states[0]=0;\n        for (const auto& adj:g) {\n         \
    \   auto old=states;\n            for (int mask=0;mask<(1<<m);++mask) if (old[mask]>=0)\n\
    \                for (int v:adj) if (!(mask>>v&1))\n                    states[mask|(1<<v)]=std::max(states[mask|(1<<v)],old[mask]+1);\n\
    \        }\n        int want=*std::max_element(states.begin(),states.end());\n\
    \        auto b=bipartite_matching(n,m,e);\n        assert(int(b.edge_ids.size())==want\
    \ && int(b.left_cover.size()+b.right_cover.size())==want);\n        std::vector<bool>\
    \ l(n),r(m);\n        for (int id:b.edge_ids) {\n            auto [u,v]=e[id];\n\
    \            assert(!l[u] && !r[v] && b.left_edge[u]==id && b.right_edge[v]==id);\n\
    \            l[u]=r[v]=true;\n        }\n        for (int u=0;u<n;++u) assert(l[u]==(b.left_edge[u]>=0));\n\
    \        for (int v=0;v<m;++v) assert(r[v]==(b.right_edge[v]>=0));\n        l.assign(n,false);\
    \ r.assign(m,false);\n        for (int u:b.left_cover) l[u]=true;\n        for\
    \ (int v:b.right_cover) r[v]=true;\n        for (auto [u,v]:e) assert(l[u] ||\
    \ r[v]);\n    }\n}\nvoid complement() {\n    for (int z=0;z<1000;++z) {\n    \
    \    int n=pick(15), k=n?pick(n*n+1):0;\n        std::vector<E> e;\n        std::vector\
    \ g(n,std::vector<bool>(n,true));\n        for (int v=0;v<n;++v) g[v][v]=false;\n\
    \        for (int i=0;i<k;++i) {\n            int u=pick(n),v=pick(n);\n     \
    \       e.emplace_back(u,v); g[u][v]=g[v][u]=false;\n        }\n        ComplementGraph\
    \ c(n,e);\n        auto ccs=c.components();\n        std::vector<int> count(n);\n\
    \        for (std::size_t i=0;i<ccs.groups.size();++i) for (int v:ccs.groups[i])\
    \ {\n            ++count[v]; assert(ccs.component[v]==int(i));\n        }\n  \
    \      for (int s=0;s<n;++s) {\n            assert(count[s]==1);\n           \
    \ std::vector<int> d(n,-1), q{s}; d[s]=0;\n            for (std::size_t i=0;i<q.size();++i)\
    \ for (int v=0;v<n;++v)\n                if (g[q[i]][v] && d[v]<0) { d[v]=d[q[i]]+1;\
    \ q.push_back(v); }\n            auto b=c.bfs(s);\n            assert(b.distance==d);\n\
    \            for (int v=0;v<n;++v) {\n                assert((d[v]>=0)==(ccs.component[v]==ccs.component[s]));\n\
    \                if (d[v]>0) assert(g[b.parent[v]][v] && d[b.parent[v]]==d[v]-1);\n\
    \                else assert(b.parent[v]==-1);\n            }\n        }\n   \
    \ }\n    int n=500000;\n    std::vector<E> star;\n    for (int u=1;u<n;++u) star.emplace_back(0,u);\n\
    \    ComplementGraph c(n,star);\n    assert(c.components().groups.size()==2 &&\
    \ c.bfs(0).distance[n-1]==-1 && c.bfs(1).distance[n-1]==1);\n}\nvoid floyd() {\n\
    \    using S=FloydWarshall::State;\n    using B=BellmanFordResult::State;\n  \
    \  for (int z=0;z<1600;++z) {\n        int n=1+pick(12), k=pick(n*n+1);\n    \
    \    std::vector<FloydWarshall::Edge> e;\n        std::vector<BellmanFordEdge>\
    \ b;\n        std::vector w(n,std::vector<ll>(n,inf));\n        std::vector<int>\
    \ potential(n);\n        for (int& x:potential) x=pick(21)-10;\n        for (int\
    \ i=0;i<k;++i) {\n            int u=pick(n),v=pick(n);\n            ll c=pick(25)-((z%3)?0:10);\n\
    \            if (z%4==0) c=pick(3)+potential[v]-potential[u];\n            e.push_back({u,v,c});\
    \ b.push_back({u,v,c}); w[u][v]=std::min(w[u][v],c);\n        }\n        FloydWarshall\
    \ g(n,e);\n        for (int s=0;s<n;++s) {\n            auto r=bellman_ford(n,b,s);\n\
    \            for (int t=0;t<n;++t) {\n                if (r.state[t]!=B::finite)\
    \ {\n                    assert(g.state(s,t)==(r.state[t]==B::unreachable?S::unreachable:S::negative_infinity));\n\
    \                    assert(!g.distance(s,t) && g.path(s,t).empty());\n      \
    \              continue;\n                }\n                assert(g.state(s,t)==S::finite\
    \ && g.distance(s,t)==r.distance[t]);\n                auto p=g.path(s,t);\n \
    \               assert(!p.empty() && int(p.size())<=n && p.front()==s && p.back()==t);\n\
    \                ll x=0;\n                for (std::size_t j=1;j<p.size();++j)\
    \ {\n                    assert(w[p[j-1]][p[j]]!=inf); x+=w[p[j-1]][p[j]];\n \
    \               }\n                assert(x==r.distance[t]);\n            }\n\
    \        }\n    }\n    std::vector<FloydWarshall::Edge> dense;\n    for (int u=0;u<75;++u)\
    \ for (int v=0;v<75;++v) dense.push_back({u,v,-1});\n    FloydWarshall g(76,dense);\n\
    \    assert(g.state(74,0)==S::negative_infinity && g.state(74,75)==S::unreachable);\n\
    \    assert(g.distance(75,75)==0);\n    std::vector<FloydWarshall::Edge> full{{0,1,inf}};\n\
    \    assert(FloydWarshall(2,full).distance(0,1)==inf);\n    full.push_back({1,2,1});\n\
    \    try { FloydWarshall(3,full); assert(false); } catch (const std::overflow_error&)\
    \ {}\n}\nvoid cut() {\n    for (int z=0;z<1500;++z) {\n        int n=2+pick(9),\
    \ m=pick(30);\n        std::vector<GlobalCutEdge> es;\n        for (int i=0;i<m;++i)\
    \ es.push_back({pick(n),pick(n),pick(21)});\n        ll want=inf;\n        for\
    \ (int mask=1;mask<(1<<n)-1;++mask) {\n            ll w=0;\n            for (auto\
    \ [u,v,c]:es) if ((mask>>u&1)!=(mask>>v&1)) w+=c;\n            want=std::min(w,want);\n\
    \        }\n        auto r=global_min_cut(n,es);\n        assert(want==r.weight);\n\
    \        int count=std::count(r.side.begin(),r.side.end(),true);\n        assert(count>0\
    \ && count<n);\n        ll w=0;\n        for (auto [u,v,c]:es) if (r.side[u]!=r.side[v])\
    \ w+=c;\n        assert(w==r.weight);\n    }\n    std::vector<GlobalCutEdge> full{{0,1,inf}};\n\
    \    assert(global_min_cut(2,full).weight==inf);\n    assert(global_min_cut(0,{}).side.empty()\
    \ && !global_min_cut(1,{}).side[0]);\n    full.push_back({0,1,1});\n    try {\
    \ global_min_cut(2,full); assert(false); } catch (const std::overflow_error&)\
    \ {}\n}\nvoid costflow() {\n    struct A { int u,v,c,w; };\n    for (int z=0;z<1800;++z)\
    \ {\n        int n=2+pick(5), m=pick(9), lim=pick(6), s=0,t=n-1;\n        std::vector<A>\
    \ es;\n        std::vector<int> p(n);\n        for (auto& w:p) w=pick(13)-6;\n\
    \        MinCostFlow f(n);\n        for (int i=0;i<m;++i) {\n            int u=pick(n),v=pick(n),c=pick(3),w=pick(8)+p[v]-p[u];\n\
    \            es.push_back({u,v,c,w});\n            assert(f.add_edge(u,v,c,w)==std::size_t(i));\n\
    \        }\n        std::vector<ll> oracle(lim+1,inf);\n        std::vector<int>\
    \ net(n);\n        auto visit=[&](auto&& self,int i,ll cost)->void {\n       \
    \     if (i==m) {\n                if (net[s]<0 || net[s]>lim || net[s]!=-net[t])\
    \ return;\n                for (int u=1;u<t;++u) if (net[u]!=0) return;\n    \
    \            oracle[net[s]]=std::min(oracle[net[s]],cost); return;\n         \
    \   }\n            auto [u,v,c,w]=es[i];\n            for (int d=0;d<=c;++d) {\n\
    \                net[u]+=d; net[v]-=d;\n                self(self,i+1,cost+ll(d)*w);\n\
    \                net[u]-=d; net[v]+=d;\n            }\n        };\n        visit(visit,0,0);\n\
    \        auto cv=f.slope(s,t,lim);\n        assert(cv.front().flow==0 && cv.front().cost==0);\n\
    \        ll previous=std::numeric_limits<ll>::min();\n        for (std::size_t\
    \ i=1;i<cv.size();++i) {\n            auto [a,x]=cv[i-1]; auto [b,y]=cv[i];\n\
    \            assert(a<b && (y-x)%(b-a)==0);\n            ll marginal=(y-x)/(b-a);\n\
    \            assert(previous<marginal); previous=marginal;\n            for (ll\
    \ d=a;d<=b;++d) assert(oracle[d]==x+marginal*(d-a));\n        }\n        for (ll\
    \ d=cv.back().flow+1;d<=lim;++d) assert(oracle[d]==inf);\n        ll total=0;\n\
    \        for (int i=0;i<m;++i) {\n            auto [u,v,c,d,w]=f.edge(i);\n  \
    \          assert(0<=d && d<=c);\n            net[u]+=int(d); net[v]-=int(d);\
    \ total+=d*w;\n        }\n        assert(net[s]==cv.back().flow && net[t]==-net[s]\
    \ && total==cv.back().cost);\n        for (int u=1;u<t;++u) assert(net[u]==0);\n\
    \    }\n    MinCostFlow g(6); // First unit uses 1->3; the second must reverse\
    \ it.\n    g.add_edge(0,1,1,0); g.add_edge(0,2,1,0);\n    auto e=g.add_edge(1,3,1,-2);\n\
    \    g.add_edge(1,4,1,2); g.add_edge(2,3,1,1); g.add_edge(2,4,1,50);\n    g.add_edge(3,5,1,0);\
    \ g.add_edge(4,5,1,0);\n    auto a=g.flow(0,5,1);\n    assert(a.flow==1 && a.cost==-2\
    \ && g.edge(e).flow==1);\n    auto b=g.flow(0,5,1);\n    assert(b.flow==1 && b.cost==5\
    \ && g.edge(e).flow==0 && g.flow(0,5,1).flow==0);\n    MinCostFlow cycle(3);\n\
    \    cycle.add_edge(0,1,1,0); cycle.add_edge(2,2,1,-1);\n    try { cycle.flow(0,1,1);\
    \ assert(false); } catch (const std::invalid_argument&) {}\n    MinCostFlow exact(3);\n\
    \    auto e01=exact.add_edge(0,1,1,-inf);\n    auto e12=exact.add_edge(1,2,1,-1);\n\
    \    auto e02=exact.add_edge(0,2,1,-3);\n    auto first=exact.flow(0,2,1);\n \
    \   assert(first.flow==1 && first.cost==std::numeric_limits<ll>::min());\n   \
    \ assert(exact.edge(e01).flow==1 && exact.edge(e12).flow==1 && exact.edge(e02).flow==0);\n\
    \    auto second=exact.flow(0,2,1);\n    assert(second.flow==1 && second.cost==-3\
    \ && exact.edge(e02).flow==1);\n    MinCostFlow big(2);\n    big.add_edge(0,1,2,inf);\n\
    \    try { big.flow(0,1,2); assert(false); } catch (const std::overflow_error&)\
    \ {}\n}\nvoid prufer() {\n    auto normalize=[](std::vector<E> e) {\n        for\
    \ (auto& [u,v]:e) if (u>v) std::swap(u,v);\n        std::sort(e.begin(),e.end());\
    \ return e;\n    };\n    for (int n=2;n<=5;++n) {\n        int m=1; for (int i=0;i<n-2;++i)\
    \ m*=n;\n        std::vector<std::vector<E>> trees;\n        for (int j=0;j<m;++j)\
    \ {\n            std::vector<int> code(n-2);\n            int a=j; for (int& v:code)\
    \ { v=a%n; a/=n; }\n            auto e=decode_prufer(code);\n            assert(encode_prufer(n,e)==code);\n\
    \            trees.push_back(normalize(e));\n        }\n        std::sort(trees.begin(),trees.end());\n\
    \        assert(std::adjacent_find(trees.begin(),trees.end())==trees.end());\n\
    \    }\n    for (int z=0;z<1000;++z) {\n        int n=2+pick(100);\n        std::vector<int>\
    \ perm(n);\n        std::iota(perm.begin(),perm.end(),0);\n        std::shuffle(perm.begin(),perm.end(),rng);\n\
    \        std::vector<E> e;\n        std::vector g(n,std::vector<bool>(n));\n \
    \       std::vector<int> deg(n);\n        for (int i=1;i<n;++i) {\n          \
    \  int u=perm[i],v=perm[pick(i)];\n            e.emplace_back(u,v); g[u][v]=g[v][u]=true;\
    \ ++deg[u]; ++deg[v];\n        }\n        std::vector<int> want;\n        for\
    \ (int i=0;i<n-2;++i) {\n            int u=int(std::find(deg.begin(),deg.end(),1)-deg.begin());\n\
    \            int v=int(std::find(g[u].begin(),g[u].end(),true)-g[u].begin());\n\
    \            want.push_back(v); --deg[u]; --deg[v]; g[u][v]=g[v][u]=false;\n \
    \       }\n        auto code=encode_prufer(n,e);\n        assert(code==want &&\
    \ normalize(decode_prufer(code))==normalize(e));\n    }\n    std::vector<E> invalid{{0,1},{1,2},{2,0}};\n\
    \    try { encode_prufer(4,invalid); assert(false); } catch (const std::invalid_argument&)\
    \ {}\n}\n}\nint main() { matching(); complement(); floyd(); cut(); costflow();\
    \ prufer(); }\n"
  code: "#include \"../daily/graph/BellmanFord.hpp\"\n#include \"../daily/graph/BipartiteMatching.hpp\"\
    \n#include \"../daily/graph/ComplementGraph.hpp\"\n#include \"../daily/graph/FloydWarshall.hpp\"\
    \n#include \"../daily/graph/GlobalMinCut.hpp\"\n#include \"../daily/graph/MinCostFlow.hpp\"\
    \n#include \"../daily/tree/PruferCode.hpp\"\n#include <algorithm>\n#include <cassert>\n\
    #include <cstdlib>\n#include <functional>\n#include <limits>\n#include <numeric>\n\
    #include <random>\n\nnamespace {\nusing namespace eez::daily;\nusing E=std::pair<int,int>;\n\
    using ll=long long;\nstd::mt19937 rng(938274);\nint pick(int n) { return int(rng()%n);\
    \ }\nconstexpr ll inf=std::numeric_limits<ll>::max();\n\nvoid matching() {\n \
    \   for (int z=0;z<2000;++z) {\n        int n=pick(8), m=pick(8), k=(n && m)?pick(30):0;\n\
    \        std::vector<E> e;\n        std::vector<std::vector<int>> g(n);\n    \
    \    for (int i=0;i<k;++i) {\n            int u=pick(n), v=pick(m);\n        \
    \    e.emplace_back(u,v); g[u].push_back(v);\n        }\n        std::vector<int>\
    \ states(1<<m,-1); states[0]=0;\n        for (const auto& adj:g) {\n         \
    \   auto old=states;\n            for (int mask=0;mask<(1<<m);++mask) if (old[mask]>=0)\n\
    \                for (int v:adj) if (!(mask>>v&1))\n                    states[mask|(1<<v)]=std::max(states[mask|(1<<v)],old[mask]+1);\n\
    \        }\n        int want=*std::max_element(states.begin(),states.end());\n\
    \        auto b=bipartite_matching(n,m,e);\n        assert(int(b.edge_ids.size())==want\
    \ && int(b.left_cover.size()+b.right_cover.size())==want);\n        std::vector<bool>\
    \ l(n),r(m);\n        for (int id:b.edge_ids) {\n            auto [u,v]=e[id];\n\
    \            assert(!l[u] && !r[v] && b.left_edge[u]==id && b.right_edge[v]==id);\n\
    \            l[u]=r[v]=true;\n        }\n        for (int u=0;u<n;++u) assert(l[u]==(b.left_edge[u]>=0));\n\
    \        for (int v=0;v<m;++v) assert(r[v]==(b.right_edge[v]>=0));\n        l.assign(n,false);\
    \ r.assign(m,false);\n        for (int u:b.left_cover) l[u]=true;\n        for\
    \ (int v:b.right_cover) r[v]=true;\n        for (auto [u,v]:e) assert(l[u] ||\
    \ r[v]);\n    }\n}\nvoid complement() {\n    for (int z=0;z<1000;++z) {\n    \
    \    int n=pick(15), k=n?pick(n*n+1):0;\n        std::vector<E> e;\n        std::vector\
    \ g(n,std::vector<bool>(n,true));\n        for (int v=0;v<n;++v) g[v][v]=false;\n\
    \        for (int i=0;i<k;++i) {\n            int u=pick(n),v=pick(n);\n     \
    \       e.emplace_back(u,v); g[u][v]=g[v][u]=false;\n        }\n        ComplementGraph\
    \ c(n,e);\n        auto ccs=c.components();\n        std::vector<int> count(n);\n\
    \        for (std::size_t i=0;i<ccs.groups.size();++i) for (int v:ccs.groups[i])\
    \ {\n            ++count[v]; assert(ccs.component[v]==int(i));\n        }\n  \
    \      for (int s=0;s<n;++s) {\n            assert(count[s]==1);\n           \
    \ std::vector<int> d(n,-1), q{s}; d[s]=0;\n            for (std::size_t i=0;i<q.size();++i)\
    \ for (int v=0;v<n;++v)\n                if (g[q[i]][v] && d[v]<0) { d[v]=d[q[i]]+1;\
    \ q.push_back(v); }\n            auto b=c.bfs(s);\n            assert(b.distance==d);\n\
    \            for (int v=0;v<n;++v) {\n                assert((d[v]>=0)==(ccs.component[v]==ccs.component[s]));\n\
    \                if (d[v]>0) assert(g[b.parent[v]][v] && d[b.parent[v]]==d[v]-1);\n\
    \                else assert(b.parent[v]==-1);\n            }\n        }\n   \
    \ }\n    int n=500000;\n    std::vector<E> star;\n    for (int u=1;u<n;++u) star.emplace_back(0,u);\n\
    \    ComplementGraph c(n,star);\n    assert(c.components().groups.size()==2 &&\
    \ c.bfs(0).distance[n-1]==-1 && c.bfs(1).distance[n-1]==1);\n}\nvoid floyd() {\n\
    \    using S=FloydWarshall::State;\n    using B=BellmanFordResult::State;\n  \
    \  for (int z=0;z<1600;++z) {\n        int n=1+pick(12), k=pick(n*n+1);\n    \
    \    std::vector<FloydWarshall::Edge> e;\n        std::vector<BellmanFordEdge>\
    \ b;\n        std::vector w(n,std::vector<ll>(n,inf));\n        std::vector<int>\
    \ potential(n);\n        for (int& x:potential) x=pick(21)-10;\n        for (int\
    \ i=0;i<k;++i) {\n            int u=pick(n),v=pick(n);\n            ll c=pick(25)-((z%3)?0:10);\n\
    \            if (z%4==0) c=pick(3)+potential[v]-potential[u];\n            e.push_back({u,v,c});\
    \ b.push_back({u,v,c}); w[u][v]=std::min(w[u][v],c);\n        }\n        FloydWarshall\
    \ g(n,e);\n        for (int s=0;s<n;++s) {\n            auto r=bellman_ford(n,b,s);\n\
    \            for (int t=0;t<n;++t) {\n                if (r.state[t]!=B::finite)\
    \ {\n                    assert(g.state(s,t)==(r.state[t]==B::unreachable?S::unreachable:S::negative_infinity));\n\
    \                    assert(!g.distance(s,t) && g.path(s,t).empty());\n      \
    \              continue;\n                }\n                assert(g.state(s,t)==S::finite\
    \ && g.distance(s,t)==r.distance[t]);\n                auto p=g.path(s,t);\n \
    \               assert(!p.empty() && int(p.size())<=n && p.front()==s && p.back()==t);\n\
    \                ll x=0;\n                for (std::size_t j=1;j<p.size();++j)\
    \ {\n                    assert(w[p[j-1]][p[j]]!=inf); x+=w[p[j-1]][p[j]];\n \
    \               }\n                assert(x==r.distance[t]);\n            }\n\
    \        }\n    }\n    std::vector<FloydWarshall::Edge> dense;\n    for (int u=0;u<75;++u)\
    \ for (int v=0;v<75;++v) dense.push_back({u,v,-1});\n    FloydWarshall g(76,dense);\n\
    \    assert(g.state(74,0)==S::negative_infinity && g.state(74,75)==S::unreachable);\n\
    \    assert(g.distance(75,75)==0);\n    std::vector<FloydWarshall::Edge> full{{0,1,inf}};\n\
    \    assert(FloydWarshall(2,full).distance(0,1)==inf);\n    full.push_back({1,2,1});\n\
    \    try { FloydWarshall(3,full); assert(false); } catch (const std::overflow_error&)\
    \ {}\n}\nvoid cut() {\n    for (int z=0;z<1500;++z) {\n        int n=2+pick(9),\
    \ m=pick(30);\n        std::vector<GlobalCutEdge> es;\n        for (int i=0;i<m;++i)\
    \ es.push_back({pick(n),pick(n),pick(21)});\n        ll want=inf;\n        for\
    \ (int mask=1;mask<(1<<n)-1;++mask) {\n            ll w=0;\n            for (auto\
    \ [u,v,c]:es) if ((mask>>u&1)!=(mask>>v&1)) w+=c;\n            want=std::min(w,want);\n\
    \        }\n        auto r=global_min_cut(n,es);\n        assert(want==r.weight);\n\
    \        int count=std::count(r.side.begin(),r.side.end(),true);\n        assert(count>0\
    \ && count<n);\n        ll w=0;\n        for (auto [u,v,c]:es) if (r.side[u]!=r.side[v])\
    \ w+=c;\n        assert(w==r.weight);\n    }\n    std::vector<GlobalCutEdge> full{{0,1,inf}};\n\
    \    assert(global_min_cut(2,full).weight==inf);\n    assert(global_min_cut(0,{}).side.empty()\
    \ && !global_min_cut(1,{}).side[0]);\n    full.push_back({0,1,1});\n    try {\
    \ global_min_cut(2,full); assert(false); } catch (const std::overflow_error&)\
    \ {}\n}\nvoid costflow() {\n    struct A { int u,v,c,w; };\n    for (int z=0;z<1800;++z)\
    \ {\n        int n=2+pick(5), m=pick(9), lim=pick(6), s=0,t=n-1;\n        std::vector<A>\
    \ es;\n        std::vector<int> p(n);\n        for (auto& w:p) w=pick(13)-6;\n\
    \        MinCostFlow f(n);\n        for (int i=0;i<m;++i) {\n            int u=pick(n),v=pick(n),c=pick(3),w=pick(8)+p[v]-p[u];\n\
    \            es.push_back({u,v,c,w});\n            assert(f.add_edge(u,v,c,w)==std::size_t(i));\n\
    \        }\n        std::vector<ll> oracle(lim+1,inf);\n        std::vector<int>\
    \ net(n);\n        auto visit=[&](auto&& self,int i,ll cost)->void {\n       \
    \     if (i==m) {\n                if (net[s]<0 || net[s]>lim || net[s]!=-net[t])\
    \ return;\n                for (int u=1;u<t;++u) if (net[u]!=0) return;\n    \
    \            oracle[net[s]]=std::min(oracle[net[s]],cost); return;\n         \
    \   }\n            auto [u,v,c,w]=es[i];\n            for (int d=0;d<=c;++d) {\n\
    \                net[u]+=d; net[v]-=d;\n                self(self,i+1,cost+ll(d)*w);\n\
    \                net[u]-=d; net[v]+=d;\n            }\n        };\n        visit(visit,0,0);\n\
    \        auto cv=f.slope(s,t,lim);\n        assert(cv.front().flow==0 && cv.front().cost==0);\n\
    \        ll previous=std::numeric_limits<ll>::min();\n        for (std::size_t\
    \ i=1;i<cv.size();++i) {\n            auto [a,x]=cv[i-1]; auto [b,y]=cv[i];\n\
    \            assert(a<b && (y-x)%(b-a)==0);\n            ll marginal=(y-x)/(b-a);\n\
    \            assert(previous<marginal); previous=marginal;\n            for (ll\
    \ d=a;d<=b;++d) assert(oracle[d]==x+marginal*(d-a));\n        }\n        for (ll\
    \ d=cv.back().flow+1;d<=lim;++d) assert(oracle[d]==inf);\n        ll total=0;\n\
    \        for (int i=0;i<m;++i) {\n            auto [u,v,c,d,w]=f.edge(i);\n  \
    \          assert(0<=d && d<=c);\n            net[u]+=int(d); net[v]-=int(d);\
    \ total+=d*w;\n        }\n        assert(net[s]==cv.back().flow && net[t]==-net[s]\
    \ && total==cv.back().cost);\n        for (int u=1;u<t;++u) assert(net[u]==0);\n\
    \    }\n    MinCostFlow g(6); // First unit uses 1->3; the second must reverse\
    \ it.\n    g.add_edge(0,1,1,0); g.add_edge(0,2,1,0);\n    auto e=g.add_edge(1,3,1,-2);\n\
    \    g.add_edge(1,4,1,2); g.add_edge(2,3,1,1); g.add_edge(2,4,1,50);\n    g.add_edge(3,5,1,0);\
    \ g.add_edge(4,5,1,0);\n    auto a=g.flow(0,5,1);\n    assert(a.flow==1 && a.cost==-2\
    \ && g.edge(e).flow==1);\n    auto b=g.flow(0,5,1);\n    assert(b.flow==1 && b.cost==5\
    \ && g.edge(e).flow==0 && g.flow(0,5,1).flow==0);\n    MinCostFlow cycle(3);\n\
    \    cycle.add_edge(0,1,1,0); cycle.add_edge(2,2,1,-1);\n    try { cycle.flow(0,1,1);\
    \ assert(false); } catch (const std::invalid_argument&) {}\n    MinCostFlow exact(3);\n\
    \    auto e01=exact.add_edge(0,1,1,-inf);\n    auto e12=exact.add_edge(1,2,1,-1);\n\
    \    auto e02=exact.add_edge(0,2,1,-3);\n    auto first=exact.flow(0,2,1);\n \
    \   assert(first.flow==1 && first.cost==std::numeric_limits<ll>::min());\n   \
    \ assert(exact.edge(e01).flow==1 && exact.edge(e12).flow==1 && exact.edge(e02).flow==0);\n\
    \    auto second=exact.flow(0,2,1);\n    assert(second.flow==1 && second.cost==-3\
    \ && exact.edge(e02).flow==1);\n    MinCostFlow big(2);\n    big.add_edge(0,1,2,inf);\n\
    \    try { big.flow(0,1,2); assert(false); } catch (const std::overflow_error&)\
    \ {}\n}\nvoid prufer() {\n    auto normalize=[](std::vector<E> e) {\n        for\
    \ (auto& [u,v]:e) if (u>v) std::swap(u,v);\n        std::sort(e.begin(),e.end());\
    \ return e;\n    };\n    for (int n=2;n<=5;++n) {\n        int m=1; for (int i=0;i<n-2;++i)\
    \ m*=n;\n        std::vector<std::vector<E>> trees;\n        for (int j=0;j<m;++j)\
    \ {\n            std::vector<int> code(n-2);\n            int a=j; for (int& v:code)\
    \ { v=a%n; a/=n; }\n            auto e=decode_prufer(code);\n            assert(encode_prufer(n,e)==code);\n\
    \            trees.push_back(normalize(e));\n        }\n        std::sort(trees.begin(),trees.end());\n\
    \        assert(std::adjacent_find(trees.begin(),trees.end())==trees.end());\n\
    \    }\n    for (int z=0;z<1000;++z) {\n        int n=2+pick(100);\n        std::vector<int>\
    \ perm(n);\n        std::iota(perm.begin(),perm.end(),0);\n        std::shuffle(perm.begin(),perm.end(),rng);\n\
    \        std::vector<E> e;\n        std::vector g(n,std::vector<bool>(n));\n \
    \       std::vector<int> deg(n);\n        for (int i=1;i<n;++i) {\n          \
    \  int u=perm[i],v=perm[pick(i)];\n            e.emplace_back(u,v); g[u][v]=g[v][u]=true;\
    \ ++deg[u]; ++deg[v];\n        }\n        std::vector<int> want;\n        for\
    \ (int i=0;i<n-2;++i) {\n            int u=int(std::find(deg.begin(),deg.end(),1)-deg.begin());\n\
    \            int v=int(std::find(g[u].begin(),g[u].end(),true)-g[u].begin());\n\
    \            want.push_back(v); --deg[u]; --deg[v]; g[u][v]=g[v][u]=false;\n \
    \       }\n        auto code=encode_prufer(n,e);\n        assert(code==want &&\
    \ normalize(decode_prufer(code))==normalize(e));\n    }\n    std::vector<E> invalid{{0,1},{1,2},{2,0}};\n\
    \    try { encode_prufer(4,invalid); assert(false); } catch (const std::invalid_argument&)\
    \ {}\n}\n}\nint main() { matching(); complement(); floyd(); cut(); costflow();\
    \ prufer(); }\n"
  dependsOn:
  - daily/graph/BellmanFord.hpp
  - daily/graph/BipartiteMatching.hpp
  - daily/graph/ComplementGraph.hpp
  - daily/graph/FloydWarshall.hpp
  - daily/graph/GlobalMinCut.hpp
  - daily/graph/MinCostFlow.hpp
  - daily/tree/PruferCode.hpp
  isVerificationFile: false
  path: tests/daily_graph_toolbox.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_graph_toolbox.cpp
layout: document
redirect_from:
- /library/tests/daily_graph_toolbox.cpp
- /library/tests/daily_graph_toolbox.cpp.html
title: tests/daily_graph_toolbox.cpp
---
