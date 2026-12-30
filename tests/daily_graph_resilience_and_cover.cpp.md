---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/data-structure/RollbackUnionFind.hpp
    title: "\u5DFB\u304D\u623B\u3057\u4ED8\u304D Union-Find"
  - icon: ':warning:'
    path: daily/graph/BatchEdgeFailureConnectivity.hpp
    title: "\u8907\u6570\u8FBA\u3092\u540C\u6642\u306B\u9664\u3044\u305F\u9023\u7D50\
      \u6027"
  - icon: ':heavy_check_mark:'
    path: daily/graph/CanonicalShortestRoutes.hpp
    title: "\u56FA\u5B9A\u7D42\u70B9\u6700\u77ED\u8DEF\uFF08\u8DDD\u96E2\u30FB\u8FBA\
      \u6570\u30FB\u9802\u70B9\u5217\u30FB\u8FBA ID \u5217\u306E\u8F9E\u66F8\u9806\
      \uFF09"
  - icon: ':warning:'
    path: daily/graph/CriticalPathSchedule.hpp
    title: "\u5148\u884C\u5236\u7D04\u306E\u5DE5\u7A0B\u8A08\u753B\u3068\u30AF\u30EA\
      \u30C6\u30A3\u30AB\u30EB\u30D1\u30B9"
  - icon: ':heavy_check_mark:'
    path: daily/graph/TopologicalSort.hpp
    title: "\u30C8\u30DD\u30ED\u30B8\u30AB\u30EB\u9806\u5E8F\u3068\u6709\u5411\u9589\
      \u8DEF"
  - icon: ':warning:'
    path: daily/tree/CentroidDecomposition.hpp
    title: "\u91CD\u5FC3\u5206\u89E3\uFF08\u91CD\u5FC3\u6728\u30FB\u91CD\u5FC3\u7956\
      \u5148\u307E\u3067\u306E\u8DDD\u96E2\uFF09"
  - icon: ':warning:'
    path: daily/tree/NearestActiveTreeVertex.hpp
    title: "\u68EE\u4E0A\u306E\u6700\u5BC4\u308A\u6709\u52B9\u9802\u70B9"
  - icon: ':heavy_check_mark:'
    path: daily/tree/TreeDiameter.hpp
    title: "\u6728\u306E\u76F4\u5F84\u30FB\u5404\u9802\u70B9\u306E\u6700\u9060\u8DDD\
      \u96E2"
  - icon: ':warning:'
    path: daily/tree/TreeDiameterPartition.hpp
    title: "\u76F4\u5F84\u4E0A\u9650\u3092\u6E80\u305F\u3059\u6700\u5C11\u8FBA\u5207\
      \u65AD"
  - icon: ':heavy_check_mark:'
    path: daily/tree/TreePathLift.hpp
    title: "\u9759\u7684\u306A\u68EE\u306E\u7956\u5148\u30FB\u7D4C\u8DEF\u96C6\u7D04\
      \u30C0\u30D6\u30EA\u30F3\u30B0"
  - icon: ':warning:'
    path: daily/tree/TreeRadiusCover.hpp
    title: "\u68EE\u306E\u6307\u5B9A\u9802\u70B9\u3092\u8986\u3046\u6700\u5C11\u306E\
      \u4E2D\u5FC3"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/graph/BatchEdgeFailureConnectivity.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/BatchEdgeFailureConnectivity.hpp.html\n\
    #line 2 \"daily/data-structure/RollbackUnionFind.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/RollbackUnionFind.hpp.html\n\
    #include <cstddef>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n\nclass RollbackUnionFind {\n    struct Change { int\
    \ a, b, size_a, size_b; };\n    std::vector<int> parent_;\n    std::vector<Change>\
    \ history_;\n    int components_;\n\n    static std::size_t checked(int n) {\n\
    \        if (n < 0) throw std::invalid_argument(\"negative rollback DSU size\"\
    );\n        return std::size_t(n);\n    }\n\npublic:\n    explicit RollbackUnionFind(int\
    \ n) : parent_(checked(n), -1), components_(n) {}\n    int leader(int v) const\
    \ {\n        while (parent_.at(v) >= 0) v = parent_[v];\n        return v;\n \
    \   }\n    bool same(int a, int b) const { return leader(a) == leader(b); }\n\
    \    int size(int v) const { return -parent_[leader(v)]; }\n    int component_count()\
    \ const noexcept { return components_; }\n\n    bool merge(int a, int b) {\n \
    \       a = leader(a); b = leader(b);\n        if (a == b) return false;\n   \
    \     if (parent_[a] > parent_[b]) std::swap(a, b);\n        history_.push_back({a,\
    \ b, parent_[a], parent_[b]});\n        parent_[a] += parent_[b];\n        parent_[b]\
    \ = a;\n        --components_;\n        return true;\n    }\n    std::size_t snapshot()\
    \ const noexcept { return history_.size(); }\n    bool undo() {\n        if (history_.empty())\
    \ return false;\n        const auto [a, b, pa, pb] = history_.back();\n      \
    \  history_.pop_back();\n        parent_[a] = pa; parent_[b] = pb;\n        ++components_;\n\
    \        return true;\n    }\n    void rollback(std::size_t token) {\n       \
    \ if (token > snapshot()) throw std::out_of_range(\"rollback DSU depth\");\n \
    \       while (snapshot() > token) undo();\n    }\n};\n\n} // namespace eez::daily\n\
    #line 5 \"daily/graph/BatchEdgeFailureConnectivity.hpp\"\n#include <limits>\n\
    #include <span>\n#line 10 \"daily/graph/BatchEdgeFailureConnectivity.hpp\"\n\n\
    namespace eez::daily {\n\nstruct BatchEdgeFailureQuery { int a,b; std::vector<std::size_t>\
    \ removed_edges; };\nstruct BatchEdgeFailureAnswer { bool connected; int components,size_a,size_b;\
    \ };\n\n// Each query starts from the original undirected graph.\ninline std::vector<BatchEdgeFailureAnswer>\
    \ batch_edge_failure_connectivity(\n    int n,std::span<const std::pair<int,int>>\
    \ edges,std::span<const BatchEdgeFailureQuery> queries) {\n    using Size=std::size_t;\n\
    \    if (n<0) throw std::invalid_argument(\"negative edge-failure graph size\"\
    );\n    auto check=[&](int v) { if (v<0 || v>=n) throw std::out_of_range(\"batch\
    \ failure vertex\"); };\n    for (auto [u,v]:edges) { check(u);check(v); }\n \
    \   const Size q=queries.size();\n    if (!q) return {};\n    std::vector<std::vector<Size>>\
    \ absent(edges.size());\n    for (Size i=0;i<q;++i) {\n        check(queries[i].a);\
    \ check(queries[i].b);\n        for (Size e:queries[i].removed_edges) {\n    \
    \        auto& v=absent.at(e);\n            if (v.empty() || v.back()!=i) v.push_back(i);\n\
    \        }\n    }\n    Size base=1;\n    while (base<q) {\n        if (base>std::numeric_limits<Size>::max()/2)\
    \ throw std::length_error(\"too many failure queries\");\n        base*=2;\n \
    \   }\n    if (base>std::vector<std::vector<Size>>{}.max_size()/2) throw std::length_error(\"\
    too many failure queries\");\n    std::vector<std::vector<Size>> active(2*base);\n\
    \    RollbackUnionFind uf(n);\n    auto include=[&](Size l,Size r,Size edge) {\n\
    \        for (l+=base,r+=base;l<r;l/=2,r/=2) {\n            if (l&1) active[l++].push_back(edge);\n\
    \            if (r&1) active[--r].push_back(edge);\n        }\n    };\n    for\
    \ (Size i=0;i<edges.size();++i) {\n        const auto [u,v]=edges[i];\n      \
    \  if (u==v) continue;\n        if (absent[i].empty()) { uf.merge(u,v); continue;\
    \ }\n        Size begin=0;\n        for (Size time:absent[i]) { include(begin,time,i);\
    \ begin=time+1; }\n        include(begin,q,i);\n    }\n    std::vector<BatchEdgeFailureAnswer>\
    \ result(q);\n    auto solve=[&](auto&& self,Size node)->void {\n        const\
    \ auto saved=uf.snapshot();\n        for (Size e:active[node]) uf.merge(edges[e].first,edges[e].second);\n\
    \        if (node<base) { self(self,node*2); self(self,node*2+1); }\n        else\
    \ if (node-base<q) {\n            const Size i=node-base;\n            const int\
    \ a=queries[i].a,b=queries[i].b;\n            result[i]={uf.same(a,b),uf.component_count(),uf.size(a),uf.size(b)};\n\
    \        }\n        uf.rollback(saved);\n    };\n    solve(solve,1);\n    return\
    \ result;\n}\n}  // namespace eez::daily\n#line 2 \"daily/graph/CanonicalShortestRoutes.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/graph/CanonicalShortestRoutes.hpp.html\n\
    #line 4 \"daily/graph/CanonicalShortestRoutes.hpp\"\n#include <cstdint>\n#include\
    \ <functional>\n#line 7 \"daily/graph/CanonicalShortestRoutes.hpp\"\n#include\
    \ <optional>\n#include <queue>\n#line 11 \"daily/graph/CanonicalShortestRoutes.hpp\"\
    \n#include <tuple>\n#line 14 \"daily/graph/CanonicalShortestRoutes.hpp\"\n\nnamespace\
    \ eez::daily {\nstruct CanonicalRouteArc { int from,to; std::uint64_t weight;\
    \ };\nstruct CanonicalRouteMetric { std::uint64_t weight; int hops; };\nstruct\
    \ CanonicalRoute { CanonicalRouteMetric metric; std::vector<int> vertices; std::vector<std::size_t>\
    \ edges; };\n\nclass CanonicalShortestRoutes {\n    using Size=std::size_t;\n\
    \    using W=std::uint64_t;\n    using Pair=std::pair<W,int>;\n    static constexpr\
    \ Size nil=std::numeric_limits<Size>::max();\n    int target_;\n    std::vector<std::optional<Pair>>\
    \ dist_;\n    std::vector<Size> next_edge_;\n    std::vector<int> next_;\n   \
    \ void check(int v) const {\n        if (v<0 || static_cast<Size>(v)>=dist_.size())\
    \ throw std::out_of_range(\"route vertex\");\n    }\n\npublic:\n    CanonicalShortestRoutes(int\
    \ n,std::span<const CanonicalRouteArc> edges,int target):target_(target) {\n \
    \       if (n<0) throw std::invalid_argument(\"negative route size\");\n     \
    \   dist_.resize(n); next_edge_.assign(n,nil); next_.assign(n,-1);\n        check(target);\n\
    \        std::vector<std::vector<Size>> rev(n);\n        for (Size i=0;i<edges.size();++i)\
    \ {\n            check(edges[i].from); check(edges[i].to); rev[edges[i].to].push_back(i);\n\
    \        }\n        using Item=std::tuple<W,int,int>;\n        std::priority_queue<Item,std::vector<Item>,std::greater<Item>>\
    \ queue;\n        dist_[target]=Pair{0,0}; queue.emplace(0,0,target);\n      \
    \  while (!queue.empty()) {\n            const auto [d,k,v]=queue.top(); queue.pop();\n\
    \            if (*dist_[v]!=Pair{d,k}) continue;\n            for (Size i:rev[v])\
    \ {\n                const auto [u,w,c]=edges[i]; (void)w;\n                if\
    \ (c>std::numeric_limits<W>::max()-d) continue;\n                const Pair p{d+c,k+1};\n\
    \                if (!dist_[u] || p<*dist_[u]) { dist_[u]=p; queue.emplace(p.first,p.second,u);\
    \ }\n            }\n        }\n        for (Size i=0;i<edges.size();++i) {\n \
    \           const auto [u,v,w]=edges[i];\n            if (!dist_[u] || !dist_[v])\
    \ continue;\n            const auto [a,h]=*dist_[u]; const auto [b,k]=*dist_[v];\n\
    \            if (h!=k+1 || a<b || a-b!=w) continue;\n            if (next_[u]<0\
    \ || std::pair{v,i}<std::pair{next_[u],next_edge_[u]}) {\n                next_[u]=v;\
    \ next_edge_[u]=i;\n            }\n        }\n    }\n    std::optional<CanonicalRouteMetric>\
    \ metric(int source) const {\n        check(source);\n        if (!dist_[source])\
    \ return std::nullopt;\n        return CanonicalRouteMetric{dist_[source]->first,dist_[source]->second};\n\
    \    }\n    std::optional<CanonicalRoute> route(int source) const {\n        const\
    \ auto d=metric(source);\n        if (!d) return std::nullopt;\n        CanonicalRoute\
    \ result{*d,{source},{}};\n        while (source!=target_) {\n            result.edges.push_back(next_edge_[source]);\n\
    \            source=next_[source]; result.vertices.push_back(source);\n      \
    \  }\n        return result;\n    }\n};\n}  // namespace eez::daily\n#line 2 \"\
    daily/graph/CriticalPathSchedule.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/CriticalPathSchedule.hpp.html\n\
    #line 2 \"daily/graph/TopologicalSort.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/TopologicalSort.hpp.html\n\
    #include <algorithm>\n#line 8 \"daily/graph/TopologicalSort.hpp\"\n\nnamespace\
    \ eez::daily {\nstruct TopologicalOrder {\n    std::vector<int> order, cycle;\
    \ // cycle omits the repeated closing vertex\n    bool unique; // false if the\
    \ graph is cyclic\n    bool acyclic() const { return cycle.empty(); }\n};\n\n\
    inline TopologicalOrder topological_sort(const std::vector<std::vector<int>>&\
    \ g,\n                                         bool lexicographic = false) {\n\
    \    int n = static_cast<int>(g.size());\n    std::vector<std::size_t> deg(n);\n\
    \    for (const auto& row : g) for (int v : row) ++deg.at(v);\n    TopologicalOrder\
    \ r{ {}, {}, true };\n    auto kahn = [&](auto& q, auto top) {\n        for (int\
    \ v = 0; v < n; ++v) if (!deg[v]) q.push(v);\n        while (!q.empty()) {\n \
    \           r.unique &= q.size() == 1;\n            int v = top(q); q.pop(); r.order.push_back(v);\n\
    \            for (int w : g[v]) if (!--deg[w]) q.push(w);\n        }\n    };\n\
    \    if (lexicographic) {\n        std::priority_queue<int,std::vector<int>,std::greater<int>>\
    \ q;\n        kahn(q, [](auto& h){return h.top();});\n    } else {\n        std::queue<int>\
    \ q;\n        kahn(q, [](auto& h){return h.front();});\n    }\n    if (static_cast<int>(r.order.size())\
    \ != n) {\n        r.unique = false;\n        // Every remaining vertex has a\
    \ remaining predecessor. Follow them to a cycle.\n        std::vector<int> pred(n,\
    \ -1), seen(n, -1);\n        int v = -1;\n        for (int u = 0; u < n; ++u)\
    \ if (deg[u]) {\n            v = u;\n            for (int w : g[u]) if (deg[w])\
    \ pred[w] = u;\n        }\n        while (seen[v] < 0) {\n            seen[v]\
    \ = static_cast<int>(r.cycle.size());\n            r.cycle.push_back(v); v = pred[v];\n\
    \        }\n        r.cycle.erase(r.cycle.begin(), r.cycle.begin()+seen[v]);\n\
    \        std::reverse(r.cycle.begin(), r.cycle.end());\n    }\n    return r;\n\
    }\n} // namespace eez::daily\n#line 11 \"daily/graph/CriticalPathSchedule.hpp\"\
    \n\nnamespace eez::daily {\n\nstruct PrecedenceTask { std::uint64_t duration,release=0;\
    \ };\nstruct PrecedenceLag { int before,after; std::uint64_t lag=0; };\nstruct\
    \ CriticalSchedule {\n    std::uint64_t makespan;\n    std::vector<std::uint64_t>\
    \ earliest,latest,slack;\n    std::vector<int> critical_path;\n};\n\ninline CriticalSchedule\
    \ critical_path_schedule(std::span<const PrecedenceTask> tasks,\n            \
    \                                   std::span<const PrecedenceLag> edges) {\n\
    \    using W=std::uint64_t;\n    using Id=std::size_t;\n    if (tasks.size()>static_cast<Id>(std::numeric_limits<int>::max()))\n\
    \        throw std::length_error(\"too many precedence tasks\");\n    const int\
    \ n=static_cast<int>(tasks.size());\n    auto add=[](W a,W b) {\n        if (b>std::numeric_limits<W>::max()-a)\
    \ throw std::overflow_error(\"schedule time\");\n        return a+b;\n    };\n\
    \    std::vector<std::vector<int>> g(n);\n    std::vector<std::vector<Id>> arcs(n);\n\
    \    for (Id i=0;i<edges.size();++i) {\n        const auto [a,b,z]=edges[i]; (void)z;\n\
    \        if (a<0 || a>=n || b<0 || b>=n) throw std::out_of_range(\"precedence\
    \ task\");\n        g[a].push_back(b); arcs[a].push_back(i);\n    }\n    auto\
    \ topo=topological_sort(g);\n    if (!topo.acyclic()) throw std::invalid_argument(\"\
    cyclic precedence\");\n    CriticalSchedule out{0,std::vector<W>(n),std::vector<W>(n),std::vector<W>(n),{}};\n\
    \    std::vector<int> pred(n,-1);\n    for (int v=0;v<n;++v) out.earliest[v]=tasks[v].release;\n\
    \    int last=-1;\n    for (int u:topo.order) {\n        const W finish=add(out.earliest[u],tasks[u].duration);\n\
    \        if (last==-1 || finish>out.makespan) { out.makespan=finish; last=u; }\n\
    \        for (Id e:arcs[u]) {\n            const auto& edge=edges[e];\n      \
    \      const W start=add(finish,edge.lag);\n            if (start>out.earliest[edge.after])\
    \ { out.earliest[edge.after]=start; pred[edge.after]=u; }\n        }\n    }\n\
    \    for (auto i=topo.order.rbegin();i!=topo.order.rend();++i) {\n        const\
    \ int u=*i;\n        out.latest[u]=out.makespan-tasks[u].duration;\n        for\
    \ (Id e:arcs[u]) {\n            const auto& edge=edges[e];\n            out.latest[u]=std::min(out.latest[u],out.latest[edge.after]-edge.lag-tasks[u].duration);\n\
    \        }\n        out.slack[u]=out.latest[u]-out.earliest[u];\n    }\n    for\
    \ (int u=last;u!=-1;u=pred[u]) out.critical_path.push_back(u);\n    std::reverse(out.critical_path.begin(),out.critical_path.end());\n\
    \    return out;\n}\n}  // namespace eez::daily\n#line 2 \"daily/tree/TreeDiameterPartition.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/tree/TreeDiameterPartition.hpp.html\n\
    #line 2 \"daily/tree/TreeDiameter.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/tree/TreeDiameter.hpp.html\n\
    #line 10 \"daily/tree/TreeDiameter.hpp\"\n\nnamespace eez::daily {\n\nstruct TreeLengthEdge\
    \ { int u, v; std::int64_t length = 1; };\nstruct TreeDiameter {\n    std::int64_t\
    \ length = 0, radius = 0;\n    std::vector<int> path, centers;\n    std::vector<std::int64_t>\
    \ eccentricity;\n};\n\n// Nonnegative lengths. A zero-edge path is allowed; centers\
    \ are vertices.\ninline TreeDiameter tree_diameter(int n, std::span<const TreeLengthEdge>\
    \ edges) {\n    if (n < 0 || edges.size() != (n ? std::size_t(n - 1) : 0))\n \
    \       throw std::invalid_argument(\"expected a tree\");\n    if (!n) return\
    \ {};\n    std::vector<std::vector<std::pair<int, std::int64_t>>> adj(n);\n  \
    \  for (auto [u, v, w] : edges) {\n        if (u < 0 || u >= n || v < 0 || v >=\
    \ n) throw std::out_of_range(\"tree endpoint\");\n        if (w < 0) throw std::invalid_argument(\"\
    negative tree length\");\n        adj[u].push_back({v, w}); adj[v].push_back({u,\
    \ w});\n    }\n    std::vector<int> parent(n), order;\n    auto sweep = [&](int\
    \ s, std::vector<std::int64_t>& d) {\n        std::fill(parent.begin(), parent.end(),\
    \ -2);\n        parent[s] = -1; d[s] = 0; order.assign(1, s);\n        int far\
    \ = s;\n        for (std::size_t i = 0; i < order.size(); ++i) {\n           \
    \ int u = order[i];\n            if (d[u] > d[far]) far = u;\n            for\
    \ (auto [v, w] : adj[u]) if (parent[v] == -2) {\n                if (d[u] > std::numeric_limits<std::int64_t>::max()\
    \ - w)\n                    throw std::overflow_error(\"tree distance exceeds\
    \ int64\");\n                parent[v] = u; d[v] = d[u] + w; order.push_back(v);\n\
    \            }\n        }\n        if (int(order.size()) != n) throw std::invalid_argument(\"\
    tree disconnected\");\n        return far;\n    };\n    TreeDiameter ans;\n  \
    \  auto& da = ans.eccentricity;\n    da.resize(n);\n    int a = sweep(0, da),\
    \ b = sweep(a, da);\n    ans.length = da[b];\n    for (int u = b; u != -1; u =\
    \ parent[u]) ans.path.push_back(u);\n    std::reverse(ans.path.begin(), ans.path.end());\n\
    \    std::vector<std::int64_t> db(n);\n    sweep(b, db);\n    for (int u = 0;\
    \ u < n; ++u) da[u] = std::max(da[u], db[u]);\n    ans.radius = *std::min_element(da.begin(),\
    \ da.end());\n    for (int u = 0; u < n; ++u) if (da[u] == ans.radius) ans.centers.push_back(u);\n\
    \    return ans;\n}\n\n} // namespace eez::daily\n#line 11 \"daily/tree/TreeDiameterPartition.hpp\"\
    \n\nnamespace eez::daily {\n\nstruct DiameterPartition { int components; std::vector<std::size_t>\
    \ cut_edges; std::vector<int> component; };\n\n// Minimize the number of cuts\
    \ subject to the bound in each remaining component.\ninline DiameterPartition\
    \ partition_tree_diameter(\n    int n,std::span<const TreeLengthEdge> edges,std::int64_t\
    \ max_diameter) {\n    using Id=std::size_t;\n    using W=std::int64_t;\n    if\
    \ (n<0 || max_diameter<0) throw std::invalid_argument(\"negative diameter partition\
    \ parameter\");\n    std::vector<std::vector<Id>> adj(n);\n    for (Id i=0;i<edges.size();++i)\
    \ {\n        auto [u,v,w]=edges[i];\n        if (u<0 || u>=n || v<0 || v>=n) throw\
    \ std::out_of_range(\"diameter partition vertex\");\n        if (w<0) throw std::invalid_argument(\"\
    negative diameter edge length\");\n        adj[u].push_back(i); adj[v].push_back(i);\n\
    \    }\n    std::vector<int> parent(n,-2),order;\n    std::vector<Id> incoming(n,edges.size());\n\
    \    for (int r=0;r<n;++r) if (parent[r]==-2) {\n        auto start=order.size();\n\
    \        parent[r]=-1; order.push_back(r);\n        for (Id j=start;j<order.size();++j)\
    \ {\n            const int u=order[j];\n            for (Id e:adj[u]) if (e!=incoming[u])\
    \ {\n                const auto& edge=edges[e];\n                const int v=edge.u==u\
    \ ? edge.v : edge.u;\n                if (parent[v]!=-2) throw std::invalid_argument(\"\
    diameter partition requires forest\");\n                parent[v]=u; incoming[v]=e;\
    \ order.push_back(v);\n            }\n        }\n    }\n    std::vector<W> depth(n);\n\
    \    std::vector<bool> cut(edges.size());\n    std::vector<std::pair<W,Id>> branches;\n\
    \    for (Id i=order.size();i-->0;) {\n        const int u=order[i];\n       \
    \ branches.clear();\n        for (Id e:adj[u]) if (e!=incoming[u]) {\n       \
    \     const auto [a,b,w]=edges[e];\n            const int v=a==u ? b : a;\n  \
    \          if (w>max_diameter-depth[v]) cut[e]=true;\n            else branches.emplace_back(w+depth[v],e);\n\
    \        }\n        std::sort(branches.begin(),branches.end());\n        while\
    \ (branches.size()>=2 && branches.back().first>max_diameter-branches[branches.size()-2].first)\
    \ {\n            cut[branches.back().second]=true; branches.pop_back();\n    \
    \    }\n        if (!branches.empty()) depth[u]=branches.back().first;\n    }\n\
    \    DiameterPartition result{0,{},std::vector<int>(n)};\n    for (int u:order)\n\
    \        result.component[u]=parent[u]==-1 || cut[incoming[u]] ? result.components++\
    \ : result.component[parent[u]];\n    for (Id e=0;e<edges.size();++e) if (cut[e])\
    \ result.cut_edges.push_back(e);\n    return result;\n}\n}  // namespace eez::daily\n\
    #line 2 \"daily/tree/TreeRadiusCover.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/tree/TreeRadiusCover.hpp.html\n\
    #line 2 \"daily/tree/NearestActiveTreeVertex.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/tree/NearestActiveTreeVertex.hpp.html\n\
    #line 2 \"daily/tree/CentroidDecomposition.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/tree/CentroidDecomposition.hpp.html\n\
    #line 8 \"daily/tree/CentroidDecomposition.hpp\"\n\nnamespace eez::daily {\n\n\
    // Unweighted forest. dist[v][i] is the original-tree distance to the\n// centroid\
    \ ancestor at depth i (if distances were requested).\nstruct CentroidDecomposition\
    \ {\n    std::vector<int> parent, level;\n    std::vector<std::vector<int>> dist;\n\
    \n    CentroidDecomposition(int n, std::span<const std::pair<int,int>> edges,\n\
    \                          bool store_distances = false) {\n        if (n < 0\
    \ || edges.size() > (n ? std::size_t(n - 1) : 0))\n            throw std::invalid_argument(\"\
    expected a forest\");\n        std::vector<std::vector<int>> adj(n);\n       \
    \ for (auto [u, v] : edges) {\n            if (u < 0 || v < 0 || u >= n || v >=\
    \ n) throw std::out_of_range(\"forest endpoint\");\n            adj[u].push_back(v);\
    \ adj[v].push_back(u);\n        }\n        parent.assign(n, -1); level.assign(n,\
    \ -1);\n        if (store_distances) dist.resize(n);\n        std::vector<int>\
    \ tree_parent(n), sub(n), seen(n, -1), order;\n        std::vector<std::pair<int,int>>\
    \ todo;\n        int epoch = 0;\n        for (int root = 0; root < n; ++root)\
    \ if (level[root] < 0) {\n            todo.emplace_back(root, -1);\n         \
    \   while (!todo.empty()) {\n                auto [s, p] = todo.back(); todo.pop_back();\n\
    \                order.assign(1, s); tree_parent[s] = -1; seen[s] = epoch;\n \
    \               for (std::size_t k = 0; k < order.size(); ++k) {\n           \
    \         int u = order[k]; sub[u] = 1;\n                    for (int v : adj[u])\
    \ if (level[v] < 0 && v != tree_parent[u]) {\n                        if (seen[v]\
    \ == epoch) throw std::invalid_argument(\"forest has a cycle\");\n           \
    \             seen[v] = epoch; tree_parent[v] = u; order.push_back(v);\n     \
    \               }\n                }\n                ++epoch;\n             \
    \   const int count = int(order.size());\n                // Follow the only child\
    \ whose subtree exceeds half, if it exists.\n                int c = s;\n    \
    \            for (auto it = order.rbegin(); it != order.rend(); ++it) {\n    \
    \                int u = *it;\n                    if (tree_parent[u] >= 0) sub[tree_parent[u]]\
    \ += sub[u];\n                    if (sub[u] > count / 2 && c == s) c = u;\n \
    \               }\n                parent[c] = p; level[c] = p == -1 ? 0 : level[p]\
    \ + 1;\n                if (store_distances) {\n                    order.assign(1,\
    \ c); tree_parent[c] = -1; dist[c].push_back(0);\n                    for (std::size_t\
    \ k = 0; k < order.size(); ++k) {\n                        int u = order[k];\n\
    \                        for (int v : adj[u]) if (level[v] < 0 && v != tree_parent[u])\
    \ {\n                            tree_parent[v] = u; dist[v].push_back(dist[u].back()\
    \ + 1);\n                            order.push_back(v);\n                   \
    \     }\n                    }\n                }\n                for (int v\
    \ : adj[c]) if (level[v] < 0) todo.emplace_back(v, c);\n            }\n      \
    \  }\n    }\n};\n\n} // namespace eez::daily\n#line 7 \"daily/tree/NearestActiveTreeVertex.hpp\"\
    \n#include <set>\n#line 12 \"daily/tree/NearestActiveTreeVertex.hpp\"\n\nnamespace\
    \ eez::daily {\n\nstruct NearestActiveTreeHit { int vertex; std::int64_t distance;\
    \ };\n\nclass NearestActiveTreeVertex {\n    CentroidDecomposition tree_;\n  \
    \  std::vector<std::set<std::pair<int,int>>> available_;\n    std::vector<bool>\
    \ active_;\n\n    void check(int v) const {\n        if (v<0 || static_cast<std::size_t>(v)>=active_.size())\
    \ throw std::out_of_range(\"active tree vertex\");\n    }\n\npublic:\n    NearestActiveTreeVertex(int\
    \ n,std::span<const std::pair<int,int>> edges)\n        :tree_(n,edges,true),available_(n),active_(n)\
    \ {}\n    bool active(int v) const { check(v); return active_[v]; }\n    bool\
    \ set_active(int v,bool value=true) {\n        check(v);\n        if (active_[v]==value)\
    \ return false;\n        active_[v]=value;\n        for (int c=v;c!=-1;c=tree_.parent[c])\
    \ {\n            const std::pair key{tree_.dist[v][tree_.level[c]],v};\n     \
    \       if (value) available_[c].insert(key);\n            else available_[c].erase(key);\n\
    \        }\n        return true;\n    }\n    std::optional<NearestActiveTreeHit>\
    \ nearest(int v) const {\n        check(v);\n        std::optional<std::pair<std::int64_t,int>>\
    \ best;\n        for (int c=v;c!=-1;c=tree_.parent[c]) if (!available_[c].empty())\
    \ {\n            const auto [d,w]=*available_[c].begin();\n            const std::pair\
    \ candidate{std::int64_t(d)+tree_.dist[v][tree_.level[c]],w};\n            if\
    \ (!best || candidate<*best) best=candidate;\n        }\n        if (!best) return\
    \ std::nullopt;\n        return NearestActiveTreeHit{best->second,best->first};\n\
    \    }\n};\n}  // namespace eez::daily\n#line 2 \"daily/tree/TreePathLift.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/tree/TreePathLift.hpp.html\n#line\
    \ 4 \"daily/tree/TreePathLift.hpp\"\n#include <bit>\n#line 11 \"daily/tree/TreePathLift.hpp\"\
    \n\nnamespace eez::daily {\n\n// Binary lifting with an independently labelled\
    \ value in each edge direction.\ntemplate<class T,class Op>\nclass TreePathLift\
    \ {\npublic:\n    struct Edge { int a,b; T a_to_b,b_to_a; };\n\nprivate:\n   \
    \ T one_;\n    Op op_;\n    std::vector<int> component_,depth_;\n    std::vector<std::vector<int>>\
    \ up_;\n    std::vector<std::vector<T>> asc_,desc_;\n\n    void check(int v) const\
    \ {\n        if (v<0 || std::size_t(v)>=depth_.size()) throw std::out_of_range(\"\
    tree lifting vertex\");\n    }\n\npublic:\n    TreePathLift(int n,std::span<const\
    \ Edge> edges,T one,Op op,std::span<const int> preferred_roots={})\n        :one_(std::move(one)),op_(std::move(op))\
    \ {\n        using Id=std::size_t;\n        if (n<0) throw std::invalid_argument(\"\
    negative forest size\");\n        const auto levels=std::max(1,int(std::bit_width(static_cast<unsigned>(n))));\n\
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
    #line 11 \"daily/tree/TreeRadiusCover.hpp\"\n\nnamespace eez::daily {\n\nstruct\
    \ TreeRadiusCoverResult { std::vector<int> centers,separated; };\n\ninline TreeRadiusCoverResult\
    \ cover_tree_terminals(\n    int n,std::span<const std::pair<int,int>> edges,\n\
    \    std::span<const int> terminals,std::int64_t radius) {\n    if (radius<0)\
    \ throw std::invalid_argument(\"negative tree cover radius\");\n    auto unit=[](char,char){return\
    \ char(0);};\n    using Lift=TreePathLift<char,decltype(unit)>;\n    std::vector<Lift::Edge>\
    \ lift_edges;\n    for (auto [a,b]:edges) lift_edges.push_back({a,b,0,0});\n \
    \   const Lift tree(n,lift_edges,0,unit);\n    NearestActiveTreeVertex nearest(n,edges);\n\
    \    std::vector<std::pair<int,int>> sorted;\n    for (int v:terminals) sorted.emplace_back(-tree.depth(v),v);\n\
    \    std::sort(sorted.begin(),sorted.end());\n    TreeRadiusCoverResult out;\n\
    \    for (auto [d,v]:sorted) {\n        const auto c=nearest.nearest(v);\n   \
    \     if (c && c->distance<=radius) continue;\n        const int a=tree.ancestor(v,static_cast<int>(std::min<std::int64_t>(-d,radius)));\n\
    \        nearest.set_active(a);\n        out.centers.push_back(a); out.separated.push_back(v);\n\
    \    }\n    return out;\n}\n}  // namespace eez::daily\n#line 8 \"tests/daily_graph_resilience_and_cover.cpp\"\
    \n#include <cassert>\n#line 10 \"tests/daily_graph_resilience_and_cover.cpp\"\n\
    #include <numeric>\n#include <random>\n#line 13 \"tests/daily_graph_resilience_and_cover.cpp\"\
    \nusing namespace eez::daily;\nusing P=std::pair<int,int>;\nusing W=std::uint64_t;\n\
    \nint main() {\n    std::mt19937 rng(2017578);\n    auto r=[&](int n) { return\
    \ int(rng()%unsigned(n)); };\n    for (int rep=0;rep<1350;++rep) {\n        const\
    \ int n=1+r(18),m=1+r(31);\n        std::vector<P> e;\n        for (int i=0;i<m;++i)\
    \ e.emplace_back(r(n),r(n));\n        std::vector<BatchEdgeFailureQuery> qs;\n\
    \        for (int i=0;i<45;++i) {\n            BatchEdgeFailureQuery q{r(n),r(n),{}};\n\
    \            for (int k=r(m+1);k--; ) q.removed_edges.push_back(r(m));\n     \
    \       qs.push_back(std::move(q));\n        }\n        const auto got=batch_edge_failure_connectivity(n,e,qs);\n\
    \        for (std::size_t i=0;i<qs.size();++i) {\n            const auto& [a,b,removed]=qs[i];\n\
    \            std::vector<bool> omit(m);\n            for (auto id:removed) omit[id]=true;\n\
    \            std::vector<int> id(n),size(n);\n            std::iota(id.begin(),id.end(),0);\n\
    \            int components=n;\n            for (int j=0;j<m;++j) if (!omit[j])\
    \ {\n                const auto [u,v]=e[j]; const int x=id[u],y=id[v];\n     \
    \           if (x!=y) { --components; for (int& k:id) if (k==x) k=y; }\n     \
    \       }\n            for (int u:id) ++size[u];\n            const auto x=got[i];\n\
    \            assert(x.connected==(id[a]==id[b]) && x.components==components &&\
    \ x.size_a==size[id[a]] && x.size_b==size[id[b]]);\n        }\n    }\n    for\
    \ (int rep=0;rep<1350;++rep) {\n        const int n=1+r(8),target=r(n);\n    \
    \    std::vector<CanonicalRouteArc> e;\n        for (int m=r(25);m--;) e.push_back({r(n),r(n),std::uint64_t(r(12))});\n\
    \        CanonicalShortestRoutes index(n,e,target);\n        for (int s=0;s<n;++s)\
    \ {\n            using Key=std::tuple<W,int,std::vector<int>,std::vector<std::size_t>>;\n\
    \            std::optional<Key> expect;\n            std::vector<int> seq{s};std::vector<std::size_t>\
    \ ids;\n            auto dfs=[&](auto&& self,int v,int mask,W weight)->void {\n\
    \                if (v==target) {\n                    Key x{weight,int(ids.size()),seq,ids};\n\
    \                    if (!expect || x<*expect) expect=std::move(x);\n        \
    \            return;\n                }\n                for (std::size_t i=0;i<e.size();++i)\
    \ if (e[i].from==v && !(mask&(1<<e[i].to))) {\n                    seq.push_back(e[i].to);ids.push_back(i);\n\
    \                    self(self,e[i].to,mask|(1<<e[i].to),weight+e[i].weight);\n\
    \                    ids.pop_back();seq.pop_back();\n                }\n     \
    \       };\n            dfs(dfs,s,1<<s,0);\n            const auto got=index.route(s);\n\
    \            assert(bool(got)==bool(expect));\n            if (got) assert((Key{got->metric.weight,got->metric.hops,got->vertices,got->edges}==*expect));\n\
    \        }\n    }\n    {\n        constexpr auto max=std::numeric_limits<W>::max();\n\
    \        const std::vector<CanonicalRouteArc> e{ {0,1,max},{1,2,1},{0,2,max} };\n\
    \        const CanonicalShortestRoutes index(3,e,2);\n        assert(index.metric(0)->weight==max\
    \ && index.metric(0)->hops==1);\n    }\n    for (int rep=0;rep<1450;++rep) {\n\
    \        const int n=1+r(10);\n        std::vector<P> e;\n        std::vector<TreeLengthEdge>\
    \ weighted;\n        std::vector<int> terminal;\n        for (int i=0;i<n;++i)\
    \ {\n            if (i && r(6)) { const int v=r(i); e.emplace_back(i,v);weighted.push_back({i,v,r(8)});\
    \ }\n            if (r(4)) terminal.push_back(i);\n        }\n        std::vector<std::vector<int>>\
    \ d(n,std::vector<int>(n,1000000));\n        for (int i=0;i<n;++i) d[i][i]=0;\n\
    \        for (auto [a,b]:e) d[a][b]=d[b][a]=1;\n        for (int k=0;k<n;++k)\
    \ for (int i=0;i<n;++i) for (int j=0;j<n;++j) d[i][j]=std::min(d[i][j],d[i][k]+d[k][j]);\n\
    \        const int radius=r(n+1);\n        const auto got=cover_tree_terminals(n,e,terminal,radius);\n\
    \        int best=n;\n        for (unsigned s=0;s<(1u<<n);++s) {\n           \
    \ bool valid=true;\n            for (int v:terminal) {\n                bool hit=false;\n\
    \                for (int u=0;u<n;++u) if ((s&(1u<<u)) && d[u][v]<=radius) hit=true;\n\
    \                valid&=hit;\n            }\n            if (valid) best=std::min(best,std::popcount(s));\n\
    \        }\n        assert(int(got.centers.size())==best && got.separated.size()==got.centers.size());\n\
    \        for (int v:terminal) {\n            bool hit=false; for (int c:got.centers)\
    \ if (d[c][v]<=radius) hit=true;\n            assert(hit);\n        }\n      \
    \  for (int u:got.separated) for (int v:got.separated) if (u!=v) assert(d[u][v]>2*radius);\n\
    \        const int bound=r(22),m=int(weighted.size());\n        auto diameter_ok=[&](unsigned\
    \ mask,const auto* parts) {\n            std::vector<std::vector<int>> dd(n,std::vector<int>(n,1000000));\n\
    \            for (int i=0;i<n;++i) dd[i][i]=0;\n            for (int j=0;j<m;++j)\
    \ if (!(mask&(1u<<j))) {\n                const auto [u,v,w]=weighted[j];dd[u][v]=dd[v][u]=static_cast<int>(w);\n\
    \            }\n            for (int k=0;k<n;++k) for (int u=0;u<n;++u) for (int\
    \ v=0;v<n;++v) dd[u][v]=std::min(dd[u][v],dd[u][k]+dd[k][v]);\n            bool\
    \ ok=true;\n            for (int u=0;u<n;++u) for (int v=0;v<n;++v) {\n      \
    \          if (parts) assert(((*parts)[u]==(*parts)[v])==(dd[u][v]<1000000));\n\
    \                if (dd[u][v]<1000000 && dd[u][v]>bound) ok=false;\n         \
    \   }\n            return ok;\n        };\n        int optimum=m;\n        for\
    \ (unsigned mask=0;mask<(1u<<m);++mask)\n            if (std::popcount(mask)<optimum\
    \ && diameter_ok(mask,static_cast<std::vector<int>*>(nullptr)))\n            \
    \    optimum=std::popcount(mask);\n        const auto parts=partition_tree_diameter(n,weighted,bound);\n\
    \        assert(int(parts.cut_edges.size())==optimum && parts.components==n-m+optimum);\n\
    \        unsigned mask=0;\n        for (auto x:parts.cut_edges) mask|=1u<<x;\n\
    \        assert(diameter_ok(mask,&parts.component));\n    }\n    {\n        constexpr\
    \ auto max=std::numeric_limits<std::int64_t>::max();\n        const std::vector<TreeLengthEdge>\
    \ e{ {0,1,max},{1,2,max} };\n        assert(partition_tree_diameter(3,e,max).cut_edges.size()==1);\n\
    \    }\n    for (int rep=0;rep<1500;++rep) {\n        const int n=1+r(10);\n \
    \       std::vector<int> perm(n);\n        std::iota(perm.begin(),perm.end(),0);std::shuffle(perm.begin(),perm.end(),rng);\n\
    \        std::vector<PrecedenceTask> tasks(n);\n        for (auto& t:tasks) t={W(r(8)),W(r(6))};\n\
    \        std::vector<PrecedenceLag> e;\n        for (int a=0;a<n;++a) for (int\
    \ b=a+1;b<n;++b) if (r(3)==0)\n            e.push_back({perm[a],perm[b],W(r(8))});\n\
    \        auto brute=[&](int delayed,W release) {\n            std::vector<W> start;\n\
    \            for (auto task:tasks) start.push_back(task.release);\n          \
    \  if (delayed>=0) start[delayed]=std::max(start[delayed],release);\n        \
    \    for (int step=0;step<n;++step)\n                for (auto [a,b,z]:e) start[b]=std::max(start[b],start[a]+tasks[a].duration+z);\n\
    \            W time=0;\n            for (int i=0;i<n;++i) time=std::max(time,start[i]+tasks[i].duration);\n\
    \            return std::pair{start,time};\n        };\n        const auto [start,finish]=brute(-1,0);\n\
    \        const auto got=critical_path_schedule(tasks,e);\n        assert(got.earliest==start\
    \ && got.makespan==finish);\n        for (int i=0;i<n;++i) {\n            assert(got.latest[i]>=got.earliest[i]\
    \ && got.slack[i]==got.latest[i]-got.earliest[i]);\n            assert(brute(i,got.latest[i]).second==finish\
    \ && brute(i,got.latest[i]+1).second>finish);\n        }\n        assert(!got.critical_path.empty());\n\
    \        const auto& p=got.critical_path;\n        assert(got.earliest[p.front()]==tasks[p.front()].release);\n\
    \        assert(got.earliest[p.back()]+tasks[p.back()].duration==finish);\n  \
    \      for (std::size_t i=1;i<p.size();++i) {\n            bool found=false;\n\
    \            for (auto [a,b,z]:e) if (a==p[i-1] && b==p[i] && got.earliest[a]+tasks[a].duration+z==got.earliest[b])\
    \ found=true;\n            assert(found);\n        }\n    }\n}\n"
  code: "#include \"../daily/graph/BatchEdgeFailureConnectivity.hpp\"\n#include \"\
    ../daily/graph/CanonicalShortestRoutes.hpp\"\n#include \"../daily/graph/CriticalPathSchedule.hpp\"\
    \n#include \"../daily/tree/TreeDiameterPartition.hpp\"\n#include \"../daily/tree/TreeRadiusCover.hpp\"\
    \n#include <algorithm>\n#include <bit>\n#include <cassert>\n#include <limits>\n\
    #include <numeric>\n#include <random>\n#include <tuple>\nusing namespace eez::daily;\n\
    using P=std::pair<int,int>;\nusing W=std::uint64_t;\n\nint main() {\n    std::mt19937\
    \ rng(2017578);\n    auto r=[&](int n) { return int(rng()%unsigned(n)); };\n \
    \   for (int rep=0;rep<1350;++rep) {\n        const int n=1+r(18),m=1+r(31);\n\
    \        std::vector<P> e;\n        for (int i=0;i<m;++i) e.emplace_back(r(n),r(n));\n\
    \        std::vector<BatchEdgeFailureQuery> qs;\n        for (int i=0;i<45;++i)\
    \ {\n            BatchEdgeFailureQuery q{r(n),r(n),{}};\n            for (int\
    \ k=r(m+1);k--; ) q.removed_edges.push_back(r(m));\n            qs.push_back(std::move(q));\n\
    \        }\n        const auto got=batch_edge_failure_connectivity(n,e,qs);\n\
    \        for (std::size_t i=0;i<qs.size();++i) {\n            const auto& [a,b,removed]=qs[i];\n\
    \            std::vector<bool> omit(m);\n            for (auto id:removed) omit[id]=true;\n\
    \            std::vector<int> id(n),size(n);\n            std::iota(id.begin(),id.end(),0);\n\
    \            int components=n;\n            for (int j=0;j<m;++j) if (!omit[j])\
    \ {\n                const auto [u,v]=e[j]; const int x=id[u],y=id[v];\n     \
    \           if (x!=y) { --components; for (int& k:id) if (k==x) k=y; }\n     \
    \       }\n            for (int u:id) ++size[u];\n            const auto x=got[i];\n\
    \            assert(x.connected==(id[a]==id[b]) && x.components==components &&\
    \ x.size_a==size[id[a]] && x.size_b==size[id[b]]);\n        }\n    }\n    for\
    \ (int rep=0;rep<1350;++rep) {\n        const int n=1+r(8),target=r(n);\n    \
    \    std::vector<CanonicalRouteArc> e;\n        for (int m=r(25);m--;) e.push_back({r(n),r(n),std::uint64_t(r(12))});\n\
    \        CanonicalShortestRoutes index(n,e,target);\n        for (int s=0;s<n;++s)\
    \ {\n            using Key=std::tuple<W,int,std::vector<int>,std::vector<std::size_t>>;\n\
    \            std::optional<Key> expect;\n            std::vector<int> seq{s};std::vector<std::size_t>\
    \ ids;\n            auto dfs=[&](auto&& self,int v,int mask,W weight)->void {\n\
    \                if (v==target) {\n                    Key x{weight,int(ids.size()),seq,ids};\n\
    \                    if (!expect || x<*expect) expect=std::move(x);\n        \
    \            return;\n                }\n                for (std::size_t i=0;i<e.size();++i)\
    \ if (e[i].from==v && !(mask&(1<<e[i].to))) {\n                    seq.push_back(e[i].to);ids.push_back(i);\n\
    \                    self(self,e[i].to,mask|(1<<e[i].to),weight+e[i].weight);\n\
    \                    ids.pop_back();seq.pop_back();\n                }\n     \
    \       };\n            dfs(dfs,s,1<<s,0);\n            const auto got=index.route(s);\n\
    \            assert(bool(got)==bool(expect));\n            if (got) assert((Key{got->metric.weight,got->metric.hops,got->vertices,got->edges}==*expect));\n\
    \        }\n    }\n    {\n        constexpr auto max=std::numeric_limits<W>::max();\n\
    \        const std::vector<CanonicalRouteArc> e{ {0,1,max},{1,2,1},{0,2,max} };\n\
    \        const CanonicalShortestRoutes index(3,e,2);\n        assert(index.metric(0)->weight==max\
    \ && index.metric(0)->hops==1);\n    }\n    for (int rep=0;rep<1450;++rep) {\n\
    \        const int n=1+r(10);\n        std::vector<P> e;\n        std::vector<TreeLengthEdge>\
    \ weighted;\n        std::vector<int> terminal;\n        for (int i=0;i<n;++i)\
    \ {\n            if (i && r(6)) { const int v=r(i); e.emplace_back(i,v);weighted.push_back({i,v,r(8)});\
    \ }\n            if (r(4)) terminal.push_back(i);\n        }\n        std::vector<std::vector<int>>\
    \ d(n,std::vector<int>(n,1000000));\n        for (int i=0;i<n;++i) d[i][i]=0;\n\
    \        for (auto [a,b]:e) d[a][b]=d[b][a]=1;\n        for (int k=0;k<n;++k)\
    \ for (int i=0;i<n;++i) for (int j=0;j<n;++j) d[i][j]=std::min(d[i][j],d[i][k]+d[k][j]);\n\
    \        const int radius=r(n+1);\n        const auto got=cover_tree_terminals(n,e,terminal,radius);\n\
    \        int best=n;\n        for (unsigned s=0;s<(1u<<n);++s) {\n           \
    \ bool valid=true;\n            for (int v:terminal) {\n                bool hit=false;\n\
    \                for (int u=0;u<n;++u) if ((s&(1u<<u)) && d[u][v]<=radius) hit=true;\n\
    \                valid&=hit;\n            }\n            if (valid) best=std::min(best,std::popcount(s));\n\
    \        }\n        assert(int(got.centers.size())==best && got.separated.size()==got.centers.size());\n\
    \        for (int v:terminal) {\n            bool hit=false; for (int c:got.centers)\
    \ if (d[c][v]<=radius) hit=true;\n            assert(hit);\n        }\n      \
    \  for (int u:got.separated) for (int v:got.separated) if (u!=v) assert(d[u][v]>2*radius);\n\
    \        const int bound=r(22),m=int(weighted.size());\n        auto diameter_ok=[&](unsigned\
    \ mask,const auto* parts) {\n            std::vector<std::vector<int>> dd(n,std::vector<int>(n,1000000));\n\
    \            for (int i=0;i<n;++i) dd[i][i]=0;\n            for (int j=0;j<m;++j)\
    \ if (!(mask&(1u<<j))) {\n                const auto [u,v,w]=weighted[j];dd[u][v]=dd[v][u]=static_cast<int>(w);\n\
    \            }\n            for (int k=0;k<n;++k) for (int u=0;u<n;++u) for (int\
    \ v=0;v<n;++v) dd[u][v]=std::min(dd[u][v],dd[u][k]+dd[k][v]);\n            bool\
    \ ok=true;\n            for (int u=0;u<n;++u) for (int v=0;v<n;++v) {\n      \
    \          if (parts) assert(((*parts)[u]==(*parts)[v])==(dd[u][v]<1000000));\n\
    \                if (dd[u][v]<1000000 && dd[u][v]>bound) ok=false;\n         \
    \   }\n            return ok;\n        };\n        int optimum=m;\n        for\
    \ (unsigned mask=0;mask<(1u<<m);++mask)\n            if (std::popcount(mask)<optimum\
    \ && diameter_ok(mask,static_cast<std::vector<int>*>(nullptr)))\n            \
    \    optimum=std::popcount(mask);\n        const auto parts=partition_tree_diameter(n,weighted,bound);\n\
    \        assert(int(parts.cut_edges.size())==optimum && parts.components==n-m+optimum);\n\
    \        unsigned mask=0;\n        for (auto x:parts.cut_edges) mask|=1u<<x;\n\
    \        assert(diameter_ok(mask,&parts.component));\n    }\n    {\n        constexpr\
    \ auto max=std::numeric_limits<std::int64_t>::max();\n        const std::vector<TreeLengthEdge>\
    \ e{ {0,1,max},{1,2,max} };\n        assert(partition_tree_diameter(3,e,max).cut_edges.size()==1);\n\
    \    }\n    for (int rep=0;rep<1500;++rep) {\n        const int n=1+r(10);\n \
    \       std::vector<int> perm(n);\n        std::iota(perm.begin(),perm.end(),0);std::shuffle(perm.begin(),perm.end(),rng);\n\
    \        std::vector<PrecedenceTask> tasks(n);\n        for (auto& t:tasks) t={W(r(8)),W(r(6))};\n\
    \        std::vector<PrecedenceLag> e;\n        for (int a=0;a<n;++a) for (int\
    \ b=a+1;b<n;++b) if (r(3)==0)\n            e.push_back({perm[a],perm[b],W(r(8))});\n\
    \        auto brute=[&](int delayed,W release) {\n            std::vector<W> start;\n\
    \            for (auto task:tasks) start.push_back(task.release);\n          \
    \  if (delayed>=0) start[delayed]=std::max(start[delayed],release);\n        \
    \    for (int step=0;step<n;++step)\n                for (auto [a,b,z]:e) start[b]=std::max(start[b],start[a]+tasks[a].duration+z);\n\
    \            W time=0;\n            for (int i=0;i<n;++i) time=std::max(time,start[i]+tasks[i].duration);\n\
    \            return std::pair{start,time};\n        };\n        const auto [start,finish]=brute(-1,0);\n\
    \        const auto got=critical_path_schedule(tasks,e);\n        assert(got.earliest==start\
    \ && got.makespan==finish);\n        for (int i=0;i<n;++i) {\n            assert(got.latest[i]>=got.earliest[i]\
    \ && got.slack[i]==got.latest[i]-got.earliest[i]);\n            assert(brute(i,got.latest[i]).second==finish\
    \ && brute(i,got.latest[i]+1).second>finish);\n        }\n        assert(!got.critical_path.empty());\n\
    \        const auto& p=got.critical_path;\n        assert(got.earliest[p.front()]==tasks[p.front()].release);\n\
    \        assert(got.earliest[p.back()]+tasks[p.back()].duration==finish);\n  \
    \      for (std::size_t i=1;i<p.size();++i) {\n            bool found=false;\n\
    \            for (auto [a,b,z]:e) if (a==p[i-1] && b==p[i] && got.earliest[a]+tasks[a].duration+z==got.earliest[b])\
    \ found=true;\n            assert(found);\n        }\n    }\n}\n"
  dependsOn:
  - daily/graph/BatchEdgeFailureConnectivity.hpp
  - daily/data-structure/RollbackUnionFind.hpp
  - daily/graph/CanonicalShortestRoutes.hpp
  - daily/graph/CriticalPathSchedule.hpp
  - daily/graph/TopologicalSort.hpp
  - daily/tree/TreeDiameterPartition.hpp
  - daily/tree/TreeDiameter.hpp
  - daily/tree/TreeRadiusCover.hpp
  - daily/tree/NearestActiveTreeVertex.hpp
  - daily/tree/CentroidDecomposition.hpp
  - daily/tree/TreePathLift.hpp
  isVerificationFile: false
  path: tests/daily_graph_resilience_and_cover.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_graph_resilience_and_cover.cpp
layout: document
redirect_from:
- /library/tests/daily_graph_resilience_and_cover.cpp
- /library/tests/daily_graph_resilience_and_cover.cpp.html
title: tests/daily_graph_resilience_and_cover.cpp
---
