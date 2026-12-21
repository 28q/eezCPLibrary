---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/graph/BellmanFord.hpp
    title: "\u8CA0\u8FBA\u3092\u542B\u3080\u5358\u4E00\u59CB\u70B9\u6700\u77ED\u8DEF"
  - icon: ':warning:'
    path: daily/graph/BoundedFlow.hpp
    title: "\u4E0A\u4E0B\u9650\u5236\u7D04\u4ED8\u304D\u30D5\u30ED\u30FC\u306E\u5B9F\
      \u884C\u53EF\u80FD\u6027"
  - icon: ':warning:'
    path: daily/graph/JohnsonShortestPaths.hpp
    title: "\u758E\u306A\u6709\u5411\u30B0\u30E9\u30D5\u306E\u8CA0\u8FBA\u3064\u304D\
      \u6700\u77ED\u8DEF"
  - icon: ':warning:'
    path: daily/graph/KCoreDecomposition.hpp
    title: "k-core \u3068\u9000\u5316\u9806\u5E8F"
  - icon: ':heavy_check_mark:'
    path: daily/graph/MaxFlow.hpp
    title: "\u6700\u5927\u6D41\u30FB\u6700\u5C0F\u30AB\u30C3\u30C8"
  - icon: ':heavy_check_mark:'
    path: daily/tree/HeavyLightDecomposition.hpp
    title: "\u30D1\u30B9\u306E\u9806\u5E8F\u3068\u6839\u5909\u66F4\u306B\u5BFE\u5FDC\
      \u3059\u308B Heavy-Light \u5206\u89E3"
  - icon: ':warning:'
    path: daily/tree/TreePathDifference.hpp
    title: "\u6728\u306E\u30D1\u30B9\u4E00\u62EC\u52A0\u7B97\uFF08\u6728\u30A4\u30E2\
      \u30B9\uFF09"
  - icon: ':heavy_check_mark:'
    path: daily/tree/TreePathLift.hpp
    title: "\u9759\u7684\u306A\u68EE\u306E\u7956\u5148\u30FB\u7D4C\u8DEF\u96C6\u7D04\
      \u30C0\u30D6\u30EA\u30F3\u30B0"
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
    \      }\n    return res;\n}\n\n} // namespace eez::daily\n#line 2 \"daily/graph/BoundedFlow.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/graph/BoundedFlow.hpp.html\n#line\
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
    };\n\n} // namespace eez::daily\n#line 5 \"daily/graph/BoundedFlow.hpp\"\n#include\
    \ <optional>\n#line 9 \"daily/graph/BoundedFlow.hpp\"\n\nnamespace eez::daily\
    \ {\n\nstruct BoundedFlowEdge { int from,to; long long lower,upper; };\n\n// Find\
    \ an edge-flow witness with the given outflow minus inflow at each vertex.\ninline\
    \ std::optional<std::vector<long long>> bounded_circulation(\n    int n,std::span<const\
    \ BoundedFlowEdge> edges,std::span<const long long> net_out={}) {\n    constexpr\
    \ auto hi=std::numeric_limits<long long>::max(), lo=std::numeric_limits<long long>::min();\n\
    \    if (n<0 || (!net_out.empty() && net_out.size()!=std::size_t(n)))\n      \
    \  throw std::invalid_argument(\"invalid circulation size or balance list\");\n\
    \    if (n>std::numeric_limits<int>::max()-2) throw std::length_error(\"circulation\
    \ too large\");\n    auto sum=[](long long a,long long b) {\n        if ((b>0\
    \ && a>hi-b) || (b<0 && a<lo-b)) throw std::overflow_error(\"circulation balance\
    \ overflow\");\n        return a+b;\n    };\n    std::vector<long long> d(n);\n\
    \    if (!net_out.empty()) d.assign(net_out.begin(),net_out.end());\n    MaxFlow\
    \ g(n+2);\n    for (auto [u,v,low,up]:edges) {\n        if (u<0 || u>=n || v<0\
    \ || v>=n) throw std::out_of_range(\"circulation vertex\");\n        if (low<0\
    \ || low>up) throw std::invalid_argument(\"invalid flow bounds\");\n        g.add_edge(u,v,up-low);\n\
    \        if (u!=v) { d[u]=sum(d[u],-low); d[v]=sum(d[v],low); }\n    }\n    long\
    \ long pos=0,neg=0;\n    for (int u=0;u<n;++u) {\n        if (d[u]>0) { pos=sum(pos,d[u]);\
    \ g.add_edge(n,u,d[u]); }\n        if (d[u]<0) {\n            if (d[u]==lo) throw\
    \ std::overflow_error(\"circulation balance overflow\");\n            neg=sum(neg,-d[u]);\
    \ g.add_edge(u,n+1,-d[u]);\n        }\n    }\n    if (pos!=neg || g.flow(n,n+1,pos)!=pos)\
    \ return std::nullopt;\n    std::vector<long long> flow;\n    flow.reserve(edges.size());\n\
    \    for (std::size_t i=0;i<edges.size();++i) flow.push_back(edges[i].lower+g.edge(i).flow);\n\
    \    return flow;\n}\n\ninline std::optional<std::vector<long long>> bounded_flow(\n\
    \    int n,std::span<const BoundedFlowEdge> edges,int s,int t,long long value)\
    \ {\n    if (n<0 || s<0 || s>=n || t<0 || t>=n || s==t || value<0)\n        throw\
    \ std::invalid_argument(\"invalid terminals or flow value\");\n    if (n>std::numeric_limits<int>::max()-2)\
    \ throw std::length_error(\"circulation too large\");\n    std::vector<long long>\
    \ d(n);\n    d[s]=value; d[t]=-value;\n    return bounded_circulation(n,edges,d);\n\
    }\n\n} // namespace eez::daily\n#line 2 \"daily/graph/JohnsonShortestPaths.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/graph/JohnsonShortestPaths.hpp.html\n\
    #line 5 \"daily/graph/JohnsonShortestPaths.hpp\"\n#include <functional>\n#line\
    \ 11 \"daily/graph/JohnsonShortestPaths.hpp\"\n#include <utility>\n#line 13 \"\
    daily/graph/JohnsonShortestPaths.hpp\"\n\nnamespace eez::daily {\n\n// Preprocess\
    \ one potential, then query only the required source rows.\nclass JohnsonShortestPaths\
    \ {\n    using Int=long long;\n    using Id=std::size_t;\n    static constexpr\
    \ Int lo=std::numeric_limits<Int>::min(),hi=std::numeric_limits<Int>::max();\n\
    \    struct Arc { int to; Int reduced; Id id; };\n    std::vector<Int> h_;\n \
    \   std::vector<std::vector<Arc>> adj_;\n\n    static Int add(Int a,Int b) {\n\
    \        if ((b>0 && a>hi-b) || (b<0 && a<lo-b)) throw std::overflow_error(\"\
    Johnson sum overflow\");\n        return a+b;\n    }\n    static Int sub(Int a,Int\
    \ b) {\n        if ((b>0 && a<lo+b) || (b<0 && a>hi+b)) throw std::overflow_error(\"\
    Johnson difference overflow\");\n        return a-b;\n    }\n    void check(int\
    \ v) const {\n        if (v<0 || Id(v)>=adj_.size()) throw std::out_of_range(\"\
    Johnson vertex\");\n    }\n\npublic:\n    struct Edge { int from,to; Int cost;\
    \ };\n    struct Row {\n        int source;\n        std::vector<std::optional<Int>>\
    \ distance;\n        std::vector<int> parent;\n        std::vector<Id> parent_edge;\n\
    \n        std::vector<Id> edge_path(int target) const {\n            if (!distance.at(target))\
    \ return {};\n            std::vector<Id> p;\n            for (int v=target;v!=source;v=parent[v])\
    \ p.push_back(parent_edge[v]);\n            std::reverse(p.begin(),p.end());\n\
    \            return p;\n        }\n    };\n\n    JohnsonShortestPaths(int n,std::span<const\
    \ Edge> edges) {\n        if (n<0) throw std::invalid_argument(\"negative graph\
    \ size\");\n        adj_.resize(n); h_.resize(n);\n        bool has_negative=false;\n\
    \        for (auto [u,v,w]:edges) { check(u); check(v); has_negative|=w<0; }\n\
    \        if (has_negative) for (int i=0;i<n;++i) {\n            bool changed=false;\n\
    \            for (auto [u,v,w]:edges) {\n                Int d=add(h_[u],w);\n\
    \                if (d<h_[v]) {\n                    if (i==n-1) throw std::invalid_argument(\"\
    negative cycle in Johnson graph\");\n                    h_[v]=d; changed=true;\n\
    \                }\n            }\n            if (!changed) break;\n        }\n\
    \        for (Id i=0;i<edges.size();++i) {\n            auto [u,v,w]=edges[i];\n\
    \            // Bellman-Ford has checked h[u]+w. Computing h[u]-h[v]\n       \
    \     // first could overflow even when the reduced cost is zero.\n          \
    \  adj_[u].push_back({v,sub(add(h_[u],w),h_[v]),i});\n        }\n    }\n\n   \
    \ Row from(int s) const {\n        check(s);\n        Row r{s,std::vector<std::optional<Int>>(adj_.size()),std::vector<int>(adj_.size(),-1),\n\
    \              std::vector<Id>(adj_.size(),std::numeric_limits<Id>::max())};\n\
    \        using Node=std::pair<Int,int>;\n        std::priority_queue<Node,std::vector<Node>,std::greater<Node>>\
    \ q;\n        q.emplace(0,s); r.distance[s]=0;\n        while (!q.empty()) {\n\
    \            auto [d,u]=q.top(); q.pop();\n            if (d!=*r.distance[u])\
    \ continue;\n            for (auto [v,w,id]:adj_[u]) {\n                Int nd=add(d,w);\n\
    \                if (!r.distance[v] || nd<*r.distance[v]) {\n                \
    \    r.distance[v]=nd; r.parent[v]=u; r.parent_edge[v]=id;\n                 \
    \   q.emplace(nd,v);\n                }\n            }\n        }\n        for\
    \ (Id v=0;v<adj_.size();++v) if (r.distance[v])\n            r.distance[v]=sub(add(*r.distance[v],h_[v]),h_[s]);\n\
    \        return r;\n    }\n};\n\n} // namespace eez::daily\n#line 2 \"daily/graph/KCoreDecomposition.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/graph/KCoreDecomposition.hpp.html\n\
    #line 9 \"daily/graph/KCoreDecomposition.hpp\"\n\nnamespace eez::daily {\n\nstruct\
    \ KCoreDecomposition {\n    std::vector<int> core,order;\n    int degeneracy=0;\n\
    };\n\ninline KCoreDecomposition k_core_decomposition(\n    int n,std::span<const\
    \ std::pair<int,int>> edges) {\n    if (n<0) throw std::invalid_argument(\"negative\
    \ graph size\");\n    if (edges.size()>std::size_t(std::numeric_limits<int>::max()/2))\n\
    \        throw std::length_error(\"too many core decomposition edges\");\n   \
    \ std::vector<std::vector<int>> adj(n);\n    for (auto [u,v]:edges) {\n      \
    \  if (u<0 || u>=n || v<0 || v>=n) throw std::out_of_range(\"core decomposition\
    \ vertex\");\n        if (u==v) throw std::invalid_argument(\"core decomposition\
    \ self-loop\");\n        adj[u].push_back(v); adj[v].push_back(u);\n    }\n  \
    \  KCoreDecomposition r{std::vector<int>(n),std::vector<int>(n)};\n    auto& d=r.core;\
    \ auto& order=r.order;\n    int max_deg=0;\n    for (int u=0;u<n;++u) { d[u]=int(adj[u].size());\
    \ max_deg=std::max(max_deg,d[u]); }\n    std::vector<int> first(std::size_t(max_deg)+1),pos(n);\n\
    \    for (int x:d) ++first[x];\n    for (int x=0,i=0;x<=max_deg;++x) { int count=first[x];\
    \ first[x]=i; i+=count; }\n    auto next=first;\n    for (int u=0;u<n;++u) { pos[u]=next[d[u]]++;\
    \ order[pos[u]]=u; }\n    for (int u:order) {\n        for (int v:adj[u]) if (d[v]>d[u])\
    \ {\n            const int j=first[d[v]]++, w=order[j];\n            std::swap(order[pos[v]],order[j]);\
    \ std::swap(pos[v],pos[w]);\n            --d[v];\n        }\n        r.degeneracy=std::max(r.degeneracy,d[u]);\n\
    \    }\n    return r;\n}\n\n} // namespace eez::daily\n#line 2 \"daily/tree/TreePathDifference.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/tree/TreePathDifference.hpp.html\n\
    #line 2 \"daily/tree/HeavyLightDecomposition.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/tree/HeavyLightDecomposition.hpp.html\n\
    \n#include <array>\n#line 11 \"daily/tree/HeavyLightDecomposition.hpp\"\n\nnamespace\
    \ eez::daily {\n\nclass HeavyLightDecomposition {\npublic:\n    struct Segment\
    \ { int l,r; bool reversed; };\n\nprivate:\n    std::vector<int> par,dep,sub,head,pos,vertex;\n\
    \    void check(int v) const {\n        if(v<0 || v>=size()) throw std::out_of_range(\"\
    tree vertex\");\n    }\n\npublic:\n    HeavyLightDecomposition(int n,std::span<const\
    \ std::pair<int,int>> edges,int root=0) {\n        if(n<0 || edges.size()!=(n==0?0:std::size_t(n-1))\
    \ ||\n           root<0 || (n ? root>=n : root!=0))\n            throw std::invalid_argument(\"\
    invalid tree size or root\");\n        if(!n) return;\n        std::vector<std::vector<int>>\
    \ graph(n);\n        for(auto [u,v]:edges) {\n            if(u<0 || u>=n || v<0\
    \ || v>=n || u==v)\n                throw std::invalid_argument(\"invalid tree\
    \ edge\");\n            graph[u].push_back(v); graph[v].push_back(u);\n      \
    \  }\n        par.assign(n,-2);\n        dep.resize(n);\n        par[root]=-1;\n\
    \        std::vector<int> order{root};\n        for(std::size_t i=0;i<order.size();++i)\
    \ {\n            int u=order[i];\n            for(int v:graph[u]) if(v!=par[u])\
    \ {\n                if(par[v]!=-2) throw std::invalid_argument(\"tree has a cycle\"\
    );\n                par[v]=u;\n                dep[v]=dep[u]+1;\n            \
    \    order.push_back(v);\n            }\n        }\n        if(int(order.size())!=n)\
    \ throw std::invalid_argument(\"tree disconnected\");\n        sub.assign(n,1);\n\
    \        std::vector<int> heavy(n,-1);\n        for(int i=n;i-- > 0;) {\n    \
    \        int u=order[i],p=par[u];\n            if(p==-1) continue;\n         \
    \   sub[p]+=sub[u];\n            if(heavy[p]==-1 || sub[heavy[p]]<sub[u]) heavy[p]=u;\n\
    \        }\n        head.resize(n); pos.resize(n);\n        vertex.reserve(n);\n\
    \        std::vector<int> pending{root};\n        while(!pending.empty()) {\n\
    \            int h=pending.back();\n            pending.pop_back();\n        \
    \    for(int u=h;u!=-1;u=heavy[u]) {\n                head[u]=h;\n           \
    \     pos[u]=int(vertex.size());\n                vertex.push_back(u);\n     \
    \           // LIFO: deeper light subtrees must precede higher siblings.\n   \
    \             for(int v:graph[u]) if(par[v]==u && v!=heavy[u]) pending.push_back(v);\n\
    \            }\n        }\n    }\n\n    int size() const { return int(vertex.size());\
    \ }\n    int position(int v) const { check(v); return pos[v]; }\n    int vertex_at(int\
    \ i) const { return vertex.at(i); }\n    int parent(int v) const { check(v); return\
    \ par[v]; }\n    int depth(int v) const { check(v); return dep[v]; }\n\n    int\
    \ lca(int u,int v) const {\n        check(u); check(v);\n        while(head[u]!=head[v])\
    \ {\n            if(dep[head[u]]<dep[head[v]]) std::swap(u,v);\n            u=par[head[u]];\n\
    \        }\n        return dep[u]<dep[v]?u:v;\n    }\n    // k = 0 gives v; -1\
    \ if the requested ancestor doesn't exist.\n    int ancestor(int v,int k) const\
    \ {\n        check(v);\n        if(k<0) throw std::out_of_range(\"negative ancestor\
    \ level\");\n        if(k>dep[v]) return -1;\n        while(k>dep[v]-dep[head[v]])\
    \ {\n            k-=dep[v]-dep[head[v]]+1;\n            v=par[head[v]];\n    \
    \    }\n        return vertex[pos[v]-k];\n    }\n    // k = 0 gives u, -1 when\
    \ beyond v along the directed path u -> v.\n    int kth_on_path(int u,int v,int\
    \ k) const {\n        if(k<0) throw std::out_of_range(\"negative path index\"\
    );\n        const int a=lca(u,v),left=dep[u]-dep[a],right=dep[v]-dep[a];\n   \
    \     if(k>left+right) return -1;\n        return k<=left ? ancestor(u,k) : ancestor(v,left+right-k);\n\
    \    }\n    std::pair<int,int> subtree(int v) const {\n        check(v);\n   \
    \     return {pos[v],pos[v]+sub[v]};\n    }\n\n    // Emit disjoint pieces in\
    \ u -> v order. If edges=true, each position\n    // refers to the edge joining\
    \ a vertex to its canonical parent.\n    template<class Emit>\n    void for_each_path(int\
    \ u,int v,Emit emit,bool edges=false) const {\n        check(u); check(v);\n \
    \       std::array<Segment,std::numeric_limits<unsigned>::digits> tail;\n    \
    \    std::size_t count=0;\n        while(head[u]!=head[v]) {\n            if(dep[head[u]]>=dep[head[v]])\
    \ {\n                emit(Segment{pos[head[u]],pos[u]+1,true});\n            \
    \    u=par[head[u]];\n            } else {\n                tail[count++]={pos[head[v]],pos[v]+1,false};\n\
    \                v=par[head[v]];\n            }\n        }\n        if(pos[u]<=pos[v])\
    \ {\n            int l=pos[u]+int(edges);\n            if(l<=pos[v]) emit(Segment{l,pos[v]+1,false});\n\
    \        } else {\n            int l=pos[v]+int(edges);\n            if(l<=pos[u])\
    \ emit(Segment{l,pos[u]+1,true});\n        }\n        while(count) emit(tail[--count]);\n\
    \    }\n\n    // Emit at most two disjoint half-open intervals in canonical positions.\n\
    \    template<class Emit>\n    void for_each_rerooted_subtree(int v,int root,Emit\
    \ emit) const {\n        check(v); check(root);\n        auto [l,r]=subtree(v);\n\
    \        if(v==root) emit(0,size());\n        else if(pos[root]<l || pos[root]>=r)\
    \ emit(l,r);\n        else {\n            auto [a,b]=subtree(ancestor(root,dep[root]-dep[v]-1));\n\
    \            if(a>0) emit(0,a);\n            if(b<size()) emit(b,size());\n  \
    \      }\n    }\n};\n\n} // namespace eez::daily\n#line 7 \"daily/tree/TreePathDifference.hpp\"\
    \n\nnamespace eez::daily {\n\n// Offline additive updates on fixed tree paths;\
    \ snapshots do not consume them.\ntemplate<class T>\nclass TreePathDifference\
    \ {\n    HeavyLightDecomposition hld_;\n    std::vector<T> dv_,de_;\n    std::vector<int>\
    \ edge_child_;\n\n    std::vector<T> collect(std::vector<T> d) const {\n     \
    \   for (int i=hld_.size();i-->0;) {\n            int u=hld_.vertex_at(i), p=hld_.parent(u);\n\
    \            if (p!=-1) d[p]+=d[u];\n        }\n        return d;\n    }\n\npublic:\n\
    \    TreePathDifference(int n,std::span<const std::pair<int,int>> edges,int root=0,T\
    \ zero=T{})\n      :hld_(n,edges,root),dv_(n,zero),de_(n,zero) {\n        edge_child_.reserve(edges.size());\n\
    \        for (auto [u,v]:edges) edge_child_.push_back(hld_.parent(u)==v ? u:v);\n\
    \    }\n\n    void add_vertices(int u,int v,const T& delta) {\n        int a=hld_.lca(u,v),p=hld_.parent(a);\n\
    \        if (u!=a) dv_[u]+=delta;\n        if (v!=a) dv_[v]+=delta;\n        if\
    \ (u==v) dv_[a]+=delta;\n        else if (u!=a && v!=a) dv_[a]-=delta;\n     \
    \   if (p!=-1) dv_[p]-=delta;\n    }\n    void add_edges(int u,int v,const T&\
    \ delta) {\n        int a=hld_.lca(u,v);\n        if (u==v) return;\n        if\
    \ (u!=a) de_[u]+=delta;\n        if (v!=a) de_[v]+=delta;\n        de_[a]-=delta;\n\
    \        if (u!=a && v!=a) de_[a]-=delta;\n    }\n    std::vector<T> vertex_values()\
    \ const { return collect(dv_); }\n    std::vector<T> edge_values() const {\n \
    \       auto d=collect(de_);\n        std::vector<T> answer;\n        answer.reserve(edge_child_.size());\n\
    \        for (int u:edge_child_) answer.push_back(std::move(d[u]));\n        return\
    \ answer;\n    }\n};\n\n} // namespace eez::daily\n#line 2 \"daily/tree/TreePathLift.hpp\"\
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
    #line 8 \"tests/daily_structured_graph.cpp\"\n#include <cassert>\n#line 10 \"\
    tests/daily_structured_graph.cpp\"\n#include <numeric>\n#include <random>\n#include\
    \ <string>\n\nnamespace {\nusing namespace eez::daily;\nusing ll=long long;\n\
    using E=std::pair<int,int>;\nstd::mt19937 rng(19408001);\nint pick(int n) { return\
    \ int(rng()%n); }\n\nvoid bounded() {\n    for (int z=0;z<2600;++z) {\n      \
    \  int n=2+pick(5),m=pick(8);\n        std::vector<BoundedFlowEdge> es;\n    \
    \    std::vector<ll> want(n),cur(n);\n        for (int i=0;i<m;++i) {\n      \
    \      int u=pick(n),v=pick(n),x=pick(3),y=x+pick(3);\n            es.push_back({u,v,x,y});\n\
    \            if (z%3==0) {\n                auto f=x+pick(y-x+1);\n          \
    \      want[u]+=f; want[v]-=f;\n            }\n        }\n        if (z%3==1)\
    \ {\n            for (auto& v:want) v=pick(9)-4;\n            want.back()-=std::accumulate(want.begin(),want.end(),0LL);\n\
    \        }\n        if (z%3==2) { want[0]=pick(6); want.back()=-want[0]; }\n \
    \       auto brute=[&](auto&& self,int i)->bool {\n            if (i==m) return\
    \ cur==want;\n            auto [u,v,a,b]=es[i];\n            for (ll f=a;f<=b;++f)\
    \ {\n                cur[u]+=f; cur[v]-=f;\n                if (self(self,i+1))\
    \ return true;\n                cur[u]-=f; cur[v]+=f;\n            }\n       \
    \     return false;\n        };\n        bool possible=brute(brute,0);\n     \
    \   auto ans=z%3==2 ? bounded_flow(n,es,0,n-1,want[0]):bounded_circulation(n,es,want);\n\
    \        assert(bool(ans)==possible);\n        if (!ans) continue;\n        std::fill(cur.begin(),cur.end(),0);\n\
    \        assert(ans->size()==es.size());\n        for (int i=0;i<m;++i) {\n  \
    \          auto [u,v,a,b]=es[i];\n            assert(a<=(*ans)[i] && (*ans)[i]<=b);\n\
    \            cur[u]+=(*ans)[i]; cur[v]-=(*ans)[i];\n        }\n        assert(cur==want);\n\
    \    }\n    constexpr ll max=std::numeric_limits<ll>::max();\n    std::vector<BoundedFlowEdge>\
    \ huge{{0,1,max,max}};\n    auto ans=bounded_flow(2,huge,0,1,max);\n    assert(ans\
    \ && (*ans)[0]==max && !bounded_circulation(2,huge));\n    assert(bounded_circulation(0,{})->empty());\n\
    }\nvoid core() {\n    for (int z=0;z<2000;++z) {\n        int n=pick(22), m=n>=2\
    \ ? pick(55):0;\n        std::vector<E> es;\n        std::vector<int> d(n);\n\
    \        for (int i=0;i<m;++i) {\n            int u=pick(n),v=pick(n-1);\n   \
    \         v+=v>=u;\n            es.emplace_back(u,v); ++d[u]; ++d[v];\n      \
    \  }\n        std::vector<int> want(n), pos(n,-1);\n        for (int k=1;k<=m;++k)\
    \ {\n            auto degree=d;\n            bool change;\n            do {\n\
    \                change=false;\n                for (int u=0;u<n;++u) if (degree[u]>=0\
    \ && degree[u]<k) {\n                    change=true; degree[u]=-1;\n        \
    \            for (auto [a,b]:es) {\n                        if (a==u && degree[b]>=0)\
    \ --degree[b];\n                        if (b==u && degree[a]>=0) --degree[a];\n\
    \                    }\n                }\n            } while (change);\n   \
    \         for (int u=0;u<n;++u) if (degree[u]>=0) want[u]=k;\n        }\n    \
    \    auto r=k_core_decomposition(n,es);\n        assert(r.core==want);\n     \
    \   assert(r.degeneracy==(n ? *std::max_element(want.begin(),want.end()):0));\n\
    \        for (int i=0;i<n;++i) { int u=r.order[i]; assert(pos[u]<0); pos[u]=i;\
    \ }\n        std::vector<int> later(n);\n        for (auto [u,v]:es) { if (pos[v]<pos[u])\
    \ std::swap(u,v); ++later[u]; }\n        for (int u=0;u<n;++u) {\n           \
    \ assert(later[u]<=r.core[u]);\n            if (pos[u]>0) assert(r.core[u]>=r.core[r.order[pos[u]-1]]);\n\
    \        }\n    }\n}\nvoid johnson() {\n    for (int z=0;z<1600;++z) {\n     \
    \   int n=1+pick(15),m=pick(60);\n        std::vector<int> h(n);\n        for\
    \ (auto& x:h) x=pick(41)-20;\n        std::vector<JohnsonShortestPaths::Edge>\
    \ es;\n        std::vector<BellmanFordEdge> bs;\n        for (int i=0;i<m;++i)\
    \ {\n            int u=pick(n),v=pick(n),w=pick(5)+h[v]-h[u];\n            es.push_back({u,v,w});\
    \ bs.push_back({u,v,w});\n        }\n        JohnsonShortestPaths p(n,es);\n \
    \       for (int s=0;s<n;++s) {\n            auto a=p.from(s);\n            auto\
    \ b=bellman_ford(n,bs,s);\n            for (int t=0;t<n;++t) {\n             \
    \   if (b.state[t]==BellmanFordResult::State::unreachable) {\n               \
    \     assert(!a.distance[t] && a.edge_path(t).empty()); continue;\n          \
    \      }\n                assert(a.distance[t]==b.distance[t]);\n            \
    \    auto path=a.edge_path(t);\n                assert(path.size()<std::size_t(n));\n\
    \                ll cost=0; int u=s;\n                for (auto i:path) {\n  \
    \                  auto [v,w,x]=es[i];\n                    assert(v==u); u=w;\
    \ cost+=x;\n                }\n                assert(u==t && cost==b.distance[t]);\n\
    \            }\n        }\n    }\n    {\n        const std::vector<JohnsonShortestPaths::Edge>\
    \ es{{0,1,2},{2,3,-4},{3,2,3}};\n        try { JohnsonShortestPaths p(4,es); assert(false);\
    \ } catch (const std::invalid_argument&) {}\n    }\n    {\n        constexpr ll\
    \ max=std::numeric_limits<ll>::max();\n        constexpr ll min=std::numeric_limits<ll>::min();\n\
    \        std::vector<JohnsonShortestPaths::Edge> extremes{{0,1,min},{1,2,max}};\n\
    \        JohnsonShortestPaths wide(3,extremes);\n        assert(wide.from(0).distance[1]==min);\n\
    \        assert(wide.from(0).distance[2]==-1);\n        assert(wide.from(1).distance[2]==max);\n\
    \        assert(wide.from(1).distance[1]==0);\n        std::vector<JohnsonShortestPaths::Edge>\
    \ es{{0,1,max}};\n        assert(JohnsonShortestPaths(2,es).from(0).distance[1]==max);\n\
    \        es.push_back({1,2,1});\n        try { JohnsonShortestPaths(3,es).from(0);\
    \ assert(false); } catch (const std::overflow_error&) {}\n    }\n}\nvoid tree()\
    \ {\n    auto op=[](const std::string& a,const std::string& b) { return a+b; };\n\
    \    using Lift=TreePathLift<std::string,decltype(op)>;\n    for (int z=0;z<1400;++z)\
    \ {\n        int n=1+pick(42);\n        std::vector<E> edges;\n        std::vector<Lift::Edge>\
    \ fold_edges;\n        struct Arc { int to, id; char label; };\n        std::vector<std::vector<Arc>>\
    \ g(n);\n        const bool connected=z%2==0;\n        for (int u=1;u<n;++u) if\
    \ (connected || pick(4)!=0) {\n            int v=pick(u);\n            auto a=char('a'+pick(26)),\
    \ b=char('A'+pick(26));\n            int id=int(edges.size());\n            edges.emplace_back(u,v);\n\
    \            fold_edges.push_back({u,v,std::string(1,a),std::string(1,b)});\n\
    \            g[u].push_back({v,id,a}); g[v].push_back({u,id,b});\n        }\n\
    \        std::vector<int> pref(n);\n        std::iota(pref.rbegin(),pref.rend(),0);\n\
    \        Lift f(n,fold_edges,\"\",op,pref);\n        std::vector<int> root(n,-1),par(n,-1),depth(n);\n\
    \        for (int s:pref) if (root[s]<0) {\n            std::vector<int> q{s};\n\
    \            root[s]=s;\n            for (std::size_t i=0;i<q.size();++i) for\
    \ (auto a:g[q[i]]) if (root[a.to]<0) {\n                root[a.to]=s; par[a.to]=q[i];\
    \ depth[a.to]=depth[q[i]]+1; q.push_back(a.to);\n            }\n        }\n  \
    \      for (int u=0;u<n;++u) {\n            assert(f.root(u)==root[u] && f.depth(u)==depth[u]);\n\
    \            for (int k=0,v=u;k<=depth[u]+1;++k,v=v<0?-1:par[v]) assert(f.ancestor(u,k)==v);\n\
    \        }\n        std::optional<TreePathDifference<ll>> d;\n        if (connected)\
    \ d.emplace(n,edges,pick(n));\n        std::vector<ll> vertex(n),edge(edges.size());\n\
    \        for (int i=0;i<62;++i) {\n            int a=pick(n),b=pick(n);\n    \
    \        std::vector<int> q{a},p(n,-1),id(n);\n            std::vector<char> label(n);\n\
    \            p[a]=a;\n            for (std::size_t j=0;j<q.size();++j) for (auto\
    \ arc:g[q[j]]) if (p[arc.to]<0) {\n                p[arc.to]=q[j]; id[arc.to]=arc.id;\
    \ label[arc.to]=arc.label; q.push_back(arc.to);\n            }\n            if\
    \ (p[b]<0) {\n                assert(f.lca(a,b)==-1 && !f.fold(a,b) && f.kth_on_path(a,b,0)==-1);\n\
    \                continue;\n            }\n            std::vector<int> walk;\n\
    \            std::string str;\n            ll x=pick(27)-13,y=pick(27)-13;\n \
    \           for (int u=b;u!=a;u=p[u]) {\n                walk.push_back(u); str.push_back(label[u]);\n\
    \                vertex[u]+=x; edge[id[u]]+=y;\n            }\n            vertex[a]+=x;\
    \ walk.push_back(a);\n            std::reverse(walk.begin(),walk.end()); std::reverse(str.begin(),str.end());\n\
    \            assert(f.fold(a,b)==str);\n            int w=*std::min_element(walk.begin(),walk.end(),[&](int\
    \ u,int v) { return depth[u]<depth[v]; });\n            assert(f.lca(a,b)==w);\n\
    \            int count=int(std::find(walk.begin(),walk.end(),w)-walk.begin());\n\
    \            assert(f.fold_up(a,count)==str.substr(0,count));\n            assert(!f.fold_up(a,depth[a]+1));\n\
    \            for (std::size_t j=0;j<walk.size();++j) assert(f.kth_on_path(a,b,int(j))==walk[j]);\n\
    \            assert(f.kth_on_path(a,b,int(walk.size()))==-1);\n            if\
    \ (d) {\n                d->add_vertices(a,b,x); d->add_edges(a,b,y);\n      \
    \          if (i%23==0) assert(d->vertex_values()==vertex && d->edge_values()==edge);\n\
    \            }\n        }\n        if (d) assert(d->vertex_values()==vertex &&\
    \ d->edge_values()==edge);\n    }\n    const std::vector<Lift::Edge> parallel{{0,1,\"\
    a\",\"b\"},{0,1,\"x\",\"y\"}};\n    try { Lift(2,parallel,\"\",op); assert(false);\
    \ } catch (const std::invalid_argument&) {}\n    assert(TreePathDifference<ll>(0,{}).edge_values().empty());\n\
    \    TreePathDifference<ll> lone(1,{});\n    lone.add_vertices(0,0,std::numeric_limits<ll>::max());\n\
    \    lone.add_edges(0,0,std::numeric_limits<ll>::min());\n    assert(lone.vertex_values()[0]==std::numeric_limits<ll>::max()\
    \ && lone.edge_values().empty());\n}\n}\nint main() { bounded(); core(); johnson();\
    \ tree(); }\n"
  code: "#include \"../daily/graph/BellmanFord.hpp\"\n#include \"../daily/graph/BoundedFlow.hpp\"\
    \n#include \"../daily/graph/JohnsonShortestPaths.hpp\"\n#include \"../daily/graph/KCoreDecomposition.hpp\"\
    \n#include \"../daily/tree/TreePathDifference.hpp\"\n#include \"../daily/tree/TreePathLift.hpp\"\
    \n#include <algorithm>\n#include <cassert>\n#include <limits>\n#include <numeric>\n\
    #include <random>\n#include <string>\n\nnamespace {\nusing namespace eez::daily;\n\
    using ll=long long;\nusing E=std::pair<int,int>;\nstd::mt19937 rng(19408001);\n\
    int pick(int n) { return int(rng()%n); }\n\nvoid bounded() {\n    for (int z=0;z<2600;++z)\
    \ {\n        int n=2+pick(5),m=pick(8);\n        std::vector<BoundedFlowEdge>\
    \ es;\n        std::vector<ll> want(n),cur(n);\n        for (int i=0;i<m;++i)\
    \ {\n            int u=pick(n),v=pick(n),x=pick(3),y=x+pick(3);\n            es.push_back({u,v,x,y});\n\
    \            if (z%3==0) {\n                auto f=x+pick(y-x+1);\n          \
    \      want[u]+=f; want[v]-=f;\n            }\n        }\n        if (z%3==1)\
    \ {\n            for (auto& v:want) v=pick(9)-4;\n            want.back()-=std::accumulate(want.begin(),want.end(),0LL);\n\
    \        }\n        if (z%3==2) { want[0]=pick(6); want.back()=-want[0]; }\n \
    \       auto brute=[&](auto&& self,int i)->bool {\n            if (i==m) return\
    \ cur==want;\n            auto [u,v,a,b]=es[i];\n            for (ll f=a;f<=b;++f)\
    \ {\n                cur[u]+=f; cur[v]-=f;\n                if (self(self,i+1))\
    \ return true;\n                cur[u]-=f; cur[v]+=f;\n            }\n       \
    \     return false;\n        };\n        bool possible=brute(brute,0);\n     \
    \   auto ans=z%3==2 ? bounded_flow(n,es,0,n-1,want[0]):bounded_circulation(n,es,want);\n\
    \        assert(bool(ans)==possible);\n        if (!ans) continue;\n        std::fill(cur.begin(),cur.end(),0);\n\
    \        assert(ans->size()==es.size());\n        for (int i=0;i<m;++i) {\n  \
    \          auto [u,v,a,b]=es[i];\n            assert(a<=(*ans)[i] && (*ans)[i]<=b);\n\
    \            cur[u]+=(*ans)[i]; cur[v]-=(*ans)[i];\n        }\n        assert(cur==want);\n\
    \    }\n    constexpr ll max=std::numeric_limits<ll>::max();\n    std::vector<BoundedFlowEdge>\
    \ huge{{0,1,max,max}};\n    auto ans=bounded_flow(2,huge,0,1,max);\n    assert(ans\
    \ && (*ans)[0]==max && !bounded_circulation(2,huge));\n    assert(bounded_circulation(0,{})->empty());\n\
    }\nvoid core() {\n    for (int z=0;z<2000;++z) {\n        int n=pick(22), m=n>=2\
    \ ? pick(55):0;\n        std::vector<E> es;\n        std::vector<int> d(n);\n\
    \        for (int i=0;i<m;++i) {\n            int u=pick(n),v=pick(n-1);\n   \
    \         v+=v>=u;\n            es.emplace_back(u,v); ++d[u]; ++d[v];\n      \
    \  }\n        std::vector<int> want(n), pos(n,-1);\n        for (int k=1;k<=m;++k)\
    \ {\n            auto degree=d;\n            bool change;\n            do {\n\
    \                change=false;\n                for (int u=0;u<n;++u) if (degree[u]>=0\
    \ && degree[u]<k) {\n                    change=true; degree[u]=-1;\n        \
    \            for (auto [a,b]:es) {\n                        if (a==u && degree[b]>=0)\
    \ --degree[b];\n                        if (b==u && degree[a]>=0) --degree[a];\n\
    \                    }\n                }\n            } while (change);\n   \
    \         for (int u=0;u<n;++u) if (degree[u]>=0) want[u]=k;\n        }\n    \
    \    auto r=k_core_decomposition(n,es);\n        assert(r.core==want);\n     \
    \   assert(r.degeneracy==(n ? *std::max_element(want.begin(),want.end()):0));\n\
    \        for (int i=0;i<n;++i) { int u=r.order[i]; assert(pos[u]<0); pos[u]=i;\
    \ }\n        std::vector<int> later(n);\n        for (auto [u,v]:es) { if (pos[v]<pos[u])\
    \ std::swap(u,v); ++later[u]; }\n        for (int u=0;u<n;++u) {\n           \
    \ assert(later[u]<=r.core[u]);\n            if (pos[u]>0) assert(r.core[u]>=r.core[r.order[pos[u]-1]]);\n\
    \        }\n    }\n}\nvoid johnson() {\n    for (int z=0;z<1600;++z) {\n     \
    \   int n=1+pick(15),m=pick(60);\n        std::vector<int> h(n);\n        for\
    \ (auto& x:h) x=pick(41)-20;\n        std::vector<JohnsonShortestPaths::Edge>\
    \ es;\n        std::vector<BellmanFordEdge> bs;\n        for (int i=0;i<m;++i)\
    \ {\n            int u=pick(n),v=pick(n),w=pick(5)+h[v]-h[u];\n            es.push_back({u,v,w});\
    \ bs.push_back({u,v,w});\n        }\n        JohnsonShortestPaths p(n,es);\n \
    \       for (int s=0;s<n;++s) {\n            auto a=p.from(s);\n            auto\
    \ b=bellman_ford(n,bs,s);\n            for (int t=0;t<n;++t) {\n             \
    \   if (b.state[t]==BellmanFordResult::State::unreachable) {\n               \
    \     assert(!a.distance[t] && a.edge_path(t).empty()); continue;\n          \
    \      }\n                assert(a.distance[t]==b.distance[t]);\n            \
    \    auto path=a.edge_path(t);\n                assert(path.size()<std::size_t(n));\n\
    \                ll cost=0; int u=s;\n                for (auto i:path) {\n  \
    \                  auto [v,w,x]=es[i];\n                    assert(v==u); u=w;\
    \ cost+=x;\n                }\n                assert(u==t && cost==b.distance[t]);\n\
    \            }\n        }\n    }\n    {\n        const std::vector<JohnsonShortestPaths::Edge>\
    \ es{{0,1,2},{2,3,-4},{3,2,3}};\n        try { JohnsonShortestPaths p(4,es); assert(false);\
    \ } catch (const std::invalid_argument&) {}\n    }\n    {\n        constexpr ll\
    \ max=std::numeric_limits<ll>::max();\n        constexpr ll min=std::numeric_limits<ll>::min();\n\
    \        std::vector<JohnsonShortestPaths::Edge> extremes{{0,1,min},{1,2,max}};\n\
    \        JohnsonShortestPaths wide(3,extremes);\n        assert(wide.from(0).distance[1]==min);\n\
    \        assert(wide.from(0).distance[2]==-1);\n        assert(wide.from(1).distance[2]==max);\n\
    \        assert(wide.from(1).distance[1]==0);\n        std::vector<JohnsonShortestPaths::Edge>\
    \ es{{0,1,max}};\n        assert(JohnsonShortestPaths(2,es).from(0).distance[1]==max);\n\
    \        es.push_back({1,2,1});\n        try { JohnsonShortestPaths(3,es).from(0);\
    \ assert(false); } catch (const std::overflow_error&) {}\n    }\n}\nvoid tree()\
    \ {\n    auto op=[](const std::string& a,const std::string& b) { return a+b; };\n\
    \    using Lift=TreePathLift<std::string,decltype(op)>;\n    for (int z=0;z<1400;++z)\
    \ {\n        int n=1+pick(42);\n        std::vector<E> edges;\n        std::vector<Lift::Edge>\
    \ fold_edges;\n        struct Arc { int to, id; char label; };\n        std::vector<std::vector<Arc>>\
    \ g(n);\n        const bool connected=z%2==0;\n        for (int u=1;u<n;++u) if\
    \ (connected || pick(4)!=0) {\n            int v=pick(u);\n            auto a=char('a'+pick(26)),\
    \ b=char('A'+pick(26));\n            int id=int(edges.size());\n            edges.emplace_back(u,v);\n\
    \            fold_edges.push_back({u,v,std::string(1,a),std::string(1,b)});\n\
    \            g[u].push_back({v,id,a}); g[v].push_back({u,id,b});\n        }\n\
    \        std::vector<int> pref(n);\n        std::iota(pref.rbegin(),pref.rend(),0);\n\
    \        Lift f(n,fold_edges,\"\",op,pref);\n        std::vector<int> root(n,-1),par(n,-1),depth(n);\n\
    \        for (int s:pref) if (root[s]<0) {\n            std::vector<int> q{s};\n\
    \            root[s]=s;\n            for (std::size_t i=0;i<q.size();++i) for\
    \ (auto a:g[q[i]]) if (root[a.to]<0) {\n                root[a.to]=s; par[a.to]=q[i];\
    \ depth[a.to]=depth[q[i]]+1; q.push_back(a.to);\n            }\n        }\n  \
    \      for (int u=0;u<n;++u) {\n            assert(f.root(u)==root[u] && f.depth(u)==depth[u]);\n\
    \            for (int k=0,v=u;k<=depth[u]+1;++k,v=v<0?-1:par[v]) assert(f.ancestor(u,k)==v);\n\
    \        }\n        std::optional<TreePathDifference<ll>> d;\n        if (connected)\
    \ d.emplace(n,edges,pick(n));\n        std::vector<ll> vertex(n),edge(edges.size());\n\
    \        for (int i=0;i<62;++i) {\n            int a=pick(n),b=pick(n);\n    \
    \        std::vector<int> q{a},p(n,-1),id(n);\n            std::vector<char> label(n);\n\
    \            p[a]=a;\n            for (std::size_t j=0;j<q.size();++j) for (auto\
    \ arc:g[q[j]]) if (p[arc.to]<0) {\n                p[arc.to]=q[j]; id[arc.to]=arc.id;\
    \ label[arc.to]=arc.label; q.push_back(arc.to);\n            }\n            if\
    \ (p[b]<0) {\n                assert(f.lca(a,b)==-1 && !f.fold(a,b) && f.kth_on_path(a,b,0)==-1);\n\
    \                continue;\n            }\n            std::vector<int> walk;\n\
    \            std::string str;\n            ll x=pick(27)-13,y=pick(27)-13;\n \
    \           for (int u=b;u!=a;u=p[u]) {\n                walk.push_back(u); str.push_back(label[u]);\n\
    \                vertex[u]+=x; edge[id[u]]+=y;\n            }\n            vertex[a]+=x;\
    \ walk.push_back(a);\n            std::reverse(walk.begin(),walk.end()); std::reverse(str.begin(),str.end());\n\
    \            assert(f.fold(a,b)==str);\n            int w=*std::min_element(walk.begin(),walk.end(),[&](int\
    \ u,int v) { return depth[u]<depth[v]; });\n            assert(f.lca(a,b)==w);\n\
    \            int count=int(std::find(walk.begin(),walk.end(),w)-walk.begin());\n\
    \            assert(f.fold_up(a,count)==str.substr(0,count));\n            assert(!f.fold_up(a,depth[a]+1));\n\
    \            for (std::size_t j=0;j<walk.size();++j) assert(f.kth_on_path(a,b,int(j))==walk[j]);\n\
    \            assert(f.kth_on_path(a,b,int(walk.size()))==-1);\n            if\
    \ (d) {\n                d->add_vertices(a,b,x); d->add_edges(a,b,y);\n      \
    \          if (i%23==0) assert(d->vertex_values()==vertex && d->edge_values()==edge);\n\
    \            }\n        }\n        if (d) assert(d->vertex_values()==vertex &&\
    \ d->edge_values()==edge);\n    }\n    const std::vector<Lift::Edge> parallel{{0,1,\"\
    a\",\"b\"},{0,1,\"x\",\"y\"}};\n    try { Lift(2,parallel,\"\",op); assert(false);\
    \ } catch (const std::invalid_argument&) {}\n    assert(TreePathDifference<ll>(0,{}).edge_values().empty());\n\
    \    TreePathDifference<ll> lone(1,{});\n    lone.add_vertices(0,0,std::numeric_limits<ll>::max());\n\
    \    lone.add_edges(0,0,std::numeric_limits<ll>::min());\n    assert(lone.vertex_values()[0]==std::numeric_limits<ll>::max()\
    \ && lone.edge_values().empty());\n}\n}\nint main() { bounded(); core(); johnson();\
    \ tree(); }\n"
  dependsOn:
  - daily/graph/BellmanFord.hpp
  - daily/graph/BoundedFlow.hpp
  - daily/graph/MaxFlow.hpp
  - daily/graph/JohnsonShortestPaths.hpp
  - daily/graph/KCoreDecomposition.hpp
  - daily/tree/TreePathDifference.hpp
  - daily/tree/HeavyLightDecomposition.hpp
  - daily/tree/TreePathLift.hpp
  isVerificationFile: false
  path: tests/daily_structured_graph.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_structured_graph.cpp
layout: document
redirect_from:
- /library/tests/daily_structured_graph.cpp
- /library/tests/daily_structured_graph.cpp.html
title: tests/daily_structured_graph.cpp
---
