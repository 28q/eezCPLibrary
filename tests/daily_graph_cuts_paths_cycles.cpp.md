---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/graph/DirectedSimpleCycles.hpp
    title: "\u6709\u5411\u5358\u7D14\u9589\u8DEF\u306E\u5168\u5217\u6319"
  - icon: ':warning:'
    path: daily/graph/GomoryHuTree.hpp
    title: "\u7121\u5411\u30B0\u30E9\u30D5\u306E\u5168\u9802\u70B9\u5BFE\u6700\u5C0F\
      \u30AB\u30C3\u30C8"
  - icon: ':heavy_check_mark:'
    path: daily/graph/MaxFlow.hpp
    title: "\u6700\u5927\u6D41\u30FB\u6700\u5C0F\u30AB\u30C3\u30C8"
  - icon: ':warning:'
    path: daily/graph/MinimumFeedbackArcSet.hpp
    title: "\u6709\u5411\u30B0\u30E9\u30D5\u3092\u975E\u5DE1\u56DE\u306B\u3059\u308B\
      \u6700\u5C0F\u91CD\u307F\u8FBA\u96C6\u5408"
  - icon: ':warning:'
    path: daily/graph/OfflineDynamicBipartite.hpp
    title: "\u8FBA\u306E\u8FFD\u52A0\u30FB\u524A\u9664\u4ED8\u304D\u4E8C\u90E8\u30B0\
      \u30E9\u30D5\u5224\u5B9A\uFF08\u30AA\u30D5\u30E9\u30A4\u30F3\uFF09"
  - icon: ':heavy_check_mark:'
    path: daily/graph/StronglyConnectedComponents.hpp
    title: "\u5F37\u9023\u7D50\u6210\u5206\u5206\u89E3\u3068\u7E2E\u7D04 DAG"
  - icon: ':heavy_check_mark:'
    path: daily/tree/TreePathLift.hpp
    title: "\u9759\u7684\u306A\u68EE\u306E\u7956\u5148\u30FB\u7D4C\u8DEF\u96C6\u7D04\
      \u30C0\u30D6\u30EA\u30F3\u30B0"
  - icon: ':heavy_check_mark:'
    path: daily/tree/TreePathOrderStatistics.hpp
    title: "\u6728\u30D1\u30B9\u4E0A\u306E\u5024\u306E\u9806\u4F4D\u3068\u9078\u629E"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/graph/DirectedSimpleCycles.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/DirectedSimpleCycles.hpp.html\n\
    #line 2 \"daily/graph/StronglyConnectedComponents.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/StronglyConnectedComponents.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n// Vertices are 0..n-1. IDs increase along every edge\
    \ between distinct SCCs.\nstruct SCCIds { int count; std::vector<int> id; };\n\
    \ninline SCCIds scc_ids(const std::vector<std::vector<int>>& g) {\n    const int\
    \ n = static_cast<int>(g.size());\n    std::vector<std::vector<int>> rev(n);\n\
    \    for (int v = 0; v < n; ++v) for (int u : g[v]) rev.at(u).push_back(v);\n\
    \    std::vector<int> order, stack, id(n, -1);\n    std::vector<unsigned char>\
    \ seen(n);\n    std::vector<std::size_t> next(n);\n    for (int s = 0; s < n;\
    \ ++s) if (!seen[s]) {\n        seen[s] = 1; stack.push_back(s);\n        while\
    \ (!stack.empty()) {\n            int v = stack.back();\n            if (next[v]\
    \ == g[v].size()) { order.push_back(v); stack.pop_back(); }\n            else\
    \ if (int u = g[v][next[v]++]; !seen[u]) {\n                seen[u] = 1; stack.push_back(u);\n\
    \            }\n        }\n    }\n    int k = 0;\n    std::reverse(order.begin(),\
    \ order.end());\n    for (int s : order) if (id[s] < 0) {\n        id[s] = k;\
    \ stack.push_back(s);\n        while (!stack.empty()) {\n            int v = stack.back();\
    \ stack.pop_back();\n            for (int u : rev[v]) if (id[u] < 0) { id[u] =\
    \ k; stack.push_back(u); }\n        }\n        ++k;\n    }\n    return {k, std::move(id)};\n\
    }\n\nstruct SCCDecomposition {\n    std::vector<int> id;\n    std::vector<std::vector<int>>\
    \ groups, dag;\n};\n\ninline SCCDecomposition strongly_connected_components(const\
    \ std::vector<std::vector<int>>& g) {\n    auto [k, id] = scc_ids(g);\n    std::vector<std::vector<int>>\
    \ groups(k), dag(k);\n    for (int v = 0; v < static_cast<int>(g.size()); ++v)\
    \ groups[id[v]].push_back(v);\n    std::vector<int> last(k, -1);\n    for (int\
    \ i = 0; i < k; ++i) for (int v : groups[i]) for (int u : g[v]) {\n        int\
    \ j = id[u];\n        if (j != i && last[j] != i) { dag[i].push_back(j); last[j]\
    \ = i; }\n    }\n    return {std::move(id), std::move(groups), std::move(dag)};\n\
    }\n} // namespace eez::daily\n#line 6 \"daily/graph/DirectedSimpleCycles.hpp\"\
    \n#include <limits>\n#include <set>\n#include <span>\n#include <stdexcept>\n#line\
    \ 11 \"daily/graph/DirectedSimpleCycles.hpp\"\n\nnamespace eez::daily {\n\n//\
    \ Johnson's cycle listing; emit receives a non-closed vertex sequence.\n// Returning\
    \ false from emit stops immediately and the function returns false.\ntemplate<class\
    \ Emit>\nbool enumerate_directed_simple_cycles(std::vector<std::vector<int>> graph,Emit\
    \ emit) {\n    if (graph.size()>static_cast<std::size_t>(std::numeric_limits<int>::max()))\n\
    \        throw std::length_error(\"too many directed cycle vertices\");\n    const\
    \ int n=static_cast<int>(graph.size());\n    for (auto& adj:graph) {\n       \
    \ for (int v:adj) if (v<0 || v>=n) throw std::out_of_range(\"directed cycle vertex\"\
    );\n        std::sort(adj.begin(),adj.end());\n        adj.erase(std::unique(adj.begin(),adj.end()),adj.end());\n\
    \    }\n    for (int low=0;low<n;) {\n        std::vector<std::vector<int>> rest(n);\n\
    \        for (int u=low;u<n;++u)\n            rest[u].assign(std::lower_bound(graph[u].begin(),graph[u].end(),low),graph[u].end());\n\
    \        const auto scc=scc_ids(rest);\n        std::vector<int> count(scc.count);\n\
    \        for (int u=low;u<n;++u) ++count[scc.id[u]];\n        int s=low;\n   \
    \     while (s<n && count[scc.id[s]]==1 && !std::binary_search(rest[s].begin(),rest[s].end(),s))\
    \ ++s;\n        if (s==n) break;\n        const int component=scc.id[s];\n   \
    \     std::vector<bool> blocked(n);\n        std::vector<std::set<int>> waits(n);\n\
    \        std::vector<int> path,pending;\n        auto unblock=[&](int v) {\n \
    \           pending.push_back(v);\n            while (!pending.empty()) {\n  \
    \              const int u=pending.back(); pending.pop_back();\n             \
    \   if (!blocked[u]) continue;\n                blocked[u]=false;\n          \
    \      for (int w:waits[u]) if (blocked[w]) pending.push_back(w);\n          \
    \      waits[u].clear();\n            }\n        };\n        struct Frame { int\
    \ v; std::size_t next=0; bool found=false; };\n        std::vector<Frame> stack;\n\
    \        auto add=[&](int v){ blocked[v]=true; path.push_back(v); stack.push_back({v,0,false});\
    \ };\n        add(s);\n        while (!stack.empty()) {\n            auto& frame=stack.back();\n\
    \            const int v=frame.v;\n            if (frame.next<rest[v].size())\
    \ {\n                const int w=rest[v][frame.next++];\n                if (scc.id[w]!=component)\
    \ continue;\n                if (w==s) {\n                    if (!emit(std::span<const\
    \ int>(path))) return false;\n                    frame.found=true;\n        \
    \        } else if (!blocked[w]) add(w);\n                continue;\n        \
    \    }\n            const bool found=frame.found;\n            if (found) unblock(v);\n\
    \            else for (int w:rest[v]) if (scc.id[w]==component) waits[w].insert(v);\n\
    \            stack.pop_back(); path.pop_back();\n            if (!stack.empty()\
    \ && found) stack.back().found=true;\n        }\n        low=s+1;\n    }\n   \
    \ return true;\n}\n}  // namespace eez::daily\n#line 2 \"daily/graph/GomoryHuTree.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/graph/GomoryHuTree.hpp.html\n#line\
    \ 2 \"daily/graph/MaxFlow.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/MaxFlow.hpp.html\n\
    #line 6 \"daily/graph/MaxFlow.hpp\"\n#include <queue>\n#line 9 \"daily/graph/MaxFlow.hpp\"\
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
    };\n\n} // namespace eez::daily\n#line 2 \"daily/tree/TreePathLift.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/tree/TreePathLift.hpp.html\n\
    #line 4 \"daily/tree/TreePathLift.hpp\"\n#include <bit>\n#line 6 \"daily/tree/TreePathLift.hpp\"\
    \n#include <optional>\n#line 11 \"daily/tree/TreePathLift.hpp\"\n\nnamespace eez::daily\
    \ {\n\n// Binary lifting with an independently labelled value in each edge direction.\n\
    template<class T,class Op>\nclass TreePathLift {\npublic:\n    struct Edge { int\
    \ a,b; T a_to_b,b_to_a; };\n\nprivate:\n    T one_;\n    Op op_;\n    std::vector<int>\
    \ component_,depth_;\n    std::vector<std::vector<int>> up_;\n    std::vector<std::vector<T>>\
    \ asc_,desc_;\n\n    void check(int v) const {\n        if (v<0 || std::size_t(v)>=depth_.size())\
    \ throw std::out_of_range(\"tree lifting vertex\");\n    }\n\npublic:\n    TreePathLift(int\
    \ n,std::span<const Edge> edges,T one,Op op,std::span<const int> preferred_roots={})\n\
    \        :one_(std::move(one)),op_(std::move(op)) {\n        using Id=std::size_t;\n\
    \        if (n<0) throw std::invalid_argument(\"negative forest size\");\n   \
    \     const auto levels=std::max(1,int(std::bit_width(static_cast<unsigned>(n))));\n\
    \        component_.assign(n,-1); depth_.assign(n,0);\n        up_.assign(levels,std::vector<int>(n));\n\
    \        asc_.assign(levels,std::vector<T>(n,one_));\n        desc_.assign(levels,std::vector<T>(n,one_));\n\
    \        std::vector<std::vector<Id>> adj(n);\n        for (Id i=0;i<edges.size();++i)\
    \ {\n            int a=edges[i].a,b=edges[i].b;\n            check(a); check(b);\n\
    \            adj[a].push_back(i); adj[b].push_back(i);\n        }\n        std::vector<Id>\
    \ incoming(n,edges.size());\n        std::vector<int> queue;\n        const auto\
    \ visit=[&](int root) {\n            if (component_[root]!=-1) return;\n     \
    \       queue.clear(); queue.push_back(root);\n            component_[root]=up_[0][root]=root;\n\
    \            for (Id i=0;i<queue.size();++i) {\n                int u=queue[i];\n\
    \                for (Id j:adj[u]) {\n                    if (j==incoming[u])\
    \ continue;\n                    const auto& e=edges[j];\n                   \
    \ bool forward=e.a==u;\n                    int v=forward ? e.b:e.a;\n       \
    \             if (component_[v]!=-1) throw std::invalid_argument(\"tree lifting\
    \ input is not a forest\");\n                    component_[v]=root; up_[0][v]=u;\
    \ depth_[v]=depth_[u]+1;\n                    asc_[0][v]=forward ? e.b_to_a:e.a_to_b;\n\
    \                    desc_[0][v]=forward ? e.a_to_b:e.b_to_a;\n              \
    \      incoming[v]=j;\n                    queue.push_back(v);\n             \
    \   }\n            }\n        };\n        for (int root:preferred_roots) { check(root);\
    \ visit(root); }\n        for (int root=0;root<n;++root) visit(root);\n      \
    \  for (int k=1;k<levels;++k) for (int v=0;v<n;++v) {\n            int middle=up_[k-1][v];\n\
    \            up_[k][v]=up_[k-1][middle];\n            asc_[k][v]=op_(asc_[k-1][v],asc_[k-1][middle]);\n\
    \            desc_[k][v]=op_(desc_[k-1][middle],desc_[k-1][v]);\n        }\n \
    \   }\n\n    int depth(int v) const { check(v); return depth_[v]; }\n    int root(int\
    \ v) const { check(v); return component_[v]; }\n    int ancestor(int v,int k)\
    \ const {\n        check(v);\n        if (k<0) throw std::invalid_argument(\"\
    negative tree ancestor distance\");\n        if (k>depth_[v]) return -1;\n   \
    \     for (int i=0;k;++i,k>>=1) if (k&1) v=up_[i][v];\n        return v;\n   \
    \ }\n    int lca(int a,int b) const {\n        check(a); check(b);\n        if\
    \ (component_[a]!=component_[b]) return -1;\n        if (depth_[a]<depth_[b])\
    \ std::swap(a,b);\n        a=ancestor(a,depth_[a]-depth_[b]);\n        if (a==b)\
    \ return a;\n        for (int k=int(up_.size());k-->0;) if (up_[k][a]!=up_[k][b])\
    \ {\n            a=up_[k][a]; b=up_[k][b];\n        }\n        return up_[0][a];\n\
    \    }\n    int kth_on_path(int a,int b,int k) const {\n        if (k<0) throw\
    \ std::invalid_argument(\"negative path position\");\n        int w=lca(a,b);\n\
    \        if (w<0) return -1;\n        int x=depth_[a]-depth_[w],y=depth_[b]-depth_[w];\n\
    \        if (k>x+y) return -1;\n        return k<=x ? ancestor(a,k):ancestor(b,x+y-k);\n\
    \    }\n    std::optional<T> fold_up(int v,int k) const {\n        check(v);\n\
    \        if (k<0) throw std::invalid_argument(\"negative tree ancestor distance\"\
    );\n        if (k>depth_[v]) return std::nullopt;\n        T acc=one_;\n     \
    \   for (int i=0;k;++i,k>>=1) if (k&1) { acc=op_(acc,asc_[i][v]); v=up_[i][v];\
    \ }\n        return acc;\n    }\n    std::optional<T> fold(int a,int b) const\
    \ {\n        int w=lca(a,b);\n        if (w<0) return std::nullopt;\n        T\
    \ left=*fold_up(a,depth_[a]-depth_[w]),right=one_;\n        for (int i=0,k=depth_[b]-depth_[w];k;++i,k>>=1)\
    \ if (k&1) {\n            right=op_(desc_[i][b],right); b=up_[i][b];\n       \
    \ }\n        return op_(left,right);\n    }\n};\n\n} // namespace eez::daily\n\
    #line 13 \"daily/graph/GomoryHuTree.hpp\"\n\nnamespace eez::daily {\nstruct UndirectedCutEdge\
    \ { int u,v; long long capacity; };\n\nclass GomoryHuTree {\n    using Label=std::pair<long\
    \ long,int>;\n    struct Min { Label operator()(Label a,Label b) const { return\
    \ std::min(a,b); } };\n    using Lift=TreePathLift<Label,Min>;\n    static constexpr\
    \ Label identity{std::numeric_limits<long long>::max(),std::numeric_limits<int>::max()};\n\
    \    int n_;\n    std::vector<UndirectedCutEdge> tree_;\n    Lift index_;\n\n\
    \    static std::vector<UndirectedCutEdge> build(int n,std::span<const UndirectedCutEdge>\
    \ edges) {\n        if (n<0) throw std::invalid_argument(\"negative cut tree size\"\
    );\n        long long total=0;\n        for (auto [a,b,c]:edges) {\n         \
    \   if (a<0 || a>=n || b<0 || b>=n) throw std::out_of_range(\"cut tree edge\"\
    );\n            if (c<0) throw std::invalid_argument(\"negative cut capacity\"\
    );\n            if (a==b) continue;\n            if (c>std::numeric_limits<long\
    \ long>::max()-total) throw std::overflow_error(\"cut capacity sum\");\n     \
    \       total+=c;\n        }\n        std::vector<int> parent(n,0);\n        std::vector<long\
    \ long> cut(n);\n        for (int s=1;s<n;++s) {\n            int t=parent[s];\n\
    \            MaxFlow flow(n);\n            for (auto [a,b,c]:edges) if (a!=b &&\
    \ c) { flow.add_edge(a,b,c); flow.add_edge(b,a,c); }\n            const auto value=flow.flow(s,t);\n\
    \            const auto side=flow.min_cut(s);\n            for (int i=1;i<n;++i)\
    \ if (i!=s && parent[i]==t && side[i]) parent[i]=s;\n            if (t!=0 && side[parent[t]])\
    \ {\n                parent[s]=parent[t]; parent[t]=s; cut[s]=cut[t]; cut[t]=value;\n\
    \            } else cut[s]=value;\n        }\n        std::vector<UndirectedCutEdge>\
    \ out;\n        for (int v=1;v<n;++v) out.push_back({v,parent[v],cut[v]});\n \
    \       return out;\n    }\n    static std::vector<Lift::Edge> labels(const std::vector<UndirectedCutEdge>&\
    \ edges) {\n        std::vector<Lift::Edge> v;\n        for (int i=0;i<static_cast<int>(edges.size());++i)\
    \ {\n            const auto [a,b,w]=edges[i];\n            const Label x{w,i};\n\
    \            v.push_back({a,b,x,x});\n        }\n        return v;\n    }\n  \
    \  std::optional<Label> witness(int a,int b) const {\n        const auto x=index_.fold(a,b);\n\
    \        if (a==b) return std::nullopt;\n        return x;\n    }\n\npublic:\n\
    \    GomoryHuTree(int n,std::span<const UndirectedCutEdge> edges)\n        :n_(n),tree_(build(n,edges)),index_(n,labels(tree_),identity,Min{})\
    \ {}\n    const std::vector<UndirectedCutEdge>& tree_edges() const { return tree_;\
    \ }\n    std::optional<long long> cut_value(int a,int b) const {\n        const\
    \ auto w=witness(a,b);\n        if (!w) return std::nullopt;\n        return w->first;\n\
    \    }\n    std::optional<std::vector<bool>> source_side(int a,int b) const {\n\
    \        const auto w=witness(a,b);\n        if (!w) return std::nullopt;\n  \
    \      std::vector<std::vector<int>> g(n_);\n        for (int i=0;i<static_cast<int>(tree_.size());++i)\
    \ if (i!=w->second) {\n            auto [u,v,c]=tree_[i]; (void)c;\n         \
    \   g[u].push_back(v); g[v].push_back(u);\n        }\n        std::vector<bool>\
    \ side(n_);\n        std::vector<int> todo{a}; side[a]=true;\n        for (std::size_t\
    \ i=0;i<todo.size();++i)\n            for (int v:g[todo[i]]) if (!side[v]) { side[v]=true;\
    \ todo.push_back(v); }\n        return side;\n    }\n};\n}  // namespace eez::daily\n\
    #line 2 \"daily/graph/MinimumFeedbackArcSet.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/MinimumFeedbackArcSet.hpp.html\n\
    #line 6 \"daily/graph/MinimumFeedbackArcSet.hpp\"\n#include <cstdint>\n#line 11\
    \ \"daily/graph/MinimumFeedbackArcSet.hpp\"\n\nnamespace eez::daily {\n\nstruct\
    \ FeedbackArcEdge { int from,to; std::uint64_t cost; };\nstruct FeedbackArcSet\
    \ {\n    std::uint64_t cost;\n    std::vector<int> order;\n    std::vector<std::size_t>\
    \ removed;\n};\n\ninline FeedbackArcSet minimum_feedback_arc_set(int n,std::span<const\
    \ FeedbackArcEdge> edges) {\n    using Mask=std::uint32_t;\n    using Cost=std::uint64_t;\n\
    \    if (n<0 || n>22) throw std::invalid_argument(\"feedback arc set requires\
    \ 0 <= n <= 22\");\n    std::vector<Cost> matrix(static_cast<std::size_t>(n)*static_cast<std::size_t>(n));\n\
    \    Cost total=0,loops=0;\n    for (auto [a,b,w]:edges) {\n        if (a<0 ||\
    \ a>=n || b<0 || b>=n) throw std::out_of_range(\"feedback arc endpoint\");\n \
    \       if (w>std::numeric_limits<Cost>::max()-total) throw std::overflow_error(\"\
    feedback cost sum\");\n        total+=w;\n        if (a==b) loops+=w;\n      \
    \  else matrix[static_cast<std::size_t>(a)*n+b]+=w;\n    }\n    const Mask bound=Mask{1}<<n;\n\
    \    std::vector<Cost> dp(bound),to_mask(n);\n    std::vector<unsigned char> last(bound);\n\
    \    for (Mask mask=1;mask<bound;++mask) {\n        for (Mask change=mask^(mask-1);change;change&=change-1)\
    \ {\n            const int b=std::countr_zero(change);\n            const bool\
    \ set=bool(mask&(Mask{1}<<b));\n            for (int a=0;a<n;++a) {\n        \
    \        const Cost c=matrix[static_cast<std::size_t>(a)*n+b];\n             \
    \   if (set) to_mask[a]+=c; else to_mask[a]-=c;\n            }\n        }\n  \
    \      dp[mask]=total;\n        for (Mask bits=mask;bits;bits&=bits-1) {\n   \
    \         const int v=std::countr_zero(bits);\n            const Cost candidate=dp[mask^(Mask{1}<<v)]+to_mask[v];\n\
    \            if (candidate<=dp[mask]) { dp[mask]=candidate; last[mask]=static_cast<unsigned\
    \ char>(v); }\n        }\n    }\n    FeedbackArcSet out{dp.back()+loops,{},{}};\n\
    \    for (Mask mask=bound-1;mask;mask^=Mask{1}<<last[mask]) out.order.push_back(last[mask]);\n\
    \    std::reverse(out.order.begin(),out.order.end());\n    std::vector<int> pos(n);\n\
    \    for (int i=0;i<n;++i) pos[out.order[i]]=i;\n    for (std::size_t i=0;i<edges.size();++i)\
    \ if (pos[edges[i].from]>=pos[edges[i].to]) out.removed.push_back(i);\n    return\
    \ out;\n}\n}  // namespace eez::daily\n#line 2 \"daily/graph/OfflineDynamicBipartite.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/graph/OfflineDynamicBipartite.hpp.html\n\
    #line 7 \"daily/graph/OfflineDynamicBipartite.hpp\"\n#include <numeric>\n#line\
    \ 12 \"daily/graph/OfflineDynamicBipartite.hpp\"\n\nnamespace eez::daily {\n\n\
    struct ActiveBipartiteEdge { std::int64_t begin,end; int u,v; };\nstruct TemporalParityQuery\
    \ { std::int64_t time; int u=-1,v=-1; };\nenum class ParityStatus { not_queried,\
    \ disconnected, inconsistent, same, opposite };\nstruct TemporalBipartiteAnswer\
    \ {\n    int components,non_bipartite;\n    ParityStatus relation;\n    bool bipartite()\
    \ const { return non_bipartite==0; }\n};\n\ninline std::vector<TemporalBipartiteAnswer>\
    \ offline_dynamic_bipartite(\n    int n,std::span<const ActiveBipartiteEdge> edges,std::span<const\
    \ TemporalParityQuery> queries) {\n    using Size=std::size_t;\n    if (n<0) throw\
    \ std::invalid_argument(\"negative temporal graph size\");\n    auto check=[&](int\
    \ a) { if (a<0 || a>=n) throw std::out_of_range(\"temporal vertex\"); };\n   \
    \ for (auto [l,r,u,v]:edges) {\n        check(u);check(v);\n        if (l>r) throw\
    \ std::invalid_argument(\"reversed temporal interval\");\n    }\n    for (auto\
    \ [time,u,v]:queries) { (void)time; if (u!=-1 || v!=-1) { check(u); check(v);\
    \ } }\n    const Size q=queries.size();\n    if (!q) return {};\n    std::vector<Size>\
    \ order(q);\n    std::iota(order.begin(),order.end(),Size{0});\n    std::sort(order.begin(),order.end(),[&](Size\
    \ a,Size b){return queries[a].time<queries[b].time;});\n    Size base=1;\n   \
    \ while (base<q) {\n        if (base>std::numeric_limits<Size>::max()/2) throw\
    \ std::length_error(\"too many temporal queries\");\n        base*=2;\n    }\n\
    \    if (base>std::vector<std::vector<std::pair<int,int>>>{}.max_size()/2)\n \
    \       throw std::length_error(\"too many temporal queries\");\n    std::vector<std::vector<std::pair<int,int>>>\
    \ bucket(2*base);\n    auto rank=[&](std::int64_t t) {\n        return base+static_cast<Size>(std::lower_bound(order.begin(),order.end(),t,[&](Size\
    \ i,std::int64_t x){\n            return queries[i].time<x;\n        })-order.begin());\n\
    \    };\n    for (auto [a,b,u,v]:edges) {\n        for (Size l=rank(a),r=rank(b);l<r;l/=2,r/=2)\
    \ {\n            if (l&1) bucket[l++].emplace_back(u,v);\n            if (r&1)\
    \ bucket[--r].emplace_back(u,v);\n        }\n    }\n\n    std::vector<int> parent(n),size(n,1),parity(n);\n\
    \    std::iota(parent.begin(),parent.end(),0);\n    std::vector<bool> bad(n);\n\
    \    int components=n,broken=0;\n    struct Change { int root,child,old_size,prev_components,prev_broken;\
    \ bool old_bad; };\n    std::vector<Change> history;\n    auto find=[&](int v)\
    \ {\n        int p=0;\n        while (v!=parent[v]) { p^=parity[v]; v=parent[v];\
    \ }\n        return std::pair{v,p};\n    };\n    auto apply=[&](int u,int v) {\n\
    \        auto [a,x]=find(u);\n        auto [b,y]=find(v);\n        if (a==b) {\n\
    \            if (x==y && !bad[a]) {\n                history.push_back({a,-1,size[a],components,broken,false});\n\
    \                bad[a]=true; ++broken;\n            }\n            return;\n\
    \        }\n        if (size[a]<size[b]) std::swap(a,b);\n        history.push_back({a,b,size[a],components,broken,bad[a]});\n\
    \        broken-=int(bad[a])+int(bad[b]);\n        parent[b]=a; parity[b]=x^y^1;\
    \ size[a]+=size[b]; bad[a]=bad[a] || bad[b];\n        broken+=int(bad[a]); --components;\n\
    \    };\n    std::vector<TemporalBipartiteAnswer> ans(q);\n    auto dfs=[&](auto&&\
    \ self,Size k)->void {\n        const Size saved=history.size();\n        for\
    \ (auto [u,v]:bucket[k]) apply(u,v);\n        if (k<base) { self(self,2*k); self(self,2*k+1);\
    \ }\n        else if (k-base<q) {\n            const Size id=order[k-base];\n\
    \            const auto [time,u,v]=queries[id]; (void)time;\n            auto\
    \ relation=ParityStatus::not_queried;\n            if (u!=-1) {\n            \
    \    const auto [a,x]=find(u); const auto [b,y]=find(v);\n                if (a!=b)\
    \ relation=ParityStatus::disconnected;\n                else if (bad[a]) relation=ParityStatus::inconsistent;\n\
    \                else relation=x==y ? ParityStatus::same : ParityStatus::opposite;\n\
    \            }\n            ans[id]={components,broken,relation};\n        }\n\
    \        while (history.size()>saved) {\n            const auto h=history.back();\
    \ history.pop_back();\n            bad[h.root]=h.old_bad; size[h.root]=h.old_size;\n\
    \            components=h.prev_components; broken=h.prev_broken;\n           \
    \ if (h.child!=-1) { parent[h.child]=h.child; parity[h.child]=0; }\n        }\n\
    \    };\n    dfs(dfs,1);\n    return ans;\n}\n}  // namespace eez::daily\n#line\
    \ 2 \"daily/tree/TreePathOrderStatistics.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/tree/TreePathOrderStatistics.hpp.html\n\
    #line 6 \"daily/tree/TreePathOrderStatistics.hpp\"\n#include <functional>\n#line\
    \ 13 \"daily/tree/TreePathOrderStatistics.hpp\"\n\nnamespace eez::daily {\n\n\
    template<class Key,class Less=std::less<Key>>\nclass TreePathOrderStatistics {\n\
    \    using Size=std::size_t;\n    struct Unit { char operator()(char,char) const\
    \ { return 0; } };\n    using Lift=TreePathLift<char,Unit>;\n    struct Node {\
    \ Size left=0,right=0; int count=0; };\n    std::vector<Key> keys_;\n    [[no_unique_address]]\
    \ Less less_;\n    Lift tree_;\n    std::vector<Node> nodes_{{}};\n    std::vector<Size>\
    \ version_;\n\n    Size rank(const Key& value) const {\n        return static_cast<Size>(std::lower_bound(keys_.begin(),keys_.end(),value,less_)-keys_.begin());\n\
    \    }\n    static int checked(Size n) {\n        if (n>static_cast<Size>(std::numeric_limits<int>::max()))\
    \ throw std::length_error(\"order-statistic forest size\");\n        return static_cast<int>(n);\n\
    \    }\n    static std::vector<typename Lift::Edge> lift_edges(std::span<const\
    \ std::pair<int,int>> edges) {\n        std::vector<typename Lift::Edge> out;\n\
    \        out.reserve(edges.size());\n        for (auto [u,v]:edges) out.push_back({u,v,0,0});\n\
    \        return out;\n    }\n    Size insert(Size root,Size l,Size r,Size at)\
    \ {\n        Node value=nodes_[root];\n        ++value.count;\n        if (r-l>1)\
    \ {\n            const Size mid=l+(r-l)/2;\n            if (at<mid) value.left=insert(value.left,l,mid,at);\n\
    \            else value.right=insert(value.right,mid,r,at);\n        }\n     \
    \   nodes_.push_back(value);\n        return nodes_.size()-1;\n    }\n    struct\
    \ Four { Size a,b,c,d; };\n    std::optional<Four> roots(int u,int v) const {\n\
    \        const int c=tree_.lca(u,v);\n        if (c<0) return std::nullopt;\n\
    \        const int p=tree_.ancestor(c,1);\n        return Four{version_[u],version_[v],version_[c],p<0\
    \ ? 0 : version_[p]};\n    }\n    int count(Four f) const {\n        return static_cast<int>((static_cast<long\
    \ long>(nodes_[f.a].count)-nodes_[f.c].count)+\n                             \
    \   (static_cast<long long>(nodes_[f.b].count)-nodes_[f.d].count));\n    }\n \
    \   Four child(Four f,bool right) const {\n        auto to=[&](Size p){ return\
    \ right ? nodes_[p].right : nodes_[p].left; };\n        return {to(f.a),to(f.b),to(f.c),to(f.d)};\n\
    \    }\n    int prefix(Four f,Size end) const {\n        Size l=0,r=keys_.size();\n\
    \        int ans=0;\n        while (l<end && end<r) {\n            const Size\
    \ mid=l+(r-l)/2;\n            if (end<=mid) { f=child(f,false); r=mid; }\n   \
    \         else { ans+=count(child(f,false)); f=child(f,true); l=mid; }\n     \
    \   }\n        return ans+(l<end ? count(f) : 0);\n    }\npublic:\n    TreePathOrderStatistics(const\
    \ std::vector<Key>& values,\n                            std::span<const std::pair<int,int>>\
    \ edges,Less less={})\n        :keys_(values),less_(std::move(less)),tree_(checked(values.size()),lift_edges(edges),0,Unit{}),\n\
    \         version_(values.size()) {\n        std::stable_sort(keys_.begin(),keys_.end(),less_);\n\
    \        keys_.erase(std::unique(keys_.begin(),keys_.end(),[&](const Key& a,const\
    \ Key& b){\n            return !less_(a,b) && !less_(b,a);\n        }),keys_.end());\n\
    \        std::vector<std::vector<int>> g(values.size());\n        for (auto [u,v]:edges)\
    \ { g[u].push_back(v); g[v].push_back(u); }\n        struct Job { int v,p; };\n\
    \        std::vector<Job> todo;\n        for (int v=0;v<static_cast<int>(values.size());++v)\
    \ if (tree_.root(v)==v) todo.push_back({v,-1});\n        for (Size i=0;i<todo.size();++i)\
    \ {\n            const auto [v,p]=todo[i];\n            version_[v]=insert(p<0\
    \ ? 0 : version_[p],0,keys_.size(),rank(values[v]));\n            for (int w:g[v])\
    \ if (w!=p) todo.push_back({w,v});\n        }\n    }\n    int count_less(int u,int\
    \ v,const Key& bound) const {\n        const auto f=roots(u,v);\n        return\
    \ f ? prefix(*f,rank(bound)) : 0;\n    }\n    int count_between(int u,int v,const\
    \ Key& low,const Key& high) const {\n        if (less_(high,low)) throw std::invalid_argument(\"\
    reversed key interval\");\n        const auto f=roots(u,v);\n        return f\
    \ ? prefix(*f,rank(high))-prefix(*f,rank(low)) : 0;\n    }\n    std::optional<Key>\
    \ kth(int u,int v,int k) const {\n        auto f=roots(u,v);\n        if (!f ||\
    \ k<0 || k>=count(*f)) return std::nullopt;\n        Size l=0,r=keys_.size();\n\
    \        while (r-l>1) {\n            const Size mid=l+(r-l)/2;\n            const\
    \ Four a=child(*f,false);\n            const int c=count(a);\n            if (k<c)\
    \ { *f=a; r=mid; }\n            else { k-=c; *f=child(*f,true); l=mid; }\n   \
    \     }\n        return keys_[l];\n    }\n};\n}  // namespace eez::daily\n#line\
    \ 7 \"tests/daily_graph_cuts_paths_cycles.cpp\"\n#include <cassert>\n#line 10\
    \ \"tests/daily_graph_cuts_paths_cycles.cpp\"\n#include <random>\n#line 12 \"\
    tests/daily_graph_cuts_paths_cycles.cpp\"\n\nusing namespace eez::daily;\nusing\
    \ P=std::pair<int,int>;\n\nint main() {\n    std::mt19937 gen(20261219);\n   \
    \ auto r=[&](int n) { return int(gen()%unsigned(n)); };\n    for (int rep=0;rep<1450;++rep)\
    \ {\n        const int n=1+r(8);\n        std::vector<UndirectedCutEdge> edges;\n\
    \        for (int m=r(25);m--; ) edges.push_back({r(n),r(n),r(16)});\n       \
    \ GomoryHuTree t(n,edges);\n        for (int a=0;a<n;++a) for (int b=a+1;b<n;++b)\
    \ {\n            long long best=std::numeric_limits<long long>::max();\n     \
    \       for (int mask=0;mask<(1<<n);++mask) if ((mask&(1<<a)) && !(mask&(1<<b)))\
    \ {\n                long long weight=0;\n                for (auto [u,v,c]:edges)\
    \ if (((mask>>u)^(mask>>v))&1) weight+=c;\n                best=std::min(best,weight);\n\
    \            }\n            const auto cut=t.source_side(a,b);\n            assert(t.cut_value(a,b)==best\
    \ && cut && (*cut)[a] && !(*cut)[b]);\n            long long weight=0;\n     \
    \       for (auto [u,v,c]:edges) if ((*cut)[u]!=(*cut)[v]) weight+=c;\n      \
    \      assert(weight==best);\n        }\n    }\n    {\n        const std::vector<UndirectedCutEdge>\
    \ edges{ {0,1,std::numeric_limits<long long>::max()} };\n        GomoryHuTree\
    \ t(2,edges);\n        assert(t.cut_value(0,1)==std::numeric_limits<long long>::max());\n\
    \        assert(!t.cut_value(1,1));\n    }\n    for (int rep=0;rep<1100;++rep)\
    \ {\n        const int n=1+r(55);\n        std::vector<int> a(n);\n        for\
    \ (int& x:a) x=r(30)-15;\n        auto less=[&](int x,int y) { return rep%2 ?\
    \ x>y : x<y; };\n        std::vector<P> edges;\n        std::vector<std::vector<int>>\
    \ g(n);\n        for (int u=1;u<n;++u) if (r(6)) { int v=r(u); edges.emplace_back(u,v);g[u].push_back(v);g[v].push_back(u);\
    \ }\n        TreePathOrderStatistics t(a,edges,less);\n        for (int it=0;it<75;++it)\
    \ {\n            const int u=r(n),v=r(n);\n            std::vector<int> p(n,-2),q{u};\n\
    \            p[u]=-1;\n            for (std::size_t i=0;i<q.size();++i)\n    \
    \            for (int w:g[q[i]]) if (p[w]==-2) { p[w]=q[i]; q.push_back(w); }\n\
    \            std::vector<int> path;\n            if (p[v]!=-2) for (int w=v;w!=-1;w=p[w])\
    \ path.push_back(a[w]);\n            std::sort(path.begin(),path.end(),less);\n\
    \            const int k=r(int(path.size())+2)-1;\n            const auto expect=k>=0\
    \ && k<int(path.size()) ? std::optional{path[k]} : std::nullopt;\n           \
    \ assert(t.kth(u,v,k)==expect);\n            int low=r(40)-20,high=r(40)-20;\n\
    \            if (less(high,low)) std::swap(low,high);\n            const auto\
    \ lo=std::lower_bound(path.begin(),path.end(),low,less);\n            const auto\
    \ hi=std::lower_bound(path.begin(),path.end(),high,less);\n            assert(t.count_less(u,v,high)==hi-path.begin());\n\
    \            assert(t.count_between(u,v,low,high)==hi-lo);\n        }\n    }\n\
    \    for (int rep=0;rep<1400;++rep) {\n        const int n=1+r(17);\n        std::vector<ActiveBipartiteEdge>\
    \ e;\n        for (int m=r(45);m--; ) {\n            int a=r(20)-10,b=r(20)-10;\n\
    \            if (a>b) std::swap(a,b);\n            e.push_back({a,b,r(n),r(n)});\n\
    \        }\n        std::vector<TemporalParityQuery> q;\n        for (int i=0;i<45;++i)\
    \ q.push_back({r(26)-13,r(n),r(n)});\n        q.push_back({0});\n        const\
    \ auto ans=offline_dynamic_bipartite(n,e,q);\n        for (int i=0;i<int(q.size());++i)\
    \ {\n            auto [time,a,b]=q[i];\n            std::vector<std::vector<int>>\
    \ g(n);\n            for (auto [l,h,u,v]:e) if (l<=time && time<h) { g[u].push_back(v);\
    \ g[v].push_back(u); }\n            std::vector<int> comp(n,-1),color(n);\n  \
    \          std::vector<bool> bad(n);\n            int components=0,bad_count=0;\n\
    \            for (int u=0;u<n;++u) if (comp[u]==-1) {\n                std::vector<int>\
    \ stack{u}; comp[u]=u; ++components;\n                for (std::size_t j=0;j<stack.size();++j)\
    \ for (int v:g[stack[j]]) {\n                    int w=stack[j];\n           \
    \         if (comp[v]==-1) { color[v]=1-color[w]; comp[v]=u; stack.push_back(v);\
    \ }\n                    else if (color[v]==color[w]) bad[u]=true;\n         \
    \       }\n                bad_count+=int(bad[u]);\n            }\n          \
    \  ParityStatus rel=ParityStatus::not_queried;\n            if (a!=-1) {\n   \
    \             if (comp[a]!=comp[b]) rel=ParityStatus::disconnected;\n        \
    \        else if (bad[comp[a]]) rel=ParityStatus::inconsistent;\n            \
    \    else rel=color[a]==color[b] ? ParityStatus::same : ParityStatus::opposite;\n\
    \            }\n            assert(ans[i].components==components && ans[i].non_bipartite==bad_count);\n\
    \            assert(ans[i].relation==rel && ans[i].bipartite()==(bad_count==0));\n\
    \        }\n    }\n    for (int rep=0;rep<1250;++rep) {\n        const int n=1+r(8);\n\
    \        std::vector<std::vector<int>> g(n);\n        std::vector<std::vector<bool>>\
    \ edge(n,std::vector<bool>(n));\n        for (int m=r(26);m--; ) {\n         \
    \   const int a=r(n),b=r(n);\n            g[a].push_back(b); edge[a][b]=true;\n\
    \        }\n        std::set<std::vector<int>> expected,actual;\n        for (int\
    \ s=0;s<n;++s) {\n            std::vector<int> path{s};\n            auto dfs=[&](auto&&\
    \ self,int mask)->void {\n                if (edge[path.back()][s]) expected.insert(path);\n\
    \                const int u=path.back();\n                for (int v=s+1;v<n;++v)\
    \ if (!(mask&(1<<v)) && edge[u][v]) {\n                    path.push_back(v);\
    \ self(self,mask|(1<<v)); path.pop_back();\n                }\n            };\n\
    \            dfs(dfs,1<<s);\n        }\n        const bool done=enumerate_directed_simple_cycles(g,[&](auto\
    \ path){\n            assert(actual.emplace(path.begin(),path.end()).second);\n\
    \            return true;\n        });\n        assert(done && expected==actual);\n\
    \        int found=0;\n        assert(enumerate_directed_simple_cycles(g,[&](auto){\
    \ ++found; return false; })==expected.empty());\n        assert(found==!expected.empty());\n\
    \    }\n    for (int rep=0;rep<1250;++rep) {\n        const int n=1+r(7);\n  \
    \      std::vector<FeedbackArcEdge> e;\n        for (int m=r(22);m--; ) e.push_back({r(n),r(n),std::uint64_t(r(23))});\n\
    \        std::vector<int> order(n),pos(n);\n        std::iota(order.begin(),order.end(),0);\n\
    \        auto evaluate=[&](const std::vector<int>& p) {\n            for (int\
    \ j=0;j<n;++j) pos[p[j]]=j;\n            std::uint64_t cost=0;\n            for\
    \ (auto [a,b,w]:e) if (pos[a]>=pos[b]) cost+=w;\n            return cost;\n  \
    \      };\n        auto best=std::numeric_limits<std::uint64_t>::max();\n    \
    \    do { best=std::min(best,evaluate(order)); } while (std::next_permutation(order.begin(),order.end()));\n\
    \        const auto got=minimum_feedback_arc_set(n,e);\n        assert(got.cost==best\
    \ && evaluate(got.order)==best);\n        for (std::size_t i=0;i<e.size();++i)\n\
    \            assert(std::binary_search(got.removed.begin(),got.removed.end(),i)==(pos[e[i].from]>=pos[e[i].to]));\n\
    \    }\n    {\n        const int n=200000;\n        std::vector<std::vector<int>>\
    \ g(n);\n        for (int v=1;v<n;++v) g[v-1].push_back(v);\n        g.back().push_back(0);\n\
    \        assert(!enumerate_directed_simple_cycles(std::move(g),[&](auto path){\n\
    \            assert(path.size()==static_cast<std::size_t>(n));\n            return\
    \ false;\n        }));\n    }\n    {\n        const std::vector<FeedbackArcEdge>\
    \ e{ {0,0,std::numeric_limits<std::uint64_t>::max()} };\n        assert(minimum_feedback_arc_set(1,e).cost==std::numeric_limits<std::uint64_t>::max());\n\
    \    }\n}\n"
  code: "#include \"../daily/graph/DirectedSimpleCycles.hpp\"\n#include \"../daily/graph/GomoryHuTree.hpp\"\
    \n#include \"../daily/graph/MinimumFeedbackArcSet.hpp\"\n#include \"../daily/graph/OfflineDynamicBipartite.hpp\"\
    \n#include \"../daily/tree/TreePathOrderStatistics.hpp\"\n#include <algorithm>\n\
    #include <cassert>\n#include <limits>\n#include <numeric>\n#include <random>\n\
    #include <set>\n\nusing namespace eez::daily;\nusing P=std::pair<int,int>;\n\n\
    int main() {\n    std::mt19937 gen(20261219);\n    auto r=[&](int n) { return\
    \ int(gen()%unsigned(n)); };\n    for (int rep=0;rep<1450;++rep) {\n        const\
    \ int n=1+r(8);\n        std::vector<UndirectedCutEdge> edges;\n        for (int\
    \ m=r(25);m--; ) edges.push_back({r(n),r(n),r(16)});\n        GomoryHuTree t(n,edges);\n\
    \        for (int a=0;a<n;++a) for (int b=a+1;b<n;++b) {\n            long long\
    \ best=std::numeric_limits<long long>::max();\n            for (int mask=0;mask<(1<<n);++mask)\
    \ if ((mask&(1<<a)) && !(mask&(1<<b))) {\n                long long weight=0;\n\
    \                for (auto [u,v,c]:edges) if (((mask>>u)^(mask>>v))&1) weight+=c;\n\
    \                best=std::min(best,weight);\n            }\n            const\
    \ auto cut=t.source_side(a,b);\n            assert(t.cut_value(a,b)==best && cut\
    \ && (*cut)[a] && !(*cut)[b]);\n            long long weight=0;\n            for\
    \ (auto [u,v,c]:edges) if ((*cut)[u]!=(*cut)[v]) weight+=c;\n            assert(weight==best);\n\
    \        }\n    }\n    {\n        const std::vector<UndirectedCutEdge> edges{\
    \ {0,1,std::numeric_limits<long long>::max()} };\n        GomoryHuTree t(2,edges);\n\
    \        assert(t.cut_value(0,1)==std::numeric_limits<long long>::max());\n  \
    \      assert(!t.cut_value(1,1));\n    }\n    for (int rep=0;rep<1100;++rep) {\n\
    \        const int n=1+r(55);\n        std::vector<int> a(n);\n        for (int&\
    \ x:a) x=r(30)-15;\n        auto less=[&](int x,int y) { return rep%2 ? x>y :\
    \ x<y; };\n        std::vector<P> edges;\n        std::vector<std::vector<int>>\
    \ g(n);\n        for (int u=1;u<n;++u) if (r(6)) { int v=r(u); edges.emplace_back(u,v);g[u].push_back(v);g[v].push_back(u);\
    \ }\n        TreePathOrderStatistics t(a,edges,less);\n        for (int it=0;it<75;++it)\
    \ {\n            const int u=r(n),v=r(n);\n            std::vector<int> p(n,-2),q{u};\n\
    \            p[u]=-1;\n            for (std::size_t i=0;i<q.size();++i)\n    \
    \            for (int w:g[q[i]]) if (p[w]==-2) { p[w]=q[i]; q.push_back(w); }\n\
    \            std::vector<int> path;\n            if (p[v]!=-2) for (int w=v;w!=-1;w=p[w])\
    \ path.push_back(a[w]);\n            std::sort(path.begin(),path.end(),less);\n\
    \            const int k=r(int(path.size())+2)-1;\n            const auto expect=k>=0\
    \ && k<int(path.size()) ? std::optional{path[k]} : std::nullopt;\n           \
    \ assert(t.kth(u,v,k)==expect);\n            int low=r(40)-20,high=r(40)-20;\n\
    \            if (less(high,low)) std::swap(low,high);\n            const auto\
    \ lo=std::lower_bound(path.begin(),path.end(),low,less);\n            const auto\
    \ hi=std::lower_bound(path.begin(),path.end(),high,less);\n            assert(t.count_less(u,v,high)==hi-path.begin());\n\
    \            assert(t.count_between(u,v,low,high)==hi-lo);\n        }\n    }\n\
    \    for (int rep=0;rep<1400;++rep) {\n        const int n=1+r(17);\n        std::vector<ActiveBipartiteEdge>\
    \ e;\n        for (int m=r(45);m--; ) {\n            int a=r(20)-10,b=r(20)-10;\n\
    \            if (a>b) std::swap(a,b);\n            e.push_back({a,b,r(n),r(n)});\n\
    \        }\n        std::vector<TemporalParityQuery> q;\n        for (int i=0;i<45;++i)\
    \ q.push_back({r(26)-13,r(n),r(n)});\n        q.push_back({0});\n        const\
    \ auto ans=offline_dynamic_bipartite(n,e,q);\n        for (int i=0;i<int(q.size());++i)\
    \ {\n            auto [time,a,b]=q[i];\n            std::vector<std::vector<int>>\
    \ g(n);\n            for (auto [l,h,u,v]:e) if (l<=time && time<h) { g[u].push_back(v);\
    \ g[v].push_back(u); }\n            std::vector<int> comp(n,-1),color(n);\n  \
    \          std::vector<bool> bad(n);\n            int components=0,bad_count=0;\n\
    \            for (int u=0;u<n;++u) if (comp[u]==-1) {\n                std::vector<int>\
    \ stack{u}; comp[u]=u; ++components;\n                for (std::size_t j=0;j<stack.size();++j)\
    \ for (int v:g[stack[j]]) {\n                    int w=stack[j];\n           \
    \         if (comp[v]==-1) { color[v]=1-color[w]; comp[v]=u; stack.push_back(v);\
    \ }\n                    else if (color[v]==color[w]) bad[u]=true;\n         \
    \       }\n                bad_count+=int(bad[u]);\n            }\n          \
    \  ParityStatus rel=ParityStatus::not_queried;\n            if (a!=-1) {\n   \
    \             if (comp[a]!=comp[b]) rel=ParityStatus::disconnected;\n        \
    \        else if (bad[comp[a]]) rel=ParityStatus::inconsistent;\n            \
    \    else rel=color[a]==color[b] ? ParityStatus::same : ParityStatus::opposite;\n\
    \            }\n            assert(ans[i].components==components && ans[i].non_bipartite==bad_count);\n\
    \            assert(ans[i].relation==rel && ans[i].bipartite()==(bad_count==0));\n\
    \        }\n    }\n    for (int rep=0;rep<1250;++rep) {\n        const int n=1+r(8);\n\
    \        std::vector<std::vector<int>> g(n);\n        std::vector<std::vector<bool>>\
    \ edge(n,std::vector<bool>(n));\n        for (int m=r(26);m--; ) {\n         \
    \   const int a=r(n),b=r(n);\n            g[a].push_back(b); edge[a][b]=true;\n\
    \        }\n        std::set<std::vector<int>> expected,actual;\n        for (int\
    \ s=0;s<n;++s) {\n            std::vector<int> path{s};\n            auto dfs=[&](auto&&\
    \ self,int mask)->void {\n                if (edge[path.back()][s]) expected.insert(path);\n\
    \                const int u=path.back();\n                for (int v=s+1;v<n;++v)\
    \ if (!(mask&(1<<v)) && edge[u][v]) {\n                    path.push_back(v);\
    \ self(self,mask|(1<<v)); path.pop_back();\n                }\n            };\n\
    \            dfs(dfs,1<<s);\n        }\n        const bool done=enumerate_directed_simple_cycles(g,[&](auto\
    \ path){\n            assert(actual.emplace(path.begin(),path.end()).second);\n\
    \            return true;\n        });\n        assert(done && expected==actual);\n\
    \        int found=0;\n        assert(enumerate_directed_simple_cycles(g,[&](auto){\
    \ ++found; return false; })==expected.empty());\n        assert(found==!expected.empty());\n\
    \    }\n    for (int rep=0;rep<1250;++rep) {\n        const int n=1+r(7);\n  \
    \      std::vector<FeedbackArcEdge> e;\n        for (int m=r(22);m--; ) e.push_back({r(n),r(n),std::uint64_t(r(23))});\n\
    \        std::vector<int> order(n),pos(n);\n        std::iota(order.begin(),order.end(),0);\n\
    \        auto evaluate=[&](const std::vector<int>& p) {\n            for (int\
    \ j=0;j<n;++j) pos[p[j]]=j;\n            std::uint64_t cost=0;\n            for\
    \ (auto [a,b,w]:e) if (pos[a]>=pos[b]) cost+=w;\n            return cost;\n  \
    \      };\n        auto best=std::numeric_limits<std::uint64_t>::max();\n    \
    \    do { best=std::min(best,evaluate(order)); } while (std::next_permutation(order.begin(),order.end()));\n\
    \        const auto got=minimum_feedback_arc_set(n,e);\n        assert(got.cost==best\
    \ && evaluate(got.order)==best);\n        for (std::size_t i=0;i<e.size();++i)\n\
    \            assert(std::binary_search(got.removed.begin(),got.removed.end(),i)==(pos[e[i].from]>=pos[e[i].to]));\n\
    \    }\n    {\n        const int n=200000;\n        std::vector<std::vector<int>>\
    \ g(n);\n        for (int v=1;v<n;++v) g[v-1].push_back(v);\n        g.back().push_back(0);\n\
    \        assert(!enumerate_directed_simple_cycles(std::move(g),[&](auto path){\n\
    \            assert(path.size()==static_cast<std::size_t>(n));\n            return\
    \ false;\n        }));\n    }\n    {\n        const std::vector<FeedbackArcEdge>\
    \ e{ {0,0,std::numeric_limits<std::uint64_t>::max()} };\n        assert(minimum_feedback_arc_set(1,e).cost==std::numeric_limits<std::uint64_t>::max());\n\
    \    }\n}\n"
  dependsOn:
  - daily/graph/DirectedSimpleCycles.hpp
  - daily/graph/StronglyConnectedComponents.hpp
  - daily/graph/GomoryHuTree.hpp
  - daily/graph/MaxFlow.hpp
  - daily/tree/TreePathLift.hpp
  - daily/graph/MinimumFeedbackArcSet.hpp
  - daily/graph/OfflineDynamicBipartite.hpp
  - daily/tree/TreePathOrderStatistics.hpp
  isVerificationFile: false
  path: tests/daily_graph_cuts_paths_cycles.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_graph_cuts_paths_cycles.cpp
layout: document
redirect_from:
- /library/tests/daily_graph_cuts_paths_cycles.cpp
- /library/tests/daily_graph_cuts_paths_cycles.cpp.html
title: tests/daily_graph_cuts_paths_cycles.cpp
---
