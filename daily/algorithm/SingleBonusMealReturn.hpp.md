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
    path: tests/sequence_transport/batch2_06.cpp
    title: tests/sequence_transport/batch2_06.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_06.cpp
    title: tests/sequence_transport/official2_06.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SingleBonusMealReturn.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SingleBonusMealReturn.hpp
  bundledCode: "#line 2 \"daily/algorithm/SingleBonusMealReturn.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/SingleBonusMealReturn.hpp.html\n\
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
    \ namespace eez::daily\n#line 8 \"daily/algorithm/SingleBonusMealReturn.hpp\"\n\
    \nnamespace eez::daily {\nstruct MealRoad{int u,v;std::uint32_t time;};struct\
    \ MealStop{int city;std::uint32_t bonus;};\ninline std::vector<std::optional<std::int64_t>>\
    \ meal_return_savings(int n,std::span<const MealRoad>roads,std::span<const MealStop>meals,int\
    \ home){\n    using namespace transport_detail;using I=std::int64_t;check(home>=0&&home<n);WeightedDigraph\
    \ g(n);\n    for(auto [u,v,w]:roads){check(u>=0&&u<n&&v>=0&&v<n);g[u].push_back({v,w});g[v].push_back({u,w});}\n\
    \    auto orig=dijkstra(g,home).dist;\n    // Distances via a meal can be almost\
    \ twice a shortest simple-path length.\n    // Add a common nonnegative offset\
    \ and store unsigned labels for that phase.\n    using P=std::pair<U,int>;std::priority_queue<P,std::vector<P>,std::greater<P>>q;std::vector<std::optional<U>>d(n);\n\
    \    constexpr U offset=std::numeric_limits<std::uint32_t>::max();auto relax=[&](int\
    \ v,U x){if(!d[v]||x<*d[v]){d[v]=x;q.emplace(x,v);}};\n    for(auto [u,b]:meals){check(u>=0&&u<n);if(orig[u])relax(u,U(*orig[u])+offset-b);}\n\
    \    while(!q.empty()){auto [x,u]=q.top();q.pop();if(d[u]!=x)continue;\n     \
    \   for(auto [v,w]:g[u])if(x<=std::numeric_limits<U>::max()-U(w))relax(v,x+U(w));}\n\
    \    std::vector<std::optional<I>>result(n);for(int i=0;i<n;++i)if(orig[i]&&d[i]){U\
    \ orig_plus=U(*orig[i])+offset;\n        if(orig_plus>=*d[i])result[i]=I(orig_plus-*d[i]);else{U\
    \ loss=*d[i]-orig_plus;if(loss>(U(1)<<63))throw std::overflow_error(\"meal detour\"\
    );\n            result[i]=loss==(U(1)<<63)?std::numeric_limits<I>::min():-I(loss);}}\n\
    \    return result;\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SingleBonusMealReturn.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/SingleBonusMealReturn.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include \"../graph/ShortestPath.hpp\"\n\
    #include <optional>\n#include <queue>\n#include <functional>\n\nnamespace eez::daily\
    \ {\nstruct MealRoad{int u,v;std::uint32_t time;};struct MealStop{int city;std::uint32_t\
    \ bonus;};\ninline std::vector<std::optional<std::int64_t>> meal_return_savings(int\
    \ n,std::span<const MealRoad>roads,std::span<const MealStop>meals,int home){\n\
    \    using namespace transport_detail;using I=std::int64_t;check(home>=0&&home<n);WeightedDigraph\
    \ g(n);\n    for(auto [u,v,w]:roads){check(u>=0&&u<n&&v>=0&&v<n);g[u].push_back({v,w});g[v].push_back({u,w});}\n\
    \    auto orig=dijkstra(g,home).dist;\n    // Distances via a meal can be almost\
    \ twice a shortest simple-path length.\n    // Add a common nonnegative offset\
    \ and store unsigned labels for that phase.\n    using P=std::pair<U,int>;std::priority_queue<P,std::vector<P>,std::greater<P>>q;std::vector<std::optional<U>>d(n);\n\
    \    constexpr U offset=std::numeric_limits<std::uint32_t>::max();auto relax=[&](int\
    \ v,U x){if(!d[v]||x<*d[v]){d[v]=x;q.emplace(x,v);}};\n    for(auto [u,b]:meals){check(u>=0&&u<n);if(orig[u])relax(u,U(*orig[u])+offset-b);}\n\
    \    while(!q.empty()){auto [x,u]=q.top();q.pop();if(d[u]!=x)continue;\n     \
    \   for(auto [v,w]:g[u])if(x<=std::numeric_limits<U>::max()-U(w))relax(v,x+U(w));}\n\
    \    std::vector<std::optional<I>>result(n);for(int i=0;i<n;++i)if(orig[i]&&d[i]){U\
    \ orig_plus=U(*orig[i])+offset;\n        if(orig_plus>=*d[i])result[i]=I(orig_plus-*d[i]);else{U\
    \ loss=*d[i]-orig_plus;if(loss>(U(1)<<63))throw std::overflow_error(\"meal detour\"\
    );\n            result[i]=loss==(U(1)<<63)?std::numeric_limits<I>::min():-I(loss);}}\n\
    \    return result;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  - daily/graph/ShortestPath.hpp
  isVerificationFile: false
  path: daily/algorithm/SingleBonusMealReturn.hpp
  requiredBy:
  - tests/sequence_transport/batch2_06.cpp
  - tests/sequence_transport/official2_06.cpp
  timestamp: '2026-12-27 02:42:39+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SingleBonusMealReturn.hpp
layout: document
title: "\u5E30\u8DEF\u3067\u4E00\u7B87\u6240\u306E\u4F11\u61A9\u98DF\u3092\u53D7\u3051\
  \u53D6\u3063\u3066\u8A31\u5BB9\u640D\u5931\u3092\u6E80\u305F\u305B\u308B\u304B"
---

## 問題

帰宅ルートのどこかで一度だけ休憩価値を差し引いてよい。全出発都市について、通常の最短路との差を求める。

## API

`meal_return_savings(n,roads,meals,home)`。`MealRoad{u,v,time}` と `MealStop{city,bonus}` の時刻・報酬は `uint32_t`。一度は食事する条件で、通常最短時間 − 食事込み最良時間を各出発点について符号付き整数で返す。不能なら `nullopt`。

## 計算量

時間 $O((N+M+K)\log(N+M+K))$、空間 $O(N+M+K)$（食事候補数 $K$）。

## なぜ正しいか

まず目的地からの最短時間 $d[v]$ を求める。食事地点 $u$ の初期値を $d[u]-B_u$ として、全地点へ同時に伝播すると結果は $\min_u(d(v,u)+d[u]-B_u)$。初期値は負でも元の道路時間が非負なので優先度順の確定は正当。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/SingleBonusMealReturn.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<MealRoad>e{{0,1,2},{1,2,2},{0,2,3}};std::vector<MealStop>p{{1,4}};
    assert(meal_return_savings(3,e,p,2)[0]==3);
}
~~~
{% endraw %}
