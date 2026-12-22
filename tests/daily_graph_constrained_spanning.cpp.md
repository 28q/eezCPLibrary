---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/UnionFind.hpp
    title: "Union-Find\uFF08\u9023\u7D50\u6210\u5206\u30FB\u30B5\u30A4\u30BA\u30FB\
      \u6210\u5206\u4E00\u89A7\uFF09"
  - icon: ':heavy_check_mark:'
    path: daily/graph/DominatorTree.hpp
    title: "\u652F\u914D\u6728 (DominatorTree)"
  - icon: ':heavy_check_mark:'
    path: daily/graph/KBestSpanningTrees.hpp
    title: "\u91CD\u307F\u9806\u306E\u4E0A\u4F4D K \u5168\u57DF\u6728 (KBestSpanningTrees)"
  - icon: ':heavy_check_mark:'
    path: daily/graph/KruskalForest.hpp
    title: "Kruskal \u6CD5\u306B\u3088\u308B\u6700\u5C0F\u30FB\u6700\u5927\u5168\u57DF\
      \u68EE"
  - icon: ':heavy_check_mark:'
    path: daily/graph/ShortestPath.hpp
    title: "\u975E\u8CA0\u8FBA\u306E\u6700\u77ED\u8DEF\uFF1ABFS\u30FB0\u20131 BFS\u30FB\
      Dijkstra"
  - icon: ':warning:'
    path: daily/graph/ShortestPathCriticality.hpp
    title: "\u6700\u77ED\u7D4C\u8DEF\u306E\u5FC5\u9808\u9802\u70B9\u30FB\u8FBA (ShortestPathCriticality)"
  - icon: ':heavy_check_mark:'
    path: daily/graph/detail/WideGraphSum.hpp
    title: "\u30B0\u30E9\u30D5\u91CD\u307F\u306E\u62E1\u5F35\u548C\u306E\u5185\u90E8\
      \u88DC\u52A9"
  - icon: ':warning:'
    path: daily/tree/SignedMaximumTreePath.hpp
    title: "\u7B26\u53F7\u4ED8\u304D\u68EE\u306E\u6700\u5927\u91CD\u307F\u30D1\u30B9\
      \ (SignedMaximumTreePath)"
  - icon: ':heavy_check_mark:'
    path: daily/tree/TreeDiameter.hpp
    title: "\u6728\u306E\u76F4\u5F84\u30FB\u5404\u9802\u70B9\u306E\u6700\u9060\u8DDD\
      \u96E2"
  - icon: ':warning:'
    path: daily/tree/TreeMassPartition.hpp
    title: "\u68EE\u306E\u6210\u5206\u91CD\u91CF\u5236\u7D04\u4ED8\u304D\u6700\u5C0F\
      \u5207\u65AD"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/graph/ShortestPathCriticality.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/ShortestPathCriticality.hpp.html\n\
    #line 2 \"daily/graph/DominatorTree.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/DominatorTree.hpp.html\n\
    \n#include <algorithm>\n#include <cassert>\n#include <cstddef>\n#include <limits>\n\
    #include <numeric>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\n// Immediate dominators in a directed graph. Root maps to itself;\n// unreachable\
    \ vertices map to -1. Vertices are indexed from zero.\ninline std::vector<int>\
    \ dominator_tree(const std::vector<std::vector<int>>& graph,\n               \
    \                       int root) {\n    assert(graph.size() < std::size_t(std::numeric_limits<int>::max()));\n\
    \    const int n=int(graph.size());\n    assert(0<=root && root<n);\n    std::vector<int>\
    \ number(n,0), vertex{0,root}, parent{0,0};\n    number[root]=1;\n    {\n    \
    \    std::vector<std::pair<int,std::size_t>> stack;\n        stack.emplace_back(root,0);\n\
    \        while (!stack.empty()) {\n            auto& [v,i]=stack.back();\n   \
    \         if (i==graph[v].size()) { stack.pop_back(); continue; }\n          \
    \  const int u=graph[v][i++];\n            assert(0<=u && u<n);\n            if\
    \ (number[u]) continue;\n            number[u]=int(vertex.size());\n         \
    \   vertex.push_back(u);\n            parent.push_back(number[v]);\n         \
    \   stack.emplace_back(u,0);\n        }\n    }\n    const int size=int(vertex.size());\n\
    \    std::vector<std::vector<int>> pred(size), bucket(size);\n    for(int i=1;i<size;++i)\
    \ for(int u:graph[vertex[i]])\n        pred[number[u]].push_back(i); // every\
    \ successor of a reachable vertex is reachable\n\n    std::vector<int> semi(size),label(size),ancestor(size),idom(size),path;\n\
    \    std::iota(semi.begin(),semi.end(),0);\n    std::iota(label.begin(),label.end(),0);\n\
    \    auto eval = [&](int v) {\n        int x=v;\n        path.clear();\n     \
    \   while (ancestor[ancestor[x]] != 0) {\n            path.push_back(x);\n   \
    \         x=ancestor[x];\n        }\n        while (!path.empty()) {\n       \
    \     x=path.back();\n            path.pop_back();\n            int p=ancestor[x];\n\
    \            if (semi[label[p]]<semi[label[x]]) label[x]=label[p];\n         \
    \   ancestor[x]=ancestor[p];\n        }\n        return label[v];\n    };\n  \
    \  for (int v=size-1;v>1;--v) {\n        for (int p : pred[v]) semi[v]=std::min(semi[v],semi[eval(p)]);\n\
    \        bucket[semi[v]].push_back(v);\n        int p=parent[v];\n        ancestor[v]=p;\n\
    \        for (int u : bucket[p]) {\n            int a=eval(u);\n            idom[u]=semi[a]<semi[u]\
    \ ? a : p;\n        }\n        bucket[p].clear();\n    }\n    for (int v=2;v<size;++v)\n\
    \        if (idom[v]!=semi[v]) idom[v]=idom[idom[v]];\n    std::vector<int> result(n,-1);\n\
    \    result[root]=root;\n    for (int v=2;v<size;++v) result[vertex[v]]=vertex[idom[v]];\n\
    \    return result;\n}\n\n} // namespace eez::daily\n#line 2 \"daily/graph/ShortestPath.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/graph/ShortestPath.hpp.html\n#line\
    \ 5 \"daily/graph/ShortestPath.hpp\"\n#include <cstdint>\n#include <deque>\n#include\
    \ <functional>\n#line 9 \"daily/graph/ShortestPath.hpp\"\n#include <optional>\n\
    #include <queue>\n#include <stdexcept>\n#line 14 \"daily/graph/ShortestPath.hpp\"\
    \n\nnamespace eez::daily {\nstruct WeightedArc { int to; std::int64_t cost; };\n\
    using WeightedDigraph = std::vector<std::vector<WeightedArc>>;\nstruct ShortestPaths\
    \ {\n    std::vector<std::optional<std::int64_t>> dist;\n    std::vector<int>\
    \ parent; // -1 at sources and unreachable vertices\n    std::vector<int> path(int\
    \ to) const {\n        if (!dist.at(to)) return {};\n        std::vector<int>\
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
    \ namespace eez::daily\n#line 10 \"daily/graph/ShortestPathCriticality.hpp\"\n\
    #include <span>\n#line 14 \"daily/graph/ShortestPathCriticality.hpp\"\n\nnamespace\
    \ eez::daily {\nstruct CriticalShortestArc { int from,to; std::int64_t cost; };\n\
    struct ShortestPathRequirements { std::vector<int> vertices; std::vector<std::size_t>\
    \ edges; };\n\nclass ShortestPathCriticality {\n    int n_,source_;\n    std::vector<std::optional<std::int64_t>>\
    \ dist_;\n    std::vector<int> edge_node_,parent_,entry_,exit_;\n    std::vector<std::size_t>\
    \ edge_id_;\n    void check(int v) const {\n        if (v<0 || v>=n_) throw std::out_of_range(\"\
    shortest criticality vertex\");\n    }\n    bool dominates(int a,int b) const\
    \ {\n        return a>=0 && entry_[a]>=0 && entry_[a]<=entry_[b] && entry_[b]<exit_[a];\n\
    \    }\npublic:\n    ShortestPathCriticality(int n,std::span<const CriticalShortestArc>\
    \ edges,int source)\n        :n_(n),source_(source),edge_node_(edges.size(),-1)\
    \ {\n        if (n<0) throw std::invalid_argument(\"negative shortest criticality\
    \ size\");\n        check(source);\n        WeightedDigraph g(n);\n        for\
    \ (auto [a,b,w]:edges) {\n            check(a);check(b);\n            if (w<0)\
    \ throw std::invalid_argument(\"negative shortest criticality edge\");\n     \
    \       g[a].push_back({b,w});\n        }\n        dist_=dijkstra(g,source).dist;\n\
    \        std::vector<std::vector<int>> tight(n);\n        for (std::size_t i=0;i<edges.size();++i)\
    \ {\n            const auto [a,b,w]=edges[i];\n            if (!dist_[a] || !dist_[b]\
    \ || *dist_[b]<*dist_[a] || *dist_[b]-*dist_[a]!=w) continue;\n            if\
    \ (tight.size()>=static_cast<std::size_t>(std::numeric_limits<int>::max()-1))\n\
    \                throw std::length_error(\"too many split shortest edges\");\n\
    \            edge_node_[i]=static_cast<int>(tight.size());\n            edge_id_.push_back(i);\n\
    \            tight[a].push_back(edge_node_[i]); tight.push_back({b});\n      \
    \  }\n        if (tight.size()>=static_cast<std::size_t>(std::numeric_limits<int>::max()))\n\
    \            throw std::length_error(\"too many shortest vertices\");\n      \
    \  parent_=dominator_tree(tight,source);\n        std::vector<std::vector<int>>\
    \ child(tight.size());\n        const int size=static_cast<int>(tight.size());\n\
    \        for (int v=0;v<size;++v) if (parent_[v]>=0 && v!=source) child[parent_[v]].push_back(v);\n\
    \        entry_.assign(size,-1); exit_.resize(size);\n        std::vector<std::pair<int,std::size_t>>\
    \ stack{{source,0}};\n        int timer=0; entry_[source]=timer++;\n        while\
    \ (!stack.empty()) {\n            auto& [v,i]=stack.back();\n            if (i==child[v].size())\
    \ { exit_[v]=timer; stack.pop_back(); }\n            else {\n                const\
    \ int w=child[v][i++];\n                entry_[w]=timer++; stack.emplace_back(w,0);\n\
    \            }\n        }\n    }\n    std::optional<std::int64_t> distance(int\
    \ v) const { check(v); return dist_[v]; }\n    bool vertex_required(int target,int\
    \ vertex) const { check(target);check(vertex);return dominates(vertex,target);\
    \ }\n    bool edge_required(int target,std::size_t id) const { check(target);return\
    \ dominates(edge_node_.at(id),target); }\n    std::optional<ShortestPathRequirements>\
    \ requirements(int target) const {\n        check(target);\n        if (!dist_[target])\
    \ return std::nullopt;\n        ShortestPathRequirements out;\n        for (int\
    \ v=target;;v=parent_[v]) {\n            if (v<n_) out.vertices.push_back(v);\n\
    \            else out.edges.push_back(edge_id_[v-n_]);\n            if (v==source_)\
    \ break;\n        }\n        std::reverse(out.vertices.begin(),out.vertices.end());\n\
    \        std::reverse(out.edges.begin(),out.edges.end());\n        return out;\n\
    \    }\n};\n}  // namespace eez::daily\n#line 2 \"daily/graph/KBestSpanningTrees.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/graph/KBestSpanningTrees.hpp.html\n\
    #line 2 \"daily/graph/KruskalForest.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/KruskalForest.hpp.html\n\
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
    };\n\nnamespace eez::daily { using ::UnionFind; }\n#line 12 \"daily/graph/KruskalForest.hpp\"\
    \n\nnamespace eez::daily {\n\nstruct KruskalEdge { int u, v; std::int64_t weight;\
    \ };\nstruct KruskalForest { int components; std::vector<int> edge_ids; };\n\n\
    // Equal-weight edges are considered in input order. Sum only if needed, in\n\
    // a type appropriate for the caller's constraints.\ntemplate<class Compare =\
    \ std::less<>>\nKruskalForest kruskal_forest(int n, std::span<const KruskalEdge>\
    \ edges, Compare before = {}) {\n    if (n < 0) throw std::invalid_argument(\"\
    negative graph size\");\n    if (edges.size() > std::size_t(std::numeric_limits<int>::max()))\n\
    \        throw std::length_error(\"too many graph edges\");\n    for (const auto&\
    \ e : edges)\n        if (e.u < 0 || e.v < 0 || e.u >= n || e.v >= n) throw std::out_of_range(\"\
    graph endpoint\");\n    std::vector<int> ids(edges.size());\n    std::iota(ids.begin(),\
    \ ids.end(), 0);\n    std::sort(ids.begin(), ids.end(), [&](int a, int b) {\n\
    \        if (before(edges[a].weight, edges[b].weight)) return true;\n        if\
    \ (before(edges[b].weight, edges[a].weight)) return false;\n        return a <\
    \ b;\n    });\n    ::UnionFind uf(n);\n    KruskalForest ans{n, {}};\n    for\
    \ (int i : ids) if (uf.merge(edges[i].u, edges[i].v)) {\n        ans.edge_ids.push_back(i);\
    \ --ans.components;\n    }\n    return ans;\n}\n\n} // namespace eez::daily\n\
    #line 2 \"daily/graph/detail/WideGraphSum.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/detail/WideGraphSum.hpp.html\n\
    #include <bit>\n#include <compare>\n#line 8 \"daily/graph/detail/WideGraphSum.hpp\"\
    \n\nnamespace eez::daily::wide_graph_detail {\n// Enough for sums of at most int-sized\
    \ many int64 integers.\nstruct WideSum {\n    std::int64_t hi;\n    std::uint64_t\
    \ lo;\n    explicit WideSum(std::int64_t value=0):hi(value<0 ? -1 : 0),lo(static_cast<std::uint64_t>(value))\
    \ {}\n    friend WideSum operator+(WideSum a,WideSum b) {\n        const auto\
    \ sum=a.lo+b.lo;\n        a.hi+=b.hi+static_cast<std::int64_t>(sum<a.lo);\n  \
    \      a.lo=sum;\n        return a;\n    }\n    friend auto operator<=>(WideSum,WideSum)=default;\n\
    \    std::int64_t narrow() const {\n        constexpr auto sign=std::uint64_t{1}<<63;\n\
    \        if ((hi==0 && lo<sign) || (hi==-1 && lo>=sign)) return std::bit_cast<std::int64_t>(lo);\n\
    \        throw std::overflow_error(\"graph sum outside signed64\");\n    }\n};\n\
    }  // namespace eez::daily::wide_graph_detail\n#line 15 \"daily/graph/KBestSpanningTrees.hpp\"\
    \n\nnamespace eez::daily {\nstruct RankedSpanningTree { std::int64_t weight; std::vector<std::size_t>\
    \ edges; };\n\n// Lawler partitioning: each child forbids the first differing\
    \ edge of its parent optimum.\ninline std::vector<RankedSpanningTree> k_best_spanning_trees(\n\
    \    int n,std::span<const KruskalEdge> edges,std::size_t k) {\n    using Id=std::size_t;\n\
    \    using wide_graph_detail::WideSum;\n    if (n<0) throw std::invalid_argument(\"\
    negative ranked spanning-tree size\");\n    for (auto [u,v,w]:edges) {\n     \
    \   (void)w; if (u<0 || u>=n || v<0 || v>=n) throw std::out_of_range(\"ranked\
    \ spanning-tree edge\");\n    }\n    if (!k) return {};\n    if (!n) return {{0,{}}};\n\
    \    std::vector<Id> ranks(edges.size()); std::iota(ranks.begin(),ranks.end(),Id{0});\n\
    \    std::sort(ranks.begin(),ranks.end(),[&](Id a,Id b){\n        return std::pair{edges[a].weight,a}<std::pair{edges[b].weight,b};\n\
    \    });\n    struct Problem {\n        std::vector<Id> forced,forbidden,tree;\n\
    \        WideSum weight;\n    };\n    auto solve=[&](const std::vector<Id>& forced,const\
    \ std::vector<Id>& forbidden)->std::optional<Problem> {\n        std::vector<bool>\
    \ blocked(edges.size());\n        for (Id e:forbidden) blocked[e]=true;\n    \
    \    Problem p{forced,forbidden,{},WideSum{}};\n        UnionFind uf(n);\n   \
    \     auto take=[&](Id e) {\n            const auto [u,v,w]=edges[e];\n      \
    \      if (!uf.merge(u,v)) return false;\n            p.tree.push_back(e); p.weight=p.weight+WideSum(w);\n\
    \            return true;\n        };\n        for (Id e:forced) if (blocked[e]\
    \ || !take(e)) return std::nullopt;\n        for (Id e:ranks) {\n            if\
    \ (p.tree.size()==static_cast<Id>(n-1)) break;\n            if (!blocked[e]) take(e);\n\
    \        }\n        if (p.tree.size()!=static_cast<Id>(n-1)) return std::nullopt;\n\
    \        return p;\n    };\n    auto greater=[](const Problem& a,const Problem&\
    \ b) {return a.weight>b.weight;};\n    std::priority_queue<Problem,std::vector<Problem>,decltype(greater)>\
    \ queue(greater);\n    if (auto p=solve({},{})) queue.push(std::move(*p));\n \
    \   std::vector<RankedSpanningTree> out;\n    while (!queue.empty() && out.size()<k)\
    \ {\n        auto p=queue.top(); queue.pop();\n        out.push_back({p.weight.narrow(),p.tree});\n\
    \        if (out.size()==k) break;\n        // solve pushes the forced edges at\
    \ the front, in their given order.\n        for (Id i=p.forced.size();i<p.tree.size();++i)\
    \ {\n            const Id e=p.tree[i];\n            p.forbidden.push_back(e);\n\
    \            if (auto child=solve(p.forced,p.forbidden)) queue.push(std::move(*child));\n\
    \            p.forbidden.pop_back(); p.forced.push_back(e);\n        }\n    }\n\
    \    return out;\n}\n}  // namespace eez::daily\n#line 2 \"daily/tree/SignedMaximumTreePath.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/tree/SignedMaximumTreePath.hpp.html\n\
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
    \    return ans;\n}\n\n} // namespace eez::daily\n#line 13 \"daily/tree/SignedMaximumTreePath.hpp\"\
    \n\nnamespace eez::daily {\nstruct SignedTreePath { std::int64_t weight; std::vector<int>\
    \ vertices; std::vector<std::size_t> edges; };\n\ninline std::optional<SignedTreePath>\
    \ maximum_signed_tree_path(std::span<const std::int64_t> vertex_weight,\n    \
    \                                                         std::span<const TreeLengthEdge>\
    \ edges) {\n    using Id=std::size_t;\n    using wide_graph_detail::WideSum;\n\
    \    if (vertex_weight.size()>static_cast<Id>(std::numeric_limits<int>::max()))\n\
    \        throw std::length_error(\"signed tree path vertices\");\n    const int\
    \ n=static_cast<int>(vertex_weight.size());\n    std::vector<std::vector<Id>>\
    \ adj(n);\n    for (Id i=0;i<edges.size();++i) {\n        const auto [u,v,w]=edges[i];\
    \ (void)w;\n        if (u<0 || u>=n || v<0 || v>=n) throw std::out_of_range(\"\
    signed tree endpoint\");\n        adj[u].push_back(i); adj[v].push_back(i);\n\
    \    }\n    if (!n) return std::nullopt;\n    const Id nil=edges.size();\n   \
    \ std::vector<Id> incoming(n,nil);\n    std::vector<int> parent(n,-2),order;\n\
    \    auto other=[&](Id e,int u) { return edges[e].u==u ? edges[e].v : edges[e].u;\
    \ };\n    for (int r=0;r<n;++r) if (parent[r]==-2) {\n        Id start=order.size();\
    \ parent[r]=-1; order.push_back(r);\n        for (Id i=start;i<order.size();++i)\
    \ {\n            const int u=order[i];\n            for (Id e:adj[u]) if (e!=incoming[u])\
    \ {\n                int v=other(e,u);\n                if (parent[v]!=-2) throw\
    \ std::invalid_argument(\"maximum path requires forest\");\n                parent[v]=u;\
    \ incoming[v]=e; order.push_back(v);\n            }\n        }\n    }\n    std::vector<WideSum>\
    \ downward(n);\n    std::vector<Id> first(n,nil);\n    WideSum best;\n    int\
    \ middle=-1; Id left=nil,right=nil;\n    for (Id i=order.size();i-->0;) {\n  \
    \      const int u=order[i];\n        Id a=nil,b=nil;\n        WideSum wa,wb;\n\
    \        for (Id e:adj[u]) if (e!=incoming[u]) {\n            const int v=other(e,u);\n\
    \            const auto value=WideSum(edges[e].length)+downward[v];\n        \
    \    if (value>wa) { wb=wa;b=a;wa=value;a=e; }\n            else if (value>wb)\
    \ { wb=value;b=e; }\n        }\n        downward[u]=WideSum(vertex_weight[u])+wa;\n\
    \        first[u]=a;\n        const auto candidate=downward[u]+wb;\n        if\
    \ (middle==-1 || candidate>best) { best=candidate;middle=u;left=a;right=b; }\n\
    \    }\n    auto append=[&](SignedTreePath& result,Id edge) {\n        for (int\
    \ v=middle;edge!=nil;edge=first[v]) {\n            result.edges.push_back(edge);\
    \ v=other(edge,v); result.vertices.push_back(v);\n        }\n    };\n    SignedTreePath\
    \ out{best.narrow(),{},{}};\n    append(out,left);\n    std::reverse(out.vertices.begin(),out.vertices.end());\
    \ std::reverse(out.edges.begin(),out.edges.end());\n    out.vertices.push_back(middle);\
    \ append(out,right);\n    return out;\n}\n}  // namespace eez::daily\n#line 2\
    \ \"daily/tree/TreeMassPartition.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/tree/TreeMassPartition.hpp.html\n\
    #line 11 \"daily/tree/TreeMassPartition.hpp\"\n\nnamespace eez::daily {\nstruct\
    \ MassCutEdge { int u,v; std::uint64_t cost; };\nstruct MassPartition { std::uint64_t\
    \ cost; std::vector<std::size_t> cut_edges; std::vector<int> component; };\n\n\
    inline std::optional<MassPartition> partition_tree_mass(std::span<const std::size_t>\
    \ mass,\n    std::span<const MassCutEdge> edges,std::size_t capacity) {\n    using\
    \ Id=std::size_t;\n    using W=std::uint64_t;\n    if (mass.size()>static_cast<Id>(std::numeric_limits<int>::max())\
    \ ||\n        capacity==std::numeric_limits<Id>::max()) throw std::length_error(\"\
    mass partition size\");\n    const int n=static_cast<int>(mass.size());\n    const\
    \ Id width=capacity+1,nil=edges.size();\n    std::vector<std::vector<Id>> adj(n);\n\
    \    W max_cost=0;\n    for (Id i=0;i<edges.size();++i) {\n        const auto\
    \ [u,v,w]=edges[i];\n        if (u<0 || u>=n || v<0 || v>=n) throw std::out_of_range(\"\
    mass partition edge\");\n        if (w>std::numeric_limits<W>::max()-max_cost)\
    \ throw std::overflow_error(\"mass cut cost sum\");\n        max_cost+=w;\n  \
    \      adj[u].push_back(i); adj[v].push_back(i);\n    }\n    auto other=[&](Id\
    \ e,int a) { return edges[e].u==a ? edges[e].v : edges[e].u; };\n    std::vector<int>\
    \ parent(n,-2),order,roots;\n    std::vector<Id> incoming(n,nil);\n    for (int\
    \ s=0;s<n;++s) if (parent[s]==-2) {\n        Id start=order.size();parent[s]=-1;roots.push_back(s);order.push_back(s);\n\
    \        for (Id i=start;i<order.size();++i) {\n            const int u=order[i];\n\
    \            for (Id e:adj[u]) if (e!=incoming[u]) {\n                const int\
    \ v=other(e,u);\n                if (parent[v]!=-2) throw std::invalid_argument(\"\
    mass partition requires a forest\");\n                parent[v]=u;incoming[v]=e;order.push_back(v);\n\
    \            }\n        }\n    }\n    for (Id w:mass) if (w>capacity) return std::nullopt;\n\
    \    struct Record { Id child_mass; bool cut; };\n    std::vector<std::vector<std::optional<W>>>\
    \ dp(n);\n    std::vector<std::vector<Record>> choice(n);\n    std::vector<Id>\
    \ best(n);\n    for (Id i=order.size();i-->0;) {\n        const int u=order[i];\n\
    \        auto& d=dp[u];\n        d.resize(width); d[mass[u]]=0;\n        for (Id\
    \ e:adj[u]) if (e!=incoming[u]) {\n            const int v=other(e,u);\n     \
    \       const auto& h=dp[v];\n            std::vector<std::optional<W>> next(width);\n\
    \            choice[v].resize(width);\n            auto relax=[&](Id at,W val,Id\
    \ child,bool cut) {\n                if (!next[at] || val<*next[at]) { next[at]=val;choice[v][at]={child,cut};\
    \ }\n            };\n            for (Id a=0;a<width;++a) if (d[a]) {\n      \
    \          relax(a,*d[a]+*h[best[v]]+edges[e].cost,best[v],true);\n          \
    \      for (Id b=0;b<=capacity-a;++b) if (h[b]) relax(a+b,*d[a]+*h[b],b,false);\n\
    \            }\n            d.swap(next);\n        }\n        Id j=0;\n      \
    \  while (!d[j]) ++j; // Cutting all child edges is always feasible.\n       \
    \ best[u]=j;\n        for (;j<width;++j) if (d[j] && *d[j]<*d[best[u]]) best[u]=j;\n\
    \    }\n    MassPartition result{0,{},std::vector<int>(n)};\n    std::vector<bool>\
    \ cut(edges.size());\n    std::vector<std::pair<int,Id>> jobs;\n    for (int r:roots)\
    \ { jobs.emplace_back(r,best[r]);result.cost+=*dp[r][best[r]]; }\n    for (Id\
    \ i=0;i<jobs.size();++i) {\n        auto [u,s]=jobs[i];\n        for (auto it=adj[u].rbegin();it!=adj[u].rend();++it)\
    \ if (*it!=incoming[u]) {\n            const int v=other(*it,u);\n           \
    \ const auto [mass_v,separate]=choice[v][s];\n            jobs.emplace_back(v,mass_v);\n\
    \            if (separate) cut[*it]=true; else s-=mass_v;\n        }\n    }\n\
    \    int components=0;\n    for (int u:order)\n        result.component[u]=parent[u]==-1\
    \ || cut[incoming[u]] ? components++ : result.component[parent[u]];\n    for (Id\
    \ e=0;e<cut.size();++e) if (cut[e]) result.cut_edges.push_back(e);\n    return\
    \ result;\n}\n}  // namespace eez::daily\n#line 11 \"tests/daily_graph_constrained_spanning.cpp\"\
    \n#include <random>\n#include <set>\n#line 14 \"tests/daily_graph_constrained_spanning.cpp\"\
    \nusing namespace eez::daily;\nusing W=std::int64_t;\nint main() {\n    std::mt19937\
    \ rng(56987);\n    auto r=[&](unsigned n){return static_cast<int>(rng()%n);};\n\
    \    for(int it=0;it<1800;++it) {\n        const int n=1+r(8),m=r(24),s=r(n),inf=1000;\n\
    \        std::vector<CriticalShortestArc> e;\n        for(int j=0;j<m;++j) e.push_back({r(n),r(n),r(6)});\n\
    \        ShortestPathCriticality p(n,e,s);\n        auto dist=[&](int vertex,int\
    \ edge) {\n            std::vector<int> d(n,inf);\n            if(vertex!=s) d[s]=0;\n\
    \            for(int j=0;j<n;++j) for(int k=0;k<m;++k) {\n                auto\
    \ [u,v,w]=e[k];\n                if(k!=edge && u!=vertex && v!=vertex) d[v]=std::min(d[v],d[u]+static_cast<int>(w));\n\
    \            }\n            return d;\n        };\n        auto d=dist(-1,-1);\n\
    \        for(int v=0;v<n;++v) {\n            auto list=p.requirements(v);\n  \
    \          assert(bool(list)==(d[v]!=inf));\n            assert(p.distance(v).value_or(inf)==d[v]);\n\
    \            for(int u=0;u<n;++u) {\n                const bool req=d[v]!=inf&&dist(u,-1)[v]>d[v];\n\
    \                assert(p.vertex_required(v,u)==req);\n                if(list)\
    \ assert((std::find(list->vertices.begin(),list->vertices.end(),u)!=list->vertices.end())==req);\n\
    \            }\n            for(int j=0;j<m;++j) {\n                const bool\
    \ req=d[v]!=inf&&dist(-1,j)[v]>d[v];\n                assert(p.edge_required(v,j)==req);\n\
    \                if(list) assert((std::find(list->edges.begin(),list->edges.end(),j)!=list->edges.end())==req);\n\
    \            }\n        }\n    }\n    for(int it=0;it<1600;++it) {\n        const\
    \ int n=1+r(10);\n        std::vector<TreeLengthEdge> e;\n        std::vector<MassCutEdge>\
    \ ce;\n        std::vector<W> w(n);\n        std::vector<std::size_t> mass(n);\n\
    \        for(int i=0;i<n;++i) {\n            if(i && r(4)) {\n               \
    \ const int p=r(i);\n                e.push_back({i,p,r(41)-20});\n          \
    \      ce.push_back({i,p,static_cast<std::uint64_t>(r(12))});\n            }\n\
    \            w[i]=r(41)-20; mass[i]=r(5);\n        }\n        W best=-2000;\n\
    \        for(int s=0;s<n;++s) {\n            auto dfs=[&](auto self,int u,int\
    \ p,W val)->void {\n                val+=w[u];best=std::max(best,val);\n     \
    \           for(auto [a,b,c]:e) {\n                    if(a==u && b!=p) self(self,b,u,val+c);\n\
    \                    if(b==u && a!=p) self(self,a,u,val+c);\n                }\n\
    \            };\n            dfs(dfs,s,-1,0);\n        }\n        auto path=maximum_signed_tree_path(w,e);\n\
    \        assert(path && path->weight==best && path->vertices.size()==path->edges.size()+1);\n\
    \        W val=0;\n        std::set<int> seen;\n        for(int v:path->vertices)\
    \ { assert(seen.insert(v).second);val+=w[v]; }\n        for(std::size_t i=0;i<path->edges.size();++i)\
    \ {\n            auto [a,b,c]=e.at(path->edges[i]);\n            assert((a==path->vertices[i]\
    \ && b==path->vertices[i+1]) ||\n                   (b==path->vertices[i] && a==path->vertices[i+1]));\n\
    \            val+=c;\n        }\n        assert(val==best);\n        const auto\
    \ cap=static_cast<std::size_t>(r(14));\n        auto oracle=[&](unsigned cut,std::vector<int>*\
    \ out)->std::uint64_t {\n            std::vector<int> label(n);std::iota(label.begin(),label.end(),0);\n\
    \            std::uint64_t cost=0;\n            for(std::size_t i=0;i<ce.size();++i)\
    \ {\n                auto [a,b,c]=ce[i];\n                if(cut>>i&1U) cost+=c;\n\
    \                else { const int x=label[a],y=label[b];for(int& z:label) if(z==x)\
    \ z=y; }\n            }\n            std::vector<std::size_t> sums(n);\n     \
    \       for(int i=0;i<n;++i) {\n                sums[label[i]]+=mass[i];\n   \
    \             if(sums[label[i]]>cap) return 10000;\n            }\n          \
    \  if(out) *out=label;\n            return cost;\n        };\n        std::uint64_t\
    \ opt=10000;\n        for(unsigned subset=0;subset<(1U<<ce.size());++subset) opt=std::min(opt,oracle(subset,nullptr));\n\
    \        auto part=partition_tree_mass(mass,ce,cap);\n        assert(bool(part)==(opt!=10000));\n\
    \        if(part) {\n            unsigned cut=0;\n            for(auto x:part->cut_edges)\
    \ {assert(!(cut>>x&1U));cut|=1U<<x;}\n            std::vector<int> label;\n  \
    \          assert(part->cost==opt && oracle(cut,&label)==opt);\n            for(int\
    \ i=0;i<n;++i) for(int j=0;j<n;++j)\n                assert((label[i]==label[j])==(part->component[i]==part->component[j]));\n\
    \        }\n    }\n    for(int it=0;it<2100;++it) {\n        const int n=1+r(6),m=r(12),k=r(26);\n\
    \        std::vector<KruskalEdge> e;\n        for(int i=0;i<m;++i) e.push_back({r(n),r(n),r(21)-10});\n\
    \        auto weight=[&](unsigned subset)->std::optional<W> {\n            if(std::popcount(subset)!=n-1)\
    \ return std::nullopt;\n            std::vector<int> label(n);std::iota(label.begin(),label.end(),0);\n\
    \            W w=0;\n            for(int j=0;j<m;++j) if(subset>>j&1U) {\n   \
    \             auto [u,v,c]=e[j];\n                const int a=label[u],b=label[v];\n\
    \                if(a==b) return std::nullopt;\n                for(int& x:label)\
    \ if(x==a) x=b;\n                w+=c;\n            }\n            return w;\n\
    \        };\n        std::vector<W> expected;\n        for(unsigned mask=0;mask<(1U<<m);++mask)\
    \ if(auto x=weight(mask)) expected.push_back(*x);\n        std::sort(expected.begin(),expected.end());\n\
    \        expected.resize(std::min(expected.size(),static_cast<std::size_t>(k)));\n\
    \        const auto got=k_best_spanning_trees(n,e,k);\n        assert(got.size()==expected.size());\n\
    \        std::set<unsigned> seen;\n        for(std::size_t j=0;j<got.size();++j)\
    \ {\n            unsigned mask=0;\n            for(auto id:got[j].edges) { assert(id<e.size()\
    \ && !(mask>>id&1U));mask|=1U<<id; }\n            assert(seen.insert(mask).second\
    \ && weight(mask)==got[j].weight && got[j].weight==expected[j]);\n        }\n\
    \    }\n    constexpr W high=std::numeric_limits<W>::max(),low=std::numeric_limits<W>::min();\n\
    \    const std::vector<W> weights{-high,high};\n    const std::vector<TreeLengthEdge>\
    \ lengths{{0,1,high}};\n    assert(maximum_signed_tree_path(weights,lengths)->weight==high);\n\
    \    const std::vector<KruskalEdge> edges{{0,1,high},{1,2,high},{2,3,low}};\n\
    \    assert(k_best_spanning_trees(4,edges,3).at(0).weight==high-1);\n    assert(!maximum_signed_tree_path({},{}));\n\
    \    assert(partition_tree_mass({}, {}, 0)->component.empty());\n    assert(k_best_spanning_trees(0,{},4).size()==1);\n\
    }\n"
  code: "#include \"../daily/graph/ShortestPathCriticality.hpp\"\n#include \"../daily/graph/KBestSpanningTrees.hpp\"\
    \n#include \"../daily/tree/SignedMaximumTreePath.hpp\"\n#include \"../daily/tree/TreeMassPartition.hpp\"\
    \n#include <algorithm>\n#include <bit>\n#include <cassert>\n#include <cstdint>\n\
    #include <limits>\n#include <numeric>\n#include <random>\n#include <set>\n#include\
    \ <vector>\nusing namespace eez::daily;\nusing W=std::int64_t;\nint main() {\n\
    \    std::mt19937 rng(56987);\n    auto r=[&](unsigned n){return static_cast<int>(rng()%n);};\n\
    \    for(int it=0;it<1800;++it) {\n        const int n=1+r(8),m=r(24),s=r(n),inf=1000;\n\
    \        std::vector<CriticalShortestArc> e;\n        for(int j=0;j<m;++j) e.push_back({r(n),r(n),r(6)});\n\
    \        ShortestPathCriticality p(n,e,s);\n        auto dist=[&](int vertex,int\
    \ edge) {\n            std::vector<int> d(n,inf);\n            if(vertex!=s) d[s]=0;\n\
    \            for(int j=0;j<n;++j) for(int k=0;k<m;++k) {\n                auto\
    \ [u,v,w]=e[k];\n                if(k!=edge && u!=vertex && v!=vertex) d[v]=std::min(d[v],d[u]+static_cast<int>(w));\n\
    \            }\n            return d;\n        };\n        auto d=dist(-1,-1);\n\
    \        for(int v=0;v<n;++v) {\n            auto list=p.requirements(v);\n  \
    \          assert(bool(list)==(d[v]!=inf));\n            assert(p.distance(v).value_or(inf)==d[v]);\n\
    \            for(int u=0;u<n;++u) {\n                const bool req=d[v]!=inf&&dist(u,-1)[v]>d[v];\n\
    \                assert(p.vertex_required(v,u)==req);\n                if(list)\
    \ assert((std::find(list->vertices.begin(),list->vertices.end(),u)!=list->vertices.end())==req);\n\
    \            }\n            for(int j=0;j<m;++j) {\n                const bool\
    \ req=d[v]!=inf&&dist(-1,j)[v]>d[v];\n                assert(p.edge_required(v,j)==req);\n\
    \                if(list) assert((std::find(list->edges.begin(),list->edges.end(),j)!=list->edges.end())==req);\n\
    \            }\n        }\n    }\n    for(int it=0;it<1600;++it) {\n        const\
    \ int n=1+r(10);\n        std::vector<TreeLengthEdge> e;\n        std::vector<MassCutEdge>\
    \ ce;\n        std::vector<W> w(n);\n        std::vector<std::size_t> mass(n);\n\
    \        for(int i=0;i<n;++i) {\n            if(i && r(4)) {\n               \
    \ const int p=r(i);\n                e.push_back({i,p,r(41)-20});\n          \
    \      ce.push_back({i,p,static_cast<std::uint64_t>(r(12))});\n            }\n\
    \            w[i]=r(41)-20; mass[i]=r(5);\n        }\n        W best=-2000;\n\
    \        for(int s=0;s<n;++s) {\n            auto dfs=[&](auto self,int u,int\
    \ p,W val)->void {\n                val+=w[u];best=std::max(best,val);\n     \
    \           for(auto [a,b,c]:e) {\n                    if(a==u && b!=p) self(self,b,u,val+c);\n\
    \                    if(b==u && a!=p) self(self,a,u,val+c);\n                }\n\
    \            };\n            dfs(dfs,s,-1,0);\n        }\n        auto path=maximum_signed_tree_path(w,e);\n\
    \        assert(path && path->weight==best && path->vertices.size()==path->edges.size()+1);\n\
    \        W val=0;\n        std::set<int> seen;\n        for(int v:path->vertices)\
    \ { assert(seen.insert(v).second);val+=w[v]; }\n        for(std::size_t i=0;i<path->edges.size();++i)\
    \ {\n            auto [a,b,c]=e.at(path->edges[i]);\n            assert((a==path->vertices[i]\
    \ && b==path->vertices[i+1]) ||\n                   (b==path->vertices[i] && a==path->vertices[i+1]));\n\
    \            val+=c;\n        }\n        assert(val==best);\n        const auto\
    \ cap=static_cast<std::size_t>(r(14));\n        auto oracle=[&](unsigned cut,std::vector<int>*\
    \ out)->std::uint64_t {\n            std::vector<int> label(n);std::iota(label.begin(),label.end(),0);\n\
    \            std::uint64_t cost=0;\n            for(std::size_t i=0;i<ce.size();++i)\
    \ {\n                auto [a,b,c]=ce[i];\n                if(cut>>i&1U) cost+=c;\n\
    \                else { const int x=label[a],y=label[b];for(int& z:label) if(z==x)\
    \ z=y; }\n            }\n            std::vector<std::size_t> sums(n);\n     \
    \       for(int i=0;i<n;++i) {\n                sums[label[i]]+=mass[i];\n   \
    \             if(sums[label[i]]>cap) return 10000;\n            }\n          \
    \  if(out) *out=label;\n            return cost;\n        };\n        std::uint64_t\
    \ opt=10000;\n        for(unsigned subset=0;subset<(1U<<ce.size());++subset) opt=std::min(opt,oracle(subset,nullptr));\n\
    \        auto part=partition_tree_mass(mass,ce,cap);\n        assert(bool(part)==(opt!=10000));\n\
    \        if(part) {\n            unsigned cut=0;\n            for(auto x:part->cut_edges)\
    \ {assert(!(cut>>x&1U));cut|=1U<<x;}\n            std::vector<int> label;\n  \
    \          assert(part->cost==opt && oracle(cut,&label)==opt);\n            for(int\
    \ i=0;i<n;++i) for(int j=0;j<n;++j)\n                assert((label[i]==label[j])==(part->component[i]==part->component[j]));\n\
    \        }\n    }\n    for(int it=0;it<2100;++it) {\n        const int n=1+r(6),m=r(12),k=r(26);\n\
    \        std::vector<KruskalEdge> e;\n        for(int i=0;i<m;++i) e.push_back({r(n),r(n),r(21)-10});\n\
    \        auto weight=[&](unsigned subset)->std::optional<W> {\n            if(std::popcount(subset)!=n-1)\
    \ return std::nullopt;\n            std::vector<int> label(n);std::iota(label.begin(),label.end(),0);\n\
    \            W w=0;\n            for(int j=0;j<m;++j) if(subset>>j&1U) {\n   \
    \             auto [u,v,c]=e[j];\n                const int a=label[u],b=label[v];\n\
    \                if(a==b) return std::nullopt;\n                for(int& x:label)\
    \ if(x==a) x=b;\n                w+=c;\n            }\n            return w;\n\
    \        };\n        std::vector<W> expected;\n        for(unsigned mask=0;mask<(1U<<m);++mask)\
    \ if(auto x=weight(mask)) expected.push_back(*x);\n        std::sort(expected.begin(),expected.end());\n\
    \        expected.resize(std::min(expected.size(),static_cast<std::size_t>(k)));\n\
    \        const auto got=k_best_spanning_trees(n,e,k);\n        assert(got.size()==expected.size());\n\
    \        std::set<unsigned> seen;\n        for(std::size_t j=0;j<got.size();++j)\
    \ {\n            unsigned mask=0;\n            for(auto id:got[j].edges) { assert(id<e.size()\
    \ && !(mask>>id&1U));mask|=1U<<id; }\n            assert(seen.insert(mask).second\
    \ && weight(mask)==got[j].weight && got[j].weight==expected[j]);\n        }\n\
    \    }\n    constexpr W high=std::numeric_limits<W>::max(),low=std::numeric_limits<W>::min();\n\
    \    const std::vector<W> weights{-high,high};\n    const std::vector<TreeLengthEdge>\
    \ lengths{{0,1,high}};\n    assert(maximum_signed_tree_path(weights,lengths)->weight==high);\n\
    \    const std::vector<KruskalEdge> edges{{0,1,high},{1,2,high},{2,3,low}};\n\
    \    assert(k_best_spanning_trees(4,edges,3).at(0).weight==high-1);\n    assert(!maximum_signed_tree_path({},{}));\n\
    \    assert(partition_tree_mass({}, {}, 0)->component.empty());\n    assert(k_best_spanning_trees(0,{},4).size()==1);\n\
    }\n"
  dependsOn:
  - daily/graph/ShortestPathCriticality.hpp
  - daily/graph/DominatorTree.hpp
  - daily/graph/ShortestPath.hpp
  - daily/graph/KBestSpanningTrees.hpp
  - daily/graph/KruskalForest.hpp
  - daily/data-structure/UnionFind.hpp
  - daily/graph/detail/WideGraphSum.hpp
  - daily/tree/SignedMaximumTreePath.hpp
  - daily/tree/TreeDiameter.hpp
  - daily/tree/TreeMassPartition.hpp
  isVerificationFile: false
  path: tests/daily_graph_constrained_spanning.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_graph_constrained_spanning.cpp
layout: document
redirect_from:
- /library/tests/daily_graph_constrained_spanning.cpp
- /library/tests/daily_graph_constrained_spanning.cpp.html
title: tests/daily_graph_constrained_spanning.cpp
---
