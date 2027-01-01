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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/TransitTransferStationMedian.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TransitTransferStationMedian.hpp
  bundledCode: "#line 2 \"daily/algorithm/TransitTransferStationMedian.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/TransitTransferStationMedian.hpp.html\n\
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
    \ namespace eez::daily\n#line 5 \"daily/algorithm/TransitTransferStationMedian.hpp\"\
    \n\nnamespace eez::daily {\nstruct TransitTransferStationMedian {\n    struct\
    \ Result{int station;std::int64_t sum;};\n    static std::optional<Result> best(int\
    \ n,const std::vector<std::vector<int>>& lines){\n        using transport_detail::check;check(n>=0);\n\
    \        std::vector<std::vector<int>> g(n);std::vector<int> last(n,-1),count(n),hub;\n\
    \        for(int i=0,k=transport_detail::size(lines.size());i<k;++i){\n      \
    \      int p=-1;\n            for(int x:lines[i]){check(x>=0&&x<n);if(last[x]!=i){last[x]=i;++count[x];}\n\
    \                if(p!=-1){g[p].push_back(x);g[x].push_back(p);}p=x;}\n      \
    \  }\n        for(int i=0;i<n;++i) if(count[i]>=2)hub.push_back(i);\n        std::optional<Result>\
    \ r;\n        for(int h:hub){\n            auto d=bfs(g,h);std::int64_t sum=0;\n\
    \            for(int j:hub){if(!d.dist[j])return std::nullopt;sum+=*d.dist[j];}\n\
    \            if(!r||sum<r->sum)r=Result{h,sum};\n        }\n        return r;\n\
    \    }\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TransitTransferStationMedian.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/TransitTransferStationMedian.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include \"../graph/ShortestPath.hpp\"\n\
    \nnamespace eez::daily {\nstruct TransitTransferStationMedian {\n    struct Result{int\
    \ station;std::int64_t sum;};\n    static std::optional<Result> best(int n,const\
    \ std::vector<std::vector<int>>& lines){\n        using transport_detail::check;check(n>=0);\n\
    \        std::vector<std::vector<int>> g(n);std::vector<int> last(n,-1),count(n),hub;\n\
    \        for(int i=0,k=transport_detail::size(lines.size());i<k;++i){\n      \
    \      int p=-1;\n            for(int x:lines[i]){check(x>=0&&x<n);if(last[x]!=i){last[x]=i;++count[x];}\n\
    \                if(p!=-1){g[p].push_back(x);g[x].push_back(p);}p=x;}\n      \
    \  }\n        for(int i=0;i<n;++i) if(count[i]>=2)hub.push_back(i);\n        std::optional<Result>\
    \ r;\n        for(int h:hub){\n            auto d=bfs(g,h);std::int64_t sum=0;\n\
    \            for(int j:hub){if(!d.dist[j])return std::nullopt;sum+=*d.dist[j];}\n\
    \            if(!r||sum<r->sum)r=Result{h,sum};\n        }\n        return r;\n\
    \    }\n};\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  - daily/graph/ShortestPath.hpp
  isVerificationFile: false
  path: daily/algorithm/TransitTransferStationMedian.hpp
  requiredBy:
  - tests/sequence_transport/official2_40.cpp
  - tests/sequence_transport/batch2_40.cpp
  timestamp: '2026-12-28 17:56:05+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/TransitTransferStationMedian.hpp
layout: document
title: "\u6307\u5B9A\u9802\u70B9\u90E8\u5206\u96C6\u5408\u5185\u306E\u8DDD\u96E2\u548C\
  \u6700\u5C0F\u306E\u9802\u70B9\uFF08\u30B0\u30E9\u30D5\u30E1\u30C7\u30A3\u30A2\u30F3\
  \uFF09"
---

## 問題

順に並んだ駅番号で複数の路線が与えられる。二路線以上が通る乗換駅の中から、他の全乗換駅までの最短の駅間移動回数の和が最小の駅を求める。

## API

`best(n, lines)`。駅は 0 始まり。各路線は停車順の駅番号列で、隣り合う駅間を双方向に移動できる。二路線以上に現れる重要駅同士が全て到達可能なら `Result{station,sum}`、候補なし・到達不能なら `nullopt`。同率は小さい駅番号。

## 計算量

停車駅の延べ数 $S$、重要駅数 $H$ に対し時間 $O((H+1)(N+S))$、空間 $O(N+S)$。

## なぜ正しいか

路線間の重複は路線番号ごと一度だけ数える。重要駅を始点にした幅優先探索で、途中に普通駅を挟んでも正しい最短距離を得る。重要駅に限った距離の総和で比較する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/TransitTransferStationMedian.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    using T=TransitTransferStationMedian;
    auto r=T::best(4,{{0,2,1},{1,3,0}});
    assert(r && r->station==0 && r->sum==2);
}
~~~
{% endraw %}
