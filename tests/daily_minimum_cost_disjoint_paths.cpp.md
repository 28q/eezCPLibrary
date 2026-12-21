---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/graph/DisjointDirectedPaths.hpp
    title: "\u8FBA\u7D20\u30FB\u5185\u90E8\u9802\u70B9\u7D20\u306A\u6709\u5411\u30D1\
      \u30B9\u306E\u6700\u5927\u96C6\u5408"
  - icon: ':heavy_check_mark:'
    path: daily/graph/MaxFlow.hpp
    title: "\u6700\u5927\u6D41\u30FB\u6700\u5C0F\u30AB\u30C3\u30C8"
  - icon: ':warning:'
    path: daily/graph/MinCostFlow.hpp
    title: "\u6700\u5C0F\u8CBB\u7528\u6D41\u30FB\u8CBB\u7528\u306E\u6298\u308C\u7DDA"
  - icon: ':warning:'
    path: daily/graph/MinimumCostDisjointPaths.hpp
    title: "\u6307\u5B9A\u672C\u6570\u306E\u8FBA\u7D20\u30FB\u5185\u90E8\u9802\u70B9\
      \u7D20\u30D1\u30B9\u306E\u6700\u5C0F\u8CBB\u7528 (MinimumCostDisjointPaths)"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/graph/MinimumCostDisjointPaths.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/MinimumCostDisjointPaths.hpp.html\n\
    #line 2 \"daily/graph/DisjointDirectedPaths.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/DisjointDirectedPaths.hpp.html\n\
    #line 2 \"daily/graph/MaxFlow.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/MaxFlow.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <limits>\n#include <queue>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\n\n// Dinic's\
    \ algorithm with an explicit DFS stack.\nclass MaxFlow {\n    struct Arc { int\
    \ to; long long cap; };\n    std::vector<std::vector<std::size_t>> adj_;\n   \
    \ std::vector<Arc> arcs_;\n\n    void check(int v) const {\n        if (v < 0\
    \ || static_cast<std::size_t>(v) >= adj_.size())\n            throw std::out_of_range(\"\
    max-flow vertex\");\n    }\n\npublic:\n    struct Edge { int from, to; long long\
    \ capacity, flow; };\n\n    explicit MaxFlow(int n) {\n        if (n < 0) throw\
    \ std::invalid_argument(\"negative graph size\");\n        adj_.resize(n);\n \
    \   }\n\n    std::size_t add_edge(int u, int v, long long cap) {\n        check(u);\
    \ check(v);\n        if (cap < 0) throw std::invalid_argument(\"negative capacity\"\
    );\n        const auto i = arcs_.size();\n        adj_[u].push_back(i); adj_[v].push_back(i\
    \ + 1);\n        arcs_.push_back({v, cap}); arcs_.push_back({u, 0});\n       \
    \ return i / 2;\n    }\n\n    std::size_t edge_count() const { return arcs_.size()\
    \ / 2; }\n    Edge edge(std::size_t i) const {\n        if (i >= edge_count())\
    \ throw std::out_of_range(\"max-flow edge\");\n        const auto &a = arcs_[2\
    \ * i], &b = arcs_[2 * i + 1];\n        return {b.to, a.to, a.cap + b.cap, b.cap};\n\
    \    }\n\n    // Returns the additional flow, up to limit, in the current residual\
    \ network.\n    long long flow(int s, int t, long long limit = std::numeric_limits<long\
    \ long>::max()) {\n        check(s); check(t);\n        if (s == t || limit <\
    \ 0) throw std::invalid_argument(\"invalid max-flow terminals or limit\");\n \
    \       std::vector<int> level(adj_.size());\n        std::vector<std::size_t>\
    \ next(adj_.size()), path;\n        std::vector<long long> cap;\n        long\
    \ long sent = 0;\n        while (sent < limit) {\n            std::fill(level.begin(),\
    \ level.end(), -1);\n            std::queue<int> q;\n            q.push(s); level[s]\
    \ = 0;\n            while (!q.empty()) {\n                const int u = q.front();\
    \ q.pop();\n                for (auto i : adj_[u]) {\n                    auto\
    \ [v, c] = arcs_[i];\n                    if (c > 0 && level[v] == -1) {\n   \
    \                     level[v] = level[u] + 1;\n                        q.push(v);\n\
    \                    }\n                }\n            }\n            if (level[t]\
    \ == -1) break;\n            std::fill(next.begin(), next.end(), 0);\n       \
    \     while (sent < limit) {\n                path.clear(); cap.clear(); cap.push_back(limit\
    \ - sent);\n                int u = s;\n                while (u != t) {\n   \
    \                 auto& p = next[u];\n                    while (p < adj_[u].size())\
    \ {\n                        auto [v, c] = arcs_[adj_[u][p]];\n              \
    \          if (c > 0 && level[v] == level[u] + 1) break;\n                   \
    \     ++p;\n                    }\n                    if (p == adj_[u].size())\
    \ {\n                        if (path.empty()) break;\n                      \
    \  u = arcs_[path.back() ^ 1].to;\n                        path.pop_back(); cap.pop_back();\n\
    \                        ++next[u];\n                    } else {\n          \
    \              auto i = adj_[u][p];\n                        path.push_back(i);\n\
    \                        cap.push_back(std::min(cap.back(), arcs_[i].cap));\n\
    \                        u = arcs_[i].to;\n                    }\n           \
    \     }\n                if (u != t) break;\n                const auto f = cap.back();\n\
    \                for (auto i : path) {\n                    arcs_[i].cap -= f;\n\
    \                    arcs_[i ^ 1].cap += f;\n                }\n             \
    \   sent += f;\n            }\n        }\n        return sent;\n    }\n\n    //\
    \ Source-side reachability in the current residual graph.\n    std::vector<bool>\
    \ min_cut(int s) const {\n        check(s);\n        std::vector<bool> reachable(adj_.size());\n\
    \        std::queue<int> q;\n        q.push(s); reachable[s] = true;\n       \
    \ while (!q.empty()) {\n            int u = q.front(); q.pop();\n            for\
    \ (auto i : adj_[u]) {\n                auto [v, c] = arcs_[i];\n            \
    \    if (c > 0 && !reachable[v]) {\n                    reachable[v] = true;\n\
    \                    q.push(v);\n                }\n            }\n        }\n\
    \        return reachable;\n    }\n};\n\n} // namespace eez::daily\n#line 6 \"\
    daily/graph/DisjointDirectedPaths.hpp\"\n#include <span>\n#line 8 \"daily/graph/DisjointDirectedPaths.hpp\"\
    \n#include <utility>\n#line 10 \"daily/graph/DisjointDirectedPaths.hpp\"\n\nnamespace\
    \ eez::daily {\nenum class PathDisjointness { edge, internal_vertex };\nstruct\
    \ DisjointPath { std::vector<int> vertices; std::vector<std::size_t> edge_ids;\
    \ };\nstruct DisjointPathCertificate {\n    std::vector<DisjointPath> paths;\n\
    \    std::vector<int> cut_vertices;\n    std::vector<std::size_t> cut_edges;\n\
    };\n\ninline DisjointPathCertificate maximum_disjoint_directed_paths(\n    int\
    \ n,std::span<const std::pair<int,int>> edges,int source,int target,\n    PathDisjointness\
    \ mode=PathDisjointness::edge) {\n    using Id=std::size_t;\n    if (n<0) throw\
    \ std::invalid_argument(\"negative disjoint graph size\");\n    auto check=[&](int\
    \ x) { if (x<0 || x>=n) throw std::out_of_range(\"disjoint path endpoint\"); };\n\
    \    check(source); check(target);\n    if (source==target) throw std::invalid_argument(\"\
    expected distinct terminals\");\n    const bool split=mode==PathDisjointness::internal_vertex;\n\
    \    if (split && n>std::numeric_limits<int>::max()/2) throw std::length_error(\"\
    split graph too large\");\n    auto in=[&](int v) { return split ? 2*v : v; };\n\
    \    auto out=[&](int v) { return split ? 2*v+1 : v; };\n    MaxFlow network(split\
    \ ? 2*n : n);\n    if (split) for (int v=0;v<n;++v) if (v!=source && v!=target)\
    \ network.add_edge(in(v),out(v),1);\n    const Id unused=std::numeric_limits<Id>::max();\n\
    \    std::vector<Id> flow_id(edges.size(),unused);\n    for (Id e=0;e<edges.size();++e)\
    \ {\n        const auto [u,v]=edges[e]; check(u); check(v);\n        if (u!=v\
    \ && v!=source && u!=target) flow_id[e]=network.add_edge(out(u),in(v),1);\n  \
    \  }\n    const auto value=network.flow(out(source),in(target));\n    const auto\
    \ side=network.min_cut(out(source));\n    DisjointPathCertificate result;\n  \
    \  if (split) for (int v=0;v<n;++v) if (v!=source && v!=target && side[in(v)]\
    \ && !side[out(v)])\n        result.cut_vertices.push_back(v);\n    std::vector<std::vector<Id>>\
    \ used(n);\n    for (Id e=0;e<edges.size();++e) if (flow_id[e]!=unused) {\n  \
    \      const auto [u,v]=edges[e];\n        if (side[out(u)] && !side[in(v)]) result.cut_edges.push_back(e);\n\
    \        if (network.edge(flow_id[e]).flow) used[u].push_back(e);\n    }\n   \
    \ std::vector<int> position(n,-1);\n    std::vector<int> path;\n    std::vector<Id>\
    \ path_edges;\n    for (long long k=0;k<value;++k) {\n        position[source]=0;\
    \ path.push_back(source);\n        while (path.back()!=target) {\n           \
    \ const int u=path.back();\n            const Id e=used[u].back(); used[u].pop_back();\n\
    \            const int v=edges[e].second;\n            if (position[v]<0) {\n\
    \                position[v]=static_cast<int>(path.size());\n                path.push_back(v);\
    \ path_edges.push_back(e);\n            } else {\n                while (path.back()!=v)\
    \ {\n                    position[path.back()]=-1;\n                    path.pop_back();\
    \ path_edges.pop_back();\n                }\n            }\n        }\n      \
    \  result.paths.push_back({path,path_edges});\n        for (int v:path) position[v]=-1;\n\
    \        path.clear(); path_edges.clear();\n    }\n    return result;\n}\n}  //\
    \ namespace eez::daily\n#line 2 \"daily/graph/MinCostFlow.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/MinCostFlow.hpp.html\n\
    #line 5 \"daily/graph/MinCostFlow.hpp\"\n#include <functional>\n#line 7 \"daily/graph/MinCostFlow.hpp\"\
    \n#include <optional>\n#line 12 \"daily/graph/MinCostFlow.hpp\"\n\nnamespace eez::daily\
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
    \ namespace eez::daily\n#line 7 \"daily/graph/MinimumCostDisjointPaths.hpp\"\n\
    #include <cstdint>\n#line 14 \"daily/graph/MinimumCostDisjointPaths.hpp\"\n\n\
    namespace eez::daily {\nstruct CostedDisjointArc { int from,to; std::int64_t cost;\
    \ };\nstruct MinimumCostDisjointPaths { std::int64_t cost; std::vector<DisjointPath>\
    \ paths; };\n\ninline std::optional<MinimumCostDisjointPaths> minimum_cost_disjoint_paths(\n\
    \    int n,std::span<const CostedDisjointArc> arcs,int source,int target,int count,\n\
    \    PathDisjointness mode=PathDisjointness::edge) {\n    using Id=std::size_t;\n\
    \    using I=std::int64_t;\n    constexpr I limit=std::numeric_limits<I>::max()/8;\n\
    \    if(n<0 || count<0 || source==target) throw std::invalid_argument(\"invalid\
    \ disjoint route request\");\n    auto check=[&](int v){if(v<0 || v>=n) throw\
    \ std::out_of_range(\"disjoint route endpoint\");};\n    check(source);check(target);\n\
    \    I total=0;\n    for(auto [u,v,c]:arcs) {\n        check(u);check(v);\n  \
    \      if(c<0) throw std::invalid_argument(\"negative disjoint route cost\");\n\
    \        if(c>limit-total) throw std::overflow_error(\"disjoint route cost sum\"\
    );\n        total+=c;\n    }\n    const bool split=mode==PathDisjointness::internal_vertex;\n\
    \    if(split && n>std::numeric_limits<int>::max()/2) throw std::length_error(\"\
    split route graph too large\");\n    if(!count) return MinimumCostDisjointPaths{0,{}};\n\
    \    if(static_cast<Id>(count)>arcs.size()) return std::nullopt;\n\n    auto in=[&](int\
    \ v){return split?2*v:v;};\n    auto out=[&](int v){return split?2*v+1:v;};\n\
    \    MinCostFlow flow(split?2*n:n);\n    if(split) for(int v=0;v<n;++v) if(v!=source\
    \ && v!=target) flow.add_edge(in(v),out(v),1,0);\n    constexpr Id nil=std::numeric_limits<Id>::max();\n\
    \    std::vector<Id> index(arcs.size(),nil);\n    for(Id i=0;i<arcs.size();++i)\
    \ {\n        const auto [u,v,c]=arcs[i];\n        if(u!=v && v!=source && u!=target)\
    \ index[i]=flow.add_edge(out(u),in(v),1,c);\n    }\n    const auto optimum=flow.flow(out(source),in(target),count);\n\
    \    if(optimum.flow!=count) return std::nullopt;\n    std::vector<std::vector<Id>>\
    \ used(n);\n    std::vector<bool> available(arcs.size()),seen(n);\n    for(Id\
    \ i=0;i<arcs.size();++i) if(index[i]!=nil && flow.edge(index[i]).flow) {\n   \
    \     available[i]=true;used[arcs[i].from].push_back(i);\n    }\n    std::vector<int>\
    \ queue;\n    std::vector<Id> predecessor(n);\n    MinimumCostDisjointPaths answer{0,{}};\n\
    \    answer.paths.reserve(count);\n    for(int i=0;i<count;++i) {\n        std::fill(seen.begin(),seen.end(),false);\n\
    \        queue.assign(1,source);seen[source]=true;\n        for(Id j=0;j<queue.size()\
    \ && !seen[target];++j) for(Id e:used[queue[j]]) if(available[e]) {\n        \
    \    const int v=arcs[e].to;\n            if(!seen[v]) {seen[v]=true;predecessor[v]=e;queue.push_back(v);}\n\
    \        }\n        if(!seen[target]) throw std::logic_error(\"disjoint route\
    \ decomposition invariant\");\n        DisjointPath route;\n        for(int v=target;v!=source;)\
    \ {\n            const Id e=predecessor[v];\n            route.vertices.push_back(v);route.edge_ids.push_back(e);\n\
    \            available[e]=false;answer.cost+=arcs[e].cost;v=arcs[e].from;\n  \
    \      }\n        route.vertices.push_back(source);\n        std::reverse(route.vertices.begin(),route.vertices.end());\n\
    \        std::reverse(route.edge_ids.begin(),route.edge_ids.end());\n        answer.paths.push_back(std::move(route));\n\
    \    }\n    if(answer.cost!=optimum.cost) throw std::logic_error(\"disjoint route\
    \ cost witness invariant\");\n    return answer;\n}\n\n}  // namespace eez::daily\n\
    #line 2 \"tests/daily_minimum_cost_disjoint_paths.cpp\"\n#include <cassert>\n\
    #line 7 \"tests/daily_minimum_cost_disjoint_paths.cpp\"\n#include <random>\n#line\
    \ 10 \"tests/daily_minimum_cost_disjoint_paths.cpp\"\nusing namespace eez::daily;\n\
    using I=std::int64_t;\n\nint main() {\n    std::mt19937 gen(492684);\n    auto\
    \ r=[&](unsigned n){return static_cast<int>(gen()%n);};\n    for(int it=0;it<4000;++it)\
    \ {\n        const int n=2+r(7),m=r(15),k=r(4),s=r(n);\n        int t=r(n-1);if(t>=s)\
    \ ++t;\n        std::vector<CostedDisjointArc> edges;\n        for(int j=0;j<m;++j)\
    \ edges.push_back({r(n),r(n),r(10)});\n        struct Path {unsigned edges,internal;I\
    \ cost;};\n        std::vector<Path> paths;\n        auto enumerate=[&](auto self,int\
    \ u,unsigned mask,unsigned visited,I cost)->void {\n            if(u==t) {paths.push_back({mask,visited&~((1U<<s)|(1U<<t)),cost});return;}\n\
    \            for(int i=0;i<m;++i) {\n                const auto [a,b,w]=edges[i];\n\
    \                if(a==u && !(visited>>b&1U)) self(self,b,mask|(1U<<i),visited|(1U<<b),cost+w);\n\
    \            }\n        };\n        enumerate(enumerate,s,0,1U<<s,0);\n      \
    \  for(auto mode:{PathDisjointness::edge,PathDisjointness::internal_vertex}) {\n\
    \            const bool split=mode==PathDisjointness::internal_vertex;\n     \
    \       std::optional<I> best;\n            auto brute=[&](auto self,std::size_t\
    \ from,int left,unsigned used,unsigned mid,I cost)->void {\n                if(!left)\
    \ {if(!best || cost<*best) best=cost;return;}\n                for(std::size_t\
    \ j=from;j<paths.size();++j) {\n                    const auto [e,v,w]=paths[j];\n\
    \                    if(!(used&e) && (!split || !(mid&v))) self(self,j+1,left-1,used|e,mid|v,cost+w);\n\
    \                }\n            };\n            brute(brute,0,k,0,0,0);\n    \
    \        const auto found=minimum_cost_disjoint_paths(n,edges,s,t,k,mode);\n \
    \           assert(bool(found)==bool(best));\n            if(!found) continue;\n\
    \            assert(found->paths.size()==static_cast<std::size_t>(k));\n     \
    \       unsigned used=0,mid=0;\n            I value=0;\n            for(const\
    \ auto& route:found->paths) {\n                unsigned seen=1U<<s;\n        \
    \        assert(route.vertices.front()==s && route.vertices.back()==t &&\n   \
    \                    route.vertices.size()==route.edge_ids.size()+1);\n      \
    \          for(std::size_t i=0;i<route.edge_ids.size();++i) {\n              \
    \      const auto e=route.edge_ids[i];\n                    const auto [a,b,w]=edges.at(e);\n\
    \                    assert(a==route.vertices[i] && b==route.vertices[i+1] &&\
    \ !(used>>e&1U) && !(seen>>b&1U));\n                    used|=1U<<e;seen|=1U<<b;value+=w;\n\
    \                }\n                const unsigned internal=seen&~((1U<<s)|(1U<<t));\n\
    \                assert(!split || !(mid&internal));mid|=internal;\n          \
    \  }\n            assert(value==best && value==found->cost);\n        }\n    }\n\
    \    const std::vector<CostedDisjointArc> reroute{\n        {0,1,0},{0,2,0},{1,3,0},{1,4,1},{2,3,1},{2,4,100},{3,5,0},{4,5,0}\n\
    \    };\n    assert(minimum_cost_disjoint_paths(6,reroute,0,5,2)->cost==2);\n\
    \    // CSES Distinct Routes II public sample, zero-based vertices.\n    const\
    \ std::vector<CostedDisjointArc> sample{\n        {0,1,1},{0,2,1},{1,4,1},{1,3,1},{2,4,1},{2,5,1},{3,7,1},{4,7,1},{5,6,1},{6,7,1}\n\
    \    };\n    assert(minimum_cost_disjoint_paths(8,sample,0,7,2)->cost==6);\n \
    \   const std::vector<CostedDisjointArc> direct{ {0,1,0},{0,1,4},{0,1,2} };\n\
    \    assert(minimum_cost_disjoint_paths(2,direct,0,1,2,PathDisjointness::internal_vertex)->cost==2);\n\
    \    constexpr I max=std::numeric_limits<I>::max()/8;\n    const std::vector<CostedDisjointArc>\
    \ wide{ {0,1,max} };\n    assert(minimum_cost_disjoint_paths(2,wide,0,1,1)->cost==max);\n\
    \    constexpr int n=150000;\n    std::vector<CostedDisjointArc> line;\n    for(int\
    \ u=0;u+1<n;++u) line.push_back({u,u+1,1});\n    assert(minimum_cost_disjoint_paths(n,line,0,n-1,1)->paths.front().edge_ids.size()==line.size());\n\
    }\n"
  code: "#include \"../daily/graph/MinimumCostDisjointPaths.hpp\"\n#include <cassert>\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <optional>\n\
    #include <random>\n#include <stdexcept>\n#include <vector>\nusing namespace eez::daily;\n\
    using I=std::int64_t;\n\nint main() {\n    std::mt19937 gen(492684);\n    auto\
    \ r=[&](unsigned n){return static_cast<int>(gen()%n);};\n    for(int it=0;it<4000;++it)\
    \ {\n        const int n=2+r(7),m=r(15),k=r(4),s=r(n);\n        int t=r(n-1);if(t>=s)\
    \ ++t;\n        std::vector<CostedDisjointArc> edges;\n        for(int j=0;j<m;++j)\
    \ edges.push_back({r(n),r(n),r(10)});\n        struct Path {unsigned edges,internal;I\
    \ cost;};\n        std::vector<Path> paths;\n        auto enumerate=[&](auto self,int\
    \ u,unsigned mask,unsigned visited,I cost)->void {\n            if(u==t) {paths.push_back({mask,visited&~((1U<<s)|(1U<<t)),cost});return;}\n\
    \            for(int i=0;i<m;++i) {\n                const auto [a,b,w]=edges[i];\n\
    \                if(a==u && !(visited>>b&1U)) self(self,b,mask|(1U<<i),visited|(1U<<b),cost+w);\n\
    \            }\n        };\n        enumerate(enumerate,s,0,1U<<s,0);\n      \
    \  for(auto mode:{PathDisjointness::edge,PathDisjointness::internal_vertex}) {\n\
    \            const bool split=mode==PathDisjointness::internal_vertex;\n     \
    \       std::optional<I> best;\n            auto brute=[&](auto self,std::size_t\
    \ from,int left,unsigned used,unsigned mid,I cost)->void {\n                if(!left)\
    \ {if(!best || cost<*best) best=cost;return;}\n                for(std::size_t\
    \ j=from;j<paths.size();++j) {\n                    const auto [e,v,w]=paths[j];\n\
    \                    if(!(used&e) && (!split || !(mid&v))) self(self,j+1,left-1,used|e,mid|v,cost+w);\n\
    \                }\n            };\n            brute(brute,0,k,0,0,0);\n    \
    \        const auto found=minimum_cost_disjoint_paths(n,edges,s,t,k,mode);\n \
    \           assert(bool(found)==bool(best));\n            if(!found) continue;\n\
    \            assert(found->paths.size()==static_cast<std::size_t>(k));\n     \
    \       unsigned used=0,mid=0;\n            I value=0;\n            for(const\
    \ auto& route:found->paths) {\n                unsigned seen=1U<<s;\n        \
    \        assert(route.vertices.front()==s && route.vertices.back()==t &&\n   \
    \                    route.vertices.size()==route.edge_ids.size()+1);\n      \
    \          for(std::size_t i=0;i<route.edge_ids.size();++i) {\n              \
    \      const auto e=route.edge_ids[i];\n                    const auto [a,b,w]=edges.at(e);\n\
    \                    assert(a==route.vertices[i] && b==route.vertices[i+1] &&\
    \ !(used>>e&1U) && !(seen>>b&1U));\n                    used|=1U<<e;seen|=1U<<b;value+=w;\n\
    \                }\n                const unsigned internal=seen&~((1U<<s)|(1U<<t));\n\
    \                assert(!split || !(mid&internal));mid|=internal;\n          \
    \  }\n            assert(value==best && value==found->cost);\n        }\n    }\n\
    \    const std::vector<CostedDisjointArc> reroute{\n        {0,1,0},{0,2,0},{1,3,0},{1,4,1},{2,3,1},{2,4,100},{3,5,0},{4,5,0}\n\
    \    };\n    assert(minimum_cost_disjoint_paths(6,reroute,0,5,2)->cost==2);\n\
    \    // CSES Distinct Routes II public sample, zero-based vertices.\n    const\
    \ std::vector<CostedDisjointArc> sample{\n        {0,1,1},{0,2,1},{1,4,1},{1,3,1},{2,4,1},{2,5,1},{3,7,1},{4,7,1},{5,6,1},{6,7,1}\n\
    \    };\n    assert(minimum_cost_disjoint_paths(8,sample,0,7,2)->cost==6);\n \
    \   const std::vector<CostedDisjointArc> direct{ {0,1,0},{0,1,4},{0,1,2} };\n\
    \    assert(minimum_cost_disjoint_paths(2,direct,0,1,2,PathDisjointness::internal_vertex)->cost==2);\n\
    \    constexpr I max=std::numeric_limits<I>::max()/8;\n    const std::vector<CostedDisjointArc>\
    \ wide{ {0,1,max} };\n    assert(minimum_cost_disjoint_paths(2,wide,0,1,1)->cost==max);\n\
    \    constexpr int n=150000;\n    std::vector<CostedDisjointArc> line;\n    for(int\
    \ u=0;u+1<n;++u) line.push_back({u,u+1,1});\n    assert(minimum_cost_disjoint_paths(n,line,0,n-1,1)->paths.front().edge_ids.size()==line.size());\n\
    }\n"
  dependsOn:
  - daily/graph/MinimumCostDisjointPaths.hpp
  - daily/graph/DisjointDirectedPaths.hpp
  - daily/graph/MaxFlow.hpp
  - daily/graph/MinCostFlow.hpp
  isVerificationFile: false
  path: tests/daily_minimum_cost_disjoint_paths.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_minimum_cost_disjoint_paths.cpp
layout: document
redirect_from:
- /library/tests/daily_minimum_cost_disjoint_paths.cpp
- /library/tests/daily_minimum_cost_disjoint_paths.cpp.html
title: tests/daily_minimum_cost_disjoint_paths.cpp
---
