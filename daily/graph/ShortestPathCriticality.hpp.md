---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/graph/DominatorTree.hpp
    title: "\u652F\u914D\u6728 (DominatorTree)"
  - icon: ':heavy_check_mark:'
    path: daily/graph/ShortestPath.hpp
    title: "\u975E\u8CA0\u8FBA\u306E\u6700\u77ED\u8DEF\uFF1ABFS\u30FB0\u20131 BFS\u30FB\
      Dijkstra"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_graph_constrained_spanning.cpp
    title: tests/daily_graph_constrained_spanning.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/graph/ShortestPathCriticality.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/graph/ShortestPathCriticality.hpp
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
    \    }\n};\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/ShortestPathCriticality.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/graph/ShortestPathCriticality.hpp.html\n\
    #include \"DominatorTree.hpp\"\n#include \"ShortestPath.hpp\"\n#include <algorithm>\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <optional>\n\
    #include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct CriticalShortestArc { int from,to; std::int64_t\
    \ cost; };\nstruct ShortestPathRequirements { std::vector<int> vertices; std::vector<std::size_t>\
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
    \    }\n};\n}  // namespace eez::daily\n"
  dependsOn:
  - daily/graph/DominatorTree.hpp
  - daily/graph/ShortestPath.hpp
  isVerificationFile: false
  path: daily/graph/ShortestPathCriticality.hpp
  requiredBy:
  - tests/daily_graph_constrained_spanning.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/graph/ShortestPathCriticality.hpp
layout: document
title: "\u6700\u77ED\u7D4C\u8DEF\u306E\u5FC5\u9808\u9802\u70B9\u30FB\u8FBA (ShortestPathCriticality)"
---

非負重み付き有向グラフと始点が与えられる。各終点への全最短経路に共通する頂点・辺を求める。

## 問題例

始点から終点までのすべての最短路に共通する頂点・辺を求める。

最短距離を保つ辺を分割して辺 ID ごとの頂点に変え、支配木を作る。

## API

`ShortestPathCriticality(n, arcs, source)`: 非負の `int64_t` 重みを持つ `CriticalShortestArc{from,to,cost}` を受け取ります。
`distance(t)`：符号付き 64 ビットで表せる最短距離。なければ `nullopt`。
`vertex_required(t,v)` / `edge_required(t,i)`：表現可能な最短距離があり、すべての最短経路が指定の頂点・辺を通るか。
到達不能ならどちらも偽で、辺 ID は元の入力順の $0$ 始まりです。
`requirements(t)`: 必須頂点と必須辺 ID を、それぞれ始点側から並べたリスト。到達不能なら `nullopt`。
平行辺は入力番号で区別し、重み $0$ の閉路も許します。始点・終点も必須頂点に含まれます。
始点自身を終点にすると、その頂点一つ・必須辺なしになります。
最短距離が `int64_t` に収まらない頂点は到達不能と同じ扱いです。
範囲外の頂点・辺 ID は、終点が到達不能でも `std::out_of_range`。分割後の頂点数が `INT_MAX` 以上なら `std::length_error`。

## 計算量

構築 $O(N+M\log(N+M+2))$、領域 $O(N+M)$、判定 $O(1)$、列挙 $O(L)$（出力長）。
頂点数を $N$、辺数を $M$ とします。C++20、AVX2 不要です。

```cpp
#include "daily/graph/ShortestPathCriticality.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
    const std::vector<CriticalShortestArc> arcs{ {0, 1, 2}, {1, 2, 3}, {0, 2, 6} };
    ShortestPathCriticality q(3, arcs, 0);
    assert(q.edge_required(2, 1));
}
```
