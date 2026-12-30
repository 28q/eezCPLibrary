---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/DiscountStoreRoundTrip.hpp
    title: "\u521D\u56DE\u9802\u70B9\u5229\u5F97\u3068\u8FBA\u8CBB\u7528\u306E\u5DEE\
      \u3092\u6700\u5927\u5316\u3059\u308B\u9589\u6B69\u9053"
  - icon: ':warning:'
    path: daily/algorithm/HotelOvernightDrivingPlan.hpp
    title: "\u6307\u5B9A\u9802\u70B9\u306E\u307F\u3067\u8DDD\u96E2\u4E0A\u9650\u3092\
      \u30EA\u30BB\u30C3\u30C8\u3067\u304D\u308B\u6700\u5C11\u9077\u79FB\u6570"
  - icon: ':warning:'
    path: daily/algorithm/OneExpressTicketRoute.hpp
    title: "\u8FFD\u52A0\u8FBA\u7FA4\u304B\u3089\u9AD8\u3005\u4E00\u8FBA\u3092\u5229\
      \u7528\u3059\u308B\u6700\u77ED\u8DEF"
  - icon: ':warning:'
    path: daily/algorithm/ParallelWindowServicePlan.hpp
    title: "\u6642\u9593\u7A93\u30FB\u51E6\u7406\u91CF\u4ED8\u304D\u306E\u5272\u8FBC\
      \u53EF\u80FD\u4E26\u5217\u30B9\u30B1\u30B8\u30E5\u30FC\u30EA\u30F3\u30B0\u306E\
      \u53EF\u5426\u30FB\u69CB\u6210"
  - icon: ':warning:'
    path: daily/algorithm/PeriodicForcedFlightFares.hpp
    title: "\u5468\u671F\u7684\u8FBA\u8CBB\u7528\u3067\u6307\u5B9A\u6B69\u6570\u306E\
      \u6709\u5411\u30B0\u30E9\u30D5\u6700\u77ED\u8DEF"
  - icon: ':warning:'
    path: daily/algorithm/SharedIdentifierTreeWitness.hpp
    title: "\u5171\u901A\u30E9\u30D9\u30EB\u96C6\u5408\u306B\u3088\u308B\u63A5\u7D9A\
      \u30B0\u30E9\u30D5\u306E\u5168\u57DF\u6728"
  - icon: ':warning:'
    path: daily/algorithm/TotalRoadDistanceShortcut.hpp
    title: "\u5168\u9802\u70B9\u5BFE\u8DDD\u96E2\u548C\u3092\u6700\u5C0F\u306B\u3059\
      \u308B\u4E00\u8FBA\u8FFD\u52A0"
  - icon: ':warning:'
    path: daily/algorithm/TransitTransferStationMedian.hpp
    title: "\u6307\u5B9A\u9802\u70B9\u90E8\u5206\u96C6\u5408\u5185\u306E\u8DDD\u96E2\
      \u548C\u6700\u5C0F\u306E\u9802\u70B9\uFF08\u30B0\u30E9\u30D5\u30E1\u30C7\u30A3\
      \u30A2\u30F3\uFF09"
  - icon: ':warning:'
    path: daily/algorithm/UnrestrictedRoadWalkCounts.hpp
    title: "\u5168\u9802\u70B9\u5BFE\u306E\u975E\u7A7A\u6709\u5411\u6B69\u9053\u6570\
      \u3068\u7121\u9650\u6027"
  - icon: ':warning:'
    path: daily/algorithm/WalkingSubwayTransfers.hpp
    title: "\u30E6\u30FC\u30AF\u30EA\u30C3\u30C9\u8DDD\u96E2\u8FBA\u3068\u9AD8\u901F\
      \u79FB\u52D5\u8FBA\u306E\u6700\u77ED\u8DEF"
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/UnionFind.hpp
    title: "Union-Find\uFF08\u9023\u7D50\u6210\u5206\u30FB\u30B5\u30A4\u30BA\u30FB\
      \u6210\u5206\u4E00\u89A7\uFF09"
  - icon: ':heavy_check_mark:'
    path: daily/graph/MaxFlow.hpp
    title: "\u6700\u5927\u6D41\u30FB\u6700\u5C0F\u30AB\u30C3\u30C8"
  - icon: ':heavy_check_mark:'
    path: daily/graph/ShortestPath.hpp
    title: "\u975E\u8CA0\u8FBA\u306E\u6700\u77ED\u8DEF\uFF1ABFS\u30FB0\u20131 BFS\u30FB\
      Dijkstra"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/algorithm/PeriodicForcedFlightFares.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/PeriodicForcedFlightFares.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/PeriodicForcedFlightFares.hpp\"\
    \n#include <optional>\n\nnamespace eez::daily {\nstruct PeriodicForcedFlightFares\
    \ {\n    struct Arc {int from,to; std::vector<std::uint32_t> fare;};\n    static\
    \ std::optional<std::uint64_t> minimum(int n,const std::vector<Arc>& arcs,int\
    \ s,int t,int days) {\n        using transport_detail::check;\n        check(0<=s\
    \ && s<n && 0<=t && t<n && days>=0);\n        for(const auto& e:arcs) check(e.from>=0\
    \ && e.from<n && e.to>=0 && e.to<n && e.from!=e.to && !e.fare.empty());\n    \
    \    using U=std::uint64_t;\n        const U inf=std::numeric_limits<U>::max();\n\
    \        std::vector<U> cur(n,inf),next(n); cur[s]=0;\n        for(int d=0;d<days;++d)\
    \ {\n            std::fill(next.begin(),next.end(),inf);\n            for(const\
    \ auto& e:arcs) if(auto w=e.fare[d%e.fare.size()];w && cur[e.from]!=inf)\n   \
    \             next[e.to]=std::min(next[e.to],cur[e.from]+w);\n            cur.swap(next);\n\
    \        }\n        if(cur[t]==inf) return std::nullopt;\n        return cur[t];\n\
    \    }\n};\n} // namespace eez::daily\n#line 2 \"daily/algorithm/DiscountStoreRoundTrip.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/DiscountStoreRoundTrip.hpp.html\n\
    #line 2 \"daily/graph/ShortestPath.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/ShortestPath.hpp.html\n\
    #line 4 \"daily/graph/ShortestPath.hpp\"\n#include <cstddef>\n#line 6 \"daily/graph/ShortestPath.hpp\"\
    \n#include <deque>\n#include <functional>\n#line 10 \"daily/graph/ShortestPath.hpp\"\
    \n#include <queue>\n#line 12 \"daily/graph/ShortestPath.hpp\"\n#include <utility>\n\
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
    \ namespace eez::daily\n#line 5 \"daily/algorithm/DiscountStoreRoundTrip.hpp\"\
    \n#include <bit>\n#include <map>\n\nnamespace eez::daily {\nstruct DiscountStoreRoundTrip\
    \ {\n    struct Road {int u,v; std::uint32_t cost;};\n    struct Deal {int store;\
    \ std::uint32_t saving;};\n    static std::uint64_t maximum(int n,const std::vector<Road>&\
    \ roads,int home,const std::vector<Deal>& deals) {\n        using transport_detail::check;\
    \ using U=std::uint64_t;\n        check(home>=0 && home<n); WeightedDigraph g(n);\n\
    \        for(auto [u,v,c]:roads) {check(u>=0 && u<n && v>=0 && v<n); g[u].push_back({v,c});g[v].push_back({u,c});}\n\
    \        std::map<int,U> price; U total=0;\n        for(auto [v,a]:deals) {check(v>=0\
    \ && v<n);total=transport_detail::add(total,a);if(a)price[v]+=a;}\n        U fixed=price[home];price.erase(home);check(price.size()<=18);\n\
    \        int k=static_cast<int>(price.size()); if(!k)return fixed;\n        std::vector<int>\
    \ stops{home};std::vector<U> save;\n        for(auto [v,a]:price){stops.push_back(v);save.push_back(a);}\n\
    \        const U inf=std::numeric_limits<U>::max();check(total<inf);\n       \
    \ std::vector<std::vector<U>> d(k+1,std::vector<U>(k+1,inf));\n        for(int\
    \ i=0;i<=k;++i){auto p=dijkstra(g,stops[i]);for(int j=0;j<=k;++j) if(p.dist[stops[j]])\
    \ d[i][j]=*p.dist[stops[j]];}\n        int m=1<<k;std::vector<U> dp(std::size_t(m)*k,inf),discount(m);\n\
    \        auto at=[&](int mask,int j)->U&{return dp[std::size_t(mask)*k+j];};\n\
    \        for(int j=0;j<k;++j) at(1<<j,j)=d[0][j+1];\n        U best=fixed;\n \
    \       for(int mask=1;mask<m;++mask){\n            int b=std::countr_zero(static_cast<unsigned>(mask));discount[mask]=discount[mask^(1<<b)]+save[b];\n\
    \            for(int j=0;j<k;++j) if((mask>>j&1) && at(mask,j)<=total) {\n   \
    \             U c=at(mask,j),budget=fixed+discount[mask];\n                if(c<=budget\
    \ && d[j+1][0]<=budget-c)best=std::max(best,budget-c-d[j+1][0]);\n           \
    \     for(int l=0;l<k;++l) if(!(mask>>l&1) && d[j+1][l+1]<=total-c)\n        \
    \            at(mask|(1<<l),l)=std::min(at(mask|(1<<l),l),c+d[j+1][l+1]);\n  \
    \          }\n        }\n        return best;\n    }\n};\n} // namespace eez::daily\n\
    #line 2 \"daily/algorithm/ParallelWindowServicePlan.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/ParallelWindowServicePlan.hpp.html\n\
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
    };\n\n} // namespace eez::daily\n#line 7 \"daily/algorithm/ParallelWindowServicePlan.hpp\"\
    \n\nnamespace eez::daily {\nstruct ParallelWindowServicePlan {\n    struct Job\
    \ {int release,deadline,amount;};\n    using Spans=std::vector<std::vector<std::pair<int,int>>>;\n\
    \    static std::optional<Spans> assign(const std::vector<Job>& jobs,int machines)\
    \ {\n        using transport_detail::check;\n        int n=transport_detail::size(jobs.size());check(machines>=0);\n\
    \        std::vector<int> x; long long need=0;\n        bool impossible=false;\n\
    \        for(auto [a,b,d]:jobs){check(a>=0 && b>=a && d>=0);x.push_back(a);x.push_back(b);need+=d;if(d>b-a)impossible=true;}\n\
    \        if(impossible)return std::nullopt;\n        Spans spans(n);if(!need)return\
    \ spans;\n        std::sort(x.begin(),x.end());x.erase(std::unique(x.begin(),x.end()),x.end());\n\
    \        int k=transport_detail::size(x.size())-1;\n        check(static_cast<long\
    \ long>(n)+k+2<=std::numeric_limits<int>::max());\n        int s=n+k,t=s+1;MaxFlow\
    \ flow(t+1);\n        std::vector<std::vector<std::pair<int,std::size_t>>> links(k);\n\
    \        for(int i=0;i<n;++i){\n            flow.add_edge(s,i,jobs[i].amount);\n\
    \            for(int j=0;j<k;++j)if(jobs[i].release<=x[j] && x[j+1]<=jobs[i].deadline)\n\
    \                links[j].emplace_back(i,flow.add_edge(i,n+j,x[j+1]-x[j]));\n\
    \        }\n        for(int j=0;j<k;++j) flow.add_edge(n+j,t,1LL*(x[j+1]-x[j])*std::min(machines,n));\n\
    \        if(flow.flow(s,t,need)!=need)return std::nullopt;\n        for(int j=0;j<k;++j){\n\
    \            int a=x[j],b=x[j+1],w=b-a,p=0;\n            for(auto [i,id]:links[j])\
    \ {\n                int d=static_cast<int>(flow.edge(id).flow);if(!d)continue;\n\
    \                int left=std::min(d,w-p);\n                if(d>left) spans[i].emplace_back(a,a+(d-left));\n\
    \                spans[i].emplace_back(a+p,(a+p)+left);\n                p=(d>left)?d-left:(p+left==w?0:p+left);\n\
    \            }\n        }\n        for(auto& out:spans){\n            std::size_t\
    \ m=0;\n            for(auto e:out){if(m && out[m-1].second==e.first)out[m-1].second=e.second;else\
    \ out[m++]=e;}\n            out.resize(m);\n        }\n        return spans;\n\
    \    }\n};\n} // namespace eez::daily\n#line 2 \"daily/algorithm/OneExpressTicketRoute.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/OneExpressTicketRoute.hpp.html\n\
    #line 5 \"daily/algorithm/OneExpressTicketRoute.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct OneExpressTicketRoute {\n    struct Edge {int u,v;std::uint32_t time;};\n\
    \    struct Result {std::uint64_t time;std::vector<int> stations;int ticket,board;};\n\
    \    static std::optional<Result> shortest(int n,const std::vector<Edge>& common,const\
    \ std::vector<Edge>& express,int s,int t) {\n        using transport_detail::check;using\
    \ U=std::uint64_t;\n        auto legal=[n](int v){return 0<=v && v<n;};check(legal(s)&&legal(t));WeightedDigraph\
    \ g(n);\n        for(auto [u,v,w]:common){check(legal(u)&&legal(v));g[u].push_back({v,w});g[v].push_back({u,w});}\n\
    \        auto a=dijkstra(g,s),b=dijkstra(g,t);int num=transport_detail::size(express.size());\n\
    \        U inf=std::numeric_limits<U>::max(),best=a.dist[t]?static_cast<U>(*a.dist[t]):inf;\n\
    \        int ticket=-1,board=-1,exit=-1;\n        for(int j=0;j<num;++j){\n  \
    \          auto [u,v,w]=express[j];check(legal(u)&&legal(v));\n            for(int\
    \ k=0;k<2;++k){\n                if(a.dist[u] && b.dist[v]){\n               \
    \     U cost=static_cast<U>(*a.dist[u])+static_cast<U>(*b.dist[v]);\n        \
    \            if(w<=inf-cost && cost+w<best){best=cost+w;ticket=j;board=u;exit=v;}\n\
    \                }\n                std::swap(u,v);\n            }\n        }\n\
    \        if(best==inf)return std::nullopt;\n        if(ticket<0)return Result{best,a.path(t),-1,-1};\n\
    \        auto path=a.path(board),end=b.path(exit);path.insert(path.end(),end.rbegin(),end.rend());\n\
    \        return Result{best,std::move(path),ticket,board};\n    }\n};\n} // namespace\
    \ eez::daily\n#line 2 \"daily/algorithm/TotalRoadDistanceShortcut.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/TotalRoadDistanceShortcut.hpp.html\n\
    #line 5 \"daily/algorithm/TotalRoadDistanceShortcut.hpp\"\n#include <cmath>\n\
    #line 7 \"daily/algorithm/TotalRoadDistanceShortcut.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct TotalRoadDistanceShortcut {\n    using Point=std::pair<int,int>;struct\
    \ Result{int u,v;long double saving,length;};\n    static std::optional<Result>\
    \ choose(const std::vector<Point>& p,const std::vector<std::pair<int,int>>& roads,\n\
    \                                        long double minimum_saving=1,long double\
    \ eps=1e-12L){\n        using transport_detail::check;check(std::isfinite(minimum_saving)&&minimum_saving>=0&&std::isfinite(eps)&&eps>=0);\n\
    \        int n=transport_detail::size(p.size());using F=long double;\n       \
    \ std::vector<std::vector<F>> d(n,std::vector<F>(n,std::numeric_limits<F>::infinity()));\n\
    \        std::vector<std::vector<bool>> adj(n,std::vector<bool>(n));\n       \
    \ auto length=[&](int u,int v){return std::hypot(static_cast<F>(p[u].first)-p[v].first,static_cast<F>(p[u].second)-p[v].second);};\n\
    \        for(int i=0;i<n;++i)d[i][i]=0;\n        for(auto [u,v]:roads){check(u>=0&&v>=0&&u<n&&v<n);d[u][v]=d[v][u]=length(u,v);adj[u][v]=adj[v][u]=true;}\n\
    \        for(int k=0;k<n;++k)for(int i=0;i<n;++i)for(int j=0;j<n;++j)d[i][j]=std::min(d[i][j],d[i][k]+d[k][j]);\n\
    \        if(n)for(F x:d[0])check(std::isfinite(x));\n        std::optional<Result>\
    \ best;\n        for(int u=0;u<n;++u)for(int v=u+1;v<n;++v)if(!adj[u][v]){\n \
    \           F l=length(u,v),save=0;\n            for(int i=0;i<n;++i)for(int j=i+1;j<n;++j){\n\
    \                F via=l+std::min(d[i][u]+d[v][j],d[i][v]+d[u][j]);save+=std::max(F(0),d[i][j]-via);\n\
    \            }\n            if(save>minimum_saving+eps && (!best || save>best->saving+eps\
    \ ||\n               (std::abs(save-best->saving)<=eps && l+eps<best->length)))best=Result{u,v,save,l};\n\
    \        }\n        return best;\n    }\n};\n} // namespace eez::daily\n#line\
    \ 2 \"daily/algorithm/TransitTransferStationMedian.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/TransitTransferStationMedian.hpp.html\n\
    #line 5 \"daily/algorithm/TransitTransferStationMedian.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct TransitTransferStationMedian {\n    struct Result{int station;std::int64_t\
    \ sum;};\n    static std::optional<Result> best(int n,const std::vector<std::vector<int>>&\
    \ lines){\n        using transport_detail::check;check(n>=0);\n        std::vector<std::vector<int>>\
    \ g(n);std::vector<int> last(n,-1),count(n),hub;\n        for(int i=0,k=transport_detail::size(lines.size());i<k;++i){\n\
    \            int p=-1;\n            for(int x:lines[i]){check(x>=0&&x<n);if(last[x]!=i){last[x]=i;++count[x];}\n\
    \                if(p!=-1){g[p].push_back(x);g[x].push_back(p);}p=x;}\n      \
    \  }\n        for(int i=0;i<n;++i) if(count[i]>=2)hub.push_back(i);\n        std::optional<Result>\
    \ r;\n        for(int h:hub){\n            auto d=bfs(g,h);std::int64_t sum=0;\n\
    \            for(int j:hub){if(!d.dist[j])return std::nullopt;sum+=*d.dist[j];}\n\
    \            if(!r||sum<r->sum)r=Result{h,sum};\n        }\n        return r;\n\
    \    }\n};\n} // namespace eez::daily\n#line 2 \"daily/algorithm/WalkingSubwayTransfers.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/WalkingSubwayTransfers.hpp.html\n\
    #line 6 \"daily/algorithm/WalkingSubwayTransfers.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct WalkingSubwayTransfers {\n    using Point=std::pair<int,int>;\n  \
    \  static long double time(Point start,Point goal,const std::vector<std::vector<Point>>&\
    \ lines,\n                            long double walk,long double train){\n \
    \       using transport_detail::check;\n        check(walk>0 && train>0 && std::isfinite(walk)\
    \ && std::isfinite(train));\n        std::vector<Point> p{start,goal};std::vector<std::vector<int>>\
    \ express(2);\n        for(const auto& line:lines){int previous=-1;for(auto x:line){\n\
    \            int v=transport_detail::size(p.size());p.push_back(x);express.emplace_back();\n\
    \            if(previous>=0){express[v].push_back(previous);express[previous].push_back(v);}previous=v;\n\
    \        }}\n        int n=transport_detail::size(p.size());\n        using F=long\
    \ double;std::vector<F> d(n,std::numeric_limits<F>::infinity());d[0]=0;\n    \
    \    std::vector<bool> done(n);\n        auto dist=[&](int u,int v){return std::hypot(static_cast<F>(p[u].first)-p[v].first,static_cast<F>(p[u].second)-p[v].second);};\n\
    \        for(int step=0;step<n;++step){\n            int v=-1;for(int j=0;j<n;++j)if(!done[j]&&(v<0||d[j]<d[v]))v=j;\n\
    \            if(v==1)break;\n            done[v]=true;\n            for(int j=0;j<n;++j)\
    \ if(!done[j])d[j]=std::min(d[j],d[v]+dist(v,j)/walk);\n            for(int j:express[v])d[j]=std::min(d[j],d[v]+dist(v,j)/train);\n\
    \        }\n        return d[1];\n    }\n};\n} // namespace eez::daily\n#line\
    \ 2 \"daily/algorithm/HotelOvernightDrivingPlan.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/HotelOvernightDrivingPlan.hpp.html\n\
    #line 5 \"daily/algorithm/HotelOvernightDrivingPlan.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct HotelOvernightDrivingPlan {\n    struct Road {int u,v;std::uint32_t\
    \ minutes;};\n    static std::optional<std::vector<int>> stops(int n,const std::vector<Road>&\
    \ roads,int s,int t,\n                                                 const std::vector<int>&\
    \ hotels,std::int64_t limit){\n        using transport_detail::check;auto legal=[n](int\
    \ v){return v>=0&&v<n;};\n        check(legal(s)&&legal(t)&&limit>=0);WeightedDigraph\
    \ g(n);\n        for(auto [u,v,c]:roads){check(legal(u)&&legal(v));g[u].push_back({v,c});g[v].push_back({u,c});}\n\
    \        std::vector<int> v{s};std::vector<bool> used(n);used[s]=used[t]=true;\n\
    \        for(int h:hotels){check(legal(h));if(!used[h]){used[h]=true;v.push_back(h);}}\n\
    \        if(s==t)return std::vector<int>{};\n        int goal=transport_detail::size(v.size());v.push_back(t);\n\
    \        std::vector<int> parent(v.size(),-1),q{0};parent[0]=0;\n        for(std::size_t\
    \ i=0;i<q.size();++i){\n            int j=q[i];auto d=dijkstra(g,v[j]);for(int\
    \ k=1;k<=goal;++k){\n                if(parent[k]>=0||!d.dist[v[k]]||*d.dist[v[k]]>limit)continue;\n\
    \                parent[k]=j;\n                if(k==goal){\n                \
    \    std::vector<int> path;\n                    for(int p=j;p!=0;p=parent[p])path.push_back(v[p]);\n\
    \                    std::reverse(path.begin(),path.end());return path;\n    \
    \            }\n                q.push_back(k);\n            }\n        }\n  \
    \      return std::nullopt;\n    }\n};\n} // namespace eez::daily\n#line 2 \"\
    daily/algorithm/UnrestrictedRoadWalkCounts.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/UnrestrictedRoadWalkCounts.hpp.html\n\
    #line 5 \"daily/algorithm/UnrestrictedRoadWalkCounts.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct UnrestrictedRoadWalkCounts {\n    struct Cell{bool infinite=false;std::uint32_t\
    \ count=0;};\n    static std::vector<std::vector<Cell>> table(int n,const std::vector<std::pair<int,int>>&\
    \ arcs,std::uint32_t mod){\n        using transport_detail::check;check(n>=0&&mod>0);\n\
    \        std::vector<std::vector<unsigned char>> reach(n,std::vector<unsigned\
    \ char>(n));\n        std::vector<std::vector<int>> g(n);\n        for(auto [u,v]:arcs){check(u>=0&&u<n&&v>=0&&v<n);g[u].push_back(v);reach[u][v]=1;}\n\
    \        for(int k=0;k<n;++k)for(int u=0;u<n;++u)if(reach[u][k])\n           \
    \ for(int v=0;v<n;++v)reach[u][v]|=reach[k][v];\n        std::vector<std::vector<Cell>>\
    \ r(n,std::vector<Cell>(n));\n        for(int k=0;k<n;++k)if(reach[k][k])for(int\
    \ u=0;u<n;++u)if(reach[u][k])\n            for(int v=0;v<n;++v)if(reach[k][v])r[u][v].infinite=true;\n\
    \        std::vector<std::size_t> degree(n);std::vector<int> order;\n        for(auto\
    \ [u,v]:arcs)if(!reach[u][u]&&!reach[v][v])++degree[v];\n        for(int v=0;v<n;++v)if(!reach[v][v]&&!degree[v])order.push_back(v);\n\
    \        for(std::size_t i=0;i<order.size();++i)for(int v:g[order[i]])if(!reach[v][v]&&!--degree[v])order.push_back(v);\n\
    \        for(int s:order){\n            std::vector<std::uint32_t> dp(n);dp[s]=1%mod;\n\
    \            for(int u:order)for(int v:g[u])if(!reach[v][v])dp[v]=static_cast<std::uint32_t>((std::uint64_t(dp[v])+dp[u])%mod);\n\
    \            for(int v:order) if(s!=v && !r[s][v].infinite)r[s][v].count=dp[v];\n\
    \        }\n        return r;\n    }\n};\n} // namespace eez::daily\n#line 2 \"\
    daily/algorithm/SharedIdentifierTreeWitness.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/SharedIdentifierTreeWitness.hpp.html\n\
    #line 2 \"daily/data-structure/UnionFind.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/UnionFind.hpp.html\n\
    #line 9 \"daily/data-structure/UnionFind.hpp\"\n\nstruct UnionFind {\n    explicit\
    \ UnionFind(std::uint32_t n) : parent_(checked(n), -1), components_(n) {}\n\n\
    \    std::int32_t leader(std::int32_t x) noexcept {\n        while (parent_[x]\
    \ >= 0) {\n            const auto p = parent_[x];\n            if (parent_[p]\
    \ >= 0) parent_[x] = parent_[p];\n            x = p;\n        }\n        return\
    \ x;\n    }\n    bool same(std::int32_t x, std::int32_t y) noexcept { return leader(x)\
    \ == leader(y); }\n    bool merge(std::int32_t x, std::int32_t y) noexcept {\n\
    \        x = leader(x); y = leader(y);\n        if (x == y) return false;\n  \
    \      if (parent_[x] > parent_[y]) std::swap(x, y);\n        parent_[x] += parent_[y];\n\
    \        parent_[y] = x;\n        --components_;\n        return true;\n    }\n\
    \    std::int32_t size(std::int32_t x) noexcept { return -parent_[leader(x)];\
    \ }\n    std::uint32_t component_count() const noexcept { return components_;\
    \ }\n\n    std::vector<std::vector<std::int32_t>> groups() {\n        std::vector<std::vector<std::int32_t>>\
    \ result;\n        result.reserve(components_);\n        std::vector<std::int32_t>\
    \ id(parent_.size(), -1);\n        for (std::int32_t v = 0; std::size_t(v) < parent_.size();\
    \ ++v) {\n            const auto r = leader(v);\n            if (id[r] < 0) {\n\
    \                id[r] = static_cast<std::int32_t>(result.size());\n         \
    \       result.emplace_back().reserve(-parent_[r]);\n            }\n         \
    \   result[id[r]].push_back(v);\n        }\n        return result;\n    }\n\n\
    private:\n    static std::size_t checked(std::uint32_t n) {\n        if (n > std::uint32_t(std::numeric_limits<std::int32_t>::max()))\n\
    \            throw std::length_error(\"UnionFind size\");\n        return n;\n\
    \    }\n    std::vector<std::int32_t> parent_;\n    std::uint32_t components_;\n\
    };\n\nnamespace eez::daily { using ::UnionFind; }\n#line 7 \"daily/algorithm/SharedIdentifierTreeWitness.hpp\"\
    \n\nnamespace eez::daily {\nstruct SharedIdentifierTreeWitness {\n    struct Edge{int\
    \ u,v;std::int64_t label;};\n    static std::optional<std::vector<Edge>> build(const\
    \ std::vector<std::vector<std::int64_t>>& labels){\n        int n=transport_detail::size(labels.size());UnionFind\
    \ uf(n);std::map<std::int64_t,int> owner;\n        std::vector<Edge> r;\n    \
    \    for(int v=0;v<n;++v)for(auto x:labels[v]){\n            auto [it,fresh]=owner.emplace(x,v);\n\
    \            if(!fresh && uf.merge(it->second,v))r.push_back({it->second,v,x});\n\
    \        }\n        if(n && uf.component_count()!=1)return std::nullopt;\n   \
    \     return r;\n    }\n};\n} // namespace eez::daily\n#line 11 \"tests/sequence_transport/batch2_40.cpp\"\
    \n#include <iostream>\n#include <random>\n#include <set>\n#include <cassert>\n\
    #line 16 \"tests/sequence_transport/batch2_40.cpp\"\nusing namespace std;using\
    \ namespace eez::daily;\nmt19937 rng(782911);int R(int n){return int(rng()%n);}\
    \ int checks=0;void ck(bool x){++checks;assert(x);}\nconst int inf=1000000;\n\
    template<typename T> auto floyd(vector<vector<T>> d){int n=int(d.size());for(int\
    \ k=0;k<n;k++)for(int i=0;i<n;i++)for(int j=0;j<n;j++)d[i][j]=min(d[i][j],d[i][k]+d[k][j]);return\
    \ d;}\nvoid flights(){\n    using A=PeriodicForcedFlightFares;\n    for(int z=0;z<800;++z){int\
    \ n=2+R(4),s=R(n),t=R(n),days=R(7);vector<A::Arc>a;\n        for(int u=0;u<n;++u)for(int\
    \ v=0;v<n;++v)if(v!=u&&R(2)){vector<uint32_t> f(1+R(4));for(auto&x:f)x=unsigned(R(6));a.push_back({u,v,f});}\n\
    \        int best=inf;auto dfs=[&](auto&&self,int day,int v,int cost)->void{if(day==days){if(v==t)best=min(best,cost);return;}for(auto&\
    \ e:a)if(e.from==v){int w=e.fare[day%e.fare.size()];if(w)self(self,day+1,e.to,cost+w);}};\n\
    \        dfs(dfs,0,s,0);auto r=A::minimum(n,a,s,t,days);ck(r?*r==unsigned(best):best==inf);\n\
    \    }\n}\nvoid shops(){\n    using A=DiscountStoreRoundTrip;\n    for(int z=0;z<500;++z){int\
    \ n=1+R(7),s=R(n);vector<A::Road> roads;vector<vector<int>> d(n,vector<int>(n,inf));for(int\
    \ v=0;v<n;++v)d[v][v]=0;\n        for(int i=0;i<n;++i)for(int j=0;j<i;++j)if(R(2)){int\
    \ w=R(9);roads.push_back({i,j,unsigned(w)});d[i][j]=d[j][i]=w;}\n        d=floyd(d);vector<A::Deal>\
    \ deals;vector<int> value(n);for(int i=R(9);i--;){int u=R(n),w=R(14);deals.push_back({u,unsigned(w)});value[u]+=w;}\n\
    \        int best=0;auto dfs=[&](auto&&self,int v,int seen,int net)->void{best=max(best,net-d[v][s]);for(int\
    \ w=0;w<n;++w)if(!(seen>>w&1)&&value[w]&&d[v][w]!=inf)self(self,w,seen|(1<<w),net+value[w]-d[v][w]);};dfs(dfs,s,1<<s,value[s]);\n\
    \        ck(A::maximum(n,roads,s,deals)==unsigned(best));\n    }\n}\nvoid windows(){\n\
    \    using A=ParallelWindowServicePlan;\n    for(int z=0;z<650;++z){int n=R(5),m=R(4),t=1+R(5);vector<A::Job>\
    \ jobs(n);for(auto&[a,b,d]:jobs){a=R(t+1);b=a+R(t-a+1);d=R(4);}\n        vector<int>\
    \ load(t);\n        auto dfs=[&](auto&&self,int i)->bool{if(i==n)return true;auto[a,b,d]=jobs.at(static_cast<size_t>(i));for(int\
    \ mask=0;mask<(1<<(b-a));++mask)if(popcount(unsigned(mask))==d){\n           \
    \ bool ok=true;for(int j=a;j<b;++j)if((mask>>(j-a)&1)&&++load[j]>m)ok=false;\n\
    \            if(ok && self(self,i+1)) return true;\n            for(int j=a;j<b;++j)if(mask>>(j-a)&1)--load[j];\n\
    \        }\n        return false;};\n        bool possible=dfs(dfs,0);auto r=A::assign(jobs,m);ck(bool(r)==possible);\n\
    \        if(r){fill(load.begin(),load.end(),0);ck(int(r->size())==n);for(int i=0;i<n;++i){int\
    \ last=jobs[i].release,sum=0;for(auto[a,b]:(*r)[i]){ck(last<=a&&a<b&&b<=jobs[i].deadline);last=b;sum+=b-a;for(int\
    \ j=a;j<b;++j)ck(++load[j]<=m);}ck(sum==jobs[i].amount);}}\n    }\n}\nvoid express(){\n\
    \    using A=OneExpressTicketRoute;\n    for(int tr=0;tr<650;++tr){int n=1+R(6),s=R(n),t=R(n);vector<A::Edge>a,b;vector<vector<int>>\
    \ d(2*n,vector<int>(2*n,inf)),ordinary(n,vector<int>(n,inf));\n        for(int\
    \ i=0;i<n*2;++i)d[i][i]=0;\n        for(int j=R(18);j--;){int u=R(n),v=R(n),w=R(9);\n\
    \            if(R(2)){a.push_back({u,v,unsigned(w)});ordinary[u][v]=ordinary[v][u]=min(ordinary[u][v],w);for(int\
    \ off:{0,n})d[u+off][v+off]=d[v+off][u+off]=min(d[u+off][v+off],w);}\n       \
    \     else{b.push_back({u,v,unsigned(w)});d[u][v+n]=min(d[u][v+n],w);d[v][u+n]=min(d[v][u+n],w);}\n\
    \        }\n        d=floyd(d);int best=min(d[s][t],d[s][t+n]);auto r=A::shortest(n,a,b,s,t);\n\
    \        ck(r?r->time==unsigned(best):best==inf);if(!r)continue;\n        ck(r->stations.front()==s&&r->stations.back()==t);\n\
    \        if(r->ticket<0){int cost=0;for(size_t j=1;j<r->stations.size();++j)cost+=ordinary[r->stations[j-1]][r->stations[j]];ck(cost==best&&r->board==-1);}\n\
    \        else{auto e=b.at(r->ticket);bool valid=false;for(size_t cut=1;cut<r->stations.size();++cut){int\
    \ x=r->stations[cut-1],y=r->stations[cut];if(x!=r->board||!((x==e.u&&y==e.v)||(x==e.v&&y==e.u)))continue;int\
    \ cost=e.time;for(size_t j=1;j<r->stations.size();++j)if(j!=cut)cost+=ordinary[r->stations[j-1]][r->stations[j]];if(cost==best)valid=true;}ck(valid);}\n\
    \    }\n}\nvoid shortcuts(){\n    using A=TotalRoadDistanceShortcut;\n    for(int\
    \ tr=0;tr<300;++tr){int n=1+R(7);vector<A::Point>p(n);for(auto&[x,y]:p){x=R(17)-8;y=R(17)-8;}\n\
    \        vector<pair<int,int>>roads;vector<vector<long double>> d(n,vector<long\
    \ double>(n,1e15L));auto length=[&](int i,int j){return hypotl(p[i].first-p[j].first,p[i].second-p[j].second);};\n\
    \        auto add=[&](int i,int j){d[i][j]=d[j][i]=length(i,j);roads.emplace_back(i,j);};\n\
    \        for(int i=0;i<n;++i){d[i][i]=0;if(i)add(i,R(i));}\n        for(int i=0;i<n;++i)for(int\
    \ j=0;j<i;++j)if(R(4)==0)add(i,j);\n        auto sum=[&](const auto& x){auto f=floyd(x);long\
    \ double total=0;for(int i=0;i<n;++i)for(int j=0;j<i;++j)total+=f[i][j];return\
    \ total;};\n        long double before=sum(d),best=1,bl=1e15;int u=-1,v=-1;\n\
    \        for(int i=0;i<n;++i)for(int j=i+1;j<n;++j)if(d[i][j]>1e14){auto e=d;long\
    \ double l=length(i,j);e[i][j]=e[j][i]=l;long double gain=before-sum(e);if(gain>1+1e-10L&&(gain>best+1e-10L||(abs(gain-best)<1e-10L&&l<bl-1e-10L))){best=gain;bl=l;u=i;v=j;}}\n\
    \        auto r=A::choose(p,roads);ck(r?r->u==u&&r->v==v&&abs(r->saving-best)<1e-9L:u==-1);\n\
    \    }\n}\nvoid station(){\n    for(int tr=0;tr<700;++tr){int n=1+R(7);vector<vector<int>>\
    \ l(R(6));vector<set<int>> membership(n);vector<vector<int>>d(n,vector<int>(n,inf));\n\
    \        for(int i=0;i<n;++i)d[i][i]=0;\n        for(int i=0;i<int(l.size());++i){auto&\
    \ a=l[i];a.resize(R(9));int prev=-1;for(int&v:a){v=R(n);membership[v].insert(i);if(prev!=-1&&prev!=v)d[prev][v]=d[v][prev]=1;prev=v;}}\n\
    \        d=floyd(d);int ans=-1,best=inf;for(int i=0;i<n;++i)if(membership[i].size()>1){int\
    \ sum=0;for(int j=0;j<n;++j)if(membership[j].size()>1)sum+=d[i][j];if(sum<best){best=sum;ans=i;}}\n\
    \        auto r=TransitTransferStationMedian::best(n,l);ck(r?r->station==ans&&r->sum==best:ans==-1);\n\
    \    }\n}\nvoid metro(){\n    using A=WalkingSubwayTransfers;using F=long double;\n\
    \    for(int tr=0;tr<400;++tr){auto pt=[](){return A::Point{R(19)-9,R(19)-9};};auto\
    \ s=pt(),t=pt();int slow=1+R(5),fast=1+R(10);\n        vector<vector<A::Point>>l(R(5));vector<A::Point>p{s,t};vector<pair<int,int>>\
    \ train;\n        for(auto& line:l){int prev=-1;for(int h=R(5);h--;){line.push_back(pt());int\
    \ i=int(p.size());p.push_back(line.back());if(prev>=0)train.emplace_back(prev,i);prev=i;}}\n\
    \        int n=int(p.size());vector<vector<F>> d(n,vector<F>(n));auto len=[&](int\
    \ a,int b){return hypotl(p[a].first-p[b].first,p[a].second-p[b].second);};\n \
    \       for(int i=0;i<n;++i)for(int j=0;j<n;++j)d[i][j]=len(i,j)/slow;\n     \
    \   for(auto[i,j]:train)d[i][j]=d[j][i]=min(d[i][j],len(i,j)/fast);\n        ck(abs(floyd(d)[0][1]-A::time(s,t,l,slow,fast))<1e-10L);\n\
    \    }\n}\nvoid hotels(){\n    using A=HotelOvernightDrivingPlan;\n    for(int\
    \ tr=0;tr<500;++tr){int n=1+R(7),s=R(n),t=R(n),lim=R(7);vector<int>h;vector<bool>hotel(n);for(int\
    \ v=0;v<n;++v)if(R(2)){h.push_back(v);hotel[v]=true;}\n        vector<A::Road>a;vector<vector<pair<int,int>>>g(n);vector<vector<int>>\
    \ ds(n,vector<int>(n,inf));for(int j=0;j<n;++j)ds[j][j]=0;\n        for(int i=0;i<n;++i)for(int\
    \ j=0;j<i;++j)if(R(2)){int w=R(8);a.push_back({i,j,unsigned(w)});g[i].emplace_back(j,w);g[j].emplace_back(i,w);ds[i][j]=ds[j][i]=w;}\n\
    \        ds=floyd(ds);vector<vector<int>> d(n,vector<int>(lim+1,inf));d[s][0]=0;\n\
    \        for(int k=0;k<n*(lim+1);++k)for(int v=0;v<n;++v)for(int used=0;used<=lim;++used){\n\
    \            if(hotel[v])d[v][0]=min(d[v][0],d[v][used]+1);\n            for(auto[j,w]:g[v])if(used+w<=lim)d[j][used+w]=min(d[j][used+w],d[v][used]);}\n\
    \        int best=*min_element(d[t].begin(),d[t].end());auto r=A::stops(n,a,s,t,h,lim);ck(r?int(r->size())==best:best==inf);\n\
    \        if(r){int prev=s;for(int v:*r){ck(hotel[v]&&ds[prev][v]<=lim);prev=v;}ck(ds[prev][t]<=lim);}\n\
    \    }\n}\nvoid counts(){\n    using A=UnrestrictedRoadWalkCounts;\n    for(int\
    \ tr=0;tr<600;++tr){int n=1+R(6),mod=1+R(12);vector<pair<int,int>>e;for(int h=R(12);h--;){int\
    \ a=R(n),b=R(n);e.emplace_back(a,b);}\n        auto r=A::table(n,e,mod);\n   \
    \     for(int s=0;s<n;++s){vector<unsigned long long> ways(n);ways[s]=1;vector<int>\
    \ finite(n);vector<bool> endless(n);\n            for(int len=1;len<=3*n;++len){vector<unsigned\
    \ long long> v(n);for(auto[a,b]:e)v[b]+=ways[a];ways.swap(v);for(int j=0;j<n;++j){if(len<n)finite[j]=(finite[j]+ways[j])%mod;else\
    \ if(ways[j])endless[j]=true;}}\n            for(int j=0;j<n;++j)ck(r[s][j].infinite==endless[j]&&(endless[j]||r[s][j].count==unsigned(finite[j])));\n\
    \        }\n    }\n}\nvoid ids(){\n    using A=SharedIdentifierTreeWitness;\n\
    \    for(int tr=0;tr<500;++tr){int n=R(9);vector<vector<int64_t>> l(n);for(auto&\
    \ row:l)for(int i=R(5);i--;)row.push_back(R(9)-4);\n        vector<vector<int>>d(n,vector<int>(n,inf));for(int\
    \ i=0;i<n;++i)for(int j=0;j<n;++j){if(i==j)d[i][j]=0;for(auto x:l[i])for(auto\
    \ y:l[j])if(x==y)d[i][j]=1;}d=floyd(d);bool ok=n==0||*max_element(d[0].begin(),d[0].end())<inf;\n\
    \        auto z=A::build(l);ck(bool(z)==ok);if(z){ck(z->size()==(n?unsigned(n-1):0));UnionFind\
    \ u(n);for(auto[a,b,x]:*z){ck(u.merge(a,b));ck(find(l[a].begin(),l[a].end(),x)!=l[a].end()&&find(l[b].begin(),l[b].end(),x)!=l[b].end());}}\n\
    \    }\n}\nint main(){flights();shops();windows();express();shortcuts();station();metro();hotels();counts();ids();cout<<checks<<\"\
    \ independent oracle comparisons\\n\";}\n"
  code: "#include \"daily/algorithm/PeriodicForcedFlightFares.hpp\"\n#include \"daily/algorithm/DiscountStoreRoundTrip.hpp\"\
    \n#include \"daily/algorithm/ParallelWindowServicePlan.hpp\"\n#include \"daily/algorithm/OneExpressTicketRoute.hpp\"\
    \n#include \"daily/algorithm/TotalRoadDistanceShortcut.hpp\"\n#include \"daily/algorithm/TransitTransferStationMedian.hpp\"\
    \n#include \"daily/algorithm/WalkingSubwayTransfers.hpp\"\n#include \"daily/algorithm/HotelOvernightDrivingPlan.hpp\"\
    \n#include \"daily/algorithm/UnrestrictedRoadWalkCounts.hpp\"\n#include \"daily/algorithm/SharedIdentifierTreeWitness.hpp\"\
    \n#include <iostream>\n#include <random>\n#include <set>\n#include <cassert>\n\
    #include <bit>\nusing namespace std;using namespace eez::daily;\nmt19937 rng(782911);int\
    \ R(int n){return int(rng()%n);} int checks=0;void ck(bool x){++checks;assert(x);}\n\
    const int inf=1000000;\ntemplate<typename T> auto floyd(vector<vector<T>> d){int\
    \ n=int(d.size());for(int k=0;k<n;k++)for(int i=0;i<n;i++)for(int j=0;j<n;j++)d[i][j]=min(d[i][j],d[i][k]+d[k][j]);return\
    \ d;}\nvoid flights(){\n    using A=PeriodicForcedFlightFares;\n    for(int z=0;z<800;++z){int\
    \ n=2+R(4),s=R(n),t=R(n),days=R(7);vector<A::Arc>a;\n        for(int u=0;u<n;++u)for(int\
    \ v=0;v<n;++v)if(v!=u&&R(2)){vector<uint32_t> f(1+R(4));for(auto&x:f)x=unsigned(R(6));a.push_back({u,v,f});}\n\
    \        int best=inf;auto dfs=[&](auto&&self,int day,int v,int cost)->void{if(day==days){if(v==t)best=min(best,cost);return;}for(auto&\
    \ e:a)if(e.from==v){int w=e.fare[day%e.fare.size()];if(w)self(self,day+1,e.to,cost+w);}};\n\
    \        dfs(dfs,0,s,0);auto r=A::minimum(n,a,s,t,days);ck(r?*r==unsigned(best):best==inf);\n\
    \    }\n}\nvoid shops(){\n    using A=DiscountStoreRoundTrip;\n    for(int z=0;z<500;++z){int\
    \ n=1+R(7),s=R(n);vector<A::Road> roads;vector<vector<int>> d(n,vector<int>(n,inf));for(int\
    \ v=0;v<n;++v)d[v][v]=0;\n        for(int i=0;i<n;++i)for(int j=0;j<i;++j)if(R(2)){int\
    \ w=R(9);roads.push_back({i,j,unsigned(w)});d[i][j]=d[j][i]=w;}\n        d=floyd(d);vector<A::Deal>\
    \ deals;vector<int> value(n);for(int i=R(9);i--;){int u=R(n),w=R(14);deals.push_back({u,unsigned(w)});value[u]+=w;}\n\
    \        int best=0;auto dfs=[&](auto&&self,int v,int seen,int net)->void{best=max(best,net-d[v][s]);for(int\
    \ w=0;w<n;++w)if(!(seen>>w&1)&&value[w]&&d[v][w]!=inf)self(self,w,seen|(1<<w),net+value[w]-d[v][w]);};dfs(dfs,s,1<<s,value[s]);\n\
    \        ck(A::maximum(n,roads,s,deals)==unsigned(best));\n    }\n}\nvoid windows(){\n\
    \    using A=ParallelWindowServicePlan;\n    for(int z=0;z<650;++z){int n=R(5),m=R(4),t=1+R(5);vector<A::Job>\
    \ jobs(n);for(auto&[a,b,d]:jobs){a=R(t+1);b=a+R(t-a+1);d=R(4);}\n        vector<int>\
    \ load(t);\n        auto dfs=[&](auto&&self,int i)->bool{if(i==n)return true;auto[a,b,d]=jobs.at(static_cast<size_t>(i));for(int\
    \ mask=0;mask<(1<<(b-a));++mask)if(popcount(unsigned(mask))==d){\n           \
    \ bool ok=true;for(int j=a;j<b;++j)if((mask>>(j-a)&1)&&++load[j]>m)ok=false;\n\
    \            if(ok && self(self,i+1)) return true;\n            for(int j=a;j<b;++j)if(mask>>(j-a)&1)--load[j];\n\
    \        }\n        return false;};\n        bool possible=dfs(dfs,0);auto r=A::assign(jobs,m);ck(bool(r)==possible);\n\
    \        if(r){fill(load.begin(),load.end(),0);ck(int(r->size())==n);for(int i=0;i<n;++i){int\
    \ last=jobs[i].release,sum=0;for(auto[a,b]:(*r)[i]){ck(last<=a&&a<b&&b<=jobs[i].deadline);last=b;sum+=b-a;for(int\
    \ j=a;j<b;++j)ck(++load[j]<=m);}ck(sum==jobs[i].amount);}}\n    }\n}\nvoid express(){\n\
    \    using A=OneExpressTicketRoute;\n    for(int tr=0;tr<650;++tr){int n=1+R(6),s=R(n),t=R(n);vector<A::Edge>a,b;vector<vector<int>>\
    \ d(2*n,vector<int>(2*n,inf)),ordinary(n,vector<int>(n,inf));\n        for(int\
    \ i=0;i<n*2;++i)d[i][i]=0;\n        for(int j=R(18);j--;){int u=R(n),v=R(n),w=R(9);\n\
    \            if(R(2)){a.push_back({u,v,unsigned(w)});ordinary[u][v]=ordinary[v][u]=min(ordinary[u][v],w);for(int\
    \ off:{0,n})d[u+off][v+off]=d[v+off][u+off]=min(d[u+off][v+off],w);}\n       \
    \     else{b.push_back({u,v,unsigned(w)});d[u][v+n]=min(d[u][v+n],w);d[v][u+n]=min(d[v][u+n],w);}\n\
    \        }\n        d=floyd(d);int best=min(d[s][t],d[s][t+n]);auto r=A::shortest(n,a,b,s,t);\n\
    \        ck(r?r->time==unsigned(best):best==inf);if(!r)continue;\n        ck(r->stations.front()==s&&r->stations.back()==t);\n\
    \        if(r->ticket<0){int cost=0;for(size_t j=1;j<r->stations.size();++j)cost+=ordinary[r->stations[j-1]][r->stations[j]];ck(cost==best&&r->board==-1);}\n\
    \        else{auto e=b.at(r->ticket);bool valid=false;for(size_t cut=1;cut<r->stations.size();++cut){int\
    \ x=r->stations[cut-1],y=r->stations[cut];if(x!=r->board||!((x==e.u&&y==e.v)||(x==e.v&&y==e.u)))continue;int\
    \ cost=e.time;for(size_t j=1;j<r->stations.size();++j)if(j!=cut)cost+=ordinary[r->stations[j-1]][r->stations[j]];if(cost==best)valid=true;}ck(valid);}\n\
    \    }\n}\nvoid shortcuts(){\n    using A=TotalRoadDistanceShortcut;\n    for(int\
    \ tr=0;tr<300;++tr){int n=1+R(7);vector<A::Point>p(n);for(auto&[x,y]:p){x=R(17)-8;y=R(17)-8;}\n\
    \        vector<pair<int,int>>roads;vector<vector<long double>> d(n,vector<long\
    \ double>(n,1e15L));auto length=[&](int i,int j){return hypotl(p[i].first-p[j].first,p[i].second-p[j].second);};\n\
    \        auto add=[&](int i,int j){d[i][j]=d[j][i]=length(i,j);roads.emplace_back(i,j);};\n\
    \        for(int i=0;i<n;++i){d[i][i]=0;if(i)add(i,R(i));}\n        for(int i=0;i<n;++i)for(int\
    \ j=0;j<i;++j)if(R(4)==0)add(i,j);\n        auto sum=[&](const auto& x){auto f=floyd(x);long\
    \ double total=0;for(int i=0;i<n;++i)for(int j=0;j<i;++j)total+=f[i][j];return\
    \ total;};\n        long double before=sum(d),best=1,bl=1e15;int u=-1,v=-1;\n\
    \        for(int i=0;i<n;++i)for(int j=i+1;j<n;++j)if(d[i][j]>1e14){auto e=d;long\
    \ double l=length(i,j);e[i][j]=e[j][i]=l;long double gain=before-sum(e);if(gain>1+1e-10L&&(gain>best+1e-10L||(abs(gain-best)<1e-10L&&l<bl-1e-10L))){best=gain;bl=l;u=i;v=j;}}\n\
    \        auto r=A::choose(p,roads);ck(r?r->u==u&&r->v==v&&abs(r->saving-best)<1e-9L:u==-1);\n\
    \    }\n}\nvoid station(){\n    for(int tr=0;tr<700;++tr){int n=1+R(7);vector<vector<int>>\
    \ l(R(6));vector<set<int>> membership(n);vector<vector<int>>d(n,vector<int>(n,inf));\n\
    \        for(int i=0;i<n;++i)d[i][i]=0;\n        for(int i=0;i<int(l.size());++i){auto&\
    \ a=l[i];a.resize(R(9));int prev=-1;for(int&v:a){v=R(n);membership[v].insert(i);if(prev!=-1&&prev!=v)d[prev][v]=d[v][prev]=1;prev=v;}}\n\
    \        d=floyd(d);int ans=-1,best=inf;for(int i=0;i<n;++i)if(membership[i].size()>1){int\
    \ sum=0;for(int j=0;j<n;++j)if(membership[j].size()>1)sum+=d[i][j];if(sum<best){best=sum;ans=i;}}\n\
    \        auto r=TransitTransferStationMedian::best(n,l);ck(r?r->station==ans&&r->sum==best:ans==-1);\n\
    \    }\n}\nvoid metro(){\n    using A=WalkingSubwayTransfers;using F=long double;\n\
    \    for(int tr=0;tr<400;++tr){auto pt=[](){return A::Point{R(19)-9,R(19)-9};};auto\
    \ s=pt(),t=pt();int slow=1+R(5),fast=1+R(10);\n        vector<vector<A::Point>>l(R(5));vector<A::Point>p{s,t};vector<pair<int,int>>\
    \ train;\n        for(auto& line:l){int prev=-1;for(int h=R(5);h--;){line.push_back(pt());int\
    \ i=int(p.size());p.push_back(line.back());if(prev>=0)train.emplace_back(prev,i);prev=i;}}\n\
    \        int n=int(p.size());vector<vector<F>> d(n,vector<F>(n));auto len=[&](int\
    \ a,int b){return hypotl(p[a].first-p[b].first,p[a].second-p[b].second);};\n \
    \       for(int i=0;i<n;++i)for(int j=0;j<n;++j)d[i][j]=len(i,j)/slow;\n     \
    \   for(auto[i,j]:train)d[i][j]=d[j][i]=min(d[i][j],len(i,j)/fast);\n        ck(abs(floyd(d)[0][1]-A::time(s,t,l,slow,fast))<1e-10L);\n\
    \    }\n}\nvoid hotels(){\n    using A=HotelOvernightDrivingPlan;\n    for(int\
    \ tr=0;tr<500;++tr){int n=1+R(7),s=R(n),t=R(n),lim=R(7);vector<int>h;vector<bool>hotel(n);for(int\
    \ v=0;v<n;++v)if(R(2)){h.push_back(v);hotel[v]=true;}\n        vector<A::Road>a;vector<vector<pair<int,int>>>g(n);vector<vector<int>>\
    \ ds(n,vector<int>(n,inf));for(int j=0;j<n;++j)ds[j][j]=0;\n        for(int i=0;i<n;++i)for(int\
    \ j=0;j<i;++j)if(R(2)){int w=R(8);a.push_back({i,j,unsigned(w)});g[i].emplace_back(j,w);g[j].emplace_back(i,w);ds[i][j]=ds[j][i]=w;}\n\
    \        ds=floyd(ds);vector<vector<int>> d(n,vector<int>(lim+1,inf));d[s][0]=0;\n\
    \        for(int k=0;k<n*(lim+1);++k)for(int v=0;v<n;++v)for(int used=0;used<=lim;++used){\n\
    \            if(hotel[v])d[v][0]=min(d[v][0],d[v][used]+1);\n            for(auto[j,w]:g[v])if(used+w<=lim)d[j][used+w]=min(d[j][used+w],d[v][used]);}\n\
    \        int best=*min_element(d[t].begin(),d[t].end());auto r=A::stops(n,a,s,t,h,lim);ck(r?int(r->size())==best:best==inf);\n\
    \        if(r){int prev=s;for(int v:*r){ck(hotel[v]&&ds[prev][v]<=lim);prev=v;}ck(ds[prev][t]<=lim);}\n\
    \    }\n}\nvoid counts(){\n    using A=UnrestrictedRoadWalkCounts;\n    for(int\
    \ tr=0;tr<600;++tr){int n=1+R(6),mod=1+R(12);vector<pair<int,int>>e;for(int h=R(12);h--;){int\
    \ a=R(n),b=R(n);e.emplace_back(a,b);}\n        auto r=A::table(n,e,mod);\n   \
    \     for(int s=0;s<n;++s){vector<unsigned long long> ways(n);ways[s]=1;vector<int>\
    \ finite(n);vector<bool> endless(n);\n            for(int len=1;len<=3*n;++len){vector<unsigned\
    \ long long> v(n);for(auto[a,b]:e)v[b]+=ways[a];ways.swap(v);for(int j=0;j<n;++j){if(len<n)finite[j]=(finite[j]+ways[j])%mod;else\
    \ if(ways[j])endless[j]=true;}}\n            for(int j=0;j<n;++j)ck(r[s][j].infinite==endless[j]&&(endless[j]||r[s][j].count==unsigned(finite[j])));\n\
    \        }\n    }\n}\nvoid ids(){\n    using A=SharedIdentifierTreeWitness;\n\
    \    for(int tr=0;tr<500;++tr){int n=R(9);vector<vector<int64_t>> l(n);for(auto&\
    \ row:l)for(int i=R(5);i--;)row.push_back(R(9)-4);\n        vector<vector<int>>d(n,vector<int>(n,inf));for(int\
    \ i=0;i<n;++i)for(int j=0;j<n;++j){if(i==j)d[i][j]=0;for(auto x:l[i])for(auto\
    \ y:l[j])if(x==y)d[i][j]=1;}d=floyd(d);bool ok=n==0||*max_element(d[0].begin(),d[0].end())<inf;\n\
    \        auto z=A::build(l);ck(bool(z)==ok);if(z){ck(z->size()==(n?unsigned(n-1):0));UnionFind\
    \ u(n);for(auto[a,b,x]:*z){ck(u.merge(a,b));ck(find(l[a].begin(),l[a].end(),x)!=l[a].end()&&find(l[b].begin(),l[b].end(),x)!=l[b].end());}}\n\
    \    }\n}\nint main(){flights();shops();windows();express();shortcuts();station();metro();hotels();counts();ids();cout<<checks<<\"\
    \ independent oracle comparisons\\n\";}\n"
  dependsOn:
  - daily/algorithm/PeriodicForcedFlightFares.hpp
  - daily/algorithm/detail/TransportTree.hpp
  - daily/algorithm/DiscountStoreRoundTrip.hpp
  - daily/graph/ShortestPath.hpp
  - daily/algorithm/ParallelWindowServicePlan.hpp
  - daily/graph/MaxFlow.hpp
  - daily/algorithm/OneExpressTicketRoute.hpp
  - daily/algorithm/TotalRoadDistanceShortcut.hpp
  - daily/algorithm/TransitTransferStationMedian.hpp
  - daily/algorithm/WalkingSubwayTransfers.hpp
  - daily/algorithm/HotelOvernightDrivingPlan.hpp
  - daily/algorithm/UnrestrictedRoadWalkCounts.hpp
  - daily/algorithm/SharedIdentifierTreeWitness.hpp
  - daily/data-structure/UnionFind.hpp
  isVerificationFile: false
  path: tests/sequence_transport/batch2_40.cpp
  requiredBy: []
  timestamp: '2026-12-28 17:56:05+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_transport/batch2_40.cpp
layout: document
redirect_from:
- /library/tests/sequence_transport/batch2_40.cpp
- /library/tests/sequence_transport/batch2_40.cpp.html
title: tests/sequence_transport/batch2_40.cpp
---
