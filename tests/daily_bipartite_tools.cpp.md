---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/graph/BipartiteDegreeRealization.hpp
    title: "\u4E8C\u90E8\u30B0\u30E9\u30D5\u306E\u6B21\u6570\u5217\u5B9F\u73FE (BipartiteDegreeRealization)"
  - icon: ':heavy_check_mark:'
    path: daily/graph/BipartiteMatching.hpp
    title: "\u4E8C\u90E8\u6700\u5927\u30DE\u30C3\u30C1\u30F3\u30B0\u30FB\u6700\u5C0F\
      \u9802\u70B9\u88AB\u8986"
  - icon: ':heavy_check_mark:'
    path: daily/graph/BipartiteWeightedVertexCover.hpp
    title: "\u4E8C\u90E8\u30B0\u30E9\u30D5\u306E\u91CD\u307F\u4ED8\u304D\u6700\u5C0F\
      \u9802\u70B9\u88AB\u8986 (BipartiteWeightedVertexCover)"
  - icon: ':heavy_check_mark:'
    path: daily/graph/DulmageMendelsohn.hpp
    title: "\u4E8C\u90E8\u30B0\u30E9\u30D5\u306E\u30C0\u30EB\u30E1\u30FC\u30B8\u30FB\
      \u30E1\u30F3\u30C7\u30EB\u30BD\u30FC\u30F3\u5206\u89E3 (DulmageMendelsohn)"
  - icon: ':heavy_check_mark:'
    path: daily/graph/MaxFlow.hpp
    title: "\u6700\u5927\u6D41\u30FB\u6700\u5C0F\u30AB\u30C3\u30C8"
  - icon: ':heavy_check_mark:'
    path: daily/graph/StronglyConnectedComponents.hpp
    title: "\u5F37\u9023\u7D50\u6210\u5206\u5206\u89E3\u3068\u7E2E\u7D04 DAG"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/graph/BipartiteDegreeRealization.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/BipartiteDegreeRealization.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <queue>\n#include <span>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\ninline bool\
    \ bipartite_degrees_feasible(std::span<const int> left,std::span<const int> right)\
    \ {\n    using Id=std::size_t;\n    if(left.size()>Id(std::numeric_limits<int>::max())\
    \ || right.size()>Id(std::numeric_limits<int>::max()))\n        throw std::length_error(\"\
    bipartite degree sequence size\");\n    std::vector<Id> left_count(right.size()+1),right_count(left.size()+1);\n\
    \    std::uint64_t sum_left=0,sum_right=0;\n    for(int d:left) {\n        if(d<0\
    \ || Id(d)>right.size()) return false;\n        ++left_count[d];sum_left+=d;\n\
    \    }\n    for(int d:right) {\n        if(d<0 || Id(d)>left.size()) return false;\n\
    \        ++right_count[d];sum_right+=d;\n    }\n    if(sum_left!=sum_right) return\
    \ false;\n    // Sum of the largest k entries on the left versus sum of min(k,\
    \ right[j]).\n    Id k=0,remaining=right.size();\n    std::uint64_t required=0,available=0;\n\
    \    for(Id d=left_count.size();d-->0;) for(Id i=0;i<left_count[d];++i) {\n  \
    \      remaining-=right_count[k++];available+=remaining;required+=d;\n       \
    \ if(required>available) return false;\n    }\n    return true;\n}\n\ninline std::optional<std::vector<std::pair<int,int>>>\
    \ realize_bipartite_degrees(\n    std::span<const int> left,std::span<const int>\
    \ right) {\n    if(!bipartite_degrees_feasible(left,right)) return std::nullopt;\n\
    \    using Entry=std::pair<int,int>;\n    std::vector<Entry> order,chosen,edges;\n\
    \    for(int i=0;i<static_cast<int>(left.size());++i) if(left[i]) order.emplace_back(left[i],i);\n\
    \    std::sort(order.rbegin(),order.rend());\n    std::priority_queue<Entry> heap;\n\
    \    for(int j=0;j<static_cast<int>(right.size());++j) if(right[j]) heap.emplace(right[j],j);\n\
    \    // Delayed reinsertion prevents parallel edges from the same left vertex.\n\
    \    for(auto [degree,u]:order) {\n        chosen.clear();\n        for(int k=0;k<degree;++k)\
    \ {\n            auto [d,v]=heap.top();heap.pop();\n            edges.emplace_back(u,v);\n\
    \            if(d>1) chosen.emplace_back(d-1,v);\n        }\n        for(auto\
    \ e:chosen) heap.push(e);\n    }\n    return edges;\n}\n\n}  // namespace eez::daily\n\
    #line 2 \"daily/graph/BipartiteWeightedVertexCover.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/BipartiteWeightedVertexCover.hpp.html\n\
    #line 2 \"daily/graph/MaxFlow.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/MaxFlow.hpp.html\n\
    #line 9 \"daily/graph/MaxFlow.hpp\"\n\nnamespace eez::daily {\n\n// Dinic's algorithm\
    \ with an explicit DFS stack.\nclass MaxFlow {\n    struct Arc { int to; long\
    \ long cap; };\n    std::vector<std::vector<std::size_t>> adj_;\n    std::vector<Arc>\
    \ arcs_;\n\n    void check(int v) const {\n        if (v < 0 || static_cast<std::size_t>(v)\
    \ >= adj_.size())\n            throw std::out_of_range(\"max-flow vertex\");\n\
    \    }\n\npublic:\n    struct Edge { int from, to; long long capacity, flow; };\n\
    \n    explicit MaxFlow(int n) {\n        if (n < 0) throw std::invalid_argument(\"\
    negative graph size\");\n        adj_.resize(n);\n    }\n\n    std::size_t add_edge(int\
    \ u, int v, long long cap) {\n        check(u); check(v);\n        if (cap < 0)\
    \ throw std::invalid_argument(\"negative capacity\");\n        const auto i =\
    \ arcs_.size();\n        adj_[u].push_back(i); adj_[v].push_back(i + 1);\n   \
    \     arcs_.push_back({v, cap}); arcs_.push_back({u, 0});\n        return i /\
    \ 2;\n    }\n\n    std::size_t edge_count() const { return arcs_.size() / 2; }\n\
    \    Edge edge(std::size_t i) const {\n        if (i >= edge_count()) throw std::out_of_range(\"\
    max-flow edge\");\n        const auto &a = arcs_[2 * i], &b = arcs_[2 * i + 1];\n\
    \        return {b.to, a.to, a.cap + b.cap, b.cap};\n    }\n\n    // Returns the\
    \ additional flow, up to limit, in the current residual network.\n    long long\
    \ flow(int s, int t, long long limit = std::numeric_limits<long long>::max())\
    \ {\n        check(s); check(t);\n        if (s == t || limit < 0) throw std::invalid_argument(\"\
    invalid max-flow terminals or limit\");\n        std::vector<int> level(adj_.size());\n\
    \        std::vector<std::size_t> next(adj_.size()), path;\n        std::vector<long\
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
    };\n\n} // namespace eez::daily\n#line 10 \"daily/graph/BipartiteWeightedVertexCover.hpp\"\
    \n\nnamespace eez::daily {\n\nstruct BipartiteWeightedVertexCover {\n    long\
    \ long cover_cost, independent_weight;\n    std::vector<int> left_cover,right_cover,left_independent,right_independent;\n\
    \    std::vector<long long> edge_packing;\n};\n\ninline BipartiteWeightedVertexCover\
    \ minimum_weight_bipartite_vertex_cover(\n    std::span<const long long> left,std::span<const\
    \ long long> right,\n    std::span<const std::pair<int,int>> edges) {\n    using\
    \ Id=std::size_t;\n    constexpr auto max_vertices=Id(std::numeric_limits<int>::max())-2;\n\
    \    constexpr auto limit=std::numeric_limits<long long>::max()-1;\n    if(left.size()>max_vertices\
    \ || right.size()>max_vertices-left.size())\n        throw std::length_error(\"\
    weighted bipartite cover vertex count\");\n    const int nl=static_cast<int>(left.size()),nr=static_cast<int>(right.size());\n\
    \    const int s=nl+nr,t=s+1;\n    MaxFlow flow(t+1);\n    long long total=0;\n\
    \    auto add_weight=[&](int u,int v,long long weight) {\n        if(weight<0)\
    \ throw std::invalid_argument(\"negative bipartite cover weight\");\n        if(weight>limit-total)\
    \ throw std::overflow_error(\"bipartite vertex weight sum\");\n        total+=weight;flow.add_edge(u,v,weight);\n\
    \    };\n    for(int l=0;l<nl;++l) add_weight(s,l,left[l]);\n    for(int r=0;r<nr;++r)\
    \ add_weight(nl+r,t,right[r]);\n    const auto offset=flow.edge_count();\n   \
    \ for(auto [l,r]:edges) {\n        if(l<0 || l>=nl || r<0 || r>=nr) throw std::out_of_range(\"\
    weighted bipartite endpoint\");\n        flow.add_edge(l,nl+r,total+1);\n    }\n\
    \    const auto cost=flow.flow(s,t);\n    const auto from_source=flow.min_cut(s);\n\
    \    BipartiteWeightedVertexCover ans{cost,total-cost,{},{},{},{},{}};\n    for(int\
    \ l=0;l<nl;++l)\n        (from_source[l]?ans.left_independent:ans.left_cover).push_back(l);\n\
    \    for(int r=0;r<nr;++r)\n        (from_source[nl+r]?ans.right_cover:ans.right_independent).push_back(r);\n\
    \    ans.edge_packing.reserve(edges.size());\n    for(Id i=0;i<edges.size();++i)\
    \ ans.edge_packing.push_back(flow.edge(offset+i).flow);\n    return ans;\n}\n\n\
    }  // namespace eez::daily\n#line 2 \"daily/graph/DulmageMendelsohn.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/daily/graph/DulmageMendelsohn.hpp.html\n\
    #line 2 \"daily/graph/BipartiteMatching.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/BipartiteMatching.hpp.html\n\
    \n#line 11 \"daily/graph/BipartiteMatching.hpp\"\n\nnamespace eez::daily {\n\n\
    struct BipartiteMatching {\n    // Edge ID at each vertex, or -1 if it is unmatched.\n\
    \    std::vector<int> left_edge, right_edge;\n    std::vector<int> edge_ids, left_cover,\
    \ right_cover;\n};\n\ninline BipartiteMatching bipartite_matching(\n    int nl,int\
    \ nr,std::span<const std::pair<int,int>> edges) {\n    constexpr int inf=std::numeric_limits<int>::max();\n\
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
    }\n\n} // namespace eez::daily\n#line 2 \"daily/graph/StronglyConnectedComponents.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/graph/StronglyConnectedComponents.hpp.html\n\
    #line 7 \"daily/graph/StronglyConnectedComponents.hpp\"\n\nnamespace eez::daily\
    \ {\n// Vertices are 0..n-1. IDs increase along every edge between distinct SCCs.\n\
    struct SCCIds { int count; std::vector<int> id; };\n\ninline SCCIds scc_ids(const\
    \ std::vector<std::vector<int>>& g) {\n    const int n = static_cast<int>(g.size());\n\
    \    std::vector<std::vector<int>> rev(n);\n    for (int v = 0; v < n; ++v) for\
    \ (int u : g[v]) rev.at(u).push_back(v);\n    std::vector<int> order, stack, id(n,\
    \ -1);\n    std::vector<unsigned char> seen(n);\n    std::vector<std::size_t>\
    \ next(n);\n    for (int s = 0; s < n; ++s) if (!seen[s]) {\n        seen[s] =\
    \ 1; stack.push_back(s);\n        while (!stack.empty()) {\n            int v\
    \ = stack.back();\n            if (next[v] == g[v].size()) { order.push_back(v);\
    \ stack.pop_back(); }\n            else if (int u = g[v][next[v]++]; !seen[u])\
    \ {\n                seen[u] = 1; stack.push_back(u);\n            }\n       \
    \ }\n    }\n    int k = 0;\n    std::reverse(order.begin(), order.end());\n  \
    \  for (int s : order) if (id[s] < 0) {\n        id[s] = k; stack.push_back(s);\n\
    \        while (!stack.empty()) {\n            int v = stack.back(); stack.pop_back();\n\
    \            for (int u : rev[v]) if (id[u] < 0) { id[u] = k; stack.push_back(u);\
    \ }\n        }\n        ++k;\n    }\n    return {k, std::move(id)};\n}\n\nstruct\
    \ SCCDecomposition {\n    std::vector<int> id;\n    std::vector<std::vector<int>>\
    \ groups, dag;\n};\n\ninline SCCDecomposition strongly_connected_components(const\
    \ std::vector<std::vector<int>>& g) {\n    auto [k, id] = scc_ids(g);\n    std::vector<std::vector<int>>\
    \ groups(k), dag(k);\n    for (int v = 0; v < static_cast<int>(g.size()); ++v)\
    \ groups[id[v]].push_back(v);\n    std::vector<int> last(k, -1);\n    for (int\
    \ i = 0; i < k; ++i) for (int v : groups[i]) for (int u : g[v]) {\n        int\
    \ j = id[u];\n        if (j != i && last[j] != i) { dag[i].push_back(j); last[j]\
    \ = i; }\n    }\n    return {std::move(id), std::move(groups), std::move(dag)};\n\
    }\n} // namespace eez::daily\n#line 11 \"daily/graph/DulmageMendelsohn.hpp\"\n\
    \nnamespace eez::daily {\n\nstruct DulmageMendelsohn {\n    enum Kind { RightDeficient,\
    \ Balanced, LeftDeficient };\n    struct Block { Kind kind; std::vector<int> left,right;\
    \ };\n    std::vector<int> matching,left_block,right_block;\n    std::vector<Block>\
    \ blocks;\n};\n\ninline DulmageMendelsohn dulmage_mendelsohn(int nl,int nr,std::span<const\
    \ std::pair<int,int>> edges) {\n    if(nl<0 || nr<0) throw std::invalid_argument(\"\
    negative bipartite size\");\n    if(nl>std::numeric_limits<int>::max()-nr-2) throw\
    \ std::length_error(\"bipartite block size\");\n    const int n=nl+nr;\n    const\
    \ auto matching=bipartite_matching(nl,nr,edges);\n    // Orient every edge L->R\
    \ and add the reverse arcs of a maximum matching.\n    std::vector<std::vector<int>>\
    \ graph(n),reverse(n);\n    auto arc=[&](int u,int v){graph[u].push_back(v);reverse[v].push_back(u);};\n\
    \    for(auto [l,r]:edges) arc(l,nl+r);\n    for(int e:matching.edge_ids) { auto\
    \ [l,r]=edges[e];arc(nl+r,l); }\n    std::vector<int> free_left,free_right;\n\
    \    for(int l=0;l<nl;++l) if(matching.left_edge[l]<0) free_left.push_back(l);\n\
    \    for(int r=0;r<nr;++r) if(matching.right_edge[r]<0) free_right.push_back(nl+r);\n\
    \    auto reachable=[&](const auto& g,std::vector<int> seeds) {\n        std::vector<bool>\
    \ seen(n);\n        for(int s:seeds) seen[s]=true;\n        for(std::size_t i=0;i<seeds.size();++i)\
    \ for(int v:g[seeds[i]]) if(!seen[v]) {\n            seen[v]=true;seeds.push_back(v);\n\
    \        }\n        return seen;\n    };\n    auto left_deficient=reachable(graph,free_left);\n\
    \    auto right_deficient=reachable(reverse,free_right);\n    auto ids=scc_ids(graph);\n\
    \    DulmageMendelsohn result{matching.edge_ids,std::vector<int>(nl),std::vector<int>(nr),{}};\n\
    \    auto block=[&](DulmageMendelsohn::Kind kind) {\n        int i=static_cast<int>(result.blocks.size());\n\
    \        result.blocks.push_back({kind,{},{}});\n        return i;\n    };\n \
    \   const int first=free_right.empty()?-1:block(DulmageMendelsohn::RightDeficient);\n\
    \    std::vector<bool> is_core(ids.count);\n    for(int v=0;v<n;++v)\n       \
    \ if(!left_deficient[v] && !right_deficient[v]) is_core[ids.id[v]]=true;\n   \
    \ std::vector<int> core(ids.count,-1);\n    for(int c=0;c<ids.count;++c) if(is_core[c])\
    \ core[c]=block(DulmageMendelsohn::Balanced);\n    const int last=free_left.empty()?-1:block(DulmageMendelsohn::LeftDeficient);\n\
    \    for(int v=0;v<n;++v) {\n        int i=left_deficient[v]?last:right_deficient[v]?first:core[ids.id[v]];\n\
    \        if(v<nl) { result.left_block[v]=i;result.blocks[i].left.push_back(v);\
    \ }\n        else { result.right_block[v-nl]=i;result.blocks[i].right.push_back(v-nl);\
    \ }\n    }\n    return result;\n}\n\n}  // namespace eez::daily\n#line 5 \"tests/daily_bipartite_tools.cpp\"\
    \n#include <bit>\n#include <cassert>\n#line 9 \"tests/daily_bipartite_tools.cpp\"\
    \n#include <random>\n#include <set>\n#line 13 \"tests/daily_bipartite_tools.cpp\"\
    \nusing namespace eez::daily;\n\nint main() {\n    constexpr int L=4,R=3;\n  \
    \  bool possible[4*4*4*4*5*5*5]{};\n    for(unsigned mask=0;mask<(1U<<(L*R));++mask)\
    \ {\n        int l[L]{},r[R]{};\n        for(int i=0;i<L;++i) for(int j=0;j<R;++j)\
    \ if(mask>>(i*R+j)&1U) {++l[i];++r[j];}\n        int key=0;\n        for(int x:l)\
    \ key=key*4+x;\n        for(int x:r) key=key*5+x;\n        possible[key]=true;\n\
    \    }\n    for(int key=0;key<static_cast<int>(std::size(possible));++key) {\n\
    \        int k=key;std::vector<int> l(L),r(R);\n        for(int j=R;j-->0;) {r[j]=k%5;k/=5;}\n\
    \        for(int i=L;i-->0;) {l[i]=k%4;k/=4;}\n        assert(bipartite_degrees_feasible(l,r)==possible[key]);\n\
    \        const auto ans=realize_bipartite_degrees(l,r);\n        assert(bool(ans)==possible[key]);\n\
    \        if(ans) {\n            std::set<std::pair<int,int>> seen;\n         \
    \   for(auto [a,b]:*ans) {assert(seen.emplace(a,b).second);--l.at(a);--r.at(b);}\n\
    \            assert(std::all_of(l.begin(),l.end(),[](int x){return x==0;}));\n\
    \            assert(std::all_of(r.begin(),r.end(),[](int x){return x==0;}));\n\
    \        }\n    }\n    const std::vector<int> z{0,0},neg{-1};\n    assert(realize_bipartite_degrees({},z)->empty());\n\
    \    assert(!realize_bipartite_degrees(neg,z));\n    for(int nl=0;nl<=3;++nl)\
    \ for(int nr=0;nr<=3;++nr) for(unsigned mask=0;mask<(1U<<(nl*nr));++mask) {\n\
    \        std::vector<std::pair<int,int>> edges;\n        for(int i=0;i<nl;++i)\
    \ for(int j=0;j<nr;++j) if(mask>>(i*nr+j)&1U) edges.emplace_back(i,j);\n     \
    \   const auto x=dulmage_mendelsohn(nl,nr,edges);\n        int best=-1;\n    \
    \    unsigned free_l=0,free_r=0,used=0;\n        const unsigned all_l=(1U<<nl)-1,all_r=(1U<<nr)-1;\n\
    \        for(unsigned s=0;s<(1U<<edges.size());++s) {\n            unsigned taken_l=0,taken_r=0;\n\
    \            bool match=true;\n            for(std::size_t i=0;i<edges.size();++i)\
    \ if(s>>i&1U) {\n                auto [a,b]=edges[i];\n                if((taken_l>>a&1U)||(taken_r>>b&1U))\
    \ {match=false;break;}\n                taken_l|=1U<<a;taken_r|=1U<<b;\n     \
    \       }\n            if(!match) continue;\n            const int size=std::popcount(s);\n\
    \            if(size>best) {best=size;free_l=free_r=used=0;}\n            if(size==best)\
    \ {free_l|=all_l^taken_l;free_r|=all_r^taken_r;used|=s;}\n        }\n        assert(x.matching.size()==static_cast<std::size_t>(best));\n\
    \        std::vector<unsigned> group(nl+nr);\n        for(int i=0;i<nl+nr;++i)\
    \ group[i]=1U<<i;\n        for(std::size_t i=0;i<edges.size();++i) {\n       \
    \     auto [a,b]=edges[i];\n            assert(x.left_block[a]<=x.right_block[b]);\n\
    \            if(used>>i&1U) {\n                const unsigned join=group[a]|group[nl+b];\n\
    \                for(unsigned& item:group) if(item&join) item=join;\n        \
    \    }\n        }\n        for(int i=0;i<nl;++i) {\n            const auto& block=x.blocks[x.left_block[i]];\n\
    \            assert((block.kind==DulmageMendelsohn::LeftDeficient)==bool(free_l>>i&1U));\n\
    \            if(block.kind==DulmageMendelsohn::Balanced)\n                for(int\
    \ j=0;j<nl;++j) assert((x.left_block[i]==x.left_block[j])==(group[i]==group[j]));\n\
    \        }\n        for(int j=0;j<nr;++j) {\n            const auto& block=x.blocks[x.right_block[j]];\n\
    \            assert((block.kind==DulmageMendelsohn::RightDeficient)==bool(free_r>>j&1U));\n\
    \            if(block.kind==DulmageMendelsohn::Balanced)\n                for(int\
    \ i=0;i<nl;++i) assert((x.left_block[i]==x.right_block[j])==(group[i]==group[nl+j]));\n\
    \        }\n        for(auto& b:x.blocks) {\n            if(b.kind==DulmageMendelsohn::Balanced)\
    \ assert(b.left.size()==b.right.size());\n            else if(b.kind==DulmageMendelsohn::LeftDeficient)\
    \ assert(b.left.size()>b.right.size());\n            else assert(b.left.size()<b.right.size());\n\
    \        }\n    }\n    std::mt19937 gen(98412);\n    auto rand=[&](unsigned bound){return\
    \ static_cast<int>(gen()%bound);};\n    for(int it=0;it<2300;++it) {\n       \
    \ const int nl=rand(7),nr=rand(7);\n        std::vector<long long> l(nl),r(nr);\n\
    \        for(auto& x:l) x=rand(17);\n        for(auto& x:r) x=rand(17);\n    \
    \    std::vector<std::pair<int,int>> e;\n        if(nl&&nr) for(int m=rand(41);m>0;--m)\
    \ e.emplace_back(rand(nl),rand(nr));\n        long long best=100000,total=0;\n\
    \        for(auto x:l) total+=x;\n        for(auto x:r) total+=x;\n        for(unsigned\
    \ s=0;s<(1U<<(nl+nr));++s)\n            if(std::all_of(e.begin(),e.end(),[&](auto\
    \ edge) {\n                auto [i,j]=edge;\n                return (s>>i&1U)\
    \ || (s>>(nl+j)&1U);\n            })) {\n                long long val=0;\n  \
    \              for(int i=0;i<nl;++i) if(s>>i&1U) val+=l[i];\n                for(int\
    \ j=0;j<nr;++j) if(s>>(nl+j)&1U) val+=r[j];\n                best=std::min(best,val);\n\
    \            }\n        auto x=minimum_weight_bipartite_vertex_cover(l,r,e);\n\
    \        assert(x.cover_cost==best && x.independent_weight==total-best);\n   \
    \     std::vector<bool> cover(nl+nr),independent(nl+nr);\n        long long actual=0,witness=0;\n\
    \        for(int i:x.left_cover) {assert(!cover[i]);cover[i]=true;actual+=l[i];}\n\
    \        for(int j:x.right_cover) {assert(!cover[nl+j]);cover[nl+j]=true;actual+=r[j];}\n\
    \        for(int i:x.left_independent) independent[i]=true;\n        for(int j:x.right_independent)\
    \ independent[nl+j]=true;\n        for(int v=0;v<nl+nr;++v) assert(cover[v]!=independent[v]);\n\
    \        for(std::size_t k=0;k<e.size();++k) {\n            auto [i,j]=e[k];auto\
    \ p=x.edge_packing.at(k);\n            assert(cover[i] || cover[nl+j]);\n    \
    \        assert(p>=0);l[i]-=p;r[j]-=p;assert(l[i]>=0&&r[j]>=0);witness+=p;\n \
    \       }\n        assert(actual==best&&witness==best);\n    }\n    const std::vector<long\
    \ long> l{std::numeric_limits<long long>::max()-2},r{1};\n    const std::vector<std::pair<int,int>>\
    \ e{{0,0}};\n    assert(minimum_weight_bipartite_vertex_cover(l,r,e).cover_cost==1);\n\
    }\n"
  code: "#include \"../daily/graph/BipartiteDegreeRealization.hpp\"\n#include \"../daily/graph/BipartiteWeightedVertexCover.hpp\"\
    \n#include \"../daily/graph/DulmageMendelsohn.hpp\"\n#include <algorithm>\n#include\
    \ <bit>\n#include <cassert>\n#include <cstddef>\n#include <limits>\n#include <random>\n\
    #include <set>\n#include <utility>\n#include <vector>\nusing namespace eez::daily;\n\
    \nint main() {\n    constexpr int L=4,R=3;\n    bool possible[4*4*4*4*5*5*5]{};\n\
    \    for(unsigned mask=0;mask<(1U<<(L*R));++mask) {\n        int l[L]{},r[R]{};\n\
    \        for(int i=0;i<L;++i) for(int j=0;j<R;++j) if(mask>>(i*R+j)&1U) {++l[i];++r[j];}\n\
    \        int key=0;\n        for(int x:l) key=key*4+x;\n        for(int x:r) key=key*5+x;\n\
    \        possible[key]=true;\n    }\n    for(int key=0;key<static_cast<int>(std::size(possible));++key)\
    \ {\n        int k=key;std::vector<int> l(L),r(R);\n        for(int j=R;j-->0;)\
    \ {r[j]=k%5;k/=5;}\n        for(int i=L;i-->0;) {l[i]=k%4;k/=4;}\n        assert(bipartite_degrees_feasible(l,r)==possible[key]);\n\
    \        const auto ans=realize_bipartite_degrees(l,r);\n        assert(bool(ans)==possible[key]);\n\
    \        if(ans) {\n            std::set<std::pair<int,int>> seen;\n         \
    \   for(auto [a,b]:*ans) {assert(seen.emplace(a,b).second);--l.at(a);--r.at(b);}\n\
    \            assert(std::all_of(l.begin(),l.end(),[](int x){return x==0;}));\n\
    \            assert(std::all_of(r.begin(),r.end(),[](int x){return x==0;}));\n\
    \        }\n    }\n    const std::vector<int> z{0,0},neg{-1};\n    assert(realize_bipartite_degrees({},z)->empty());\n\
    \    assert(!realize_bipartite_degrees(neg,z));\n    for(int nl=0;nl<=3;++nl)\
    \ for(int nr=0;nr<=3;++nr) for(unsigned mask=0;mask<(1U<<(nl*nr));++mask) {\n\
    \        std::vector<std::pair<int,int>> edges;\n        for(int i=0;i<nl;++i)\
    \ for(int j=0;j<nr;++j) if(mask>>(i*nr+j)&1U) edges.emplace_back(i,j);\n     \
    \   const auto x=dulmage_mendelsohn(nl,nr,edges);\n        int best=-1;\n    \
    \    unsigned free_l=0,free_r=0,used=0;\n        const unsigned all_l=(1U<<nl)-1,all_r=(1U<<nr)-1;\n\
    \        for(unsigned s=0;s<(1U<<edges.size());++s) {\n            unsigned taken_l=0,taken_r=0;\n\
    \            bool match=true;\n            for(std::size_t i=0;i<edges.size();++i)\
    \ if(s>>i&1U) {\n                auto [a,b]=edges[i];\n                if((taken_l>>a&1U)||(taken_r>>b&1U))\
    \ {match=false;break;}\n                taken_l|=1U<<a;taken_r|=1U<<b;\n     \
    \       }\n            if(!match) continue;\n            const int size=std::popcount(s);\n\
    \            if(size>best) {best=size;free_l=free_r=used=0;}\n            if(size==best)\
    \ {free_l|=all_l^taken_l;free_r|=all_r^taken_r;used|=s;}\n        }\n        assert(x.matching.size()==static_cast<std::size_t>(best));\n\
    \        std::vector<unsigned> group(nl+nr);\n        for(int i=0;i<nl+nr;++i)\
    \ group[i]=1U<<i;\n        for(std::size_t i=0;i<edges.size();++i) {\n       \
    \     auto [a,b]=edges[i];\n            assert(x.left_block[a]<=x.right_block[b]);\n\
    \            if(used>>i&1U) {\n                const unsigned join=group[a]|group[nl+b];\n\
    \                for(unsigned& item:group) if(item&join) item=join;\n        \
    \    }\n        }\n        for(int i=0;i<nl;++i) {\n            const auto& block=x.blocks[x.left_block[i]];\n\
    \            assert((block.kind==DulmageMendelsohn::LeftDeficient)==bool(free_l>>i&1U));\n\
    \            if(block.kind==DulmageMendelsohn::Balanced)\n                for(int\
    \ j=0;j<nl;++j) assert((x.left_block[i]==x.left_block[j])==(group[i]==group[j]));\n\
    \        }\n        for(int j=0;j<nr;++j) {\n            const auto& block=x.blocks[x.right_block[j]];\n\
    \            assert((block.kind==DulmageMendelsohn::RightDeficient)==bool(free_r>>j&1U));\n\
    \            if(block.kind==DulmageMendelsohn::Balanced)\n                for(int\
    \ i=0;i<nl;++i) assert((x.left_block[i]==x.right_block[j])==(group[i]==group[nl+j]));\n\
    \        }\n        for(auto& b:x.blocks) {\n            if(b.kind==DulmageMendelsohn::Balanced)\
    \ assert(b.left.size()==b.right.size());\n            else if(b.kind==DulmageMendelsohn::LeftDeficient)\
    \ assert(b.left.size()>b.right.size());\n            else assert(b.left.size()<b.right.size());\n\
    \        }\n    }\n    std::mt19937 gen(98412);\n    auto rand=[&](unsigned bound){return\
    \ static_cast<int>(gen()%bound);};\n    for(int it=0;it<2300;++it) {\n       \
    \ const int nl=rand(7),nr=rand(7);\n        std::vector<long long> l(nl),r(nr);\n\
    \        for(auto& x:l) x=rand(17);\n        for(auto& x:r) x=rand(17);\n    \
    \    std::vector<std::pair<int,int>> e;\n        if(nl&&nr) for(int m=rand(41);m>0;--m)\
    \ e.emplace_back(rand(nl),rand(nr));\n        long long best=100000,total=0;\n\
    \        for(auto x:l) total+=x;\n        for(auto x:r) total+=x;\n        for(unsigned\
    \ s=0;s<(1U<<(nl+nr));++s)\n            if(std::all_of(e.begin(),e.end(),[&](auto\
    \ edge) {\n                auto [i,j]=edge;\n                return (s>>i&1U)\
    \ || (s>>(nl+j)&1U);\n            })) {\n                long long val=0;\n  \
    \              for(int i=0;i<nl;++i) if(s>>i&1U) val+=l[i];\n                for(int\
    \ j=0;j<nr;++j) if(s>>(nl+j)&1U) val+=r[j];\n                best=std::min(best,val);\n\
    \            }\n        auto x=minimum_weight_bipartite_vertex_cover(l,r,e);\n\
    \        assert(x.cover_cost==best && x.independent_weight==total-best);\n   \
    \     std::vector<bool> cover(nl+nr),independent(nl+nr);\n        long long actual=0,witness=0;\n\
    \        for(int i:x.left_cover) {assert(!cover[i]);cover[i]=true;actual+=l[i];}\n\
    \        for(int j:x.right_cover) {assert(!cover[nl+j]);cover[nl+j]=true;actual+=r[j];}\n\
    \        for(int i:x.left_independent) independent[i]=true;\n        for(int j:x.right_independent)\
    \ independent[nl+j]=true;\n        for(int v=0;v<nl+nr;++v) assert(cover[v]!=independent[v]);\n\
    \        for(std::size_t k=0;k<e.size();++k) {\n            auto [i,j]=e[k];auto\
    \ p=x.edge_packing.at(k);\n            assert(cover[i] || cover[nl+j]);\n    \
    \        assert(p>=0);l[i]-=p;r[j]-=p;assert(l[i]>=0&&r[j]>=0);witness+=p;\n \
    \       }\n        assert(actual==best&&witness==best);\n    }\n    const std::vector<long\
    \ long> l{std::numeric_limits<long long>::max()-2},r{1};\n    const std::vector<std::pair<int,int>>\
    \ e{{0,0}};\n    assert(minimum_weight_bipartite_vertex_cover(l,r,e).cover_cost==1);\n\
    }\n"
  dependsOn:
  - daily/graph/BipartiteDegreeRealization.hpp
  - daily/graph/BipartiteWeightedVertexCover.hpp
  - daily/graph/MaxFlow.hpp
  - daily/graph/DulmageMendelsohn.hpp
  - daily/graph/BipartiteMatching.hpp
  - daily/graph/StronglyConnectedComponents.hpp
  isVerificationFile: false
  path: tests/daily_bipartite_tools.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_bipartite_tools.cpp
layout: document
redirect_from:
- /library/tests/daily_bipartite_tools.cpp
- /library/tests/daily_bipartite_tools.cpp.html
title: tests/daily_bipartite_tools.cpp
---
