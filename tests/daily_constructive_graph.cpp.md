---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/graph/BipartiteMatching.hpp
    title: "\u4E8C\u90E8\u6700\u5927\u30DE\u30C3\u30C1\u30F3\u30B0\u30FB\u6700\u5C0F\
      \u9802\u70B9\u88AB\u8986"
  - icon: ':warning:'
    path: daily/graph/DAGPathCover.hpp
    title: "DAG \u306E\u6700\u5C0F\u9802\u70B9\u7D20\u30D1\u30B9\u88AB\u8986"
  - icon: ':warning:'
    path: daily/graph/DAGReachability.hpp
    title: "DAG \u306E\u5230\u9054\u53EF\u80FD\u6027\u3068\u63A8\u79FB\u7C21\u7D04"
  - icon: ':warning:'
    path: daily/graph/FundamentalCycles.hpp
    title: "\u7121\u5411\u30B0\u30E9\u30D5\u306E\u57FA\u672C\u9589\u8DEF\u57FA\u5E95"
  - icon: ':warning:'
    path: daily/graph/GraphDegreeRealization.hpp
    title: "\u6B21\u6570\u5217\u304B\u3089\u306E\u5358\u7D14\u30B0\u30E9\u30D5\u69CB\
      \u6210"
  - icon: ':warning:'
    path: daily/graph/StableMatching.hpp
    title: "\u4E8C\u90E8\u5B89\u5B9A\u30DE\u30C3\u30C1\u30F3\u30B0"
  - icon: ':heavy_check_mark:'
    path: daily/graph/TopologicalSort.hpp
    title: "\u30C8\u30DD\u30ED\u30B8\u30AB\u30EB\u9806\u5E8F\u3068\u6709\u5411\u9589\
      \u8DEF"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/graph/DAGPathCover.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/DAGPathCover.hpp.html\n\
    #line 2 \"daily/graph/BipartiteMatching.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/BipartiteMatching.hpp.html\n\
    \n#include <algorithm>\n#include <cstddef>\n#include <limits>\n#include <span>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\nstruct BipartiteMatching {\n    // Edge ID at each vertex, or -1 if it\
    \ is unmatched.\n    std::vector<int> left_edge, right_edge;\n    std::vector<int>\
    \ edge_ids, left_cover, right_cover;\n};\n\ninline BipartiteMatching bipartite_matching(\n\
    \    int nl,int nr,std::span<const std::pair<int,int>> edges) {\n    constexpr\
    \ int inf=std::numeric_limits<int>::max();\n    if(nl<0 || nr<0) throw std::invalid_argument(\"\
    negative bipartite size\");\n    if (nl==inf || edges.size()>std::size_t(inf))\n\
    \        throw std::length_error(\"bipartite graph too large\");\n    std::vector<std::vector<int>>\
    \ adj(nl);\n    for(int id=0;id<int(edges.size());++id) {\n        auto [u,v]=edges[id];\n\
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
    }\n\n} // namespace eez::daily\n#line 2 \"daily/graph/TopologicalSort.hpp\"\n\
    // https://28q.github.io/eezCPLibrary/daily/graph/TopologicalSort.hpp.html\n#line\
    \ 5 \"daily/graph/TopologicalSort.hpp\"\n#include <functional>\n#include <queue>\n\
    #line 8 \"daily/graph/TopologicalSort.hpp\"\n\nnamespace eez::daily {\nstruct\
    \ TopologicalOrder {\n    std::vector<int> order, cycle; // cycle omits the repeated\
    \ closing vertex\n    bool unique; // false if the graph is cyclic\n    bool acyclic()\
    \ const { return cycle.empty(); }\n};\n\ninline TopologicalOrder topological_sort(const\
    \ std::vector<std::vector<int>>& g,\n                                        \
    \ bool lexicographic = false) {\n    int n = static_cast<int>(g.size());\n   \
    \ std::vector<std::size_t> deg(n);\n    for (const auto& row : g) for (int v :\
    \ row) ++deg.at(v);\n    TopologicalOrder r{ {}, {}, true };\n    auto kahn =\
    \ [&](auto& q, auto top) {\n        for (int v = 0; v < n; ++v) if (!deg[v]) q.push(v);\n\
    \        while (!q.empty()) {\n            r.unique &= q.size() == 1;\n      \
    \      int v = top(q); q.pop(); r.order.push_back(v);\n            for (int w\
    \ : g[v]) if (!--deg[w]) q.push(w);\n        }\n    };\n    if (lexicographic)\
    \ {\n        std::priority_queue<int,std::vector<int>,std::greater<int>> q;\n\
    \        kahn(q, [](auto& h){return h.top();});\n    } else {\n        std::queue<int>\
    \ q;\n        kahn(q, [](auto& h){return h.front();});\n    }\n    if (static_cast<int>(r.order.size())\
    \ != n) {\n        r.unique = false;\n        // Every remaining vertex has a\
    \ remaining predecessor. Follow them to a cycle.\n        std::vector<int> pred(n,\
    \ -1), seen(n, -1);\n        int v = -1;\n        for (int u = 0; u < n; ++u)\
    \ if (deg[u]) {\n            v = u;\n            for (int w : g[u]) if (deg[w])\
    \ pred[w] = u;\n        }\n        while (seen[v] < 0) {\n            seen[v]\
    \ = static_cast<int>(r.cycle.size());\n            r.cycle.push_back(v); v = pred[v];\n\
    \        }\n        r.cycle.erase(r.cycle.begin(), r.cycle.begin()+seen[v]);\n\
    \        std::reverse(r.cycle.begin(), r.cycle.end());\n    }\n    return r;\n\
    }\n} // namespace eez::daily\n#line 9 \"daily/graph/DAGPathCover.hpp\"\n\nnamespace\
    \ eez::daily {\n\nstruct DAGPathCover {\n    std::vector<std::vector<int>> paths;\n\
    \    std::vector<int> path_of;\n    // Chosen outgoing edge ID at each vertex,\
    \ or -1 at path ends.\n    std::vector<int> next_edge;\n};\n\ninline DAGPathCover\
    \ minimum_dag_path_cover(int n,std::span<const std::pair<int,int>> edges) {\n\
    \    if (n<0) throw std::invalid_argument(\"negative DAG size\");\n    std::vector<std::vector<int>>\
    \ g(n);\n    for (auto [u,v]:edges) {\n        if (u<0 || u>=n || v<0 || v>=n)\
    \ throw std::out_of_range(\"path cover vertex\");\n        g[u].push_back(v);\n\
    \    }\n    if (!topological_sort(g).acyclic()) throw std::invalid_argument(\"\
    path cover input is not a DAG\");\n    auto m=bipartite_matching(n,n,edges);\n\
    \    DAGPathCover result{{},std::vector<int>(n),std::move(m.left_edge)};\n   \
    \ for (int u=0;u<n;++u) if (m.right_edge[u]==-1) {\n        auto c=int(result.paths.size());\n\
    \        auto& path=result.paths.emplace_back();\n        for (int v=u;v!=-1;)\
    \ {\n            path.push_back(v); result.path_of[v]=c;\n            int e=result.next_edge[v];\n\
    \            v=e==-1 ? -1:edges[e].second;\n        }\n    }\n    return result;\n\
    }\n\n} // namespace eez::daily\n#line 2 \"daily/graph/DAGReachability.hpp\"\n\
    // https://28q.github.io/eezCPLibrary/daily/graph/DAGReachability.hpp.html\n#line\
    \ 5 \"daily/graph/DAGReachability.hpp\"\n#include <bit>\n#line 7 \"daily/graph/DAGReachability.hpp\"\
    \n#include <cstdint>\n#line 12 \"daily/graph/DAGReachability.hpp\"\n\nnamespace\
    \ eez::daily {\n\nclass DAGReachability {\n    using Word=std::uint64_t;\n   \
    \ std::vector<std::vector<Word>> reach_;\n    std::vector<std::pair<int,int>>\
    \ reduction_;\n    void check(int u) const {\n        if (u<0 || std::size_t(u)>=reach_.size())\
    \ throw std::out_of_range(\"DAG reachability vertex\");\n    }\n    bool test(int\
    \ u,int v) const { return (reach_[u][v/64]>>(v%64)&Word(1))!=0; }\n\npublic:\n\
    \    DAGReachability(int n,std::span<const std::pair<int,int>> edges) {\n    \
    \    if (n<0) throw std::invalid_argument(\"negative DAG size\");\n        const\
    \ std::size_t blocks=(std::size_t(n)+63)/64;\n        reach_.resize(n);\n    \
    \    std::vector<std::vector<int>> g(n);\n        for (auto [u,v]:edges) { check(u);\
    \ check(v); g[u].push_back(v); }\n        auto t=topological_sort(g);\n      \
    \  if (!t.acyclic()) throw std::invalid_argument(\"reachability input is not a\
    \ DAG\");\n        std::vector<int> rank(n);\n        for (int i=0;i<n;++i) rank[t.order[i]]=i;\n\
    \        for (auto i=t.order.rbegin();i!=t.order.rend();++i) {\n            int\
    \ u=*i;\n            auto& row=reach_[u];\n            row.assign(blocks,0);\n\
    \            row[u/64] |= Word(1)<<(u%64);\n            // Earlier outgoing neighbors\
    \ are the only ones that can reach a\n            // later neighbor. Skip an edge\
    \ when an alternate path is known.\n            std::sort(g[u].begin(),g[u].end(),[&](int\
    \ a,int b) { return rank[a]<rank[b]; });\n            for (int v:g[u]) if (!test(u,v))\
    \ {\n                reduction_.emplace_back(u,v);\n                for (std::size_t\
    \ j=0;j<blocks;++j) row[j]|=reach_[v][j];\n            }\n        }\n    }\n\n\
    \    bool reachable(int u,int v) const { check(u); check(v); return test(u,v);\
    \ }\n    int reachable_count(int u) const {\n        check(u);\n        int count=0;\n\
    \        for (Word w:reach_[u]) count+=std::popcount(w);\n        return count;\n\
    \    }\n    const std::vector<std::pair<int,int>>& reduction_edges() const { return\
    \ reduction_; }\n};\n\n} // namespace eez::daily\n#line 2 \"daily/graph/FundamentalCycles.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/graph/FundamentalCycles.hpp.html\n\
    #line 4 \"daily/graph/FundamentalCycles.hpp\"\n#include <optional>\n#line 9 \"\
    daily/graph/FundamentalCycles.hpp\"\n\nnamespace eez::daily {\n\nclass FundamentalCycles\
    \ {\n    using Id=std::size_t;\n    std::vector<std::pair<int,int>> edges_;\n\
    \    std::vector<int> parent_,depth_;\n    std::vector<Id> incoming_,basis_;\n\
    \    std::vector<bool> tree_;\n    void check(int v) const {\n        if (v<0\
    \ || Id(v)>=parent_.size()) throw std::out_of_range(\"cycle-space vertex\");\n\
    \    }\n\npublic:\n    struct Cycle {\n        // The closing vertex is not repeated.\n\
    \        std::vector<int> vertices;\n        std::vector<Id> edges;\n    };\n\n\
    \    FundamentalCycles(int n,std::span<const std::pair<int,int>> edges)\n    \
    \    :edges_(edges.begin(),edges.end()) {\n        if (n<0) throw std::invalid_argument(\"\
    negative graph size\");\n        parent_.assign(n,-2); depth_.resize(n); incoming_.resize(n);\n\
    \        tree_.resize(edges.size());\n        std::vector<std::vector<Id>> adjacency(n);\n\
    \        for (Id i=0;i<edges.size();++i) {\n            auto [u,v]=edges[i]; check(u);\
    \ check(v);\n            adjacency[u].push_back(i); adjacency[v].push_back(i);\n\
    \        }\n        std::vector<int> queue;\n        for (int s=0;s<n;++s) if\
    \ (parent_[s]==-2) {\n            parent_[s]=-1; queue.clear(); queue.push_back(s);\n\
    \            for (Id j=0;j<queue.size();++j) {\n                int u=queue[j];\n\
    \                for (Id i:adjacency[u]) {\n                    auto [a,b]=edges[i];\n\
    \                    int v=u==a ? b:a;\n                    if (parent_[v]!=-2)\
    \ continue;\n                    parent_[v]=u; depth_[v]=depth_[u]+1; incoming_[v]=i;\n\
    \                    tree_[i]=true; queue.push_back(v);\n                }\n \
    \           }\n        }\n        for (Id i=0;i<edges.size();++i) if (!tree_[i])\
    \ basis_.push_back(i);\n    }\n\n    const std::vector<Id>& basis_edges() const\
    \ { return basis_; }\n    bool is_tree_edge(Id e) const { return tree_.at(e);\
    \ }\n\n    std::optional<Cycle> cycle(Id e) const {\n        if (is_tree_edge(e))\
    \ return std::nullopt;\n        auto [a,b]=edges_[e];\n        Cycle c{{a},{e}};\n\
    \        if (a==b) return c;\n        std::vector<int> right;\n        std::vector<Id>\
    \ edges_right;\n        int u=b,v=a;\n        while (u!=v) {\n            if (depth_[u]>=depth_[v])\
    \ {\n                c.vertices.push_back(u); c.edges.push_back(incoming_[u]);\n\
    \                u=parent_[u];\n            } else {\n                right.push_back(v);\
    \ edges_right.push_back(incoming_[v]);\n                v=parent_[v];\n      \
    \      }\n        }\n        c.vertices.push_back(u);\n        c.vertices.insert(c.vertices.end(),right.rbegin(),right.rend());\n\
    \        c.vertices.pop_back(); // do not repeat a when the path closes\n    \
    \    c.edges.insert(c.edges.end(),edges_right.rbegin(),edges_right.rend());\n\
    \        return c;\n    }\n};\n\n} // namespace eez::daily\n#line 2 \"daily/graph/GraphDegreeRealization.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/graph/GraphDegreeRealization.hpp.html\n\
    #line 11 \"daily/graph/GraphDegreeRealization.hpp\"\n\nnamespace eez::daily {\n\
    \n// Havel-Hakimi: construct a simple graph with the prescribed labelled degrees.\n\
    inline std::optional<std::vector<std::pair<int,int>>> realize_graph_degrees(std::span<const\
    \ int> degrees) {\n    if (degrees.size()>std::size_t(std::numeric_limits<int>::max()))\n\
    \        throw std::length_error(\"too many vertices for degree realization\"\
    );\n    const int n=int(degrees.size());\n    using Entry=std::pair<int,int>;\n\
    \    std::priority_queue<Entry> todo;\n    bool odd=false;\n    for (int u=0;u<n;++u)\
    \ {\n        int d=degrees[u];\n        if (d<0 || d>=n) return std::nullopt;\n\
    \        if (d>0) todo.emplace(d,u);\n        odd^=(d%2)!=0;\n    }\n    if (odd)\
    \ return std::nullopt;\n    std::vector<Entry> edges,changed;\n    while (!todo.empty())\
    \ {\n        auto [d,u]=todo.top(); todo.pop();\n        if (std::size_t(d)>todo.size())\
    \ return std::nullopt;\n        changed.clear();\n        for (int i=0;i<d;++i)\
    \ {\n            auto [other,v]=todo.top(); todo.pop();\n            edges.emplace_back(u,v);\n\
    \            if (other>1) changed.emplace_back(other-1,v);\n        }\n      \
    \  for (auto ent:changed) todo.push(ent);\n    }\n    return edges;\n}\n\n} //\
    \ namespace eez::daily\n#line 2 \"daily/graph/StableMatching.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/StableMatching.hpp.html\n\
    #line 10 \"daily/graph/StableMatching.hpp\"\n\nnamespace eez::daily {\n\nstruct\
    \ StableMatching {\n    std::vector<int> left_match,right_match;\n};\n\n// Preferences\
    \ are strict, best first. A pair is acceptable only if both list it.\ninline StableMatching\
    \ stable_matching(std::span<const std::vector<int>> left,\n                  \
    \                    std::span<const std::vector<int>> right) {\n    using Size=std::size_t;\n\
    \    constexpr auto max=Size(std::numeric_limits<int>::max());\n    if (left.size()>max\
    \ || right.size()>max) throw std::length_error(\"stable matching side too large\"\
    );\n    std::vector<int> stamp(right.size(),-1),queue;\n    for (int u=0;u<int(left.size());++u)\
    \ {\n        if (!left[u].empty()) queue.push_back(u);\n        for (int v:left[u])\
    \ {\n            if (v<0 || Size(v)>=right.size() || stamp[v]==u)\n          \
    \      throw std::invalid_argument(\"invalid or duplicate left preference\");\n\
    \            stamp[v]=u;\n        }\n    }\n    std::vector<std::vector<std::pair<int,Size>>>\
    \ rank(right.size());\n    for (Size v=0;v<right.size();++v) {\n        for (Size\
    \ i=0;i<right[v].size();++i) {\n            int u=right[v][i];\n            if\
    \ (u<0 || Size(u)>=left.size()) throw std::invalid_argument(\"invalid right preference\"\
    );\n            rank[v].emplace_back(u,i);\n        }\n        auto& row=rank[v];\n\
    \        std::sort(row.begin(),row.end());\n        for (Size i=1;i<row.size();++i)\n\
    \            if (row[i-1].first==row[i].first) throw std::invalid_argument(\"\
    duplicate right preference\");\n    }\n    StableMatching r{std::vector<int>(left.size(),-1),std::vector<int>(right.size(),-1)};\n\
    \    std::vector<Size> next(left.size()),chosen(right.size());\n    for (Size\
    \ i=0;i<queue.size();++i) {\n        int u=queue[i];\n        while (next[u]<left[u].size())\
    \ {\n            int v=left[u][next[u]++];\n            const auto& row=rank[v];\n\
    \            auto k=std::lower_bound(row.begin(),row.end(),u,[](auto entry,int\
    \ key) { return entry.first<key; });\n            if (k==row.end() || k->first!=u)\
    \ continue;\n            int other=r.right_match[v];\n            if (other!=-1\
    \ && chosen[v]<k->second) continue;\n            if (other!=-1) { r.left_match[other]=-1;\
    \ queue.push_back(other); }\n            r.left_match[u]=v; r.right_match[v]=u;\
    \ chosen[v]=k->second;\n            break;\n        }\n    }\n    return r;\n\
    }\n\n} // namespace eez::daily\n#line 7 \"tests/daily_constructive_graph.cpp\"\
    \n#include <cassert>\n#line 9 \"tests/daily_constructive_graph.cpp\"\n#include\
    \ <numeric>\n#include <random>\n\nnamespace {\nusing namespace eez::daily;\nusing\
    \ E=std::pair<int,int>;\nstd::mt19937 rng(489392);\nint pick(int n) { return int(rng()%n);\
    \ }\n\nvoid dags() {\n    for (int z=0;z<2000;++z) {\n        int n=pick(10);\n\
    \        std::vector<int> p(n);\n        std::iota(p.begin(),p.end(),0); std::shuffle(p.begin(),p.end(),rng);\n\
    \        std::vector<E> e;\n        std::vector<int> adj(n);\n        for (int\
    \ i=0;i<n;++i) for (int j=i+1;j<n;++j) if (pick(3)!=0) {\n            e.emplace_back(p[i],p[j]);\n\
    \            if (pick(4)==0) e.push_back(e.back());\n            adj[p[i]]|=1<<p[j];\n\
    \        }\n        std::shuffle(e.begin(),e.end(),rng);\n        auto closure=[&](const\
    \ std::vector<E>& edges) {\n            std::vector<int> d(n);\n            for\
    \ (int i=0;i<n;++i) d[i]=1<<i;\n            for (auto [u,v]:edges) d[u]|=1<<v;\n\
    \            for (int k=0;k<n;++k) for (int i=0;i<n;++i) if (d[i]>>k&1) d[i]|=d[k];\n\
    \            return d;\n        };\n        auto d=closure(e);\n        DAGReachability\
    \ r(n,e);\n        for (int u=0;u<n;++u) {\n            assert(r.reachable_count(u)==std::popcount(unsigned(d[u])));\n\
    \            for (int v=0;v<n;++v) assert(r.reachable(u,v)==((d[u]>>v&1)!=0));\n\
    \        }\n        auto tr=r.reduction_edges();\n        assert(closure(tr)==d);\n\
    \        for (std::size_t i=0;i<tr.size();++i) {\n            auto [u,v]=tr[i];\n\
    \            assert(adj[u]>>v&1);\n            auto shrunk=tr; shrunk.erase(shrunk.begin()+i);\n\
    \            assert(!(closure(shrunk)[u]>>v&1));\n        }\n        auto c=minimum_dag_path_cover(n,e);\n\
    \        // Enumerate possible path vertex subsets, then partition all vertices.\n\
    \        std::vector<int> end(1<<n), best(1<<n,n+1);\n        best[0]=0;\n   \
    \     for (int i=0;i<n;++i) end[1<<i]=1<<i;\n        for (int m=1;m<(1<<n);++m)\
    \ {\n            for (int i=0;i<n;++i) if (end[m]>>i&1)\n                for (int\
    \ j=0;j<n;++j) if (!(m>>j&1) && (adj[i]>>j&1))\n                    end[m|(1<<j)]|=1<<j;\n\
    \            for (int s=m;s;s=(s-1)&m) if ((s&(m&-m)) && end[s])\n           \
    \     best[m]=std::min(best[m],1+best[m^s]);\n        }\n        assert(int(c.paths.size())==best.back());\n\
    \        std::vector<bool> seen(n);\n        for (int i=0;i<int(c.paths.size());++i)\
    \ {\n            const auto& path=c.paths[i];\n            for (std::size_t j=0;j<path.size();++j)\
    \ {\n                int u=path[j];\n                assert(!seen[u] && c.path_of[u]==i);\n\
    \                seen[u]=true;\n                if (j+1<path.size()) {\n     \
    \               int id=c.next_edge[u];\n                    assert(id>=0 && e[id]==E(u,path[j+1]));\n\
    \                } else assert(c.next_edge[u]==-1);\n            }\n        }\n\
    \        assert(std::all_of(seen.begin(),seen.end(),[](bool x){return x;}));\n\
    \    }\n    std::vector<E> cycle{{0,1},{1,0}};\n    try { DAGReachability(2,cycle);\
    \ assert(false); } catch (const std::invalid_argument&) {}\n    try { minimum_dag_path_cover(2,cycle);\
    \ assert(false); } catch (const std::invalid_argument&) {}\n    std::vector<E>\
    \ chain;\n    for (int i=1;i<1025;++i) chain.emplace_back(i-1,i);\n    DAGReachability\
    \ r(1025,chain);\n    assert(r.reachable(0,1024) && r.reachable_count(64)==961\
    \ && !r.reachable(64,63));\n}\n\nvoid cycles() {\n    for (int z=0;z<1300;++z)\
    \ {\n        int n=1+pick(12),m=pick(13);\n        std::vector<E> e;\n       \
    \ for (int i=0;i<m;++i) e.emplace_back(pick(n),pick(n));\n        FundamentalCycles\
    \ r(n,e);\n        std::vector<int> uf(n);\n        std::iota(uf.begin(),uf.end(),0);\n\
    \        auto root=[&](int u){while (u!=uf[u]) u=uf[u]; return u;};\n        int\
    \ dim=m;\n        for (auto [u,v]:e) { u=root(u);v=root(v); if (u!=v) { uf[u]=v;\
    \ --dim; } }\n        assert(int(r.basis_edges().size())==dim);\n        std::vector<int>\
    \ mask(m);\n        for (int id=0;id<m;++id) {\n            auto c=r.cycle(id);\n\
    \            assert(bool(c)!=r.is_tree_edge(id));\n            if (!c) continue;\n\
    \            assert(c->vertices.size()==c->edges.size() && c->edges.front()==std::size_t(id));\n\
    \            std::vector<bool> seen(n);\n            for (std::size_t i=0;i<c->edges.size();++i)\
    \ {\n                int u=c->vertices[i],v=c->vertices[(i+1)%c->vertices.size()];\n\
    \                auto j=c->edges[i];\n                assert((e[j]==E(u,v) ||\
    \ e[j]==E(v,u)) && !seen[u]);\n                if (i!=0) assert(r.is_tree_edge(j));\n\
    \                seen[u]=true; mask[id]|=1<<j;\n            }\n        }\n   \
    \     for (int w=0;w<(1<<m);++w) {\n            unsigned parity=0;\n         \
    \   for (int i=0;i<m;++i) if (w>>i&1) parity^=(1u<<e[i].first)^(1u<<e[i].second);\n\
    \            if (parity!=0) continue;\n            int t=w;\n            for (auto\
    \ id:r.basis_edges()) if (w>>id&1) t^=mask[id];\n            assert(t==0);\n \
    \       }\n    }\n    std::vector<E> e;\n    for (int i=1;i<200000;++i) e.emplace_back(i-1,i);\n\
    \    e.emplace_back(0,199999);\n    FundamentalCycles r(200000,e);\n    assert(r.basis_edges().size()==1\
    \ && r.cycle(r.basis_edges().front())->edges.size()==200000);\n}\n\nvoid degree()\
    \ {\n    assert(realize_graph_degrees({})->empty());\n    for (int n=1;n<=6;++n)\
    \ {\n        int num=1;\n        std::vector<int> power(n);\n        for (int\
    \ i=0;i<n;++i) { power[i]=num; num*=n; }\n        std::vector<E> all;\n      \
    \  for (int i=0;i<n;++i) for (int j=i+1;j<n;++j) all.emplace_back(i,j);\n    \
    \    std::vector<bool> possible(num);\n        for (unsigned g=0;g<(1u<<all.size());++g)\
    \ {\n            int code=0;\n            for (std::size_t i=0;i<all.size();++i)\
    \ if (g>>i&1) {\n                auto [u,v]=all[i]; code+=power[u]+power[v];\n\
    \            }\n            possible[code]=true;\n        }\n        for (int\
    \ code=0;code<num;++code) {\n            std::vector<int> d(n),found(n);\n   \
    \         for (int u=0;u<n;++u) d[u]=code/power[u]%n;\n            auto r=realize_graph_degrees(d);\n\
    \            assert(bool(r)==possible[code]);\n            if (!r) continue;\n\
    \            std::vector seen(n,std::vector<bool>(n));\n            for (auto\
    \ [u,v]:*r) {\n                assert(u!=v && !seen[u][v]);\n                seen[u][v]=seen[v][u]=true;\
    \ ++found[u]; ++found[v];\n            }\n            assert(found==d);\n    \
    \    }\n    }\n    std::vector<int> invalid{-1};\n    assert(!realize_graph_degrees(invalid));\n\
    }\n\nvoid stable() {\n    for (int z=0;z<2500;++z) {\n        int n=pick(6),m=pick(6);\n\
    \        std::vector<std::vector<int>> left(n),right(m);\n        auto row=[&](int\
    \ count,std::vector<int>& a) {\n            a.resize(count); std::iota(a.begin(),a.end(),0);\n\
    \            std::shuffle(a.begin(),a.end(),rng); a.resize(pick(count+1));\n \
    \       };\n        for (auto& a:left) row(m,a);\n        for (auto& b:right)\
    \ row(n,b);\n        std::vector l(n,std::vector<int>(m+1,m)),r(m,std::vector<int>(n+1,n));\n\
    \        for (int i=0;i<n;++i) for (int k=0;k<int(left[i].size());++k) l[i][left[i][k]]=k;\n\
    \        for (int j=0;j<m;++j) for (int k=0;k<int(right[j].size());++k) r[j][right[j][k]]=k;\n\
    \        auto test=[&](const std::vector<int>& a,const std::vector<int>& b) {\n\
    \            for (int i=0;i<n;++i) for (int j=0;j<m;++j)\n                if (l[i][j]<l[i][a[i]<0?m:a[i]]\
    \ && r[j][i]<r[j][b[j]<0?n:b[j]]) return false;\n            return true;\n  \
    \      };\n        auto s=stable_matching(left,right);\n        assert(test(s.left_match,s.right_match));\n\
    \        for (int u=0;u<n;++u) if (s.left_match[u]!=-1) {\n            int v=s.left_match[u];\n\
    \            assert(s.right_match[v]==u && l[u][v]<m && r[v][u]<n);\n        }\n\
    \        for (int v=0;v<m;++v) if (s.right_match[v]!=-1) assert(s.left_match[s.right_match[v]]==v);\n\
    \        std::vector<int> a(n,-1),b(m,-1);\n        int stable_count=0;\n    \
    \    auto enumerate=[&](auto&& self,int u)->void {\n            if (u==n) {\n\
    \                if (!test(a,b)) return;\n                ++stable_count;\n  \
    \              for (int i=0;i<n;++i) assert(l[i][s.left_match[i]<0?m:s.left_match[i]]<=l[i][a[i]<0?m:a[i]]);\n\
    \                return;\n            }\n            self(self,u+1);\n       \
    \     for (int v=0;v<m;++v) if (b[v]==-1 && l[u][v]<m && r[v][u]<n) {\n      \
    \          a[u]=v;b[v]=u;self(self,u+1);a[u]=b[v]=-1;\n            }\n       \
    \ };\n        enumerate(enumerate,0);\n        assert(stable_count>0);\n    }\n\
    \    std::vector<std::vector<int>> dup{{0,0}}, r{{0}};\n    try { stable_matching(dup,r);\
    \ assert(false); } catch (const std::invalid_argument&) {}\n    try { stable_matching(r,dup);\
    \ assert(false); } catch (const std::invalid_argument&) {}\n}\n}\nint main() {\
    \ dags(); cycles(); degree(); stable(); }\n"
  code: "#include \"../daily/graph/DAGPathCover.hpp\"\n#include \"../daily/graph/DAGReachability.hpp\"\
    \n#include \"../daily/graph/FundamentalCycles.hpp\"\n#include \"../daily/graph/GraphDegreeRealization.hpp\"\
    \n#include \"../daily/graph/StableMatching.hpp\"\n#include <algorithm>\n#include\
    \ <cassert>\n#include <bit>\n#include <numeric>\n#include <random>\n\nnamespace\
    \ {\nusing namespace eez::daily;\nusing E=std::pair<int,int>;\nstd::mt19937 rng(489392);\n\
    int pick(int n) { return int(rng()%n); }\n\nvoid dags() {\n    for (int z=0;z<2000;++z)\
    \ {\n        int n=pick(10);\n        std::vector<int> p(n);\n        std::iota(p.begin(),p.end(),0);\
    \ std::shuffle(p.begin(),p.end(),rng);\n        std::vector<E> e;\n        std::vector<int>\
    \ adj(n);\n        for (int i=0;i<n;++i) for (int j=i+1;j<n;++j) if (pick(3)!=0)\
    \ {\n            e.emplace_back(p[i],p[j]);\n            if (pick(4)==0) e.push_back(e.back());\n\
    \            adj[p[i]]|=1<<p[j];\n        }\n        std::shuffle(e.begin(),e.end(),rng);\n\
    \        auto closure=[&](const std::vector<E>& edges) {\n            std::vector<int>\
    \ d(n);\n            for (int i=0;i<n;++i) d[i]=1<<i;\n            for (auto [u,v]:edges)\
    \ d[u]|=1<<v;\n            for (int k=0;k<n;++k) for (int i=0;i<n;++i) if (d[i]>>k&1)\
    \ d[i]|=d[k];\n            return d;\n        };\n        auto d=closure(e);\n\
    \        DAGReachability r(n,e);\n        for (int u=0;u<n;++u) {\n          \
    \  assert(r.reachable_count(u)==std::popcount(unsigned(d[u])));\n            for\
    \ (int v=0;v<n;++v) assert(r.reachable(u,v)==((d[u]>>v&1)!=0));\n        }\n \
    \       auto tr=r.reduction_edges();\n        assert(closure(tr)==d);\n      \
    \  for (std::size_t i=0;i<tr.size();++i) {\n            auto [u,v]=tr[i];\n  \
    \          assert(adj[u]>>v&1);\n            auto shrunk=tr; shrunk.erase(shrunk.begin()+i);\n\
    \            assert(!(closure(shrunk)[u]>>v&1));\n        }\n        auto c=minimum_dag_path_cover(n,e);\n\
    \        // Enumerate possible path vertex subsets, then partition all vertices.\n\
    \        std::vector<int> end(1<<n), best(1<<n,n+1);\n        best[0]=0;\n   \
    \     for (int i=0;i<n;++i) end[1<<i]=1<<i;\n        for (int m=1;m<(1<<n);++m)\
    \ {\n            for (int i=0;i<n;++i) if (end[m]>>i&1)\n                for (int\
    \ j=0;j<n;++j) if (!(m>>j&1) && (adj[i]>>j&1))\n                    end[m|(1<<j)]|=1<<j;\n\
    \            for (int s=m;s;s=(s-1)&m) if ((s&(m&-m)) && end[s])\n           \
    \     best[m]=std::min(best[m],1+best[m^s]);\n        }\n        assert(int(c.paths.size())==best.back());\n\
    \        std::vector<bool> seen(n);\n        for (int i=0;i<int(c.paths.size());++i)\
    \ {\n            const auto& path=c.paths[i];\n            for (std::size_t j=0;j<path.size();++j)\
    \ {\n                int u=path[j];\n                assert(!seen[u] && c.path_of[u]==i);\n\
    \                seen[u]=true;\n                if (j+1<path.size()) {\n     \
    \               int id=c.next_edge[u];\n                    assert(id>=0 && e[id]==E(u,path[j+1]));\n\
    \                } else assert(c.next_edge[u]==-1);\n            }\n        }\n\
    \        assert(std::all_of(seen.begin(),seen.end(),[](bool x){return x;}));\n\
    \    }\n    std::vector<E> cycle{{0,1},{1,0}};\n    try { DAGReachability(2,cycle);\
    \ assert(false); } catch (const std::invalid_argument&) {}\n    try { minimum_dag_path_cover(2,cycle);\
    \ assert(false); } catch (const std::invalid_argument&) {}\n    std::vector<E>\
    \ chain;\n    for (int i=1;i<1025;++i) chain.emplace_back(i-1,i);\n    DAGReachability\
    \ r(1025,chain);\n    assert(r.reachable(0,1024) && r.reachable_count(64)==961\
    \ && !r.reachable(64,63));\n}\n\nvoid cycles() {\n    for (int z=0;z<1300;++z)\
    \ {\n        int n=1+pick(12),m=pick(13);\n        std::vector<E> e;\n       \
    \ for (int i=0;i<m;++i) e.emplace_back(pick(n),pick(n));\n        FundamentalCycles\
    \ r(n,e);\n        std::vector<int> uf(n);\n        std::iota(uf.begin(),uf.end(),0);\n\
    \        auto root=[&](int u){while (u!=uf[u]) u=uf[u]; return u;};\n        int\
    \ dim=m;\n        for (auto [u,v]:e) { u=root(u);v=root(v); if (u!=v) { uf[u]=v;\
    \ --dim; } }\n        assert(int(r.basis_edges().size())==dim);\n        std::vector<int>\
    \ mask(m);\n        for (int id=0;id<m;++id) {\n            auto c=r.cycle(id);\n\
    \            assert(bool(c)!=r.is_tree_edge(id));\n            if (!c) continue;\n\
    \            assert(c->vertices.size()==c->edges.size() && c->edges.front()==std::size_t(id));\n\
    \            std::vector<bool> seen(n);\n            for (std::size_t i=0;i<c->edges.size();++i)\
    \ {\n                int u=c->vertices[i],v=c->vertices[(i+1)%c->vertices.size()];\n\
    \                auto j=c->edges[i];\n                assert((e[j]==E(u,v) ||\
    \ e[j]==E(v,u)) && !seen[u]);\n                if (i!=0) assert(r.is_tree_edge(j));\n\
    \                seen[u]=true; mask[id]|=1<<j;\n            }\n        }\n   \
    \     for (int w=0;w<(1<<m);++w) {\n            unsigned parity=0;\n         \
    \   for (int i=0;i<m;++i) if (w>>i&1) parity^=(1u<<e[i].first)^(1u<<e[i].second);\n\
    \            if (parity!=0) continue;\n            int t=w;\n            for (auto\
    \ id:r.basis_edges()) if (w>>id&1) t^=mask[id];\n            assert(t==0);\n \
    \       }\n    }\n    std::vector<E> e;\n    for (int i=1;i<200000;++i) e.emplace_back(i-1,i);\n\
    \    e.emplace_back(0,199999);\n    FundamentalCycles r(200000,e);\n    assert(r.basis_edges().size()==1\
    \ && r.cycle(r.basis_edges().front())->edges.size()==200000);\n}\n\nvoid degree()\
    \ {\n    assert(realize_graph_degrees({})->empty());\n    for (int n=1;n<=6;++n)\
    \ {\n        int num=1;\n        std::vector<int> power(n);\n        for (int\
    \ i=0;i<n;++i) { power[i]=num; num*=n; }\n        std::vector<E> all;\n      \
    \  for (int i=0;i<n;++i) for (int j=i+1;j<n;++j) all.emplace_back(i,j);\n    \
    \    std::vector<bool> possible(num);\n        for (unsigned g=0;g<(1u<<all.size());++g)\
    \ {\n            int code=0;\n            for (std::size_t i=0;i<all.size();++i)\
    \ if (g>>i&1) {\n                auto [u,v]=all[i]; code+=power[u]+power[v];\n\
    \            }\n            possible[code]=true;\n        }\n        for (int\
    \ code=0;code<num;++code) {\n            std::vector<int> d(n),found(n);\n   \
    \         for (int u=0;u<n;++u) d[u]=code/power[u]%n;\n            auto r=realize_graph_degrees(d);\n\
    \            assert(bool(r)==possible[code]);\n            if (!r) continue;\n\
    \            std::vector seen(n,std::vector<bool>(n));\n            for (auto\
    \ [u,v]:*r) {\n                assert(u!=v && !seen[u][v]);\n                seen[u][v]=seen[v][u]=true;\
    \ ++found[u]; ++found[v];\n            }\n            assert(found==d);\n    \
    \    }\n    }\n    std::vector<int> invalid{-1};\n    assert(!realize_graph_degrees(invalid));\n\
    }\n\nvoid stable() {\n    for (int z=0;z<2500;++z) {\n        int n=pick(6),m=pick(6);\n\
    \        std::vector<std::vector<int>> left(n),right(m);\n        auto row=[&](int\
    \ count,std::vector<int>& a) {\n            a.resize(count); std::iota(a.begin(),a.end(),0);\n\
    \            std::shuffle(a.begin(),a.end(),rng); a.resize(pick(count+1));\n \
    \       };\n        for (auto& a:left) row(m,a);\n        for (auto& b:right)\
    \ row(n,b);\n        std::vector l(n,std::vector<int>(m+1,m)),r(m,std::vector<int>(n+1,n));\n\
    \        for (int i=0;i<n;++i) for (int k=0;k<int(left[i].size());++k) l[i][left[i][k]]=k;\n\
    \        for (int j=0;j<m;++j) for (int k=0;k<int(right[j].size());++k) r[j][right[j][k]]=k;\n\
    \        auto test=[&](const std::vector<int>& a,const std::vector<int>& b) {\n\
    \            for (int i=0;i<n;++i) for (int j=0;j<m;++j)\n                if (l[i][j]<l[i][a[i]<0?m:a[i]]\
    \ && r[j][i]<r[j][b[j]<0?n:b[j]]) return false;\n            return true;\n  \
    \      };\n        auto s=stable_matching(left,right);\n        assert(test(s.left_match,s.right_match));\n\
    \        for (int u=0;u<n;++u) if (s.left_match[u]!=-1) {\n            int v=s.left_match[u];\n\
    \            assert(s.right_match[v]==u && l[u][v]<m && r[v][u]<n);\n        }\n\
    \        for (int v=0;v<m;++v) if (s.right_match[v]!=-1) assert(s.left_match[s.right_match[v]]==v);\n\
    \        std::vector<int> a(n,-1),b(m,-1);\n        int stable_count=0;\n    \
    \    auto enumerate=[&](auto&& self,int u)->void {\n            if (u==n) {\n\
    \                if (!test(a,b)) return;\n                ++stable_count;\n  \
    \              for (int i=0;i<n;++i) assert(l[i][s.left_match[i]<0?m:s.left_match[i]]<=l[i][a[i]<0?m:a[i]]);\n\
    \                return;\n            }\n            self(self,u+1);\n       \
    \     for (int v=0;v<m;++v) if (b[v]==-1 && l[u][v]<m && r[v][u]<n) {\n      \
    \          a[u]=v;b[v]=u;self(self,u+1);a[u]=b[v]=-1;\n            }\n       \
    \ };\n        enumerate(enumerate,0);\n        assert(stable_count>0);\n    }\n\
    \    std::vector<std::vector<int>> dup{{0,0}}, r{{0}};\n    try { stable_matching(dup,r);\
    \ assert(false); } catch (const std::invalid_argument&) {}\n    try { stable_matching(r,dup);\
    \ assert(false); } catch (const std::invalid_argument&) {}\n}\n}\nint main() {\
    \ dags(); cycles(); degree(); stable(); }\n"
  dependsOn:
  - daily/graph/DAGPathCover.hpp
  - daily/graph/BipartiteMatching.hpp
  - daily/graph/TopologicalSort.hpp
  - daily/graph/DAGReachability.hpp
  - daily/graph/FundamentalCycles.hpp
  - daily/graph/GraphDegreeRealization.hpp
  - daily/graph/StableMatching.hpp
  isVerificationFile: false
  path: tests/daily_constructive_graph.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_constructive_graph.cpp
layout: document
redirect_from:
- /library/tests/daily_constructive_graph.cpp
- /library/tests/daily_constructive_graph.cpp.html
title: tests/daily_constructive_graph.cpp
---
