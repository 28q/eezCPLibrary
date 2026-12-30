---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/graph/EdgeFailureConnectivity.hpp
    title: "\u8FBA\u3092\u4E00\u672C\u9664\u3044\u305F\u3068\u304D\u306E\u9023\u7D50\
      \u6027"
  - icon: ':warning:'
    path: daily/graph/KShortestSimplePaths.hpp
    title: "\u77ED\u3044\u9806\u306B K \u672C\u306E\u9802\u70B9\u5358\u7D14\u30D1\u30B9"
  - icon: ':heavy_check_mark:'
    path: daily/graph/Lowlink.hpp
    title: "\u6A4B\u30FB\u95A2\u7BC0\u70B9\u30FB\u4E8C\u8FBA\u9023\u7D50\u6210\u5206"
  - icon: ':warning:'
    path: daily/graph/StrongConnectivityAugmentation.hpp
    title: "\u6700\u5C11\u672C\u6570\u306E\u8FBA\u3067\u5F37\u9023\u7D50\u5316"
  - icon: ':heavy_check_mark:'
    path: daily/graph/StronglyConnectedComponents.hpp
    title: "\u5F37\u9023\u7D50\u6210\u5206\u5206\u89E3\u3068\u7E2E\u7D04 DAG"
  - icon: ':warning:'
    path: daily/graph/TopologicalOrderIndex.hpp
    title: "\u30C8\u30DD\u30ED\u30B8\u30AB\u30EB\u9806\u5E8F\u306E\u500B\u6570\u30FB\
      \u9806\u4F4D\u30FB\u9078\u629E"
  - icon: ':heavy_check_mark:'
    path: daily/tree/OfflineLCA.hpp
    title: "\u30AA\u30D5\u30E9\u30A4\u30F3 LCA\uFF08\u6700\u8FD1\u5171\u901A\u7956\
      \u5148\uFF09\u306E\u4E00\u62EC\u8A08\u7B97"
  - icon: ':heavy_check_mark:'
    path: daily/tree/OfflineTreePathPositions.hpp
    title: "\u6728\u30D1\u30B9\u306E k \u756A\u76EE\u306E\u9802\u70B9\u3092\u4E00\u62EC\
      \u53D6\u5F97"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/graph/EdgeFailureConnectivity.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/EdgeFailureConnectivity.hpp.html\n\
    #line 2 \"daily/graph/Lowlink.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/Lowlink.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <span>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\nstruct Lowlink\
    \ {\n    struct Bridge { int from_component, to_component; std::size_t edge_id;\
    \ };\n    std::vector<int> order, low, component;\n    std::vector<bool> articulation,\
    \ is_bridge;\n    std::vector<std::vector<int>> groups;\n    std::vector<Bridge>\
    \ bridge_forest;\n\n    Lowlink(int n, std::span<const std::pair<int, int>> edges)\
    \ {\n        if (n < 0) throw std::invalid_argument(\"negative graph size\");\n\
    \        using Size = std::size_t;\n        const Size no_edge = edges.size();\n\
    \        std::vector<std::vector<Size>> adj(n);\n        for (Size i = 0; i <\
    \ edges.size(); ++i) {\n            auto [u, v] = edges[i];\n            if (u\
    \ < 0 || u >= n || v < 0 || v >= n) throw std::out_of_range(\"lowlink vertex\"\
    );\n            adj[u].push_back(i); adj[v].push_back(i);\n        }\n       \
    \ const auto other = [&](int v, Size i) {\n            auto [a, b] = edges[i];\n\
    \            return v == a ? b : a;\n        };\n        order.assign(n, -1);\
    \ low.resize(n);\n        articulation.resize(n); is_bridge.resize(edges.size());\n\
    \        struct Frame { int v; Size incoming, next = 0; };\n        std::vector<Frame>\
    \ dfs;\n        int timer = 0;\n        for (int r = 0; r < n; ++r) {\n      \
    \      if (order[r] != -1) continue;\n            dfs.push_back({r, no_edge});\n\
    \            order[r] = low[r] = timer++;\n            int root_children = 0;\n\
    \            while (!dfs.empty()) {\n                auto& f = dfs.back();\n \
    \               int v = f.v;\n                if (f.next < adj[v].size()) {\n\
    \                    Size i = adj[v][f.next++];\n                    if (i ==\
    \ f.incoming) continue;\n                    int w = other(v, i);\n          \
    \          if (order[w] == -1) {\n                        if (v == r) ++root_children;\n\
    \                        order[w] = low[w] = timer++;\n                      \
    \  dfs.push_back({w, i});\n                    } else low[v] = std::min(low[v],\
    \ order[w]);\n                } else {\n                    const Size i = f.incoming;\n\
    \                    dfs.pop_back();\n                    if (i == no_edge) break;\n\
    \                    int p = dfs.back().v;\n                    low[p] = std::min(low[p],\
    \ low[v]);\n                    is_bridge[i] = low[v] > order[p];\n          \
    \          if (p != r && low[v] >= order[p]) articulation[p] = true;\n       \
    \         }\n            }\n            articulation[r] = root_children > 1;\n\
    \        }\n        component.assign(n, -1);\n        for (int r = 0; r < n; ++r)\
    \ {\n            if (component[r] != -1) continue;\n            int c = static_cast<int>(groups.size());\n\
    \            groups.push_back({r}); component[r] = c;\n            auto& group\
    \ = groups.back();\n            for (Size j = 0; j < group.size(); ++j) {\n  \
    \              int v = group[j];\n                for (auto i : adj[v]) {\n  \
    \                  int w = other(v, i);\n                    if (!is_bridge[i]\
    \ && component[w] == -1) {\n                        component[w] = c;\n      \
    \                  group.push_back(w);\n                    }\n              \
    \  }\n            }\n        }\n        for (Size i = 0; i < edges.size(); ++i)\
    \ {\n            if (!is_bridge[i]) continue;\n            auto [u, v] = edges[i];\n\
    \            bridge_forest.push_back({component[u], component[v], i});\n     \
    \   }\n    }\n};\n\n} // namespace eez::daily\n#line 9 \"daily/graph/EdgeFailureConnectivity.hpp\"\
    \n\nnamespace eez::daily {\n\n// Preprocess a static undirected multigraph for\
    \ connectivity after one edge removal.\nclass EdgeFailureConnectivity {\n    std::vector<int>\
    \ block_, root_, in_, out_, child_;\n    int components_=0;\n\n    void check(int\
    \ v) const {\n        if (v<0 || static_cast<std::size_t>(v)>=block_.size())\n\
    \            throw std::out_of_range(\"edge failure vertex\");\n    }\npublic:\n\
    \    EdgeFailureConnectivity(int n,std::span<const std::pair<int,int>> edges)\
    \ {\n        auto cut=Lowlink(n,edges);\n        block_=std::move(cut.component);\n\
    \        const int k=static_cast<int>(cut.groups.size());\n        root_.assign(k,-1);\
    \ in_.resize(k); out_.resize(k); child_.assign(edges.size(),-1);\n        std::vector<std::vector<std::pair<int,std::size_t>>>\
    \ adj(k);\n        for (auto [u,v,i]:cut.bridge_forest) { adj[u].emplace_back(v,i);\
    \ adj[v].emplace_back(u,i); }\n        int timer=0;\n        std::vector<std::pair<int,std::size_t>>\
    \ stack;\n        for (int r=0;r<k;++r) if (root_[r]==-1) {\n            ++components_;\n\
    \            root_[r]=r; in_[r]=timer++; stack.emplace_back(r,0);\n          \
    \  while (!stack.empty()) {\n                auto &[u,i]=stack.back();\n     \
    \           if (i==adj[u].size()) { out_[u]=timer; stack.pop_back(); continue;\
    \ }\n                const auto [v,e]=adj[u][i++];\n                if (root_[v]!=-1)\
    \ continue;\n                root_[v]=r; in_[v]=timer++; child_[e]=v; stack.emplace_back(v,0);\n\
    \            }\n        }\n    }\n    int components() const { return components_;\
    \ }\n    bool is_bridge(std::size_t edge) const { return child_.at(edge)!=-1;\
    \ }\n    int components_without(std::size_t edge) const { return components_+int(is_bridge(edge));\
    \ }\n    bool connected_without(int a,int b,std::size_t edge) const {\n      \
    \  check(a); check(b);\n        const int c=child_.at(edge),u=block_[a],v=block_[b];\n\
    \        if (root_[u]!=root_[v]) return false;\n        if (c==-1) return true;\n\
    \        const auto within=[&](int x) { return in_[c]<=in_[x] && in_[x]<out_[c];\
    \ };\n        return within(u)==within(v);\n    }\n};\n}  // namespace eez::daily\n\
    #line 2 \"daily/graph/KShortestSimplePaths.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/KShortestSimplePaths.hpp.html\n\
    #line 5 \"daily/graph/KShortestSimplePaths.hpp\"\n#include <cstdint>\n#include\
    \ <limits>\n#include <optional>\n#include <queue>\n#include <set>\n#line 14 \"\
    daily/graph/KShortestSimplePaths.hpp\"\n\nnamespace eez::daily {\n\nstruct SimplePathEdge\
    \ { int from,to; std::int64_t weight; };\nstruct SimplePath {\n    std::int64_t\
    \ weight;\n    std::vector<int> vertices;\n    std::vector<std::size_t> edges;\n\
    };\n\n// Yen's algorithm, directed nonnegative graph. Equal weights have unspecified\
    \ order.\ninline std::vector<SimplePath> k_shortest_simple_paths(\n    int n,std::span<const\
    \ SimplePathEdge> edges,int source,int target,std::size_t k) {\n    using Id=std::size_t;\n\
    \    using W=std::int64_t;\n    const auto max=std::numeric_limits<W>::max();\n\
    \    if (n<0) throw std::invalid_argument(\"negative path graph size\");\n   \
    \ auto check=[&](int v) { if (v<0 || v>=n) throw std::out_of_range(\"simple path\
    \ vertex\"); };\n    check(source); check(target);\n    std::vector<std::vector<Id>>\
    \ adj(n);\n    for (Id i=0;i<edges.size();++i) {\n        const auto [u,v,w]=edges[i];\n\
    \        check(u); check(v);\n        if (w<0) throw std::invalid_argument(\"\
    simple path edge is negative\");\n        adj[u].push_back(i);\n    }\n    if\
    \ (!k) return {};\n    std::vector<bool> blocked_vertex(n),blocked_edge(edges.size());\n\
    \    auto shortest=[&](int start)->std::optional<SimplePath> {\n        using\
    \ Item=std::pair<W,int>;\n        auto greater=[](const Item& a,const Item& b)\
    \ { return a>b; };\n        std::priority_queue<Item,std::vector<Item>,decltype(greater)>\
    \ queue(greater);\n        std::vector<W> dist(n);\n        std::vector<bool>\
    \ known(n);\n        std::vector<Id> prev(n,edges.size());\n        known[start]=true;\
    \ queue.emplace(0,start);\n        while (!queue.empty()) {\n            const\
    \ auto [x,u]=queue.top(); queue.pop();\n            if (dist[u]!=x) continue;\n\
    \            if (u==target) break;\n            for (Id i:adj[u]) {\n        \
    \        const auto [a,v,w]=edges[i]; (void)a;\n                if (blocked_vertex[v]\
    \ || blocked_edge[i] || w>max-x) continue;\n                const auto y=x+w;\n\
    \                if (!known[v] || y<dist[v]) { known[v]=true; dist[v]=y; prev[v]=i;\
    \ queue.emplace(y,v); }\n            }\n        }\n        if (!known[target])\
    \ return std::nullopt;\n        SimplePath out{dist[target],{target},{}};\n  \
    \      for (int v=target;v!=start;) {\n            const Id i=prev[v];\n     \
    \       out.edges.push_back(i); v=edges[i].from; out.vertices.push_back(v);\n\
    \        }\n        std::reverse(out.edges.begin(),out.edges.end());\n       \
    \ std::reverse(out.vertices.begin(),out.vertices.end());\n        return out;\n\
    \    };\n    auto first=shortest(source);\n    if (!first) return {};\n    auto\
    \ greater=[](const SimplePath& a,const SimplePath& b) {\n        if (a.weight!=b.weight)\
    \ return a.weight>b.weight;\n        return a.edges>b.edges;\n    };\n    std::priority_queue<SimplePath,std::vector<SimplePath>,decltype(greater)>\
    \ queue(greater);\n    std::set<std::vector<Id>> known;\n    known.insert(first->edges);\n\
    \    std::vector<SimplePath> result;\n    result.push_back(std::move(*first));\n\
    \    while (result.size()<k) {\n        const auto& base=result.back();\n    \
    \    const Id len=base.edges.size();\n        std::vector<std::vector<Id>> diverging(len);\n\
    \        for (Id i=0;i<len;++i) diverging[i].push_back(base.edges[i]);\n     \
    \   for (Id j=0;j+1<result.size();++j) {\n            const auto& path=result[j].edges;\n\
    \            Id i=0;\n            while (i<len && i<path.size() && base.edges[i]==path[i])\
    \ ++i;\n            if (i<len && i<path.size()) diverging[i].push_back(path[i]);\n\
    \        }\n        W prefix=0;\n        for (Id i=0;i<len;++i) {\n          \
    \  for (Id e:diverging[i]) blocked_edge[e]=true;\n            auto spur=shortest(base.vertices[i]);\n\
    \            if (spur && spur->weight<=max-prefix) {\n                spur->weight+=prefix;\n\
    \                spur->edges.insert(spur->edges.begin(),base.edges.begin(),base.edges.begin()+i);\n\
    \                if (known.insert(spur->edges).second) {\n                   \
    \ spur->vertices.insert(spur->vertices.begin(),base.vertices.begin(),base.vertices.begin()+i);\n\
    \                    queue.push(std::move(*spur));\n                }\n      \
    \      }\n            for (Id e:diverging[i]) blocked_edge[e]=false;\n       \
    \     blocked_vertex[base.vertices[i]]=true;\n            prefix+=edges[base.edges[i]].weight;\n\
    \        }\n        for (Id i=0;i<len;++i) blocked_vertex[base.vertices[i]]=false;\n\
    \        if (queue.empty()) break;\n        result.push_back(queue.top()); queue.pop();\n\
    \    }\n    return result;\n}\n}  // namespace eez::daily\n#line 2 \"daily/graph/StrongConnectivityAugmentation.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/graph/StrongConnectivityAugmentation.hpp.html\n\
    #line 2 \"daily/graph/StronglyConnectedComponents.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/StronglyConnectedComponents.hpp.html\n\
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
    }\n} // namespace eez::daily\n#line 10 \"daily/graph/StrongConnectivityAugmentation.hpp\"\
    \n\nnamespace eez::daily {\nnamespace strong_augmentation_detail {\ninline SCCDecomposition\
    \ decomposition(const std::vector<std::vector<int>>& graph) {\n    if (graph.size()>static_cast<std::size_t>(std::numeric_limits<int>::max()))\n\
    \        throw std::length_error(\"too many SCC augmentation vertices\");\n  \
    \  for (const auto& adj:graph) for (int w:adj)\n        if (w<0 || static_cast<std::size_t>(w)>=graph.size())\
    \ throw std::out_of_range(\"SCC augmentation edge\");\n    return strongly_connected_components(graph);\n\
    }\ninline std::pair<std::vector<int>,std::vector<int>> ends(const std::vector<std::vector<int>>&\
    \ dag) {\n    const int n=static_cast<int>(dag.size());\n    std::vector<bool>\
    \ in(n);\n    for (const auto& adj:dag) for (int w:adj) in[w]=true;\n    std::vector<int>\
    \ sources,sinks;\n    for (int v=0;v<n;++v) {\n        if (!in[v]) sources.push_back(v);\n\
    \        if (dag[v].empty()) sinks.push_back(v);\n    }\n    return {std::move(sources),std::move(sinks)};\n\
    }\n}  // namespace strong_augmentation_detail\n\ninline std::size_t minimum_strong_augmentation_size(const\
    \ std::vector<std::vector<int>>& graph) {\n    auto scc=strong_augmentation_detail::decomposition(graph);\n\
    \    if (scc.dag.size()<=1) return 0;\n    const auto [sources,sinks]=strong_augmentation_detail::ends(scc.dag);\n\
    \    return std::max(sources.size(),sinks.size());\n}\n\ninline std::vector<std::pair<int,int>>\
    \ augment_strong_connectivity(\n    const std::vector<std::vector<int>>& graph)\
    \ {\n    auto scc=strong_augmentation_detail::decomposition(graph);\n    const\
    \ int n=static_cast<int>(scc.dag.size());\n    if (n<=1) return {};\n    const\
    \ auto [sources,sinks]=strong_augmentation_detail::ends(scc.dag);\n    std::vector<int>\
    \ used_at(n,-1),todo,free_sources,free_sinks;\n    std::vector<bool> paired_sink(n);\n\
    \    std::vector<std::pair<int,int>> pair;\n    for (int s:sources) {\n      \
    \  todo.clear(); todo.push_back(s); used_at[s]=s;\n        int t=-1;\n       \
    \ for (std::size_t i=0;i<todo.size();++i) {\n            const int v=todo[i];\n\
    \            if (scc.dag[v].empty() && !paired_sink[v]) { t=v; break; }\n    \
    \        for (int w:scc.dag[v]) if (used_at[w]!=s) { used_at[w]=s; todo.push_back(w);\
    \ }\n        }\n        if (t<0) free_sources.push_back(s);\n        else { pair.emplace_back(s,t);\
    \ paired_sink[t]=true; }\n    }\n    for (int t:sinks) if (!paired_sink[t]) free_sinks.push_back(t);\n\
    \    std::vector<std::pair<int,int>> out;\n    auto add=[&](int t,int s) { out.emplace_back(scc.groups[t].front(),scc.groups[s].front());\
    \ };\n    for (std::size_t i=0;i<pair.size();++i) add(pair[i].second,pair[(i+1)%pair.size()].first);\n\
    \    for (std::size_t i=0;i<std::max(free_sources.size(),free_sinks.size());++i)\n\
    \        add(i<free_sinks.size() ? free_sinks[i] : pair.front().second,\n    \
    \        i<free_sources.size() ? free_sources[i] : pair.front().first);\n    return\
    \ out;\n}\n}  // namespace eez::daily\n#line 2 \"daily/graph/TopologicalOrderIndex.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/graph/TopologicalOrderIndex.hpp.html\n\
    #include <bit>\n#line 11 \"daily/graph/TopologicalOrderIndex.hpp\"\n\nnamespace\
    \ eez::daily {\n\nstruct TopologicalOrderCount {\n    std::uint64_t value; //\
    \ UINT64_MAX when excess == true.\n    bool excess;\n};\n\nclass TopologicalOrderIndex\
    \ {\n    using Mask=std::uint32_t;\n    using Count=TopologicalOrderCount;\n \
    \   int n_;\n    Mask full_;\n    std::vector<Mask> before_;\n    std::vector<std::uint64_t>\
    \ count_;\n    std::vector<bool> excess_;\n\n    static Count add(Count a,Count\
    \ b) {\n        constexpr auto cap=std::numeric_limits<std::uint64_t>::max();\n\
    \        if (a.excess || b.excess || b.value>cap-a.value) return {cap,true};\n\
    \        return {a.value+b.value,false};\n    }\n    Count at(Mask m) const {\
    \ return {count_[m],excess_[m]}; }\n    bool next(Mask m,int v) const { return\
    \ (before_[v]&m)==before_[v]; }\n\npublic:\n    TopologicalOrderIndex(int n,std::span<const\
    \ std::pair<int,int>> edges):n_(n) {\n        if (n<0 || n>22) throw std::invalid_argument(\"\
    topological order index requires 0 <= n <= 22\");\n        full_=(Mask{1}<<n)-1;\n\
    \        before_.assign(n,0);\n        for (auto [u,v]:edges) {\n            if\
    \ (u<0 || u>=n || v<0 || v>=n) throw std::out_of_range(\"topological edge\");\n\
    \            before_[v]|=Mask{1}<<u;\n        }\n        count_.assign(full_+1,0);\
    \ excess_.assign(full_+1,false); count_[full_]=1;\n        for (Mask m=full_;m-->0;)\
    \ {\n            Count sum{0,false};\n            for (Mask todo=full_^m;todo;todo&=todo-1)\
    \ {\n                const int v=std::countr_zero(todo);\n                if (next(m,v))\
    \ sum=add(sum,at(m|(Mask{1}<<v)));\n            }\n            count_[m]=sum.value;\
    \ excess_[m]=sum.excess;\n        }\n    }\n    Count count() const { return at(0);\
    \ }\n    std::optional<std::vector<int>> kth(std::uint64_t k) const {\n      \
    \  if (!excess_[0] && k>=count_[0]) return std::nullopt;\n        std::vector<int>\
    \ out;\n        Mask m=0;\n        while (m!=full_) {\n            for (Mask todo=full_^m;todo;todo&=todo-1)\
    \ {\n                const int v=std::countr_zero(todo);\n                if (!next(m,v))\
    \ continue;\n                const Mask t=m|(Mask{1}<<v);\n                if\
    \ (excess_[t] || k<count_[t]) { m=t; out.push_back(v); break; }\n            \
    \    k-=count_[t];\n            }\n        }\n        return out;\n    }\n   \
    \ Count rank(std::span<const int> order) const {\n        if (order.size()!=static_cast<std::size_t>(n_))\
    \ throw std::invalid_argument(\"wrong order length\");\n        Count rank{0,false};\n\
    \        Mask m=0;\n        for (int v:order) {\n            if (v<0 || v>=n_)\
    \ throw std::invalid_argument(\"vertex outside topological order\");\n       \
    \     const Mask bit=Mask{1}<<v;\n            if ((m&bit) || !next(m,v)) throw\
    \ std::invalid_argument(\"not a topological order\");\n            for (Mask todo=(full_^m)&(bit-1);todo;todo&=todo-1)\
    \ {\n                const int u=std::countr_zero(todo);\n                if (next(m,u))\
    \ rank=add(rank,at(m|(Mask{1}<<u)));\n            }\n            m|=bit;\n   \
    \     }\n        return rank;\n    }\n};\n}  // namespace eez::daily\n#line 2\
    \ \"daily/tree/OfflineTreePathPositions.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/tree/OfflineTreePathPositions.hpp.html\n\
    #line 2 \"daily/tree/OfflineLCA.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/tree/OfflineLCA.hpp.html\n\
    #line 9 \"daily/tree/OfflineLCA.hpp\"\n\nnamespace eez::daily {\n\n// Parent -1\
    \ denotes a root. Answers are in input query order.\ninline std::vector<int> offline_lca(std::span<const\
    \ int> parent,\n                                    std::span<const std::pair<int,int>>\
    \ queries) {\n    using Id = std::size_t;\n    if (parent.size() > static_cast<Id>(std::numeric_limits<int>::max()))\
    \ throw std::length_error(\"too many vertices\");\n    const int n = static_cast<int>(parent.size());\n\
    \    std::vector<std::vector<int>> children(n);\n    for (int v=0; v<n; ++v) {\n\
    \        const int p=parent[v];\n        if (p < -1 || p >= n) throw std::out_of_range(\"\
    parent vertex\");\n        if (p >= 0) children[p].push_back(v);\n    }\n    std::vector<std::vector<std::pair<int,Id>>>\
    \ at(n);\n    for (Id i=0; i<queries.size(); ++i) {\n        const auto [u,v]=queries[i];\n\
    \        if (u<0 || u>=n || v<0 || v>=n) throw std::out_of_range(\"LCA query vertex\"\
    );\n        at[u].emplace_back(v,i);\n        at[v].emplace_back(u,i);\n    }\n\
    \    std::vector<int> ans(queries.size(),-1), dsu(n), size(n,1), ancestor(n),\
    \ root(n,-1);\n    std::vector<bool> done(n);\n    auto find=[&](int u) {\n  \
    \      while (u!=dsu[u]) { dsu[u]=dsu[dsu[u]]; u=dsu[u]; }\n        return u;\n\
    \    };\n    struct Frame { int vertex; Id next; };\n    std::vector<Frame> stack;\n\
    \    int seen=0;\n    auto enter=[&](int v,int r) { dsu[v]=ancestor[v]=v; root[v]=r;\
    \ ++seen; stack.push_back({v,0}); };\n    for (int r=0; r<n; ++r) if (parent[r]==-1)\
    \ {\n        enter(r,r);\n        while (!stack.empty()) {\n            auto&\
    \ [v,i]=stack.back();\n            if (i<children[v].size()) { enter(children[v][i++],r);\
    \ continue; }\n            done[v]=true;\n            for (auto [w,id]:at[v])\
    \ if (root[w]==r && done[w]) ans[id]=ancestor[find(w)];\n            const int\
    \ u=v;\n            stack.pop_back();\n            if (!stack.empty()) {\n   \
    \             const int p=stack.back().vertex;\n                int a=find(p),b=find(u);\n\
    \                if (size[a]<size[b]) std::swap(a,b);\n                dsu[b]=a;\
    \ size[a]+=size[b]; ancestor[a]=p;\n            }\n        }\n    }\n    if (seen!=n)\
    \ throw std::invalid_argument(\"parent array contains a cycle\");\n    return\
    \ ans;\n}\n}  // namespace eez::daily\n#line 8 \"daily/tree/OfflineTreePathPositions.hpp\"\
    \n\nnamespace eez::daily {\nstruct TreePathPositionQuery { int from,to,k; };\n\
    \n// Returns the vertex k edges after from on the path to to, or -1.\ninline std::vector<int>\
    \ offline_tree_path_positions(\n    std::span<const int> parent,std::span<const\
    \ TreePathPositionQuery> queries) {\n    using Id=std::size_t;\n    std::vector<std::pair<int,int>>\
    \ pairs;\n    pairs.reserve(queries.size());\n    for (auto [a,b,k]:queries) {\
    \ (void)k; pairs.emplace_back(a,b); }\n    const auto lca=offline_lca(parent,pairs);\n\
    \    const int n=static_cast<int>(parent.size());\n    std::vector<std::vector<int>>\
    \ children(n);\n    std::vector<int> roots, todo, depth(n);\n    for (int v=0;v<n;++v)\
    \ {\n        if (parent[v]==-1) roots.push_back(v);\n        else children[parent[v]].push_back(v);\n\
    \    }\n    todo=roots;\n    for (Id i=0;i<todo.size();++i) {\n        int v=todo[i];\n\
    \        for (int w:children[v]) { depth[w]=depth[v]+1; todo.push_back(w); }\n\
    \    }\n    std::vector<std::vector<std::pair<int,Id>>> at(n);\n    for (Id i=0;i<queries.size();++i)\
    \ if (lca[i]!=-1) {\n        const auto [a,b,k]=queries[i];\n        const int\
    \ x=depth[a]-depth[lca[i]], y=depth[b]-depth[lca[i]];\n        if (k<0 || k>x+y)\
    \ continue;\n        if (k<=x) at[a].emplace_back(depth[a]-k,i);\n        else\
    \ at[b].emplace_back(depth[b]-(x+y-k),i);\n    }\n    std::vector<int> ans(queries.size(),-1);\n\
    \    std::vector<int> path;\n    std::vector<std::pair<int,Id>> stack;\n    auto\
    \ enter=[&](int v) {\n        path.push_back(v); stack.emplace_back(v,0);\n  \
    \      for (auto [d,i]:at[v]) ans[i]=path[d];\n    };\n    for (int r:roots) {\n\
    \        enter(r);\n        while (!stack.empty()) {\n            auto& [u,i]=stack.back();\n\
    \            if (i==children[u].size()) { stack.pop_back(); path.pop_back(); }\n\
    \            else enter(children[u][i++]);\n        }\n    }\n    return ans;\n\
    }\n}  // namespace eez::daily\n#line 7 \"tests/daily_graph_queries_and_order.cpp\"\
    \n#include <cassert>\n#line 9 \"tests/daily_graph_queries_and_order.cpp\"\n#include\
    \ <numeric>\n#include <random>\n#line 12 \"tests/daily_graph_queries_and_order.cpp\"\
    \n\nusing P=std::pair<int,int>;\nusing namespace eez::daily;\n\nstatic std::vector<std::vector<bool>>\
    \ reach(std::vector<std::vector<bool>> adj) {\n    const int n=int(adj.size());\n\
    \    for (int i=0;i<n;++i) adj[i][i]=true;\n    for (int k=0;k<n;++k) for (int\
    \ i=0;i<n;++i) for (int j=0;j<n;++j)\n        if (adj[i][k] && adj[k][j]) adj[i][j]=true;\n\
    \    return adj;\n}\n\nint main() {\n    std::mt19937 rng(15673);\n    auto rnd=[&](int\
    \ n) { return int(rng()%unsigned(n)); };\n    for (int rep=0;rep<1200;++rep) {\n\
    \        const int n=1+rnd(12);\n        std::vector<P> e;\n        for (int m=1+rnd(25);m--;\
    \ ) e.emplace_back(rnd(n),rnd(n));\n        EdgeFailureConnectivity index(n,e);\n\
    \        for (int removed=0;removed<int(e.size());++removed) {\n            std::vector<std::vector<bool>>\
    \ a(n,std::vector<bool>(n));\n            for (int i=0;i<int(e.size());++i) if\
    \ (i!=removed) {\n                const auto [u,v]=e[i]; a[u][v]=a[v][u]=true;\n\
    \            }\n            const auto connected=reach(a);\n            int count=0;\n\
    \            for (int i=0;i<n;++i) {\n                bool leader=true;\n    \
    \            for (int j=0;j<i;++j) if (connected[i][j]) leader=false;\n      \
    \          count+=int(leader);\n                for (int j=0;j<n;++j) assert(index.connected_without(i,j,removed)==connected[i][j]);\n\
    \            }\n            assert(index.components_without(removed)==count);\n\
    \        }\n    }\n    for (int rep=0;rep<1500;++rep) {\n        const int n=1+rnd(16);\n\
    \        std::vector<std::vector<int>> g(n);\n        std::vector<std::vector<bool>>\
    \ a(n,std::vector<bool>(n));\n        for (int m=rnd(80);m--; ) {\n          \
    \  const int u=rnd(n),v=rnd(n);\n            g[u].push_back(v); a[u][v]=true;\n\
    \        }\n        auto closure=reach(a);\n        std::vector<int> comp(n,-1);\n\
    \        int size=0;\n        for (int i=0;i<n;++i) if (comp[i]==-1) {\n     \
    \       for (int j=i;j<n;++j) if (closure[i][j] && closure[j][i]) comp[j]=size;\n\
    \            ++size;\n        }\n        std::vector<bool> in(size),out(size);\n\
    \        for (int i=0;i<n;++i) for (int j:g[i]) if (comp[i]!=comp[j]) in[comp[j]]=out[comp[i]]=true;\n\
    \        std::size_t optimum=size==1 ? 0 : std::max(std::count(in.begin(),in.end(),false),std::count(out.begin(),out.end(),false));\n\
    \        auto aug=augment_strong_connectivity(g);\n        assert(aug.size()==optimum\
    \ && minimum_strong_augmentation_size(g)==optimum);\n        for (auto [u,v]:aug)\
    \ a[u][v]=true;\n        for (const auto& row:reach(a)) assert(std::all_of(row.begin(),row.end(),[](bool\
    \ b){return b;}));\n    }\n    for (int rep=0;rep<700;++rep) {\n        const\
    \ int n=rnd(8);\n        std::vector<P> e;\n        if (n) for (int m=rnd(19);m--;\
    \ ) {\n            int a=rnd(n),b=rnd(n);\n            if (rep%2 && a>b) std::swap(a,b);\n\
    \            if (rep%2 && a==b) continue;\n            e.emplace_back(a,b);\n\
    \        }\n        TopologicalOrderIndex idx(n,e);\n        std::vector<int>\
    \ p(n),pos(n);\n        std::iota(p.begin(),p.end(),0);\n        std::uint64_t\
    \ k=0;\n        do {\n            for (int i=0;i<n;++i) pos[p[i]]=i;\n       \
    \     if (!std::all_of(e.begin(),e.end(),[&](P edge){return pos[edge.first]<pos[edge.second];}))\
    \ continue;\n            assert(idx.kth(k)==p);\n            const auto r=idx.rank(p);\n\
    \            assert(!r.excess && r.value==k++);\n        } while (std::next_permutation(p.begin(),p.end()));\n\
    \        assert(!idx.count().excess && idx.count().value==k && !idx.kth(k));\n\
    \    }\n    {\n        const TopologicalOrderIndex big(22,{});\n        constexpr\
    \ auto k=std::numeric_limits<std::uint64_t>::max();\n        assert(big.count().excess\
    \ && big.count().value==k);\n        const auto p=big.kth(k);\n        assert(p);\n\
    \        assert(!big.rank(*p).excess && big.rank(*p).value==k);\n        std::vector<int>\
    \ reverse(22); std::iota(reverse.rbegin(),reverse.rend(),0);\n        assert(big.rank(reverse).excess);\n\
    \    }\n    for (int rep=0;rep<1600;++rep) {\n        const int n=1+rnd(8),s=rnd(n),t=rnd(n);\n\
    \        std::vector<SimplePathEdge> e;\n        for (int m=rnd(19);m--; ) e.push_back({rnd(n),rnd(n),rnd(12)});\n\
    \        std::vector<std::int64_t> all;\n        auto dfs=[&](auto&& self,int\
    \ u,int mask,std::int64_t w)->void {\n            if (u==t) { all.push_back(w);\
    \ return; }\n            for (auto x:e) if (x.from==u && !(mask&(1<<x.to))) self(self,x.to,mask|(1<<x.to),w+x.weight);\n\
    \        };\n        dfs(dfs,s,1<<s,0);\n        std::sort(all.begin(),all.end());\n\
    \        const std::size_t k=rnd(24);\n        auto got=k_shortest_simple_paths(n,e,s,t,k);\n\
    \        assert(got.size()==std::min(k,all.size()));\n        std::set<std::vector<std::size_t>>\
    \ seen;\n        for (std::size_t i=0;i<got.size();++i) {\n            const auto&\
    \ p=got[i];\n            assert(p.weight==all[i] && p.vertices.front()==s && p.vertices.back()==t);\n\
    \            assert(seen.insert(p.edges).second && std::set<int>(p.vertices.begin(),p.vertices.end()).size()==p.vertices.size());\n\
    \            assert(p.vertices.size()==p.edges.size()+1);\n            std::int64_t\
    \ w=0;\n            for (std::size_t j=0;j<p.edges.size();++j) {\n           \
    \     const auto x=e.at(p.edges[j]);\n                assert(x.from==p.vertices[j]\
    \ && x.to==p.vertices[j+1]);\n                w+=x.weight;\n            }\n  \
    \          assert(w==p.weight);\n        }\n    }\n    {\n        constexpr auto\
    \ max=std::numeric_limits<std::int64_t>::max();\n        const std::vector<SimplePathEdge>\
    \ e{{0,1,max},{1,2,1},{0,2,max}};\n        auto got=k_shortest_simple_paths(3,e,0,2,3);\n\
    \        assert(got.size()==1 && got.front().weight==max && got.front().edges==std::vector<std::size_t>{2});\n\
    \    }\n    for (int rep=0;rep<1200;++rep) {\n        const int n=1+rnd(60);\n\
    \        std::vector<int> p(n,-1), perm(n);\n        std::iota(perm.begin(),perm.end(),0);\n\
    \        std::shuffle(perm.begin(),perm.end(),rng);\n        for (int i=1;i<n;++i)\
    \ if (rnd(6)) p[perm[i]]=perm[rnd(i)];\n        std::vector<TreePathPositionQuery>\
    \ qs;\n        std::vector<int> expected;\n        for (int j=0;j<80;++j) {\n\
    \            const int a=rnd(n),b=rnd(n);\n            std::vector<int> path,tail;\n\
    \            for (int v=a;v!=-1;v=p[v]) path.push_back(v);\n            int v=b;\n\
    \            while (v!=-1 && std::find(path.begin(),path.end(),v)==path.end())\
    \ {\n                tail.push_back(v); v=p[v];\n            }\n            if\
    \ (v==-1) path.clear();\n            else {\n                path.erase(std::find(path.begin(),path.end(),v)+1,path.end());\n\
    \                path.insert(path.end(),tail.rbegin(),tail.rend());\n        \
    \    }\n            const int k=rnd(int(path.size())+4)-1;\n            qs.push_back({a,b,k});\n\
    \            expected.push_back(k>=0 && k<int(path.size()) ? path[k] : -1);\n\
    \        }\n        assert(offline_tree_path_positions(p,qs)==expected);\n   \
    \ }\n    const int big=200000;\n    std::vector<int> chain(big); std::iota(chain.begin(),chain.end(),-1);\n\
    \    const std::vector<TreePathPositionQuery> q{{0,big-1,big/2},{big-1,0,big/2},{0,0,1}};\n\
    \    assert((offline_tree_path_positions(chain,q)==std::vector<int>{big/2,big/2-1,-1}));\n\
    }\n"
  code: "#include \"../daily/graph/EdgeFailureConnectivity.hpp\"\n#include \"../daily/graph/KShortestSimplePaths.hpp\"\
    \n#include \"../daily/graph/StrongConnectivityAugmentation.hpp\"\n#include \"\
    ../daily/graph/TopologicalOrderIndex.hpp\"\n#include \"../daily/tree/OfflineTreePathPositions.hpp\"\
    \n#include <algorithm>\n#include <cassert>\n#include <limits>\n#include <numeric>\n\
    #include <random>\n#include <set>\n\nusing P=std::pair<int,int>;\nusing namespace\
    \ eez::daily;\n\nstatic std::vector<std::vector<bool>> reach(std::vector<std::vector<bool>>\
    \ adj) {\n    const int n=int(adj.size());\n    for (int i=0;i<n;++i) adj[i][i]=true;\n\
    \    for (int k=0;k<n;++k) for (int i=0;i<n;++i) for (int j=0;j<n;++j)\n     \
    \   if (adj[i][k] && adj[k][j]) adj[i][j]=true;\n    return adj;\n}\n\nint main()\
    \ {\n    std::mt19937 rng(15673);\n    auto rnd=[&](int n) { return int(rng()%unsigned(n));\
    \ };\n    for (int rep=0;rep<1200;++rep) {\n        const int n=1+rnd(12);\n \
    \       std::vector<P> e;\n        for (int m=1+rnd(25);m--; ) e.emplace_back(rnd(n),rnd(n));\n\
    \        EdgeFailureConnectivity index(n,e);\n        for (int removed=0;removed<int(e.size());++removed)\
    \ {\n            std::vector<std::vector<bool>> a(n,std::vector<bool>(n));\n \
    \           for (int i=0;i<int(e.size());++i) if (i!=removed) {\n            \
    \    const auto [u,v]=e[i]; a[u][v]=a[v][u]=true;\n            }\n           \
    \ const auto connected=reach(a);\n            int count=0;\n            for (int\
    \ i=0;i<n;++i) {\n                bool leader=true;\n                for (int\
    \ j=0;j<i;++j) if (connected[i][j]) leader=false;\n                count+=int(leader);\n\
    \                for (int j=0;j<n;++j) assert(index.connected_without(i,j,removed)==connected[i][j]);\n\
    \            }\n            assert(index.components_without(removed)==count);\n\
    \        }\n    }\n    for (int rep=0;rep<1500;++rep) {\n        const int n=1+rnd(16);\n\
    \        std::vector<std::vector<int>> g(n);\n        std::vector<std::vector<bool>>\
    \ a(n,std::vector<bool>(n));\n        for (int m=rnd(80);m--; ) {\n          \
    \  const int u=rnd(n),v=rnd(n);\n            g[u].push_back(v); a[u][v]=true;\n\
    \        }\n        auto closure=reach(a);\n        std::vector<int> comp(n,-1);\n\
    \        int size=0;\n        for (int i=0;i<n;++i) if (comp[i]==-1) {\n     \
    \       for (int j=i;j<n;++j) if (closure[i][j] && closure[j][i]) comp[j]=size;\n\
    \            ++size;\n        }\n        std::vector<bool> in(size),out(size);\n\
    \        for (int i=0;i<n;++i) for (int j:g[i]) if (comp[i]!=comp[j]) in[comp[j]]=out[comp[i]]=true;\n\
    \        std::size_t optimum=size==1 ? 0 : std::max(std::count(in.begin(),in.end(),false),std::count(out.begin(),out.end(),false));\n\
    \        auto aug=augment_strong_connectivity(g);\n        assert(aug.size()==optimum\
    \ && minimum_strong_augmentation_size(g)==optimum);\n        for (auto [u,v]:aug)\
    \ a[u][v]=true;\n        for (const auto& row:reach(a)) assert(std::all_of(row.begin(),row.end(),[](bool\
    \ b){return b;}));\n    }\n    for (int rep=0;rep<700;++rep) {\n        const\
    \ int n=rnd(8);\n        std::vector<P> e;\n        if (n) for (int m=rnd(19);m--;\
    \ ) {\n            int a=rnd(n),b=rnd(n);\n            if (rep%2 && a>b) std::swap(a,b);\n\
    \            if (rep%2 && a==b) continue;\n            e.emplace_back(a,b);\n\
    \        }\n        TopologicalOrderIndex idx(n,e);\n        std::vector<int>\
    \ p(n),pos(n);\n        std::iota(p.begin(),p.end(),0);\n        std::uint64_t\
    \ k=0;\n        do {\n            for (int i=0;i<n;++i) pos[p[i]]=i;\n       \
    \     if (!std::all_of(e.begin(),e.end(),[&](P edge){return pos[edge.first]<pos[edge.second];}))\
    \ continue;\n            assert(idx.kth(k)==p);\n            const auto r=idx.rank(p);\n\
    \            assert(!r.excess && r.value==k++);\n        } while (std::next_permutation(p.begin(),p.end()));\n\
    \        assert(!idx.count().excess && idx.count().value==k && !idx.kth(k));\n\
    \    }\n    {\n        const TopologicalOrderIndex big(22,{});\n        constexpr\
    \ auto k=std::numeric_limits<std::uint64_t>::max();\n        assert(big.count().excess\
    \ && big.count().value==k);\n        const auto p=big.kth(k);\n        assert(p);\n\
    \        assert(!big.rank(*p).excess && big.rank(*p).value==k);\n        std::vector<int>\
    \ reverse(22); std::iota(reverse.rbegin(),reverse.rend(),0);\n        assert(big.rank(reverse).excess);\n\
    \    }\n    for (int rep=0;rep<1600;++rep) {\n        const int n=1+rnd(8),s=rnd(n),t=rnd(n);\n\
    \        std::vector<SimplePathEdge> e;\n        for (int m=rnd(19);m--; ) e.push_back({rnd(n),rnd(n),rnd(12)});\n\
    \        std::vector<std::int64_t> all;\n        auto dfs=[&](auto&& self,int\
    \ u,int mask,std::int64_t w)->void {\n            if (u==t) { all.push_back(w);\
    \ return; }\n            for (auto x:e) if (x.from==u && !(mask&(1<<x.to))) self(self,x.to,mask|(1<<x.to),w+x.weight);\n\
    \        };\n        dfs(dfs,s,1<<s,0);\n        std::sort(all.begin(),all.end());\n\
    \        const std::size_t k=rnd(24);\n        auto got=k_shortest_simple_paths(n,e,s,t,k);\n\
    \        assert(got.size()==std::min(k,all.size()));\n        std::set<std::vector<std::size_t>>\
    \ seen;\n        for (std::size_t i=0;i<got.size();++i) {\n            const auto&\
    \ p=got[i];\n            assert(p.weight==all[i] && p.vertices.front()==s && p.vertices.back()==t);\n\
    \            assert(seen.insert(p.edges).second && std::set<int>(p.vertices.begin(),p.vertices.end()).size()==p.vertices.size());\n\
    \            assert(p.vertices.size()==p.edges.size()+1);\n            std::int64_t\
    \ w=0;\n            for (std::size_t j=0;j<p.edges.size();++j) {\n           \
    \     const auto x=e.at(p.edges[j]);\n                assert(x.from==p.vertices[j]\
    \ && x.to==p.vertices[j+1]);\n                w+=x.weight;\n            }\n  \
    \          assert(w==p.weight);\n        }\n    }\n    {\n        constexpr auto\
    \ max=std::numeric_limits<std::int64_t>::max();\n        const std::vector<SimplePathEdge>\
    \ e{{0,1,max},{1,2,1},{0,2,max}};\n        auto got=k_shortest_simple_paths(3,e,0,2,3);\n\
    \        assert(got.size()==1 && got.front().weight==max && got.front().edges==std::vector<std::size_t>{2});\n\
    \    }\n    for (int rep=0;rep<1200;++rep) {\n        const int n=1+rnd(60);\n\
    \        std::vector<int> p(n,-1), perm(n);\n        std::iota(perm.begin(),perm.end(),0);\n\
    \        std::shuffle(perm.begin(),perm.end(),rng);\n        for (int i=1;i<n;++i)\
    \ if (rnd(6)) p[perm[i]]=perm[rnd(i)];\n        std::vector<TreePathPositionQuery>\
    \ qs;\n        std::vector<int> expected;\n        for (int j=0;j<80;++j) {\n\
    \            const int a=rnd(n),b=rnd(n);\n            std::vector<int> path,tail;\n\
    \            for (int v=a;v!=-1;v=p[v]) path.push_back(v);\n            int v=b;\n\
    \            while (v!=-1 && std::find(path.begin(),path.end(),v)==path.end())\
    \ {\n                tail.push_back(v); v=p[v];\n            }\n            if\
    \ (v==-1) path.clear();\n            else {\n                path.erase(std::find(path.begin(),path.end(),v)+1,path.end());\n\
    \                path.insert(path.end(),tail.rbegin(),tail.rend());\n        \
    \    }\n            const int k=rnd(int(path.size())+4)-1;\n            qs.push_back({a,b,k});\n\
    \            expected.push_back(k>=0 && k<int(path.size()) ? path[k] : -1);\n\
    \        }\n        assert(offline_tree_path_positions(p,qs)==expected);\n   \
    \ }\n    const int big=200000;\n    std::vector<int> chain(big); std::iota(chain.begin(),chain.end(),-1);\n\
    \    const std::vector<TreePathPositionQuery> q{{0,big-1,big/2},{big-1,0,big/2},{0,0,1}};\n\
    \    assert((offline_tree_path_positions(chain,q)==std::vector<int>{big/2,big/2-1,-1}));\n\
    }\n"
  dependsOn:
  - daily/graph/EdgeFailureConnectivity.hpp
  - daily/graph/Lowlink.hpp
  - daily/graph/KShortestSimplePaths.hpp
  - daily/graph/StrongConnectivityAugmentation.hpp
  - daily/graph/StronglyConnectedComponents.hpp
  - daily/graph/TopologicalOrderIndex.hpp
  - daily/tree/OfflineTreePathPositions.hpp
  - daily/tree/OfflineLCA.hpp
  isVerificationFile: false
  path: tests/daily_graph_queries_and_order.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_graph_queries_and_order.cpp
layout: document
redirect_from:
- /library/tests/daily_graph_queries_and_order.cpp
- /library/tests/daily_graph_queries_and_order.cpp.html
title: tests/daily_graph_queries_and_order.cpp
---
