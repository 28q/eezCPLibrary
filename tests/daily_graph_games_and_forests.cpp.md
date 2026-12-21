---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/graph/DisjointDirectedPaths.hpp
    title: "\u8FBA\u7D20\u30FB\u5185\u90E8\u9802\u70B9\u7D20\u306A\u6709\u5411\u30D1\
      \u30B9\u306E\u6700\u5927\u96C6\u5408"
  - icon: ':warning:'
    path: daily/graph/GraphGameRetrograde.hpp
    title: "\u6709\u5411\u30B2\u30FC\u30E0\u30B0\u30E9\u30D5\u306E\u52DD\u6557\u3068\
      \u624B\u6570"
  - icon: ':heavy_check_mark:'
    path: daily/graph/MaxFlow.hpp
    title: "\u6700\u5927\u6D41\u30FB\u6700\u5C0F\u30AB\u30C3\u30C8"
  - icon: ':warning:'
    path: daily/graph/TournamentHamiltonian.hpp
    title: "\u30C8\u30FC\u30CA\u30E1\u30F3\u30C8\u306E\u30CF\u30DF\u30EB\u30C8\u30F3\
      \u8DEF\u30FB\u9589\u8DEF"
  - icon: ':warning:'
    path: daily/tree/AncestorClosedKnapsack.hpp
    title: "\u7956\u5148\u9078\u629E\u5236\u7D04\u4ED8\u304D\u30CA\u30C3\u30D7\u30B5\
      \u30C3\u30AF"
  - icon: ':heavy_check_mark:'
    path: daily/tree/OfflineTreePathMo.hpp
    title: "\u6728\u306E\u30D1\u30B9\u96C6\u5408\u306B\u5BFE\u3059\u308B\u4E00\u62EC\
      \u7167\u4F1A\uFF08Mo \u6CD5\uFF09"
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
  bundledCode: "#line 2 \"daily/graph/DisjointDirectedPaths.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/DisjointDirectedPaths.hpp.html\n\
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
    \ namespace eez::daily\n#line 2 \"daily/graph/GraphGameRetrograde.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/GraphGameRetrograde.hpp.html\n\
    #line 9 \"daily/graph/GraphGameRetrograde.hpp\"\n\nnamespace eez::daily {\nenum\
    \ class GraphGameOutcome { draw, win, lose };\nstruct GraphGameState {\n    GraphGameOutcome\
    \ outcome=GraphGameOutcome::draw;\n    int plies=-1;  // A winner minimizes termination\
    \ time, a loser maximizes it.\n    int next=-1;\n};\n\ninline std::vector<GraphGameState>\
    \ solve_graph_game(const std::vector<std::vector<int>>& graph) {\n    using Size=std::size_t;\n\
    \    if (graph.size()>static_cast<Size>(std::numeric_limits<int>::max()))\n  \
    \      throw std::length_error(\"game graph size\");\n    const int n=static_cast<int>(graph.size());\n\
    \    using Outcome=GraphGameOutcome;\n    std::vector<GraphGameState> ans(n);\n\
    \    std::vector<std::vector<int>> reverse(n);\n    std::vector<Size> remaining(n);\n\
    \    std::vector<int> queue;\n    for (int u=0;u<n;++u) {\n        remaining[u]=graph[u].size();\n\
    \        if (!remaining[u]) { ans[u]={Outcome::lose,0,-1}; queue.push_back(u);\
    \ }\n        for (int v:graph[u]) {\n            if (v<0 || v>=n) throw std::out_of_range(\"\
    game graph edge\");\n            reverse[v].push_back(u);\n        }\n    }\n\
    \    for (Size i=0;i<queue.size();++i) {\n        const int v=queue[i];\n    \
    \    for (int u:reverse[v]) if (ans[u].outcome==Outcome::draw) {\n           \
    \ if (ans[v].outcome==Outcome::lose) {\n                ans[u]={Outcome::win,ans[v].plies+1,v};\n\
    \                queue.push_back(u);\n            } else if (--remaining[u]==0)\
    \ {\n                ans[u]={Outcome::lose,ans[v].plies+1,v};\n              \
    \  queue.push_back(u);\n            }\n        }\n    }\n    for (int u=0;u<n;++u)\
    \ if (ans[u].outcome==Outcome::draw)\n        for (int v:graph[u]) if (ans[v].outcome==Outcome::draw)\
    \ { ans[u].next=v; break; }\n    return ans;\n}\n}  // namespace eez::daily\n\
    #line 2 \"daily/graph/TournamentHamiltonian.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/TournamentHamiltonian.hpp.html\n\
    #include <array>\n#line 5 \"daily/graph/TournamentHamiltonian.hpp\"\n#include\
    \ <optional>\n#line 8 \"daily/graph/TournamentHamiltonian.hpp\"\n\nnamespace eez::daily\
    \ {\n\n// beats(a,b) represents one orientation for each distinct unordered pair.\n\
    template<class Beats>\nstd::vector<int> tournament_hamiltonian_path(int n,Beats\
    \ beats) {\n    if (n<0) throw std::invalid_argument(\"negative tournament size\"\
    );\n    std::vector<int> path;\n    path.reserve(n);\n    for (int v=0;v<n;++v)\
    \ {\n        std::size_t lo=0,hi=path.size();\n        while (lo<hi) {\n     \
    \       const auto mid=lo+(hi-lo)/2;\n            if (beats(path[mid],v)) lo=mid+1;\
    \ else hi=mid;\n        }\n        path.insert(path.begin()+lo,v);\n    }\n  \
    \  return path;\n}\n\ntemplate<class Beats>\nstd::optional<std::vector<int>> tournament_hamiltonian_cycle(int\
    \ n,Beats beats) {\n    const auto path=tournament_hamiltonian_path(n,[&](int\
    \ a,int b){return beats(a,b);});\n    if (n<3) return std::nullopt;\n    int end=n-1;\n\
    \    while (end>=2 && !beats(path[end],path.front())) --end;\n    if (end<2) return\
    \ std::nullopt;\n    std::vector<int> cycle(path.begin(),path.begin()+end+1),incoming(n);\n\
    \    std::vector<bool> inside(n);\n    for (int v:cycle) inside[v]=true;\n   \
    \ for (int v=0;v<n;++v) if (!inside[v])\n        for (int u:cycle) incoming[v]+=int(beats(u,v));\n\
    \    auto enter=[&](int u) {\n        inside[u]=true;\n        for (int v=0;v<n;++v)\
    \ if (!inside[v]) incoming[v]+=int(beats(u,v));\n    };\n    while (cycle.size()<path.size())\
    \ {\n        const auto len=cycle.size();\n        int mixed=-1;\n        std::vector<int>\
    \ above,below;\n        for (int v=0;v<n;++v) if (!inside[v]) {\n            if\
    \ (!incoming[v]) above.push_back(v);\n            else if (static_cast<std::size_t>(incoming[v])==len)\
    \ below.push_back(v);\n            else { mixed=v; break; }\n        }\n     \
    \   if (mixed!=-1) {\n            for (std::size_t i=0;i<len;++i) if (beats(cycle[i],mixed)\
    \ && beats(mixed,cycle[(i+1)%len])) {\n                cycle.insert(cycle.begin()+i+1,mixed);\
    \ enter(mixed); break;\n            }\n            continue;\n        }\n    \
    \    int a=-1,b=-1;\n        for (int x:below) {\n            for (int y:above)\
    \ if (beats(x,y)) { a=x;b=y; break; }\n            if (a!=-1) break;\n       \
    \ }\n        if (a==-1) return std::nullopt;\n        const std::array pair{a,b};\n\
    \        cycle.insert(cycle.begin()+1,pair.begin(),pair.end());\n        enter(a);\
    \ enter(b);\n    }\n    return cycle;\n}\n}  // namespace eez::daily\n#line 2\
    \ \"daily/tree/AncestorClosedKnapsack.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/tree/AncestorClosedKnapsack.hpp.html\n\
    #line 4 \"daily/tree/AncestorClosedKnapsack.hpp\"\n#include <cstdint>\n#line 11\
    \ \"daily/tree/AncestorClosedKnapsack.hpp\"\n\nnamespace eez::daily {\nstruct\
    \ PrerequisiteItem { int parent; std::size_t weight; std::int64_t value; };\n\
    struct PrerequisiteSelection {\n    std::size_t weight;\n    std::int64_t value;\n\
    \    std::vector<int> vertices;\n};\n\nclass AncestorClosedKnapsack {\n    using\
    \ Size=std::size_t;\n    using Val=std::int64_t;\n    Size width_;\n    std::vector<PrerequisiteItem>\
    \ item_;\n    std::vector<int> order_;\n    std::vector<Size> after_;\n    std::vector<std::optional<Val>>\
    \ dp_;\n\n    static Val add(Val a,Val b) {\n        if ((b>0 && a>std::numeric_limits<Val>::max()-b)\
    \ ||\n            (b<0 && a<std::numeric_limits<Val>::min()-b))\n            throw\
    \ std::overflow_error(\"prerequisite value sum\");\n        return a+b;\n    }\n\
    \    auto& at(Size row,Size w) { return dp_[row*width_+w]; }\n    const auto&\
    \ at(Size row,Size w) const { return dp_[row*width_+w]; }\n    void check(Size\
    \ w) const { if (w>=width_) throw std::out_of_range(\"prerequisite capacity\"\
    ); }\n\npublic:\n    AncestorClosedKnapsack(std::span<const PrerequisiteItem>\
    \ items,Size capacity)\n        :width_(capacity+1),item_(items.begin(),items.end())\
    \ {\n        if (!width_ || items.size()>static_cast<Size>(std::numeric_limits<int>::max())\
    \ ||\n            items.size()+1>dp_.max_size()/width_) throw std::length_error(\"\
    prerequisite table size\");\n        const int n=static_cast<int>(items.size());\n\
    \        std::vector<std::vector<int>> child(n);\n        std::vector<int> roots;\n\
    \        for (int v=0;v<n;++v) {\n            const int p=items[v].parent;\n \
    \           if (p< -1 || p>=n) throw std::out_of_range(\"prerequisite parent\"\
    );\n            if (p==-1) roots.push_back(v); else child[p].push_back(v);\n \
    \       }\n        struct Frame { int v; Size i,row; };\n        std::vector<Frame>\
    \ stack;\n        auto push=[&](int v) {\n            stack.push_back({v,0,order_.size()});\n\
    \            order_.push_back(v); after_.push_back(0);\n        };\n        for\
    \ (int r:roots) {\n            push(r);\n            while (!stack.empty()) {\n\
    \                auto& x=stack.back();\n                if (x.i==child[x.v].size())\
    \ { after_[x.row]=order_.size(); stack.pop_back(); }\n                else push(child[x.v][x.i++]);\n\
    \            }\n        }\n        if (order_.size()!=items.size()) throw std::invalid_argument(\"\
    cyclic prerequisites\");\n        dp_.resize((order_.size()+1)*width_);\n    \
    \    at(order_.size(),0)=0;\n        for (Size i=order_.size();i-->0;) {\n   \
    \         const auto [p,w,v]=item_[order_[i]]; (void)p;\n            for (Size\
    \ j=0;j<width_;++j) {\n                auto& dst=at(i,j);\n                dst=at(after_[i],j);\n\
    \                if (j>=w && at(i+1,j-w)) {\n                    const Val take=add(v,*at(i+1,j-w));\n\
    \                    if (!dst || take>*dst) dst=take;\n                }\n   \
    \         }\n        }\n    }\n    std::optional<Val> exact_value(Size weight)\
    \ const { check(weight); return at(0,weight); }\n    std::optional<PrerequisiteSelection>\
    \ exact(Size weight) const {\n        const auto opt=exact_value(weight);\n  \
    \      if (!opt) return std::nullopt;\n        PrerequisiteSelection out{weight,*opt,{}};\n\
    \        for (Size i=0;i<order_.size();) {\n            if (at(after_[i],weight)==at(i,weight))\
    \ i=after_[i];\n            else { out.vertices.push_back(order_[i]); weight-=item_[order_[i]].weight;\
    \ ++i; }\n        }\n        return out;\n    }\n    PrerequisiteSelection best_at_most(Size\
    \ capacity) const {\n        check(capacity);\n        Size best=0;\n        for\
    \ (Size w=1;w<=capacity;++w)\n            if (at(0,w) && *at(0,w)>*at(0,best))\
    \ best=w;\n        return *exact(best);\n    }\n};\n}  // namespace eez::daily\n\
    #line 2 \"daily/tree/OfflineTreePathMo.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/tree/OfflineTreePathMo.hpp.html\n\
    #line 2 \"daily/tree/TreePathLift.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/tree/TreePathLift.hpp.html\n\
    #line 4 \"daily/tree/TreePathLift.hpp\"\n#include <bit>\n#line 11 \"daily/tree/TreePathLift.hpp\"\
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
    #line 5 \"daily/tree/OfflineTreePathMo.hpp\"\n#include <cmath>\n#line 10 \"daily/tree/OfflineTreePathMo.hpp\"\
    \n\nnamespace eez::daily {\n\n// answer(id,connected) sees exactly the vertex\
    \ set of the path, or the empty set.\n// add(v) and remove(v) act on an initially\
    \ empty set; the final set is empty.\ntemplate<class Add,class Remove,class Answer>\n\
    void run_offline_tree_path_mo(int n,std::span<const std::pair<int,int>> edges,\n\
    \                              std::span<const std::pair<int,int>> query,\n  \
    \                            Add add,Remove remove,Answer answer) {\n    using\
    \ Id=std::size_t;\n    auto one=[](char,char) { return char(0); };\n    using\
    \ Lift=TreePathLift<char,decltype(one)>;\n    std::vector<typename Lift::Edge>\
    \ lift;\n    lift.reserve(edges.size());\n    for (auto [u,v]:edges) lift.push_back({u,v,0,0});\n\
    \    const Lift tree(n,lift,0,one);\n    std::vector<std::vector<int>> g(n);\n\
    \    for (auto [u,v]:edges) { g[u].push_back(v); g[v].push_back(u); }\n    std::vector<Id>\
    \ enter(n),exit(n);\n    std::vector<int> euler;\n    struct Frame { int u,p;\
    \ Id i; };\n    std::vector<Frame> stack;\n    const auto push=[&](int u,int p)\
    \ {\n        enter[u]=euler.size(); euler.push_back(u); stack.push_back({u,p,0});\n\
    \    };\n    for (int s=0;s<n;++s) if (tree.root(s)==s) {\n        push(s,-1);\n\
    \        while (!stack.empty()) {\n            auto& frame=stack.back();\n   \
    \         const int u=frame.u;\n            if (frame.i==g[u].size()) { exit[u]=euler.size();\
    \ euler.push_back(u); stack.pop_back(); }\n            else {\n              \
    \  const int v=g[u][frame.i++];\n                if (v!=frame.p) push(v,u);\n\
    \            }\n        }\n    }\n    struct Interval { Id l,r,id; int extra;\
    \ };\n    std::vector<Interval> qs;\n    std::vector<Id> disconnected;\n    for\
    \ (Id i=0;i<query.size();++i) {\n        auto [u,v]=query[i];\n        const int\
    \ w=tree.lca(u,v);\n        if (w<0) { disconnected.push_back(i); continue; }\n\
    \        if (enter[u]>enter[v]) std::swap(u,v);\n        if (u==w) qs.push_back({enter[u],enter[v]+1,i,-1});\n\
    \        else qs.push_back({exit[u],enter[v]+1,i,w});\n    }\n    for (Id id:disconnected)\
    \ answer(id,false);\n    const Id block=std::max<Id>(1,static_cast<Id>(std::sqrt(static_cast<double>(euler.size()))));\n\
    \    std::sort(qs.begin(),qs.end(),[&](const auto& a,const auto& b){\n       \
    \ const Id x=a.l/block,y=b.l/block;\n        if (x!=y) return x<y;\n        return\
    \ x%2 ? a.r>b.r : a.r<b.r;\n    });\n    std::vector<bool> active(n);\n    auto\
    \ flip=[&](int v) {\n        if (active[v]) remove(v); else add(v);\n        active[v]=!active[v];\n\
    \    };\n    Id l=0,r=0;\n    for (auto [a,b,id,extra]:qs) {\n        while (l>a)\
    \ flip(euler[--l]);\n        while (r<b) flip(euler[r++]);\n        while (l<a)\
    \ flip(euler[l++]);\n        while (r>b) flip(euler[--r]);\n        if (extra!=-1)\
    \ flip(extra);\n        answer(id,true);\n        if (extra!=-1) flip(extra);\n\
    \    }\n    while (l<r) flip(euler[l++]);\n}\n}  // namespace eez::daily\n#line\
    \ 7 \"tests/daily_graph_games_and_forests.cpp\"\n#include <cassert>\n#line 9 \"\
    tests/daily_graph_games_and_forests.cpp\"\n#include <numeric>\n#include <random>\n\
    #include <set>\nusing namespace eez::daily;\nusing P=std::pair<int,int>;\n\nint\
    \ main() {\n    std::mt19937 rng(777829);\n    auto r=[&](int n) { return int(rng()%unsigned(n));\
    \ };\n    for (int rep=0;rep<1500;++rep) {\n        const int n=2+r(6),m=r(13),s=0,t=n-1;\n\
    \        std::vector<P> es;\n        for (int i=0;i<m;++i) es.emplace_back(r(n),r(n));\n\
    \        std::vector<P> resources;\n        auto dfs=[&](auto&& self,int u,int\
    \ vm,int em)->void {\n            if (u==t) { resources.emplace_back(vm ^ (1<<s)\
    \ ^ (1<<t),em); return; }\n            for (int i=0;i<m;++i) if (es[i].first==u\
    \ && !(vm&(1<<es[i].second)))\n                self(self,es[i].second,vm|(1<<es[i].second),em|(1<<i));\n\
    \        };\n        dfs(dfs,s,1<<s,0);\n        for (bool split:{false,true})\
    \ {\n            auto pack=[&](auto&& self,int i,int vm,int em)->int {\n     \
    \           if (i==int(resources.size())) return 0;\n                const auto\
    \ [v,e]=resources[i];\n                const int no=self(self,i+1,vm,em);\n  \
    \              return ((split && (v&vm)) || (em&e)) ? no : std::max(no,1+self(self,i+1,vm|v,em|e));\n\
    \            };\n            const int optimal=pack(pack,0,0,0);\n           \
    \ const auto got=maximum_disjoint_directed_paths(n,es,s,t,split?PathDisjointness::internal_vertex:PathDisjointness::edge);\n\
    \            assert(int(got.paths.size())==optimal);\n            int vm=0,em=0;\n\
    \            for (const auto& p:got.paths) {\n                assert(p.vertices.front()==s\
    \ && p.vertices.back()==t && p.vertices.size()==p.edge_ids.size()+1);\n      \
    \          int actual=1<<s;\n                for (std::size_t i=0;i<p.edge_ids.size();++i)\
    \ {\n                    const auto id=p.edge_ids[i];\n                    assert((es[id]==P{p.vertices[i],p.vertices[i+1]}));\n\
    \                    assert(!(em&(1<<id))); em|=1<<id;\n                    const\
    \ int bit=1<<p.vertices[i+1];\n                    assert(!(actual&bit)); actual|=bit;\n\
    \                }\n                if (split) {\n                    actual^=(1<<s)|(1<<t);\n\
    \                    assert(!(actual&vm)); vm|=actual;\n                }\n  \
    \          }\n            assert(int(got.cut_vertices.size()+got.cut_edges.size())==optimal);\n\
    \            int cut_v=0,cut_e=0;\n            for (int v:got.cut_vertices) cut_v|=1<<v;\n\
    \            for (auto e:got.cut_edges) cut_e|=1<<e;\n            for (auto [v,e]:resources)\
    \ assert((v&cut_v) || (e&cut_e));\n        }\n    }\n    for (int rep=0;rep<1300;++rep)\
    \ {\n        const int n=1+r(22);\n        std::vector<std::vector<int>> g(n);\n\
    \        for (int m=r(90);m--; ) { int u=r(n),v=r(n);g[u].push_back(v); }\n  \
    \      const auto got=solve_graph_game(g);\n        using O=GraphGameOutcome;\n\
    \        std::vector<O> out(n,O::draw);\n        for (int pass=0;pass<=n;++pass)\
    \ {\n            const auto before=out;\n            for (int u=0;u<n;++u) {\n\
    \                bool win=false,lose=true;\n                for (int v:g[u]) {\
    \ win|=before[v]==O::lose;lose&=before[v]==O::win; }\n                if (win)\
    \ out[u]=O::win;\n                else if (lose) out[u]=O::lose;\n           \
    \ }\n        }\n        const int inf=100000;\n        std::vector<int> len(n,inf);\n\
    \        for (int pass=0;pass<=2*n;++pass) {\n            const auto before=len;\n\
    \            for (int u=0;u<n;++u) {\n                if (out[u]==O::lose) {\n\
    \                    int best=0; for (int v:g[u]) best=std::max(best,std::min(inf,before[v]+1));\n\
    \                    len[u]=best;\n                } else if (out[u]==O::win)\
    \ {\n                    for (int v:g[u]) if (out[v]==O::lose) len[u]=std::min(len[u],before[v]+1);\n\
    \                }\n            }\n        }\n        for (int u=0;u<n;++u) {\n\
    \            assert(got[u].outcome==out[u] && got[u].plies==(out[u]==O::draw ?\
    \ -1 : len[u]));\n            if (g[u].empty()) assert(got[u].next==-1);\n   \
    \         else {\n                const int v=got[u].next;\n                assert(std::find(g[u].begin(),g[u].end(),v)!=g[u].end());\n\
    \                if (out[u]==O::draw) assert(out[v]==O::draw);\n             \
    \   else assert(out[v]!=out[u] && len[v]+1==len[u]);\n            }\n        }\n\
    \    }\n    for (int rep=0;rep<1350;++rep) {\n        const int n=1+r(55);\n \
    \       std::vector<std::vector<int>> g(n);\n        std::vector<P> edges,qs;\n\
    \        for (int u=1;u<n;++u) if (r(6)) {\n            int v=r(u);edges.emplace_back(u,v);g[u].push_back(v);g[v].push_back(u);\n\
    \        }\n        for (int i=0;i<70;++i) qs.emplace_back(r(n),r(n));\n     \
    \   std::set<int> active;\n        std::vector<bool> answered(qs.size());\n  \
    \      auto add=[&](int u){ assert(active.insert(u).second); };\n        auto\
    \ remove=[&](int u){ assert(active.erase(u)==1); };\n        run_offline_tree_path_mo(n,edges,qs,add,remove,[&](std::size_t\
    \ i,bool connected){\n            assert(!answered[i]); answered[i]=true;\n  \
    \          const auto [a,b]=qs[i];\n            std::vector<int> parent(n,-2),todo{a};\
    \ parent[a]=-1;\n            for (std::size_t j=0;j<todo.size();++j)\n       \
    \         for (int u:g[todo[j]]) if (parent[u]==-2) { parent[u]=todo[j];todo.push_back(u);\
    \ }\n            assert(connected==(parent[b]!=-2));\n            std::set<int>\
    \ expected;\n            if (connected) for (int v=b;v!=-1;v=parent[v]) expected.insert(v);\n\
    \            assert(expected==active);\n        });\n        assert(active.empty()\
    \ && std::all_of(answered.begin(),answered.end(),[](bool x){return x;}));\n  \
    \  }\n    for (int rep=0;rep<1350;++rep) {\n        const int n=r(12);\n     \
    \   const std::size_t cap=15;\n        std::vector<int> p(n); std::iota(p.begin(),p.end(),0);std::shuffle(p.begin(),p.end(),rng);\n\
    \        std::vector<PrerequisiteItem> items(n);\n        for (int j=0;j<n;++j)\
    \ items[p[j]]={j && r(6) ? p[r(j)] : -1,std::size_t(r(7)),r(27)-13};\n       \
    \ std::vector<std::optional<std::int64_t>> best(cap+1);\n        for (int mask=0;mask<(1<<n);++mask)\
    \ {\n            std::size_t w=0; std::int64_t v=0; bool valid=true;\n       \
    \     for (int i=0;i<n;++i) if (mask&(1<<i)) {\n                const auto item=items[i];\n\
    \                if (item.parent!=-1 && !(mask&(1<<item.parent))) valid=false;\n\
    \                w+=item.weight; v+=item.value;\n            }\n            if\
    \ (valid && w<=cap && (!best[w] || v>*best[w])) best[w]=v;\n        }\n      \
    \  AncestorClosedKnapsack dp(items,cap);\n        std::int64_t prefix=0;\n   \
    \     for (std::size_t w=0;w<=cap;++w) {\n            const auto got=dp.exact(w);\n\
    \            assert(bool(got)==bool(best[w]) && dp.exact_value(w)==best[w]);\n\
    \            if (got) {\n                std::size_t weight=0; std::int64_t value=0;\n\
    \                std::vector<bool> seen(n);\n                for (int u:got->vertices)\
    \ { assert(!seen[u]);seen[u]=true;weight+=items[u].weight;value+=items[u].value;\
    \ }\n                for (int u:got->vertices) assert(items[u].parent==-1 || seen[items[u].parent]);\n\
    \                assert(weight==w && value==*best[w] && got->value==value);\n\
    \                prefix=std::max(prefix,value);\n            }\n            assert(dp.best_at_most(w).value==prefix);\n\
    \        }\n    }\n    for (int n=0;n<=6;++n) for (unsigned mask=0;mask<(1u<<(n*(n-1)/2));++mask)\
    \ {\n        std::vector<std::vector<bool>> adj(n,std::vector<bool>(n));\n   \
    \     int id=0;\n        for (int u=0;u<n;++u) for (int v=u+1;v<n;++v,++id) {\n\
    \            adj[u][v]=bool(mask&(1u<<id)); adj[v][u]=!adj[u][v];\n        }\n\
    \        auto beats=[&](int u,int v){return bool(adj[u][v]);};\n        auto valid=[&](const\
    \ auto& order,bool cycle) {\n            assert(int(order.size())==n && int(std::set<int>(order.begin(),order.end()).size())==n);\n\
    \            for (int i=1;i<n;++i) assert(beats(order[i-1],order[i]));\n     \
    \       if (cycle) assert(beats(order.back(),order.front()));\n        };\n  \
    \      valid(tournament_hamiltonian_path(n,beats),false);\n        auto closure=adj;\n\
    \        for (int v=0;v<n;++v) closure[v][v]=true;\n        for (int k=0;k<n;++k)\
    \ for (int u=0;u<n;++u) for (int v=0;v<n;++v)\n            if (closure[u][k] &&\
    \ closure[k][v]) closure[u][v]=true;\n        bool strong=n>=3;\n        for (const\
    \ auto& row:closure) strong&=std::all_of(row.begin(),row.end(),[](bool x){return\
    \ x;});\n        const auto c=tournament_hamiltonian_cycle(n,beats);\n       \
    \ assert(bool(c)==strong);\n        if (c) valid(*c,true);\n    }\n}\n"
  code: "#include \"../daily/graph/DisjointDirectedPaths.hpp\"\n#include \"../daily/graph/GraphGameRetrograde.hpp\"\
    \n#include \"../daily/graph/TournamentHamiltonian.hpp\"\n#include \"../daily/tree/AncestorClosedKnapsack.hpp\"\
    \n#include \"../daily/tree/OfflineTreePathMo.hpp\"\n#include <algorithm>\n#include\
    \ <cassert>\n#include <limits>\n#include <numeric>\n#include <random>\n#include\
    \ <set>\nusing namespace eez::daily;\nusing P=std::pair<int,int>;\n\nint main()\
    \ {\n    std::mt19937 rng(777829);\n    auto r=[&](int n) { return int(rng()%unsigned(n));\
    \ };\n    for (int rep=0;rep<1500;++rep) {\n        const int n=2+r(6),m=r(13),s=0,t=n-1;\n\
    \        std::vector<P> es;\n        for (int i=0;i<m;++i) es.emplace_back(r(n),r(n));\n\
    \        std::vector<P> resources;\n        auto dfs=[&](auto&& self,int u,int\
    \ vm,int em)->void {\n            if (u==t) { resources.emplace_back(vm ^ (1<<s)\
    \ ^ (1<<t),em); return; }\n            for (int i=0;i<m;++i) if (es[i].first==u\
    \ && !(vm&(1<<es[i].second)))\n                self(self,es[i].second,vm|(1<<es[i].second),em|(1<<i));\n\
    \        };\n        dfs(dfs,s,1<<s,0);\n        for (bool split:{false,true})\
    \ {\n            auto pack=[&](auto&& self,int i,int vm,int em)->int {\n     \
    \           if (i==int(resources.size())) return 0;\n                const auto\
    \ [v,e]=resources[i];\n                const int no=self(self,i+1,vm,em);\n  \
    \              return ((split && (v&vm)) || (em&e)) ? no : std::max(no,1+self(self,i+1,vm|v,em|e));\n\
    \            };\n            const int optimal=pack(pack,0,0,0);\n           \
    \ const auto got=maximum_disjoint_directed_paths(n,es,s,t,split?PathDisjointness::internal_vertex:PathDisjointness::edge);\n\
    \            assert(int(got.paths.size())==optimal);\n            int vm=0,em=0;\n\
    \            for (const auto& p:got.paths) {\n                assert(p.vertices.front()==s\
    \ && p.vertices.back()==t && p.vertices.size()==p.edge_ids.size()+1);\n      \
    \          int actual=1<<s;\n                for (std::size_t i=0;i<p.edge_ids.size();++i)\
    \ {\n                    const auto id=p.edge_ids[i];\n                    assert((es[id]==P{p.vertices[i],p.vertices[i+1]}));\n\
    \                    assert(!(em&(1<<id))); em|=1<<id;\n                    const\
    \ int bit=1<<p.vertices[i+1];\n                    assert(!(actual&bit)); actual|=bit;\n\
    \                }\n                if (split) {\n                    actual^=(1<<s)|(1<<t);\n\
    \                    assert(!(actual&vm)); vm|=actual;\n                }\n  \
    \          }\n            assert(int(got.cut_vertices.size()+got.cut_edges.size())==optimal);\n\
    \            int cut_v=0,cut_e=0;\n            for (int v:got.cut_vertices) cut_v|=1<<v;\n\
    \            for (auto e:got.cut_edges) cut_e|=1<<e;\n            for (auto [v,e]:resources)\
    \ assert((v&cut_v) || (e&cut_e));\n        }\n    }\n    for (int rep=0;rep<1300;++rep)\
    \ {\n        const int n=1+r(22);\n        std::vector<std::vector<int>> g(n);\n\
    \        for (int m=r(90);m--; ) { int u=r(n),v=r(n);g[u].push_back(v); }\n  \
    \      const auto got=solve_graph_game(g);\n        using O=GraphGameOutcome;\n\
    \        std::vector<O> out(n,O::draw);\n        for (int pass=0;pass<=n;++pass)\
    \ {\n            const auto before=out;\n            for (int u=0;u<n;++u) {\n\
    \                bool win=false,lose=true;\n                for (int v:g[u]) {\
    \ win|=before[v]==O::lose;lose&=before[v]==O::win; }\n                if (win)\
    \ out[u]=O::win;\n                else if (lose) out[u]=O::lose;\n           \
    \ }\n        }\n        const int inf=100000;\n        std::vector<int> len(n,inf);\n\
    \        for (int pass=0;pass<=2*n;++pass) {\n            const auto before=len;\n\
    \            for (int u=0;u<n;++u) {\n                if (out[u]==O::lose) {\n\
    \                    int best=0; for (int v:g[u]) best=std::max(best,std::min(inf,before[v]+1));\n\
    \                    len[u]=best;\n                } else if (out[u]==O::win)\
    \ {\n                    for (int v:g[u]) if (out[v]==O::lose) len[u]=std::min(len[u],before[v]+1);\n\
    \                }\n            }\n        }\n        for (int u=0;u<n;++u) {\n\
    \            assert(got[u].outcome==out[u] && got[u].plies==(out[u]==O::draw ?\
    \ -1 : len[u]));\n            if (g[u].empty()) assert(got[u].next==-1);\n   \
    \         else {\n                const int v=got[u].next;\n                assert(std::find(g[u].begin(),g[u].end(),v)!=g[u].end());\n\
    \                if (out[u]==O::draw) assert(out[v]==O::draw);\n             \
    \   else assert(out[v]!=out[u] && len[v]+1==len[u]);\n            }\n        }\n\
    \    }\n    for (int rep=0;rep<1350;++rep) {\n        const int n=1+r(55);\n \
    \       std::vector<std::vector<int>> g(n);\n        std::vector<P> edges,qs;\n\
    \        for (int u=1;u<n;++u) if (r(6)) {\n            int v=r(u);edges.emplace_back(u,v);g[u].push_back(v);g[v].push_back(u);\n\
    \        }\n        for (int i=0;i<70;++i) qs.emplace_back(r(n),r(n));\n     \
    \   std::set<int> active;\n        std::vector<bool> answered(qs.size());\n  \
    \      auto add=[&](int u){ assert(active.insert(u).second); };\n        auto\
    \ remove=[&](int u){ assert(active.erase(u)==1); };\n        run_offline_tree_path_mo(n,edges,qs,add,remove,[&](std::size_t\
    \ i,bool connected){\n            assert(!answered[i]); answered[i]=true;\n  \
    \          const auto [a,b]=qs[i];\n            std::vector<int> parent(n,-2),todo{a};\
    \ parent[a]=-1;\n            for (std::size_t j=0;j<todo.size();++j)\n       \
    \         for (int u:g[todo[j]]) if (parent[u]==-2) { parent[u]=todo[j];todo.push_back(u);\
    \ }\n            assert(connected==(parent[b]!=-2));\n            std::set<int>\
    \ expected;\n            if (connected) for (int v=b;v!=-1;v=parent[v]) expected.insert(v);\n\
    \            assert(expected==active);\n        });\n        assert(active.empty()\
    \ && std::all_of(answered.begin(),answered.end(),[](bool x){return x;}));\n  \
    \  }\n    for (int rep=0;rep<1350;++rep) {\n        const int n=r(12);\n     \
    \   const std::size_t cap=15;\n        std::vector<int> p(n); std::iota(p.begin(),p.end(),0);std::shuffle(p.begin(),p.end(),rng);\n\
    \        std::vector<PrerequisiteItem> items(n);\n        for (int j=0;j<n;++j)\
    \ items[p[j]]={j && r(6) ? p[r(j)] : -1,std::size_t(r(7)),r(27)-13};\n       \
    \ std::vector<std::optional<std::int64_t>> best(cap+1);\n        for (int mask=0;mask<(1<<n);++mask)\
    \ {\n            std::size_t w=0; std::int64_t v=0; bool valid=true;\n       \
    \     for (int i=0;i<n;++i) if (mask&(1<<i)) {\n                const auto item=items[i];\n\
    \                if (item.parent!=-1 && !(mask&(1<<item.parent))) valid=false;\n\
    \                w+=item.weight; v+=item.value;\n            }\n            if\
    \ (valid && w<=cap && (!best[w] || v>*best[w])) best[w]=v;\n        }\n      \
    \  AncestorClosedKnapsack dp(items,cap);\n        std::int64_t prefix=0;\n   \
    \     for (std::size_t w=0;w<=cap;++w) {\n            const auto got=dp.exact(w);\n\
    \            assert(bool(got)==bool(best[w]) && dp.exact_value(w)==best[w]);\n\
    \            if (got) {\n                std::size_t weight=0; std::int64_t value=0;\n\
    \                std::vector<bool> seen(n);\n                for (int u:got->vertices)\
    \ { assert(!seen[u]);seen[u]=true;weight+=items[u].weight;value+=items[u].value;\
    \ }\n                for (int u:got->vertices) assert(items[u].parent==-1 || seen[items[u].parent]);\n\
    \                assert(weight==w && value==*best[w] && got->value==value);\n\
    \                prefix=std::max(prefix,value);\n            }\n            assert(dp.best_at_most(w).value==prefix);\n\
    \        }\n    }\n    for (int n=0;n<=6;++n) for (unsigned mask=0;mask<(1u<<(n*(n-1)/2));++mask)\
    \ {\n        std::vector<std::vector<bool>> adj(n,std::vector<bool>(n));\n   \
    \     int id=0;\n        for (int u=0;u<n;++u) for (int v=u+1;v<n;++v,++id) {\n\
    \            adj[u][v]=bool(mask&(1u<<id)); adj[v][u]=!adj[u][v];\n        }\n\
    \        auto beats=[&](int u,int v){return bool(adj[u][v]);};\n        auto valid=[&](const\
    \ auto& order,bool cycle) {\n            assert(int(order.size())==n && int(std::set<int>(order.begin(),order.end()).size())==n);\n\
    \            for (int i=1;i<n;++i) assert(beats(order[i-1],order[i]));\n     \
    \       if (cycle) assert(beats(order.back(),order.front()));\n        };\n  \
    \      valid(tournament_hamiltonian_path(n,beats),false);\n        auto closure=adj;\n\
    \        for (int v=0;v<n;++v) closure[v][v]=true;\n        for (int k=0;k<n;++k)\
    \ for (int u=0;u<n;++u) for (int v=0;v<n;++v)\n            if (closure[u][k] &&\
    \ closure[k][v]) closure[u][v]=true;\n        bool strong=n>=3;\n        for (const\
    \ auto& row:closure) strong&=std::all_of(row.begin(),row.end(),[](bool x){return\
    \ x;});\n        const auto c=tournament_hamiltonian_cycle(n,beats);\n       \
    \ assert(bool(c)==strong);\n        if (c) valid(*c,true);\n    }\n}\n"
  dependsOn:
  - daily/graph/DisjointDirectedPaths.hpp
  - daily/graph/MaxFlow.hpp
  - daily/graph/GraphGameRetrograde.hpp
  - daily/graph/TournamentHamiltonian.hpp
  - daily/tree/AncestorClosedKnapsack.hpp
  - daily/tree/OfflineTreePathMo.hpp
  - daily/tree/TreePathLift.hpp
  isVerificationFile: false
  path: tests/daily_graph_games_and_forests.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_graph_games_and_forests.cpp
layout: document
redirect_from:
- /library/tests/daily_graph_games_and_forests.cpp
- /library/tests/daily_graph_games_and_forests.cpp.html
title: tests/daily_graph_games_and_forests.cpp
---
