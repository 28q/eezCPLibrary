---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  - icon: ':heavy_check_mark:'
    path: daily/graph/ShortestPath.hpp
    title: "\u975E\u8CA0\u8FBA\u306E\u6700\u77ED\u8DEF\uFF1ABFS\u30FB0\u20131 BFS\u30FB\
      Dijkstra"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_40.cpp
    title: tests/sequence_transport/batch2_40.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_40.cpp
    title: tests/sequence_transport/official2_40.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/HotelOvernightDrivingPlan.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/HotelOvernightDrivingPlan.hpp
  bundledCode: "#line 2 \"daily/algorithm/HotelOvernightDrivingPlan.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/HotelOvernightDrivingPlan.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 2 \"daily/graph/ShortestPath.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/graph/ShortestPath.hpp.html\n#line\
    \ 4 \"daily/graph/ShortestPath.hpp\"\n#include <cstddef>\n#line 6 \"daily/graph/ShortestPath.hpp\"\
    \n#include <deque>\n#include <functional>\n#line 9 \"daily/graph/ShortestPath.hpp\"\
    \n#include <optional>\n#include <queue>\n#line 12 \"daily/graph/ShortestPath.hpp\"\
    \n#include <utility>\n#line 14 \"daily/graph/ShortestPath.hpp\"\n\nnamespace eez::daily\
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
    \ namespace eez::daily\n#line 5 \"daily/algorithm/HotelOvernightDrivingPlan.hpp\"\
    \n\nnamespace eez::daily {\nstruct HotelOvernightDrivingPlan {\n    struct Road\
    \ {int u,v;std::uint32_t minutes;};\n    static std::optional<std::vector<int>>\
    \ stops(int n,const std::vector<Road>& roads,int s,int t,\n                  \
    \                               const std::vector<int>& hotels,std::int64_t limit){\n\
    \        using transport_detail::check;auto legal=[n](int v){return v>=0&&v<n;};\n\
    \        check(legal(s)&&legal(t)&&limit>=0);WeightedDigraph g(n);\n        for(auto\
    \ [u,v,c]:roads){check(legal(u)&&legal(v));g[u].push_back({v,c});g[v].push_back({u,c});}\n\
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
    \      return std::nullopt;\n    }\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/HotelOvernightDrivingPlan.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/HotelOvernightDrivingPlan.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include \"../graph/ShortestPath.hpp\"\n\
    \nnamespace eez::daily {\nstruct HotelOvernightDrivingPlan {\n    struct Road\
    \ {int u,v;std::uint32_t minutes;};\n    static std::optional<std::vector<int>>\
    \ stops(int n,const std::vector<Road>& roads,int s,int t,\n                  \
    \                               const std::vector<int>& hotels,std::int64_t limit){\n\
    \        using transport_detail::check;auto legal=[n](int v){return v>=0&&v<n;};\n\
    \        check(legal(s)&&legal(t)&&limit>=0);WeightedDigraph g(n);\n        for(auto\
    \ [u,v,c]:roads){check(legal(u)&&legal(v));g[u].push_back({v,c});g[v].push_back({u,c});}\n\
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
    \      return std::nullopt;\n    }\n};\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  - daily/graph/ShortestPath.hpp
  isVerificationFile: false
  path: daily/algorithm/HotelOvernightDrivingPlan.hpp
  requiredBy:
  - tests/sequence_transport/official2_40.cpp
  - tests/sequence_transport/batch2_40.cpp
  timestamp: '2026-12-28 17:56:05+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/HotelOvernightDrivingPlan.hpp
layout: document
title: "\u6307\u5B9A\u9802\u70B9\u306E\u307F\u3067\u8DDD\u96E2\u4E0A\u9650\u3092\u30EA\
  \u30BB\u30C3\u30C8\u3067\u304D\u308B\u6700\u5C11\u9077\u79FB\u6570"
---

## 問題

道路とホテルのある駅が与えられる。一日ごとの総走行時間に上限があり、途中泊はホテル駅でしかできないとき、最少宿泊回数と宿泊先を求める。

## API

`stops(n, roads, s, t, hotels, limit)`。`Road{u,v,minutes}` は双方向。日ごとに最大 `limit` 走行し、日の切替はホテルのみで行う。返す列は途中泊するホテルの順、空列は直行、`nullopt` は不可能。

## 計算量

異なる途中ホテル数を $H$ とし、時間 $O((H+1)((N+M)\log(N+M)+H))$、空間 $O(N+M+H)$。

## なぜ正しいか

ホテル・始終点間の最短時間が上限以内なら一日で直接移動できる。各地点を一度だけ展開する幅優先探索でこの「一日辺」をたどり、最少日数の親から途中泊の地点を復元する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/HotelOvernightDrivingPlan.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    using H=HotelOvernightDrivingPlan;
    auto a=H::stops(3,{{0,1,5},{1,2,5}},0,2,{1},6);
    assert(a && *a==std::vector<int>{1});
}
~~~
{% endraw %}
