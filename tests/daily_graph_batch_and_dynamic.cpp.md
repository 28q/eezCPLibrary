---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/data-structure/IndexedPriorityQueue.hpp
    title: "\u6DFB\u5B57\u4ED8\u304D\u512A\u5148\u5EA6\u4ED8\u304D\u30AD\u30E5\u30FC"
  - icon: ':warning:'
    path: daily/graph/DirectedReachabilityBatch.hpp
    title: "\u6709\u5411\u30B0\u30E9\u30D5\u306E\u5230\u9054\u53EF\u80FD\u6027\u3092\
      \u4E00\u62EC\u5224\u5B9A"
  - icon: ':warning:'
    path: daily/graph/ProductShortestPath.hpp
    title: "\u72B6\u614B\u5236\u7D04\u4ED8\u304D\u6700\u77ED\u7D4C\u8DEF"
  - icon: ':heavy_check_mark:'
    path: daily/graph/ShortestPath.hpp
    title: "\u975E\u8CA0\u8FBA\u306E\u6700\u77ED\u8DEF\uFF1ABFS\u30FB0\u20131 BFS\u30FB\
      Dijkstra"
  - icon: ':warning:'
    path: daily/graph/ShortestWalkCount.hpp
    title: "\u6700\u77ED\u30A6\u30A9\u30FC\u30AF\u306E\u500B\u6570\u3068\u7121\u9650\
      \u5224\u5B9A"
  - icon: ':heavy_check_mark:'
    path: daily/graph/StronglyConnectedComponents.hpp
    title: "\u5F37\u9023\u7D50\u6210\u5206\u5206\u89E3\u3068\u7E2E\u7D04 DAG"
  - icon: ':warning:'
    path: daily/tree/CentroidDecomposition.hpp
    title: "\u91CD\u5FC3\u5206\u89E3\uFF08\u91CD\u5FC3\u6728\u30FB\u91CD\u5FC3\u7956\
      \u5148\u307E\u3067\u306E\u8DDD\u96E2\uFF09"
  - icon: ':warning:'
    path: daily/tree/NearestActiveTreeVertex.hpp
    title: "\u68EE\u4E0A\u306E\u6700\u5BC4\u308A\u6709\u52B9\u9802\u70B9"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/graph/DirectedReachabilityBatch.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/DirectedReachabilityBatch.hpp.html\n\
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
    }\n} // namespace eez::daily\n#line 6 \"daily/graph/DirectedReachabilityBatch.hpp\"\
    \n#include <cstdint>\n#include <limits>\n#include <span>\n#include <stdexcept>\n\
    #line 12 \"daily/graph/DirectedReachabilityBatch.hpp\"\n\nnamespace eez::daily\
    \ {\n\n// Answers many directed reachability queries with only linear working\
    \ space.\ninline std::vector<bool> directed_reachability_batch(\n    const std::vector<std::vector<int>>&\
    \ graph,std::span<const std::pair<int,int>> query) {\n    using Id=std::size_t;\n\
    \    if (graph.size()>static_cast<Id>(std::numeric_limits<int>::max()))\n    \
    \    throw std::length_error(\"too many reachability vertices\");\n    const auto\
    \ check=[&](int v) {\n        if (v<0 || static_cast<Id>(v)>=graph.size()) throw\
    \ std::out_of_range(\"reachability vertex\");\n    };\n    for (const auto& adj:graph)\
    \ for (int w:adj) check(w);\n    for (auto [a,b]:query) { check(a); check(b);\
    \ }\n    std::vector<bool> ans(query.size());\n    if (query.empty()) return ans;\n\
    \    const auto scc=strongly_connected_components(graph);\n    const int n=static_cast<int>(scc.dag.size());\n\
    \    std::vector<bool> is_source(n),is_target(n);\n    int sources=0,targets=0;\n\
    \    for (Id i=0;i<query.size();++i) {\n        const auto [a,b]=query[i];\n \
    \       const int u=scc.id[a],v=scc.id[b];\n        if (u==v) { ans[i]=true; continue;\
    \ }\n        // The condensation has increasing topological component IDs.\n \
    \       if (u>v) continue;\n        if (!is_source[u]) { is_source[u]=true; ++sources;\
    \ }\n        if (!is_target[v]) { is_target[v]=true; ++targets; }\n    }\n   \
    \ const bool forward=sources<=targets;\n    std::vector<std::vector<std::pair<int,Id>>>\
    \ by(n);\n    for (Id i=0;i<query.size();++i) {\n        const int u=scc.id[query[i].first],v=scc.id[query[i].second];\n\
    \        if (u<v) by[forward ? u : v].emplace_back(forward ? v : u,i);\n    }\n\
    \    std::vector<int> keys;\n    for (int v=0;v<n;++v) if (!by[v].empty()) keys.push_back(v);\n\
    \    std::vector<std::uint64_t> mask(n);\n    for (Id start=0;start<keys.size();start+=64)\
    \ {\n        std::fill(mask.begin(),mask.end(),0);\n        const Id size=std::min<Id>(64,keys.size()-start);\n\
    \        for (Id i=0;i<size;++i) mask[keys[start+i]]=std::uint64_t{1}<<i;\n  \
    \      if (forward) {\n            for (int v=0;v<n;++v) if (mask[v])\n      \
    \          for (int w:scc.dag[v]) mask[w]|=mask[v];\n        } else {\n      \
    \      for (int v=n;v-->0;) for (int w:scc.dag[v]) mask[v]|=mask[w];\n       \
    \ }\n        for (Id i=0;i<size;++i)\n            for (auto [v,q]:by[keys[start+i]])\
    \ ans[q]=bool((mask[v]>>i)&1);\n    }\n    return ans;\n}\n}  // namespace eez::daily\n\
    #line 2 \"daily/graph/ProductShortestPath.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/ProductShortestPath.hpp.html\n\
    #line 2 \"daily/data-structure/IndexedPriorityQueue.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/IndexedPriorityQueue.hpp.html\n\
    #include <cassert>\n#line 5 \"daily/data-structure/IndexedPriorityQueue.hpp\"\n\
    #include <functional>\n#include <optional>\n#line 9 \"daily/data-structure/IndexedPriorityQueue.hpp\"\
    \n\nnamespace eez::daily {\n\ntemplate<class T, class Compare = std::less<T>>\n\
    class IndexedPriorityQueue {\n    static constexpr auto missing = std::size_t(-1);\n\
    \    std::vector<std::optional<T>> key_;\n    std::vector<std::size_t> heap_,\
    \ pos_;\n    [[no_unique_address]] Compare less_;\n\n    bool earlier(std::size_t\
    \ a, std::size_t b) const {\n        a = heap_[a]; b = heap_[b];\n        if (less_(*key_[a],\
    \ *key_[b])) return true;\n        return !less_(*key_[b], *key_[a]) && a < b;\n\
    \    }\n\n    void swap_at(std::size_t a, std::size_t b) {\n        std::swap(heap_[a],\
    \ heap_[b]);\n        pos_[heap_[a]] = a;\n        pos_[heap_[b]] = b;\n    }\n\
    \n    void fix(std::size_t i) {\n        if (i && earlier(i, (i - 1) / 2)) {\n\
    \            do {\n                auto p = (i - 1) / 2;\n                swap_at(p,\
    \ i);\n                i = p;\n            } while (i && earlier(i, (i - 1) /\
    \ 2));\n        } else {\n            while (i < heap_.size() / 2) {\n       \
    \         auto c = 2 * i + 1;\n                if (c + 1 < heap_.size() && earlier(c\
    \ + 1, c)) ++c;\n                if (!earlier(c, i)) break;\n                swap_at(i,\
    \ c);\n                i = c;\n            }\n        }\n    }\n\npublic:\n  \
    \  explicit IndexedPriorityQueue(std::size_t n, Compare cmp = Compare{})\n   \
    \     : key_(n), pos_(n, missing), less_(std::move(cmp)) { heap_.reserve(n); }\n\
    \n    std::size_t size() const { return heap_.size(); }\n    bool empty() const\
    \ { return heap_.empty(); }\n    const std::optional<T>& get(std::size_t id) const\
    \ { return key_.at(id); }\n    bool contains(std::size_t id) const { return get(id).has_value();\
    \ }\n\n    void set(std::size_t id, T value) {\n        key_.at(id) = std::move(value);\n\
    \        if (pos_[id] == missing) {\n            pos_[id] = heap_.size();\n  \
    \          heap_.push_back(id);\n        }\n        fix(pos_[id]);\n    }\n\n\
    \    bool erase(std::size_t id) {\n        if (!contains(id)) return false;\n\
    \        auto i = pos_[id];\n        swap_at(i, heap_.size() - 1);\n        heap_.pop_back();\n\
    \        pos_[id] = missing;\n        key_[id].reset();\n        if (i < heap_.size())\
    \ fix(i);\n        return true;\n    }\n\n    std::size_t top_id() const {\n \
    \       assert(!empty());\n        return heap_.front();\n    }\n\n    std::pair<std::size_t,\
    \ T> pop() {\n        const auto id = top_id();\n        T value = std::move(*key_[id]);\n\
    \        erase(id);\n        return {id, std::move(value)};\n    }\n};\n\n} //\
    \ namespace eez::daily\n#line 12 \"daily/graph/ProductShortestPath.hpp\"\n\nnamespace\
    \ eez::daily {\nstruct ProductPathArc { int to; std::int64_t weight; int label;\
    \ };\nstruct ProductPath {\n    std::int64_t distance;\n    std::vector<int> vertices,states;\n\
    \    std::vector<std::size_t> edge_slots;  // Local adjacency index at each departure.\n\
    };\n\n// transition(state,label) returns a state in [0,state_count), or -1 to\
    \ forbid an arc.\ntemplate<class Transition,class Accept>\nstd::optional<ProductPath>\
    \ product_shortest_path(\n    const std::vector<std::vector<ProductPathArc>>&\
    \ graph,int state_count,\n    int source,int initial,int target,Transition transition,Accept\
    \ accept) {\n    using Id=std::size_t;\n    using W=std::int64_t;\n    if (state_count<=0\
    \ || initial<0 || initial>=state_count) throw std::invalid_argument(\"product\
    \ path state\");\n    const auto check=[&](int v) {\n        if (v<0 || static_cast<Id>(v)>=graph.size())\
    \ throw std::out_of_range(\"product path vertex\");\n    };\n    check(source);\
    \ check(target);\n    for (const auto& adj:graph) for (auto [v,w,label]:adj) {\n\
    \        (void)label; check(v);\n        if (w<0) throw std::invalid_argument(\"\
    negative product path edge\");\n    }\n    const Id k=static_cast<Id>(state_count);\n\
    \    if (graph.size()>std::vector<Id>{}.max_size()/k ||\n        graph.size()>std::vector<W>{}.max_size()/k)\n\
    \        throw std::length_error(\"product graph too large\");\n    const Id total=graph.size()*k,\
    \ start=static_cast<Id>(source)*k+initial;\n    std::vector<Id> prev(total,total),slot(total);\n\
    \    std::vector<W> dist(total);\n    std::vector<bool> reached(total);\n    IndexedPriorityQueue<W>\
    \ queue(total);\n    reached[start]=true; queue.set(start,0);\n    while (!queue.empty())\
    \ {\n        const auto [id,d]=queue.pop();\n        const auto u=id/k;\n    \
    \    const auto state=static_cast<int>(id%k);\n        if (u==static_cast<Id>(target)\
    \ && accept(state)) {\n            ProductPath out{d,{},{},{}};\n            for\
    \ (Id x=id;;x=prev[x]) {\n                // Appended vertices were all provided\
    \ as int endpoints of input arcs.\n                out.vertices.push_back(static_cast<int>(x/k));\n\
    \                out.states.push_back(static_cast<int>(x%k));\n              \
    \  if (x==start) break;\n                out.edge_slots.push_back(slot[x]);\n\
    \            }\n            std::reverse(out.vertices.begin(),out.vertices.end());\n\
    \            std::reverse(out.states.begin(),out.states.end());\n            std::reverse(out.edge_slots.begin(),out.edge_slots.end());\n\
    \            return out;\n        }\n        for (Id i=0;i<graph[u].size();++i)\
    \ {\n            const auto [v,w,label]=graph[u][i];\n            const int to=transition(state,label);\n\
    \            if (to==-1) continue;\n            if (to<0 || to>=state_count) throw\
    \ std::out_of_range(\"product transition state\");\n            if (w>std::numeric_limits<W>::max()-d)\
    \ continue;\n            const Id next=static_cast<Id>(v)*k+to;\n            if\
    \ (!reached[next] || d+w<dist[next]) {\n                reached[next]=true; dist[next]=d+w;\
    \ prev[next]=id; slot[next]=i; queue.set(next,d+w);\n            }\n        }\n\
    \    }\n    return std::nullopt;\n}\n}  // namespace eez::daily\n#line 2 \"daily/graph/ShortestWalkCount.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/graph/ShortestWalkCount.hpp.html\n\
    #line 2 \"daily/graph/ShortestPath.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/ShortestPath.hpp.html\n\
    #line 6 \"daily/graph/ShortestPath.hpp\"\n#include <deque>\n#line 10 \"daily/graph/ShortestPath.hpp\"\
    \n#include <queue>\n#line 14 \"daily/graph/ShortestPath.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct WeightedArc { int to; std::int64_t cost; };\nusing WeightedDigraph\
    \ = std::vector<std::vector<WeightedArc>>;\nstruct ShortestPaths {\n    std::vector<std::optional<std::int64_t>>\
    \ dist;\n    std::vector<int> parent; // -1 at sources and unreachable vertices\n\
    \    std::vector<int> path(int to) const {\n        if (!dist.at(to)) return {};\n\
    \        std::vector<int> vs;\n        for (int v = to; v != -1; v = parent[v])\
    \ vs.push_back(v);\n        std::reverse(vs.begin(), vs.end()); return vs;\n \
    \   }\n};\n\ninline ShortestPaths bfs(const std::vector<std::vector<int>>& g,\
    \ const std::vector<int>& sources) {\n    ShortestPaths r; r.dist.resize(g.size());\
    \ r.parent.assign(g.size(), -1);\n    std::queue<int> q;\n    for (int s : sources)\
    \ if (!r.dist.at(s)) { r.dist[s] = 0; q.push(s); }\n    while (!q.empty()) {\n\
    \        int v = q.front(); q.pop();\n        for (int u : g[v]) if (!r.dist.at(u))\
    \ {\n            r.dist[u] = *r.dist[v]+1; r.parent[u] = v; q.push(u);\n     \
    \   }\n    }\n    return r;\n}\ninline ShortestPaths bfs(const std::vector<std::vector<int>>&\
    \ g, int source) {\n    return bfs(g, std::vector<int>{source});\n}\n\nnamespace\
    \ shortest_path_detail {\nusing Item = std::pair<std::int64_t,int>;\ntemplate<class\
    \ Push, class Pop, class Empty>\nShortestPaths search(const WeightedDigraph& g,\
    \ const std::vector<int>& sources,\n                     bool binary, Push push,\
    \ Pop pop, Empty empty) {\n    ShortestPaths r; r.dist.resize(g.size()); r.parent.assign(g.size(),\
    \ -1);\n    for (int s : sources) if (!r.dist.at(s)) { r.dist[s] = 0; push(Item{0,s},\
    \ 0); }\n    while (!empty()) {\n        auto [d,v] = pop();\n        if (d !=\
    \ *r.dist[v]) continue;\n        for (auto [w,c] : g[v]) {\n            auto&\
    \ best = r.dist.at(w);\n            if (c < 0 || (binary && c > 1)) throw std::invalid_argument(\"\
    edge cost\");\n            if (c > std::numeric_limits<std::int64_t>::max() -\
    \ d) continue;\n            if (!best || d+c < *best) {\n                best\
    \ = d+c; r.parent[w] = v; push(Item{*best,w}, c);\n            }\n        }\n\
    \    }\n    return r;\n}\n} // namespace shortest_path_detail\n\ninline ShortestPaths\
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
    \ namespace eez::daily\n#line 11 \"daily/graph/ShortestWalkCount.hpp\"\n\nnamespace\
    \ eez::daily {\n\nstruct ShortestWalkCounts {\n    ShortestPaths paths;\n    std::vector<std::uint64_t>\
    \ count;  // 0 if unreachable or infinite.\n    std::vector<bool> infinite;\n\
    };\n\ninline ShortestWalkCounts count_shortest_walks(\n    const WeightedDigraph&\
    \ graph,int source,std::uint64_t modulus) {\n    if (!modulus) throw std::invalid_argument(\"\
    zero count modulus\");\n    if (graph.size()>static_cast<std::size_t>(std::numeric_limits<int>::max()))\n\
    \        throw std::length_error(\"too many walk count vertices\");\n    const\
    \ int n=static_cast<int>(graph.size());\n    if (source<0 || source>=n) throw\
    \ std::out_of_range(\"walk count source\");\n    for (const auto& adj:graph) for\
    \ (auto [v,w]:adj) {\n        if (v<0 || v>=n) throw std::out_of_range(\"walk\
    \ count edge\");\n        if (w<0) throw std::invalid_argument(\"negative shortest-walk\
    \ edge\");\n    }\n    auto paths=dijkstra(graph,source);\n    std::vector<std::vector<int>>\
    \ tight(n);\n    std::vector<bool> loop(n);\n    for (int u=0;u<n;++u) if (paths.dist[u])\
    \ {\n        for (auto [v,w]:graph[u]) if (paths.dist[v] && *paths.dist[v]>=*paths.dist[u]\
    \ &&\n                                     w==*paths.dist[v]-*paths.dist[u]) {\n\
    \            tight[u].push_back(v);\n            if (u==v) loop[u]=true;\n   \
    \     }\n    }\n    const auto scc=strongly_connected_components(tight);\n   \
    \ ShortestWalkCounts out{std::move(paths),std::vector<std::uint64_t>(n),std::vector<bool>(n)};\n\
    \    out.count[source]=1%modulus;\n    auto add=[&](std::uint64_t a,std::uint64_t\
    \ b) {\n        return a>=modulus-b ? a-(modulus-b) : a+b;\n    };\n    for (const\
    \ auto& group:scc.groups) {\n        bool bad=group.size()>1;\n        for (int\
    \ u:group) if (loop[u] || out.infinite[u]) bad=true;\n        for (int u:group)\
    \ {\n            if (bad) { out.infinite[u]=true; out.count[u]=0; }\n        \
    \    for (int v:tight[u]) {\n                if (bad) out.infinite[v]=true;\n\
    \                else out.count[v]=add(out.count[v],out.count[u]);\n         \
    \   }\n        }\n    }\n    return out;\n}\n}  // namespace eez::daily\n#line\
    \ 2 \"daily/tree/NearestActiveTreeVertex.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/tree/NearestActiveTreeVertex.hpp.html\n\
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
    \    }\n};\n}  // namespace eez::daily\n#line 8 \"tests/daily_graph_batch_and_dynamic.cpp\"\
    \n#include <numeric>\n#line 10 \"tests/daily_graph_batch_and_dynamic.cpp\"\n#include\
    \ <random>\n\nusing P=std::pair<int,int>;\nusing namespace eez::daily;\n\nstatic\
    \ std::vector<std::vector<int>> distances(const std::vector<std::vector<int>>&\
    \ graph) {\n    int n=int(graph.size());\n    std::vector<std::vector<int>> d(n,std::vector<int>(n,-1));\n\
    \    for (int i=0;i<n;++i) {\n        std::vector<int> q{i};\n        d[i][i]=0;\n\
    \        for (std::size_t j=0;j<q.size();++j)\n            for (int v:graph[q[j]])\
    \ if (d[i][v]<0) { d[i][v]=d[i][q[j]]+1; q.push_back(v); }\n    }\n    return\
    \ d;\n}\n\nint main() {\n    std::mt19937 rng(722115);\n    auto r=[&](int n)\
    \ { return int(rng()%unsigned(n)); };\n    for (int rep=0;rep<1250;++rep) {\n\
    \        int n=1+r(36);\n        std::vector<std::vector<int>> g(n);\n       \
    \ for (int m=r(70);m--; ) { int a=r(n),b=r(n); g[a].push_back(b); }\n        std::vector<P>\
    \ q;\n        for (int j=0;j<80;++j) q.emplace_back(r(n),r(n));\n        const\
    \ auto got=directed_reachability_batch(g,q);\n        const auto d=distances(g);\n\
    \        for (int i=0;i<int(q.size());++i) assert(got[i]==(d[q[i].first][q[i].second]>=0));\n\
    \    }\n    for (int rep=0;rep<1000;++rep) {\n        const int n=1+r(8),s=r(n);\n\
    \        WeightedDigraph g(n);\n        for (int m=r(23);m--; ) { int a=r(n),b=r(n);\
    \ g[a].push_back({b,r(8)}); }\n        const auto mod=rep%3 ? std::uint64_t(1+r(1000))\
    \ : std::numeric_limits<std::uint64_t>::max();\n        const auto got=count_shortest_walks(g,s,mod);\n\
    \        constexpr int inf=1000000;\n        std::vector<int> d(n,inf); d[s]=0;\n\
    \        for (int pass=0;pass<n;++pass)\n            for (int u=0;u<n;++u) for\
    \ (auto [v,w]:g[u]) d[v]=std::min(d[v],d[u]+int(w));\n        std::vector<std::vector<int>>\
    \ adj(n);\n        for (int u=0;u<n;++u) for (auto [v,w]:g[u])\n            if\
    \ (d[u]<inf && d[u]+w==d[v]) adj[u].push_back(v);\n        const auto dc=distances(adj);\n\
    \        for (int t=0;t<n;++t) {\n            assert(bool(got.paths.dist[t])==(d[t]<inf));\n\
    \            if (d[t]>=inf) {\n                assert(!got.infinite[t] && got.count[t]==0);\n\
    \                continue;\n            }\n            assert(*got.paths.dist[t]==d[t]);\n\
    \            bool infinite=false;\n            for (int u=0;u<n;++u) if (dc[s][u]>=0\
    \ && dc[u][t]>=0)\n                for (int v:adj[u]) if (dc[v][u]>=0) infinite=true;\n\
    \            assert(got.infinite[t]==infinite);\n            if (infinite) { assert(got.count[t]==0);\
    \ continue; }\n            auto enumerate=[&](auto&& self,int u)->std::uint64_t\
    \ {\n                if (u==t) return 1;\n                std::uint64_t x=0;\n\
    \                for (int v:adj[u]) if (dc[v][t]>=0) x+=self(self,v);\n      \
    \          return x;\n            };\n            assert(got.count[t]==enumerate(enumerate,s)%mod);\n\
    \        }\n    }\n    {\n        WeightedDigraph g(131);\n        for (int v=0;v<130;++v)\
    \ g[v]={{v+1,0},{v+1,0}};\n        assert(count_shortest_walks(g,0,std::numeric_limits<std::uint64_t>::max()).count.back()==4);\n\
    \        g[19].push_back({19,0});\n        const auto a=count_shortest_walks(g,0,1);\n\
    \        for (int v=0;v<131;++v) assert(a.infinite[v]==(v>=19) && a.count[v]==0);\n\
    \    }\n    for (int rep=0;rep<1350;++rep) {\n        const int n=1+r(8),k=1+r(6),s=r(n),initial=r(k),t=r(n);\n\
    \        std::vector<std::vector<ProductPathArc>> g(n);\n        for (int m=r(40);m--;\
    \ ) { int a=r(n),b=r(n); g[a].push_back({b,r(15),r(6)}); }\n        std::vector<std::vector<int>>\
    \ trans(k,std::vector<int>(6));\n        std::vector<bool> accept(k);\n      \
    \  for (int i=0;i<k;++i) {\n            accept[i]=bool(r(2));\n            for\
    \ (int& j:trans[i]) j=r(k+1)-1;\n        }\n        auto step=[&](int x,int label){return\
    \ trans[x][label];};\n        const auto got=product_shortest_path(g,k,s,initial,t,step,[&](int\
    \ x){return bool(accept[x]);});\n        constexpr int inf=1000000;\n        std::vector<int>\
    \ d(n*k,inf); d[s*k+initial]=0;\n        for (int i=0;i<n*k;++i) {\n         \
    \   const auto prev=d;\n            for (int u=0;u<n;++u) for (int x=0;x<k;++x)\
    \ for (auto [v,c,label]:g[u]) {\n                const int y=step(x,label);\n\
    \                if (y!=-1) d[v*k+y]=std::min(d[v*k+y],prev[u*k+x]+int(c));\n\
    \            }\n        }\n        int best=inf;\n        for (int i=0;i<k;++i)\
    \ if (accept[i]) best=std::min(best,d[t*k+i]);\n        assert(bool(got)==(best<inf));\n\
    \        if (!got) continue;\n        assert(got->distance==best && got->vertices.front()==s\
    \ && got->vertices.back()==t);\n        assert(got->states.front()==initial &&\
    \ accept[got->states.back()]);\n        assert(got->vertices.size()==got->states.size()\
    \ && got->vertices.size()==got->edge_slots.size()+1);\n        int sum=0;\n  \
    \      for (std::size_t i=0;i<got->edge_slots.size();++i) {\n            auto\
    \ [v,w,a]=g[got->vertices[i]].at(got->edge_slots[i]);\n            assert(v==got->vertices[i+1]\
    \ && step(got->states[i],a)==got->states[i+1]);\n            sum+=int(w);\n  \
    \      }\n        assert(sum==best);\n    }\n    for (int rep=0;rep<950;++rep)\
    \ {\n        const int n=1+r(55);\n        std::vector<P> es;\n        std::vector<std::vector<int>>\
    \ g(n);\n        for (int v=1;v<n;++v) if (r(7)) {\n            const int p=r(v);\n\
    \            es.emplace_back(p,v); g[p].push_back(v); g[v].push_back(p);\n   \
    \     }\n        const auto d=distances(g);\n        NearestActiveTreeVertex tree(n,es);\n\
    \        std::vector<bool> active(n);\n        for (int j=0;j<70;++j) {\n    \
    \        const int v=r(n),u=r(n);\n            const bool value=r(2);\n      \
    \      assert(tree.set_active(v,value)==(active[v]!=value)); active[v]=value;\n\
    \            assert(tree.active(v)==value);\n            int w=-1;\n         \
    \   for (int i=0;i<n;++i) if (active[i] && d[u][i]>=0 &&\n                   \
    \                       (w<0 || P{d[u][i],i}<P{d[u][w],w})) w=i;\n           \
    \ const auto got=tree.nearest(u);\n            assert(bool(got)==(w>=0));\n  \
    \          if (got) assert(got->vertex==w && got->distance==d[u][w]);\n      \
    \  }\n    }\n    {\n        const int n=200000;\n        std::vector<std::vector<int>>\
    \ path(n);\n        for (int v=1;v<n;++v) path[v-1].push_back(v);\n        std::vector<P>\
    \ q;\n        for (int i=0;i<512;++i) { q.emplace_back(i,n-i-1); q.emplace_back(n-i-1,i);\
    \ }\n        const auto got=directed_reachability_batch(path,q);\n        for\
    \ (int i=0;i<int(q.size());++i) assert(got[i]==(i%2==0));\n    }\n}\n"
  code: "#include \"../daily/graph/DirectedReachabilityBatch.hpp\"\n#include \"../daily/graph/ProductShortestPath.hpp\"\
    \n#include \"../daily/graph/ShortestWalkCount.hpp\"\n#include \"../daily/tree/NearestActiveTreeVertex.hpp\"\
    \n#include <algorithm>\n#include <cassert>\n#include <limits>\n#include <numeric>\n\
    #include <queue>\n#include <random>\n\nusing P=std::pair<int,int>;\nusing namespace\
    \ eez::daily;\n\nstatic std::vector<std::vector<int>> distances(const std::vector<std::vector<int>>&\
    \ graph) {\n    int n=int(graph.size());\n    std::vector<std::vector<int>> d(n,std::vector<int>(n,-1));\n\
    \    for (int i=0;i<n;++i) {\n        std::vector<int> q{i};\n        d[i][i]=0;\n\
    \        for (std::size_t j=0;j<q.size();++j)\n            for (int v:graph[q[j]])\
    \ if (d[i][v]<0) { d[i][v]=d[i][q[j]]+1; q.push_back(v); }\n    }\n    return\
    \ d;\n}\n\nint main() {\n    std::mt19937 rng(722115);\n    auto r=[&](int n)\
    \ { return int(rng()%unsigned(n)); };\n    for (int rep=0;rep<1250;++rep) {\n\
    \        int n=1+r(36);\n        std::vector<std::vector<int>> g(n);\n       \
    \ for (int m=r(70);m--; ) { int a=r(n),b=r(n); g[a].push_back(b); }\n        std::vector<P>\
    \ q;\n        for (int j=0;j<80;++j) q.emplace_back(r(n),r(n));\n        const\
    \ auto got=directed_reachability_batch(g,q);\n        const auto d=distances(g);\n\
    \        for (int i=0;i<int(q.size());++i) assert(got[i]==(d[q[i].first][q[i].second]>=0));\n\
    \    }\n    for (int rep=0;rep<1000;++rep) {\n        const int n=1+r(8),s=r(n);\n\
    \        WeightedDigraph g(n);\n        for (int m=r(23);m--; ) { int a=r(n),b=r(n);\
    \ g[a].push_back({b,r(8)}); }\n        const auto mod=rep%3 ? std::uint64_t(1+r(1000))\
    \ : std::numeric_limits<std::uint64_t>::max();\n        const auto got=count_shortest_walks(g,s,mod);\n\
    \        constexpr int inf=1000000;\n        std::vector<int> d(n,inf); d[s]=0;\n\
    \        for (int pass=0;pass<n;++pass)\n            for (int u=0;u<n;++u) for\
    \ (auto [v,w]:g[u]) d[v]=std::min(d[v],d[u]+int(w));\n        std::vector<std::vector<int>>\
    \ adj(n);\n        for (int u=0;u<n;++u) for (auto [v,w]:g[u])\n            if\
    \ (d[u]<inf && d[u]+w==d[v]) adj[u].push_back(v);\n        const auto dc=distances(adj);\n\
    \        for (int t=0;t<n;++t) {\n            assert(bool(got.paths.dist[t])==(d[t]<inf));\n\
    \            if (d[t]>=inf) {\n                assert(!got.infinite[t] && got.count[t]==0);\n\
    \                continue;\n            }\n            assert(*got.paths.dist[t]==d[t]);\n\
    \            bool infinite=false;\n            for (int u=0;u<n;++u) if (dc[s][u]>=0\
    \ && dc[u][t]>=0)\n                for (int v:adj[u]) if (dc[v][u]>=0) infinite=true;\n\
    \            assert(got.infinite[t]==infinite);\n            if (infinite) { assert(got.count[t]==0);\
    \ continue; }\n            auto enumerate=[&](auto&& self,int u)->std::uint64_t\
    \ {\n                if (u==t) return 1;\n                std::uint64_t x=0;\n\
    \                for (int v:adj[u]) if (dc[v][t]>=0) x+=self(self,v);\n      \
    \          return x;\n            };\n            assert(got.count[t]==enumerate(enumerate,s)%mod);\n\
    \        }\n    }\n    {\n        WeightedDigraph g(131);\n        for (int v=0;v<130;++v)\
    \ g[v]={{v+1,0},{v+1,0}};\n        assert(count_shortest_walks(g,0,std::numeric_limits<std::uint64_t>::max()).count.back()==4);\n\
    \        g[19].push_back({19,0});\n        const auto a=count_shortest_walks(g,0,1);\n\
    \        for (int v=0;v<131;++v) assert(a.infinite[v]==(v>=19) && a.count[v]==0);\n\
    \    }\n    for (int rep=0;rep<1350;++rep) {\n        const int n=1+r(8),k=1+r(6),s=r(n),initial=r(k),t=r(n);\n\
    \        std::vector<std::vector<ProductPathArc>> g(n);\n        for (int m=r(40);m--;\
    \ ) { int a=r(n),b=r(n); g[a].push_back({b,r(15),r(6)}); }\n        std::vector<std::vector<int>>\
    \ trans(k,std::vector<int>(6));\n        std::vector<bool> accept(k);\n      \
    \  for (int i=0;i<k;++i) {\n            accept[i]=bool(r(2));\n            for\
    \ (int& j:trans[i]) j=r(k+1)-1;\n        }\n        auto step=[&](int x,int label){return\
    \ trans[x][label];};\n        const auto got=product_shortest_path(g,k,s,initial,t,step,[&](int\
    \ x){return bool(accept[x]);});\n        constexpr int inf=1000000;\n        std::vector<int>\
    \ d(n*k,inf); d[s*k+initial]=0;\n        for (int i=0;i<n*k;++i) {\n         \
    \   const auto prev=d;\n            for (int u=0;u<n;++u) for (int x=0;x<k;++x)\
    \ for (auto [v,c,label]:g[u]) {\n                const int y=step(x,label);\n\
    \                if (y!=-1) d[v*k+y]=std::min(d[v*k+y],prev[u*k+x]+int(c));\n\
    \            }\n        }\n        int best=inf;\n        for (int i=0;i<k;++i)\
    \ if (accept[i]) best=std::min(best,d[t*k+i]);\n        assert(bool(got)==(best<inf));\n\
    \        if (!got) continue;\n        assert(got->distance==best && got->vertices.front()==s\
    \ && got->vertices.back()==t);\n        assert(got->states.front()==initial &&\
    \ accept[got->states.back()]);\n        assert(got->vertices.size()==got->states.size()\
    \ && got->vertices.size()==got->edge_slots.size()+1);\n        int sum=0;\n  \
    \      for (std::size_t i=0;i<got->edge_slots.size();++i) {\n            auto\
    \ [v,w,a]=g[got->vertices[i]].at(got->edge_slots[i]);\n            assert(v==got->vertices[i+1]\
    \ && step(got->states[i],a)==got->states[i+1]);\n            sum+=int(w);\n  \
    \      }\n        assert(sum==best);\n    }\n    for (int rep=0;rep<950;++rep)\
    \ {\n        const int n=1+r(55);\n        std::vector<P> es;\n        std::vector<std::vector<int>>\
    \ g(n);\n        for (int v=1;v<n;++v) if (r(7)) {\n            const int p=r(v);\n\
    \            es.emplace_back(p,v); g[p].push_back(v); g[v].push_back(p);\n   \
    \     }\n        const auto d=distances(g);\n        NearestActiveTreeVertex tree(n,es);\n\
    \        std::vector<bool> active(n);\n        for (int j=0;j<70;++j) {\n    \
    \        const int v=r(n),u=r(n);\n            const bool value=r(2);\n      \
    \      assert(tree.set_active(v,value)==(active[v]!=value)); active[v]=value;\n\
    \            assert(tree.active(v)==value);\n            int w=-1;\n         \
    \   for (int i=0;i<n;++i) if (active[i] && d[u][i]>=0 &&\n                   \
    \                       (w<0 || P{d[u][i],i}<P{d[u][w],w})) w=i;\n           \
    \ const auto got=tree.nearest(u);\n            assert(bool(got)==(w>=0));\n  \
    \          if (got) assert(got->vertex==w && got->distance==d[u][w]);\n      \
    \  }\n    }\n    {\n        const int n=200000;\n        std::vector<std::vector<int>>\
    \ path(n);\n        for (int v=1;v<n;++v) path[v-1].push_back(v);\n        std::vector<P>\
    \ q;\n        for (int i=0;i<512;++i) { q.emplace_back(i,n-i-1); q.emplace_back(n-i-1,i);\
    \ }\n        const auto got=directed_reachability_batch(path,q);\n        for\
    \ (int i=0;i<int(q.size());++i) assert(got[i]==(i%2==0));\n    }\n}\n"
  dependsOn:
  - daily/graph/DirectedReachabilityBatch.hpp
  - daily/graph/StronglyConnectedComponents.hpp
  - daily/graph/ProductShortestPath.hpp
  - daily/data-structure/IndexedPriorityQueue.hpp
  - daily/graph/ShortestWalkCount.hpp
  - daily/graph/ShortestPath.hpp
  - daily/tree/NearestActiveTreeVertex.hpp
  - daily/tree/CentroidDecomposition.hpp
  isVerificationFile: false
  path: tests/daily_graph_batch_and_dynamic.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_graph_batch_and_dynamic.cpp
layout: document
redirect_from:
- /library/tests/daily_graph_batch_and_dynamic.cpp
- /library/tests/daily_graph_batch_and_dynamic.cpp.html
title: tests/daily_graph_batch_and_dynamic.cpp
---
