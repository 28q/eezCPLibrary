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
    path: tests/sequence_transport/batch2_39.cpp
    title: tests/sequence_transport/batch2_39.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_39.cpp
    title: tests/sequence_transport/official2_39.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/InterchangeElevatorTravelTime.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/InterchangeElevatorTravelTime.hpp
  bundledCode: "#line 2 \"daily/algorithm/InterchangeElevatorTravelTime.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/daily/algorithm/InterchangeElevatorTravelTime.hpp.html\n\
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
    \ namespace eez::daily\n#line 5 \"daily/algorithm/InterchangeElevatorTravelTime.hpp\"\
    \n#include <map>\n#line 7 \"daily/algorithm/InterchangeElevatorTravelTime.hpp\"\
    \n\nnamespace eez::daily {\nstruct InterchangeElevatorTravelTime {\n    struct\
    \ Lift{std::uint16_t seconds_per_floor;std::vector<std::uint16_t> stops;};\n \
    \   static std::optional<std::int64_t> minimum(std::vector<Lift> lifts,std::uint16_t\
    \ from,std::uint16_t to,std::uint32_t transfer=60) {\n        if(from==to)return\
    \ 0;\n        using namespace transport_detail;WeightedDigraph g;std::map<std::uint16_t,int>\
    \ hub;std::vector<int>sources;\n        auto node=[&](){if(g.size()>=std::size_t(std::numeric_limits<int>::max()))throw\
    \ std::length_error(\"elevator states\");int i=size(g.size());g.emplace_back();return\
    \ i;};\n        for(auto& [sec,stops]:lifts){std::sort(stops.begin(),stops.end());stops.erase(std::unique(stops.begin(),stops.end()),stops.end());\n\
    \            int previous=-1;std::uint16_t last=0;for(auto level:stops){auto h=hub.find(level);if(h==hub.end())h=hub.emplace(level,node()).first;\n\
    \                int v=node();g[v].push_back({h->second,0});g[h->second].push_back({v,transfer});if(level==from)sources.push_back(v);\n\
    \                if(previous>=0){std::int64_t time=std::int64_t(level-last)*sec;g[previous].push_back({v,time});g[v].push_back({previous,time});}last=level;previous=v;}}\n\
    \        auto it=hub.find(to);if(it==hub.end())return std::nullopt;\n        return\
    \ dijkstra(g,sources).dist[it->second];\n    }\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/InterchangeElevatorTravelTime.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/InterchangeElevatorTravelTime.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include \"../graph/ShortestPath.hpp\"\n\
    #include <map>\n#include <optional>\n\nnamespace eez::daily {\nstruct InterchangeElevatorTravelTime\
    \ {\n    struct Lift{std::uint16_t seconds_per_floor;std::vector<std::uint16_t>\
    \ stops;};\n    static std::optional<std::int64_t> minimum(std::vector<Lift> lifts,std::uint16_t\
    \ from,std::uint16_t to,std::uint32_t transfer=60) {\n        if(from==to)return\
    \ 0;\n        using namespace transport_detail;WeightedDigraph g;std::map<std::uint16_t,int>\
    \ hub;std::vector<int>sources;\n        auto node=[&](){if(g.size()>=std::size_t(std::numeric_limits<int>::max()))throw\
    \ std::length_error(\"elevator states\");int i=size(g.size());g.emplace_back();return\
    \ i;};\n        for(auto& [sec,stops]:lifts){std::sort(stops.begin(),stops.end());stops.erase(std::unique(stops.begin(),stops.end()),stops.end());\n\
    \            int previous=-1;std::uint16_t last=0;for(auto level:stops){auto h=hub.find(level);if(h==hub.end())h=hub.emplace(level,node()).first;\n\
    \                int v=node();g[v].push_back({h->second,0});g[h->second].push_back({v,transfer});if(level==from)sources.push_back(v);\n\
    \                if(previous>=0){std::int64_t time=std::int64_t(level-last)*sec;g[previous].push_back({v,time});g[v].push_back({previous,time});}last=level;previous=v;}}\n\
    \        auto it=hub.find(to);if(it==hub.end())return std::nullopt;\n        return\
    \ dijkstra(g,sources).dist[it->second];\n    }\n};\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  - daily/graph/ShortestPath.hpp
  isVerificationFile: false
  path: daily/algorithm/InterchangeElevatorTravelTime.hpp
  requiredBy:
  - tests/sequence_transport/batch2_39.cpp
  - tests/sequence_transport/official2_39.cpp
  timestamp: '2026-12-28 17:18:14+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/InterchangeElevatorTravelTime.hpp
layout: document
title: "\u7570\u306A\u308B\u968E\u306B\u6B62\u307E\u308B\u30A8\u30EC\u30D9\u30FC\u30BF\
  \u30FC\u9593\u306E\u4E57\u63DB\u6642\u9593\u3092\u542B\u3080\u6700\u901F\u79FB\u52D5"
---

## 問題

各エレベーターの停止階と一階当たりの時間が与えられる。同じ階で別のエレベーターに乗り換える固定時間を含め、指定階間の最少移動時間を求める。

## API

`InterchangeElevatorTravelTime::minimum(lifts,from,to,transfer)`。`Lift{seconds_per_floor,stops}` は 16 bit の非負の階数・秒数。乗換時間は `uint32_t`。停止階の順序・重複は不問。最初の乗車は無料。

## 計算量

停止階の延べ個数を $S$、機数を $L$ として時間 $O((S+L)\log(S+L))$、空間 $O(S+L)$。

## なぜ正しいか

各停止位置に「その機に乗った状態」を置き、同じ機の隣り合う停止階を実時間で結ぶ。階ごとに共通の乗換点を置き、下車無料・再乗車有料で接続する。出発階の全乗車状態から一斉に探索すれば、初乗り分は課金されない。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/InterchangeElevatorTravelTime.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    using L=InterchangeElevatorTravelTime;
    std::vector<L::Lift> lifts{{2,{0,5}},{1,{5,12}}};
    assert(L::minimum(lifts,0,12,10)==27);
}
~~~
{% endraw %}
