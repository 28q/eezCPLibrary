---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/graph/MaxFlow.hpp
    title: "\u6700\u5927\u6D41\u30FB\u6700\u5C0F\u30AB\u30C3\u30C8"
  - icon: ':warning:'
    path: daily/graph/MaximumDensitySubgraph.hpp
    title: "\u6700\u5BC6\u306A\u8A98\u5C0E\u90E8\u5206\u30B0\u30E9\u30D5"
  - icon: ':heavy_check_mark:'
    path: daily/graph/ParetoShortestPaths.hpp
    title: "\u8CC7\u6E90\u5236\u7D04\u4ED8\u304D\u7D4C\u8DEF\u306E\u30D1\u30EC\u30FC\
      \u30C8\u6700\u77ED\u8DEF"
  - icon: ':warning:'
    path: daily/tree/OfflineSubtreeColorStatistics.hpp
    title: "\u90E8\u5206\u6728\u306E\u8272\u306E\u51FA\u73FE\u983B\u5EA6\u3092\u4E00\
      \u62EC\u96C6\u8A08"
  - icon: ':warning:'
    path: daily/tree/TreeDistanceMoments.hpp
    title: "\u6728\u306E\u9802\u70B9\u5225\u306E\u91CD\u307F\u4ED8\u304D\u8DDD\u96E2\
      \u30E2\u30FC\u30E1\u30F3\u30C8"
  - icon: ':warning:'
    path: daily/tree/TreeIndependentSetSensitivity.hpp
    title: "\u9802\u70B9\u3092\u56FA\u5B9A\u3057\u305F\u68EE\u306E\u6700\u5927\u91CD\
      \u307F\u72EC\u7ACB\u96C6\u5408"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/graph/MaximumDensitySubgraph.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/MaximumDensitySubgraph.hpp.html\n\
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
    daily/graph/MaximumDensitySubgraph.hpp\"\n#include <numeric>\n#include <span>\n\
    #line 10 \"daily/graph/MaximumDensitySubgraph.hpp\"\n\nnamespace eez::daily {\n\
    struct DensityEdge { int a,b; long long weight; };\nstruct DensitySubgraph { long\
    \ long numerator,denominator; std::vector<int> vertices; };\n\ninline DensitySubgraph\
    \ maximum_density_subgraph(int n,std::span<const DensityEdge> edges) {\n    using\
    \ W=long long;\n    if (n<0) throw std::invalid_argument(\"negative density graph\
    \ size\");\n    constexpr W max=std::numeric_limits<W>::max();\n    if (n>std::numeric_limits<int>::max()-2)\
    \ throw std::length_error(\"density network size\");\n    std::vector<W> origin_weight(n);\n\
    \    W total=0;\n    for (auto [a,b,w]:edges) {\n        if (a<0 || a>=n || b<0\
    \ || b>=n) throw std::out_of_range(\"density edge endpoint\");\n        if (w<0)\
    \ throw std::invalid_argument(\"negative density edge weight\");\n        if (w>max-total)\
    \ throw std::overflow_error(\"density edge sum\");\n        total+=w; origin_weight[a]+=w;\n\
    \    }\n    if (!n) return {0,1,{}};\n    DensitySubgraph best{0,1,{0}};\n   \
    \ const int source=n,sink=n+1;\n    while (total) {\n        if (best.denominator>max/total)\
    \ throw std::overflow_error(\"density scaled edge sum\");\n        const W bound=best.denominator*total;\n\
    \        MaxFlow network(sink+1);\n        // Orient each undirected edge once,\
    \ arbitrarily. Its source charge\n        // is erased exactly when both endpoints\
    \ lie on the selected side:\n        // selecting only the tail incurs an equally\
    \ large crossing arc.\n        for (int v=0;v<n;++v) {\n            if (origin_weight[v])\
    \ network.add_edge(source,v,best.denominator*origin_weight[v]);\n            if\
    \ (best.numerator) network.add_edge(v,sink,best.numerator);\n        }\n     \
    \   for (auto [a,b,w]:edges) if (a!=b && w) network.add_edge(a,b,best.denominator*w);\n\
    \        if (network.flow(source,sink,bound)==bound) break;\n        const auto\
    \ side=network.min_cut(source);\n        W internal=0;\n        for (auto [a,b,w]:edges)\
    \ if (side[a] && side[b]) internal+=w;\n        best.vertices.clear();\n     \
    \   for (int v=0;v<n;++v) if (side[v]) best.vertices.push_back(v);\n        const\
    \ W count=static_cast<W>(best.vertices.size());\n        const W gcd=std::gcd(internal,count);\n\
    \        best.numerator=internal/gcd; best.denominator=count/gcd;\n    }\n   \
    \ return best;\n}\n}  // namespace eez::daily\n#line 2 \"daily/graph/ParetoShortestPaths.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/graph/ParetoShortestPaths.hpp.html\n\
    #line 5 \"daily/graph/ParetoShortestPaths.hpp\"\n#include <cstdint>\n#include\
    \ <functional>\n#include <iterator>\n#line 9 \"daily/graph/ParetoShortestPaths.hpp\"\
    \n#include <map>\n#include <optional>\n#line 14 \"daily/graph/ParetoShortestPaths.hpp\"\
    \n#include <tuple>\n#line 16 \"daily/graph/ParetoShortestPaths.hpp\"\n\nnamespace\
    \ eez::daily {\nstruct ParetoPathEdge { int from,to; std::uint64_t resource,cost;\
    \ };\nstruct ParetoPathChoice { std::uint64_t resource,cost; std::size_t handle;\
    \ };\nstruct ParetoRoute {\n    std::uint64_t resource,cost;\n    std::vector<int>\
    \ vertices;\n    std::vector<std::size_t> edges;\n};\n\nclass ParetoShortestPaths\
    \ {\n    using Id=std::size_t;\n    using W=std::uint64_t;\n    static constexpr\
    \ Id nil=std::numeric_limits<Id>::max();\n    struct Label { W resource,cost;\
    \ int vertex; Id prev,edge; };\n    std::vector<Label> labels_;\n    std::vector<std::map<W,Id>>\
    \ front_;\n    void check(int v) const {\n        if (v<0 || static_cast<Id>(v)>=front_.size())\
    \ throw std::out_of_range(\"Pareto path vertex\");\n    }\n    ParetoPathChoice\
    \ choice(Id id) const { return {labels_[id].resource,labels_[id].cost,id}; }\n\
    \npublic:\n    ParetoShortestPaths(int n,std::span<const ParetoPathEdge> edges,int\
    \ source,W resource_limit) {\n        if (n<0) throw std::invalid_argument(\"\
    negative Pareto path size\");\n        front_.resize(n); check(source);\n    \
    \    std::vector<std::vector<Id>> adj(n);\n        for (Id i=0;i<edges.size();++i)\
    \ {\n            check(edges[i].from); check(edges[i].to); adj[edges[i].from].push_back(i);\n\
    \        }\n        using Item=std::tuple<W,W,Id>;\n        std::priority_queue<Item,std::vector<Item>,std::greater<Item>>\
    \ queue;\n        auto offer=[&](int v,W a,W b,Id parent,Id e) {\n           \
    \ auto& f=front_[v];\n            auto where=f.lower_bound(a);\n            if\
    \ (where!=f.begin() && labels_[std::prev(where)->second].cost<=b) return;\n  \
    \          if (where!=f.end() && where->first==a && labels_[where->second].cost<=b)\
    \ return;\n            while (where!=f.end() && labels_[where->second].cost>=b)\
    \ where=f.erase(where);\n            const Id id=labels_.size();\n           \
    \ labels_.push_back({a,b,v,parent,e}); f.emplace_hint(where,a,id); queue.emplace(b,a,id);\n\
    \        };\n        offer(source,0,0,nil,nil);\n        while (!queue.empty())\
    \ {\n            auto [b,a,id]=queue.top(); queue.pop();\n            const int\
    \ u=labels_[id].vertex;\n            const auto current=front_[u].find(a);\n \
    \           if (current==front_[u].end() || current->second!=id) continue;\n \
    \           for (Id e:adj[u]) {\n                const auto& x=edges[e];\n   \
    \             if (x.resource<=resource_limit-a && x.cost<=std::numeric_limits<W>::max()-b)\n\
    \                    offer(x.to,a+x.resource,b+x.cost,id,e);\n            }\n\
    \        }\n    }\n    std::vector<ParetoPathChoice> frontier(int vertex) const\
    \ {\n        check(vertex);\n        std::vector<ParetoPathChoice> result;\n \
    \       for (auto [a,id]:front_[vertex]) { (void)a; result.push_back(choice(id));\
    \ }\n        return result;\n    }\n    std::optional<ParetoPathChoice> best_with_budget(int\
    \ vertex,W budget) const {\n        check(vertex);\n        auto it=front_[vertex].upper_bound(budget);\n\
    \        if (it==front_[vertex].begin()) return std::nullopt;\n        return\
    \ choice(std::prev(it)->second);\n    }\n    ParetoRoute route(Id handle) const\
    \ {\n        const auto& last=labels_.at(handle);\n        ParetoRoute result{last.resource,last.cost,{},{}};\n\
    \        for (Id i=handle;i!=nil;i=labels_[i].prev) {\n            result.vertices.push_back(labels_[i].vertex);\n\
    \            if (labels_[i].edge!=nil) result.edges.push_back(labels_[i].edge);\n\
    \        }\n        std::reverse(result.vertices.begin(),result.vertices.end());\n\
    \        std::reverse(result.edges.begin(),result.edges.end());\n        return\
    \ result;\n    }\n};\n}  // namespace eez::daily\n#line 2 \"daily/tree/OfflineSubtreeColorStatistics.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/tree/OfflineSubtreeColorStatistics.hpp.html\n\
    #line 9 \"daily/tree/OfflineSubtreeColorStatistics.hpp\"\n#include <utility>\n\
    #line 11 \"daily/tree/OfflineSubtreeColorStatistics.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct SubtreeColorQuery { int vertex,threshold; };\nstruct SubtreeColorStatistics\
    \ { int at_least_threshold,distinct,max_frequency; };\n\ntemplate<class Key,class\
    \ Less=std::less<Key>>\nstd::vector<SubtreeColorStatistics> offline_subtree_color_statistics(\n\
    \    std::span<const int> parent,const std::vector<Key>& colors,\n    std::span<const\
    \ SubtreeColorQuery> queries,Less less={}) {\n    using Size=std::size_t;\n  \
    \  if (parent.size()!=colors.size()) throw std::invalid_argument(\"subtree color\
    \ array size\");\n    if (parent.size()>static_cast<Size>(std::numeric_limits<int>::max()))\n\
    \        throw std::length_error(\"subtree color vertices\");\n    const int n=static_cast<int>(parent.size());\n\
    \    std::vector<std::vector<int>> child(n);\n    std::vector<int> roots,order;\n\
    \    for (int v=0;v<n;++v) {\n        const int p=parent[v];\n        if (p< -1\
    \ || p>=n) throw std::out_of_range(\"subtree parent\");\n        if (p==-1) roots.push_back(v);\
    \ else child[p].push_back(v);\n    }\n    std::vector<std::vector<Size>> at(n);\n\
    \    for (Size i=0;i<queries.size();++i) {\n        auto [v,k]=queries[i];\n \
    \       if (v<0 || v>=n || k<=0) throw std::out_of_range(\"subtree color query\"\
    );\n        at[v].push_back(i);\n    }\n    std::vector<Size> in(n),out(n);\n\
    \    std::vector<int> heavy(n,-1);\n    struct Frame { int v; Size i; };\n   \
    \ std::vector<Frame> walk;\n    auto push=[&](int v) { in[v]=order.size(); order.push_back(v);\
    \ walk.push_back({v,0}); };\n    for (int r:roots) {\n        push(r);\n     \
    \   while (!walk.empty()) {\n            auto& [v,i]=walk.back();\n          \
    \  if (i<child[v].size()) { push(child[v][i++]); continue; }\n            out[v]=order.size();\n\
    \            for (int w:child[v])\n                if (heavy[v]==-1 || out[w]-in[w]>out[heavy[v]]-in[heavy[v]])\
    \ heavy[v]=w;\n            walk.pop_back();\n        }\n    }\n    if (order.size()!=parent.size())\
    \ throw std::invalid_argument(\"cyclic subtree parents\");\n    auto keys=colors;\n\
    \    std::sort(keys.begin(),keys.end(),less);\n    keys.erase(std::unique(keys.begin(),keys.end(),[&](const\
    \ Key& a,const Key& b){\n        return !less(a,b) && !less(b,a);\n    }),keys.end());\n\
    \    std::vector<Size> id(n);\n    for (int v=0;v<n;++v)\n        id[v]=static_cast<Size>(std::lower_bound(keys.begin(),keys.end(),colors[v],less)-keys.begin());\n\
    \    std::vector<int> frequency(keys.size()),at_least(static_cast<Size>(n)+1);\n\
    \    int max_frequency=0;\n    auto update=[&](int v,bool add) {\n        int&\
    \ f=frequency[id[v]];\n        if (add) { ++at_least[++f]; max_frequency=std::max(max_frequency,f);\
    \ }\n        else {\n            --at_least[f--];\n            if (max_frequency\
    \ && !at_least[max_frequency]) --max_frequency;\n        }\n    };\n    std::vector<SubtreeColorStatistics>\
    \ result(queries.size());\n    struct Visit { int v; Size next; bool keep,heavy_done;\
    \ };\n    std::vector<Visit> stack;\n    for (int r:roots) {\n        stack.push_back({r,0,false,false});\n\
    \        while (!stack.empty()) {\n            auto& f=stack.back();\n       \
    \     const int v=f.v,h=heavy[v];\n            while (f.next<child[v].size() &&\
    \ child[v][f.next]==h) ++f.next;\n            if (f.next<child[v].size()) {\n\
    \                const int w=child[v][f.next++];\n                stack.push_back({w,0,false,false});\n\
    \                continue;\n            }\n            if (!f.heavy_done && h!=-1)\
    \ {\n                f.heavy_done=true; stack.push_back({h,0,true,false}); continue;\n\
    \            }\n            for (int w:child[v]) if (w!=h)\n                for\
    \ (Size i=in[w];i<out[w];++i) update(order[i],true);\n            update(v,true);\n\
    \            for (Size i:at[v]) {\n                const int k=queries[i].threshold;\n\
    \                result[i]={k<=n ? at_least[k] : 0,at_least[1],max_frequency};\n\
    \            }\n            if (!f.keep) for (Size i=in[v];i<out[v];++i) update(order[i],false);\n\
    \            stack.pop_back();\n        }\n    }\n    return result;\n}\n}  //\
    \ namespace eez::daily\n#line 2 \"daily/tree/TreeDistanceMoments.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/tree/TreeDistanceMoments.hpp.html\n\
    #line 10 \"daily/tree/TreeDistanceMoments.hpp\"\n\nnamespace eez::daily {\nstruct\
    \ MomentTreeEdge { int u,v; std::int64_t length; };\n\ntemplate<class Ring>\n\
    std::vector<std::vector<Ring>> tree_distance_moments(\n    std::span<const Ring>\
    \ mass,std::span<const MomentTreeEdge> edges,std::size_t degree) {\n    using\
    \ Size=std::size_t;\n    if (mass.size()>static_cast<Size>(std::numeric_limits<int>::max())\
    \ || degree==std::numeric_limits<Size>::max())\n        throw std::length_error(\"\
    tree moment size\");\n    const int n=static_cast<int>(mass.size());\n    std::vector<std::vector<std::pair<int,std::int64_t>>>\
    \ g(n);\n    for (auto [u,v,d]:edges) {\n        if (u<0 || u>=n || v<0 || v>=n)\
    \ throw std::out_of_range(\"tree moment endpoint\");\n        if (d<0) throw std::invalid_argument(\"\
    negative tree distance\");\n        g[u].emplace_back(v,d); g[v].emplace_back(u,d);\n\
    \    }\n    std::vector<int> parent(n,-2),order;\n    std::vector<std::int64_t>\
    \ upward(n);\n    for (int root=0;root<n;++root) if (parent[root]==-2) {\n   \
    \     Size first=order.size(); order.push_back(root); parent[root]=-1;\n     \
    \   for (Size i=first;i<order.size();++i) {\n            const int u=order[i];\n\
    \            for (auto [v,d]:g[u]) if (v!=parent[u]) {\n                if (parent[v]!=-2)\
    \ throw std::invalid_argument(\"expected a forest\");\n                parent[v]=u;\
    \ upward[v]=d; order.push_back(v);\n            }\n        }\n    }\n    if (!n)\
    \ return {};\n    std::vector<std::vector<Ring>> binom(degree+1);\n    for (Size\
    \ i=0;i<=degree;++i) {\n        binom[i].assign(i+1,Ring{1});\n        for (Size\
    \ j=1;j<i;++j) binom[i][j]=binom[i-1][j-1]+binom[i-1][j];\n    }\n    std::vector<Ring>\
    \ power(degree+1),shift(degree+1),other(degree+1);\n    auto translate=[&](const\
    \ std::vector<Ring>& a,std::int64_t d) {\n        power[0]=Ring{1};\n        for\
    \ (Size k=1;k<=degree;++k) power[k]=power[k-1]*Ring(d);\n        for (Size k=0;k<=degree;++k)\
    \ {\n            shift[k]=Ring{};\n            for (Size j=0;j<=k;++j) shift[k]=shift[k]+binom[k][j]*power[k-j]*a[j];\n\
    \        }\n    };\n    std::vector<std::vector<Ring>> sub(n,std::vector<Ring>(degree+1));\n\
    \    for (int v=0;v<n;++v) sub[v][0]=mass[v];\n    for (Size i=order.size();i-->0;)\
    \ {\n        const int v=order[i],p=parent[v];\n        if (p<0) continue;\n \
    \       translate(sub[v],upward[v]);\n        for (Size k=0;k<=degree;++k) sub[p][k]=sub[p][k]+shift[k];\n\
    \    }\n    auto answer=sub;\n    for (int v:order) if (parent[v]>=0) {\n    \
    \    translate(sub[v],upward[v]);\n        for (Size k=0;k<=degree;++k) other[k]=answer[parent[v]][k]-shift[k];\n\
    \        translate(other,upward[v]);\n        for (Size k=0;k<=degree;++k) answer[v][k]=sub[v][k]+shift[k];\n\
    \    }\n    return answer;\n}\n}  // namespace eez::daily\n#line 2 \"daily/tree/TreeIndependentSetSensitivity.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/tree/TreeIndependentSetSensitivity.hpp.html\n\
    #line 12 \"daily/tree/TreeIndependentSetSensitivity.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct TreeIndependentSet { std::int64_t weight; std::vector<int> vertices;\
    \ };\n\nclass TreeIndependentSetSensitivity {\n    using Val=std::int64_t;\n \
    \   std::vector<int> root_,parent_,order_;\n    std::vector<Val> down0_,down1_,all0_,all1_;\n\
    \    Val total_=0;\n    static Val add(Val a,Val b) {\n        if ((b>0 && a>std::numeric_limits<Val>::max()-b)\
    \ ||\n            (b<0 && a<std::numeric_limits<Val>::min()-b)) throw std::overflow_error(\"\
    independent set weight\");\n        return a+b;\n    }\n    void check(int v)\
    \ const {\n        if (v<0 || static_cast<std::size_t>(v)>=root_.size()) throw\
    \ std::out_of_range(\"independent set vertex\");\n    }\n    Val fresh_best(int\
    \ v) const { return std::max(down0_[v],down1_[v]); }\n    std::pair<Val,Val> without_child(int\
    \ p,int v) const {\n        return {all0_[p]-fresh_best(v),all1_[p]-down0_[v]};\n\
    \    }\npublic:\n    TreeIndependentSetSensitivity(std::span<const Val> weight,std::span<const\
    \ std::pair<int,int>> edges) {\n        if (weight.size()>static_cast<std::size_t>(std::numeric_limits<int>::max()))\n\
    \            throw std::length_error(\"independent set vertices\");\n        const\
    \ int n=static_cast<int>(weight.size());\n        root_.assign(n,-1); parent_.assign(n,-1);\n\
    \        std::vector<std::vector<int>> g(n);\n        for (auto [u,v]:edges) {\
    \ check(u); check(v); g[u].push_back(v); g[v].push_back(u); }\n        for (int\
    \ r=0;r<n;++r) if (root_[r]==-1) {\n            std::size_t start=order_.size();\n\
    \            root_[r]=r; order_.push_back(r);\n            for (auto i=start;i<order_.size();++i)\
    \ {\n                const int v=order_[i];\n                for (int w:g[v])\
    \ if (w!=parent_[v]) {\n                    if (root_[w]!=-1) throw std::invalid_argument(\"\
    expected an independent-set forest\");\n                    root_[w]=r; parent_[w]=v;\
    \ order_.push_back(w);\n                }\n            }\n        }\n        down0_.assign(n,0);\
    \ down1_.assign(weight.begin(),weight.end());\n        for (std::size_t i=order_.size();i-->0;)\
    \ {\n            const int v=order_[i],p=parent_[v];\n            if (p==-1) total_=add(total_,fresh_best(v));\n\
    \            else { down0_[p]=add(down0_[p],fresh_best(v)); down1_[p]=add(down1_[p],down0_[v]);\
    \ }\n        }\n        all0_=down0_; all1_=down1_;\n        for (int v:order_)\
    \ if (parent_[v]!=-1) {\n            const auto [a,b]=without_child(parent_[v],v);\n\
    \            all0_[v]=add(down0_[v],std::max(a,b)); all1_[v]=add(down1_[v],a);\n\
    \        }\n    }\n    Val optimum() const { return total_; }\n    Val pinned_value(int\
    \ v,bool included) const {\n        check(v);\n        return add(total_-fresh_best(root_[v]),included\
    \ ? all1_[v] : all0_[v]);\n    }\n    TreeIndependentSet witness(std::optional<std::pair<int,bool>>\
    \ pin=std::nullopt) const {\n        std::vector<int> placed(root_.size(),-1);\n\
    \        TreeIndependentSet out{total_,{}};\n        if (pin) {\n            auto\
    \ [v,choose]=*pin;\n            out.weight=pinned_value(v,choose);\n         \
    \   while (true) {\n                placed[v]=int(choose);\n                const\
    \ int p=parent_[v];\n                if (p==-1) break;\n                const\
    \ auto [a,b]=without_child(p,v);\n                choose=!choose && b>a;\n   \
    \             v=p;\n            }\n        }\n        for (int v:order_) {\n \
    \           const int p=parent_[v];\n            if (placed[v]<0) placed[v]=int((p==-1\
    \ || !placed[p]) && down1_[v]>down0_[v]);\n            if (placed[v]) out.vertices.push_back(v);\n\
    \        }\n        return out;\n    }\n};\n}  // namespace eez::daily\n#line\
    \ 7 \"tests/daily_graph_pareto_and_moments.cpp\"\n#include <cassert>\n#line 11\
    \ \"tests/daily_graph_pareto_and_moments.cpp\"\n#include <random>\nusing namespace\
    \ eez::daily;\nusing P=std::pair<int,int>;\n\nint main() {\n    std::mt19937 rng(706724);\n\
    \    auto r=[&](int n) { return int(rng()%unsigned(n)); };\n    for (int rep=0;rep<1450;++rep)\
    \ {\n        const int n=1+r(9);\n        std::vector<DensityEdge> e;\n      \
    \  for (int m=r(25);m--; ) e.push_back({r(n),r(n),r(15)});\n        long long\
    \ p=0,q=1;\n        for (int mask=1;mask<(1<<n);++mask) {\n            int count=0;\
    \ long long w=0;\n            for (int u=0;u<n;++u) count+=bool(mask&(1<<u));\n\
    \            for (auto [u,v,c]:e) if ((mask&(1<<u)) && (mask&(1<<v))) w+=c;\n\
    \            if (w*q>p*count) { p=w;q=count; }\n        }\n        const auto\
    \ got=maximum_density_subgraph(n,e);\n        assert(got.numerator*q==p*got.denominator\
    \ && std::gcd(got.numerator,got.denominator)==1);\n        std::vector<bool> seen(n);\n\
    \        for (int v:got.vertices) { assert(!seen.at(v));seen[v]=true; }\n    \
    \    long long w=0;\n        for (auto [a,b,c]:e) if (seen[a] && seen[b]) w+=c;\n\
    \        assert(!got.vertices.empty() && w*got.denominator==got.numerator*static_cast<long\
    \ long>(got.vertices.size()));\n    }\n    for (int rep=0;rep<1550;++rep) {\n\
    \        const int n=1+r(9),bound=r(12),s=r(n),width=bound+1;\n        std::vector<ParetoPathEdge>\
    \ e;\n        for (int m=r(40);m--; ) e.push_back({r(n),r(n),std::uint64_t(r(7)),std::uint64_t(r(17))});\n\
    \        constexpr int inf=900000;\n        std::vector<int> dist(n*width,inf);\n\
    \        dist[s*width]=0;\n        for (int pass=0;pass<n*width;++pass) {\n  \
    \          const auto old=dist;\n            for (auto [u,v,w,c]:e) for (int b=0;b+int(w)<=bound;++b)\
    \ {\n                auto& d=dist[v*width+b+int(w)];\n                d=std::min(d,old[u*width+b]+int(c));\n\
    \            }\n        }\n        const ParetoShortestPaths index(n,e,s,bound);\n\
    \        for (int v=0;v<n;++v) {\n            const auto got=index.frontier(v);\n\
    \            int best=inf, j=0;\n            for (int b=0;b<=bound;++b) {\n  \
    \              if (dist[v*width+b]<best) {\n                    best=dist[v*width+b];\n\
    \                    assert(j<int(got.size()) && got[j].resource==unsigned(b)\
    \ && got[j].cost==unsigned(best));\n                    const auto path=index.route(got[j++].handle);\n\
    \                    assert(path.vertices.front()==s && path.vertices.back()==v\
    \ && path.vertices.size()==path.edges.size()+1);\n                    std::uint64_t\
    \ cost=0,used=0;\n                    for (std::size_t i=0;i<path.edges.size();++i)\
    \ {\n                        const auto [x,y,w,c]=e.at(path.edges[i]);\n     \
    \                   assert(x==path.vertices[i] && y==path.vertices[i+1]);\n  \
    \                      used+=w;cost+=c;\n                    }\n             \
    \       assert(cost==unsigned(best) && used==unsigned(b));\n                }\n\
    \                const auto a=index.best_with_budget(v,b);\n                assert(bool(a)==(best!=inf));\n\
    \                if (a) assert(a->cost==unsigned(best));\n            }\n    \
    \        assert(j==int(got.size()));\n        }\n    }\n    {\n        constexpr\
    \ auto max=std::numeric_limits<std::uint64_t>::max();\n        std::vector<ParetoPathEdge>\
    \ e{ {0,1,max,max},{1,2,1,0},{0,2,0,0} };\n        ParetoShortestPaths index(3,e,0,max);\n\
    \        assert(index.best_with_budget(1,max)->cost==max && index.frontier(2).size()==1);\n\
    \    }\n    for (int rep=0;rep<1200;++rep) {\n        const int n=1+r(15);\n \
    \       std::vector<std::vector<P>> g(n);\n        std::vector<MomentTreeEdge>\
    \ e;\n        std::vector<std::int64_t> mass(n);\n        for (auto& m:mass) m=r(11)-5;\n\
    \        for (int v=1;v<n;++v) if (r(6)) {\n            const int u=r(v),d=r(8);\
    \ e.push_back({u,v,d}); g[u].emplace_back(v,d); g[v].emplace_back(u,d);\n    \
    \    }\n        const auto got=tree_distance_moments<std::int64_t>(mass,e,4);\n\
    \        for (int v=0;v<n;++v) {\n            std::vector<int> d(n,-1),todo{v};\
    \ d[v]=0;\n            for (std::size_t i=0;i<todo.size();++i) for (auto [u,w]:g[todo[i]])\
    \ if (d[u]<0) {\n                d[u]=d[todo[i]]+w;todo.push_back(u);\n      \
    \      }\n            std::vector<std::int64_t> want(5);\n            for (int\
    \ u=0;u<n;++u) if (d[u]>=0) {\n                std::int64_t p=1;\n           \
    \     for (auto& x:want) { x+=mass[u]*p; p*=d[u]; }\n            }\n         \
    \   assert(got[v]==want);\n        }\n    }\n    for (int rep=0;rep<1350;++rep)\
    \ {\n        const int n=1+r(49);\n        std::vector<int> p(n,-1),a(n),perm(n);\n\
    \        std::iota(perm.begin(),perm.end(),0); std::shuffle(perm.begin(),perm.end(),rng);\n\
    \        for (int i=1;i<n;++i) if (r(6)) p[perm[i]]=perm[r(i)];\n        for (int&\
    \ x:a) x=r(11)-5;\n        std::vector<SubtreeColorQuery> q;\n        for (int\
    \ i=0;i<55;++i) q.push_back({r(n),1+r(n+4)});\n        const auto got=offline_subtree_color_statistics(p,a,q);\n\
    \        for (int i=0;i<int(q.size());++i) {\n            auto [target,k]=q[i];\n\
    \            std::map<int,int> freq;\n            for (int v=0;v<n;++v) for (int\
    \ u=v;u!=-1;u=p[u]) if (u==target) { ++freq[a[v]]; break; }\n            int at=0,max=0;\n\
    \            for (auto [color,count]:freq) { (void)color;at+=count>=k;max=std::max(max,count);\
    \ }\n            assert(got[i].distinct==int(freq.size()) && got[i].max_frequency==max\
    \ && got[i].at_least_threshold==at);\n        }\n    }\n    for (int rep=0;rep<1450;++rep)\
    \ {\n        const int n=1+r(11);\n        constexpr auto low=std::numeric_limits<std::int64_t>::min();\n\
    \        std::vector<P> e;\n        std::vector<std::int64_t> w(n),yes(n,low),no(n,low);\n\
    \        for (int i=1;i<n;++i) if (r(6)) e.emplace_back(i,r(i));\n        for\
    \ (auto& x:w) x=r(53)-26;\n        std::int64_t best=0;\n        for (int mask=0;mask<(1<<n);++mask)\
    \ {\n            bool ok=true;\n            for (auto [a,b]:e) if ((mask&(1<<a))\
    \ && (mask&(1<<b))) ok=false;\n            if (!ok) continue;\n            std::int64_t\
    \ value=0;\n            for (int i=0;i<n;++i) if (mask&(1<<i)) value+=w[i];\n\
    \            best=std::max(best,value);\n            for (int i=0;i<n;++i) {\n\
    \                auto& want=(mask&(1<<i)) ? yes[i] : no[i];\n                want=std::max(want,value);\n\
    \            }\n        }\n        const TreeIndependentSetSensitivity index(w,e);\n\
    \        assert(index.optimum()==best);\n        for (int i=0;i<n;++i) for (bool\
    \ pin:{false,true}) {\n            const auto got=index.witness(P{i,int(pin)});\n\
    \            assert(index.pinned_value(i,pin)==(pin ? yes[i] : no[i]));\n    \
    \        std::int64_t value=0;\n            std::vector<bool> seen(n);\n     \
    \       for (int v:got.vertices) { assert(!seen.at(v)); seen[v]=true; value+=w[v];\
    \ }\n            for (auto [a,b]:e) assert(!seen[a] || !seen[b]);\n          \
    \  assert(seen[i]==pin && got.weight==value && value==(pin ? yes[i] : no[i]));\n\
    \        }\n    }\n    {\n        const int n=200000;\n        std::vector<int>\
    \ parent(n),color(n,1);\n        std::iota(parent.begin(),parent.end(),-1);\n\
    \        const std::vector<SubtreeColorQuery> q{ {0,n},{n-1,2} };\n        const\
    \ auto a=offline_subtree_color_statistics(parent,color,q);\n        assert(a[0].at_least_threshold==1\
    \ && a[0].max_frequency==n && a[1].at_least_threshold==0);\n    }\n}\n"
  code: "#include \"../daily/graph/MaximumDensitySubgraph.hpp\"\n#include \"../daily/graph/ParetoShortestPaths.hpp\"\
    \n#include \"../daily/tree/OfflineSubtreeColorStatistics.hpp\"\n#include \"../daily/tree/TreeDistanceMoments.hpp\"\
    \n#include \"../daily/tree/TreeIndependentSetSensitivity.hpp\"\n#include <algorithm>\n\
    #include <cassert>\n#include <limits>\n#include <map>\n#include <numeric>\n#include\
    \ <random>\nusing namespace eez::daily;\nusing P=std::pair<int,int>;\n\nint main()\
    \ {\n    std::mt19937 rng(706724);\n    auto r=[&](int n) { return int(rng()%unsigned(n));\
    \ };\n    for (int rep=0;rep<1450;++rep) {\n        const int n=1+r(9);\n    \
    \    std::vector<DensityEdge> e;\n        for (int m=r(25);m--; ) e.push_back({r(n),r(n),r(15)});\n\
    \        long long p=0,q=1;\n        for (int mask=1;mask<(1<<n);++mask) {\n \
    \           int count=0; long long w=0;\n            for (int u=0;u<n;++u) count+=bool(mask&(1<<u));\n\
    \            for (auto [u,v,c]:e) if ((mask&(1<<u)) && (mask&(1<<v))) w+=c;\n\
    \            if (w*q>p*count) { p=w;q=count; }\n        }\n        const auto\
    \ got=maximum_density_subgraph(n,e);\n        assert(got.numerator*q==p*got.denominator\
    \ && std::gcd(got.numerator,got.denominator)==1);\n        std::vector<bool> seen(n);\n\
    \        for (int v:got.vertices) { assert(!seen.at(v));seen[v]=true; }\n    \
    \    long long w=0;\n        for (auto [a,b,c]:e) if (seen[a] && seen[b]) w+=c;\n\
    \        assert(!got.vertices.empty() && w*got.denominator==got.numerator*static_cast<long\
    \ long>(got.vertices.size()));\n    }\n    for (int rep=0;rep<1550;++rep) {\n\
    \        const int n=1+r(9),bound=r(12),s=r(n),width=bound+1;\n        std::vector<ParetoPathEdge>\
    \ e;\n        for (int m=r(40);m--; ) e.push_back({r(n),r(n),std::uint64_t(r(7)),std::uint64_t(r(17))});\n\
    \        constexpr int inf=900000;\n        std::vector<int> dist(n*width,inf);\n\
    \        dist[s*width]=0;\n        for (int pass=0;pass<n*width;++pass) {\n  \
    \          const auto old=dist;\n            for (auto [u,v,w,c]:e) for (int b=0;b+int(w)<=bound;++b)\
    \ {\n                auto& d=dist[v*width+b+int(w)];\n                d=std::min(d,old[u*width+b]+int(c));\n\
    \            }\n        }\n        const ParetoShortestPaths index(n,e,s,bound);\n\
    \        for (int v=0;v<n;++v) {\n            const auto got=index.frontier(v);\n\
    \            int best=inf, j=0;\n            for (int b=0;b<=bound;++b) {\n  \
    \              if (dist[v*width+b]<best) {\n                    best=dist[v*width+b];\n\
    \                    assert(j<int(got.size()) && got[j].resource==unsigned(b)\
    \ && got[j].cost==unsigned(best));\n                    const auto path=index.route(got[j++].handle);\n\
    \                    assert(path.vertices.front()==s && path.vertices.back()==v\
    \ && path.vertices.size()==path.edges.size()+1);\n                    std::uint64_t\
    \ cost=0,used=0;\n                    for (std::size_t i=0;i<path.edges.size();++i)\
    \ {\n                        const auto [x,y,w,c]=e.at(path.edges[i]);\n     \
    \                   assert(x==path.vertices[i] && y==path.vertices[i+1]);\n  \
    \                      used+=w;cost+=c;\n                    }\n             \
    \       assert(cost==unsigned(best) && used==unsigned(b));\n                }\n\
    \                const auto a=index.best_with_budget(v,b);\n                assert(bool(a)==(best!=inf));\n\
    \                if (a) assert(a->cost==unsigned(best));\n            }\n    \
    \        assert(j==int(got.size()));\n        }\n    }\n    {\n        constexpr\
    \ auto max=std::numeric_limits<std::uint64_t>::max();\n        std::vector<ParetoPathEdge>\
    \ e{ {0,1,max,max},{1,2,1,0},{0,2,0,0} };\n        ParetoShortestPaths index(3,e,0,max);\n\
    \        assert(index.best_with_budget(1,max)->cost==max && index.frontier(2).size()==1);\n\
    \    }\n    for (int rep=0;rep<1200;++rep) {\n        const int n=1+r(15);\n \
    \       std::vector<std::vector<P>> g(n);\n        std::vector<MomentTreeEdge>\
    \ e;\n        std::vector<std::int64_t> mass(n);\n        for (auto& m:mass) m=r(11)-5;\n\
    \        for (int v=1;v<n;++v) if (r(6)) {\n            const int u=r(v),d=r(8);\
    \ e.push_back({u,v,d}); g[u].emplace_back(v,d); g[v].emplace_back(u,d);\n    \
    \    }\n        const auto got=tree_distance_moments<std::int64_t>(mass,e,4);\n\
    \        for (int v=0;v<n;++v) {\n            std::vector<int> d(n,-1),todo{v};\
    \ d[v]=0;\n            for (std::size_t i=0;i<todo.size();++i) for (auto [u,w]:g[todo[i]])\
    \ if (d[u]<0) {\n                d[u]=d[todo[i]]+w;todo.push_back(u);\n      \
    \      }\n            std::vector<std::int64_t> want(5);\n            for (int\
    \ u=0;u<n;++u) if (d[u]>=0) {\n                std::int64_t p=1;\n           \
    \     for (auto& x:want) { x+=mass[u]*p; p*=d[u]; }\n            }\n         \
    \   assert(got[v]==want);\n        }\n    }\n    for (int rep=0;rep<1350;++rep)\
    \ {\n        const int n=1+r(49);\n        std::vector<int> p(n,-1),a(n),perm(n);\n\
    \        std::iota(perm.begin(),perm.end(),0); std::shuffle(perm.begin(),perm.end(),rng);\n\
    \        for (int i=1;i<n;++i) if (r(6)) p[perm[i]]=perm[r(i)];\n        for (int&\
    \ x:a) x=r(11)-5;\n        std::vector<SubtreeColorQuery> q;\n        for (int\
    \ i=0;i<55;++i) q.push_back({r(n),1+r(n+4)});\n        const auto got=offline_subtree_color_statistics(p,a,q);\n\
    \        for (int i=0;i<int(q.size());++i) {\n            auto [target,k]=q[i];\n\
    \            std::map<int,int> freq;\n            for (int v=0;v<n;++v) for (int\
    \ u=v;u!=-1;u=p[u]) if (u==target) { ++freq[a[v]]; break; }\n            int at=0,max=0;\n\
    \            for (auto [color,count]:freq) { (void)color;at+=count>=k;max=std::max(max,count);\
    \ }\n            assert(got[i].distinct==int(freq.size()) && got[i].max_frequency==max\
    \ && got[i].at_least_threshold==at);\n        }\n    }\n    for (int rep=0;rep<1450;++rep)\
    \ {\n        const int n=1+r(11);\n        constexpr auto low=std::numeric_limits<std::int64_t>::min();\n\
    \        std::vector<P> e;\n        std::vector<std::int64_t> w(n),yes(n,low),no(n,low);\n\
    \        for (int i=1;i<n;++i) if (r(6)) e.emplace_back(i,r(i));\n        for\
    \ (auto& x:w) x=r(53)-26;\n        std::int64_t best=0;\n        for (int mask=0;mask<(1<<n);++mask)\
    \ {\n            bool ok=true;\n            for (auto [a,b]:e) if ((mask&(1<<a))\
    \ && (mask&(1<<b))) ok=false;\n            if (!ok) continue;\n            std::int64_t\
    \ value=0;\n            for (int i=0;i<n;++i) if (mask&(1<<i)) value+=w[i];\n\
    \            best=std::max(best,value);\n            for (int i=0;i<n;++i) {\n\
    \                auto& want=(mask&(1<<i)) ? yes[i] : no[i];\n                want=std::max(want,value);\n\
    \            }\n        }\n        const TreeIndependentSetSensitivity index(w,e);\n\
    \        assert(index.optimum()==best);\n        for (int i=0;i<n;++i) for (bool\
    \ pin:{false,true}) {\n            const auto got=index.witness(P{i,int(pin)});\n\
    \            assert(index.pinned_value(i,pin)==(pin ? yes[i] : no[i]));\n    \
    \        std::int64_t value=0;\n            std::vector<bool> seen(n);\n     \
    \       for (int v:got.vertices) { assert(!seen.at(v)); seen[v]=true; value+=w[v];\
    \ }\n            for (auto [a,b]:e) assert(!seen[a] || !seen[b]);\n          \
    \  assert(seen[i]==pin && got.weight==value && value==(pin ? yes[i] : no[i]));\n\
    \        }\n    }\n    {\n        const int n=200000;\n        std::vector<int>\
    \ parent(n),color(n,1);\n        std::iota(parent.begin(),parent.end(),-1);\n\
    \        const std::vector<SubtreeColorQuery> q{ {0,n},{n-1,2} };\n        const\
    \ auto a=offline_subtree_color_statistics(parent,color,q);\n        assert(a[0].at_least_threshold==1\
    \ && a[0].max_frequency==n && a[1].at_least_threshold==0);\n    }\n}\n"
  dependsOn:
  - daily/graph/MaximumDensitySubgraph.hpp
  - daily/graph/MaxFlow.hpp
  - daily/graph/ParetoShortestPaths.hpp
  - daily/tree/OfflineSubtreeColorStatistics.hpp
  - daily/tree/TreeDistanceMoments.hpp
  - daily/tree/TreeIndependentSetSensitivity.hpp
  isVerificationFile: false
  path: tests/daily_graph_pareto_and_moments.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_graph_pareto_and_moments.cpp
layout: document
redirect_from:
- /library/tests/daily_graph_pareto_and_moments.cpp
- /library/tests/daily_graph_pareto_and_moments.cpp.html
title: tests/daily_graph_pareto_and_moments.cpp
---
