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
    path: tests/sequence_transport/batch2_05.cpp
    title: tests/sequence_transport/batch2_05.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_05.cpp
    title: tests/sequence_transport/official2_05.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SharedCommuteShortcut.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SharedCommuteShortcut.hpp
  bundledCode: "#line 2 \"daily/algorithm/SharedCommuteShortcut.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/SharedCommuteShortcut.hpp.html\n\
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
    \ namespace eez::daily\n#line 5 \"daily/algorithm/SharedCommuteShortcut.hpp\"\n\
    #include <numeric>\n#line 7 \"daily/algorithm/SharedCommuteShortcut.hpp\"\n\n\
    namespace eez::daily {\nstruct CommuteRoad{int u,v;std::uint32_t length;};\ninline\
    \ std::pair<std::uint64_t,int> shared_commute_shortcut(std::span<const std::uint32_t>demand,std::span<const\
    \ CommuteRoad>roads,int home,std::uint32_t time){\n    using namespace transport_detail;int\
    \ n=size(demand.size());check(home>=0&&home<n);WeightedDigraph g(n);\n    for(auto\
    \ [u,v,w]:roads){check(u>=0&&u<n&&v>=0&&v<n&&w>0);g[u].push_back({v,w});g[v].push_back({u,w});}\n\
    \    auto d=dijkstra(g,home).dist;std::vector<int> order;std::vector<U> mass(demand.begin(),demand.end());\n\
    \    for(int i=0;i<n;++i){check(d[i]||!demand[i]);if(d[i])order.push_back(i);}\n\
    \    std::sort(order.begin(),order.end(),[&](int a,int b){return *d[a]>*d[b];});std::pair<U,int>ans{0,0};\n\
    \    for(int u:order){if(U(*d[u])>time){U cut=U(*d[u])-time;if(mass[u]>std::numeric_limits<U>::max()/cut)throw\
    \ std::overflow_error(\"commute savings\");\n            U value=mass[u]*cut;if(value>ans.first||(value==ans.first&&u<ans.second))ans={value,u};}\n\
    \        if(u==home)continue;\n        int parent=n;for(auto [v,w]:g[u])if(d[v]&&*d[u]-w==*d[v])parent=std::min(parent,v);\n\
    \        mass[parent]+=mass[u];}\n    return ans;\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SharedCommuteShortcut.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/SharedCommuteShortcut.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include \"../graph/ShortestPath.hpp\"\n\
    #include <numeric>\n#include <utility>\n\nnamespace eez::daily {\nstruct CommuteRoad{int\
    \ u,v;std::uint32_t length;};\ninline std::pair<std::uint64_t,int> shared_commute_shortcut(std::span<const\
    \ std::uint32_t>demand,std::span<const CommuteRoad>roads,int home,std::uint32_t\
    \ time){\n    using namespace transport_detail;int n=size(demand.size());check(home>=0&&home<n);WeightedDigraph\
    \ g(n);\n    for(auto [u,v,w]:roads){check(u>=0&&u<n&&v>=0&&v<n&&w>0);g[u].push_back({v,w});g[v].push_back({u,w});}\n\
    \    auto d=dijkstra(g,home).dist;std::vector<int> order;std::vector<U> mass(demand.begin(),demand.end());\n\
    \    for(int i=0;i<n;++i){check(d[i]||!demand[i]);if(d[i])order.push_back(i);}\n\
    \    std::sort(order.begin(),order.end(),[&](int a,int b){return *d[a]>*d[b];});std::pair<U,int>ans{0,0};\n\
    \    for(int u:order){if(U(*d[u])>time){U cut=U(*d[u])-time;if(mass[u]>std::numeric_limits<U>::max()/cut)throw\
    \ std::overflow_error(\"commute savings\");\n            U value=mass[u]*cut;if(value>ans.first||(value==ans.first&&u<ans.second))ans={value,u};}\n\
    \        if(u==home)continue;\n        int parent=n;for(auto [v,w]:g[u])if(d[v]&&*d[u]-w==*d[v])parent=std::min(parent,v);\n\
    \        mass[parent]+=mass[u];}\n    return ans;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  - daily/graph/ShortestPath.hpp
  isVerificationFile: false
  path: daily/algorithm/SharedCommuteShortcut.hpp
  requiredBy:
  - tests/sequence_transport/official2_05.cpp
  - tests/sequence_transport/batch2_05.cpp
  timestamp: '2026-12-27 02:25:53+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SharedCommuteShortcut.hpp
layout: document
title: "\u56FA\u5B9A\u6700\u77ED\u8DEF\u6728\u306E\u4E00\u9802\u70B9\u304B\u3089\u7D42\
  \u70B9\u3078\u306E\u77ED\u7D61\u3067\u7DCF\u8DDD\u96E2\u3092\u6700\u5C0F\u5316"
---

## 問題

正重み無向網で各人が同距離なら最小番号の次駅を選んで終点へ向かう。任意一点から一定時間で終点に短絡するとき全員の節約時間を最大化。

## API

`shared_commute_shortcut(demand,roads,home,time)` は `(最大総時短,同率最小の都市番号)`。`CommuteRoad{u,v,length}` の長さは正、人数・近道時間は `uint32_t`。需要がある都市が本来帰宅不能なら `invalid_argument`。積のオーバーフローは `overflow_error`。

## 計算量

時間 $O((N+M)\log (N+M))$、空間 $O(N+M)$。

## なぜ正しいか

最短距離を終点から計算し、各頂点から距離を正確に使い切る隣駅のうち最小番号を親とする。距離は親方向に必ず減少するので、降順に人を親へ加算すれば各設置候補を通る人数になる。節約はその人数と正の短縮幅の積。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/SharedCommuteShortcut.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t>p{0,2,3};std::vector<CommuteRoad>e{{0,1,4},{1,2,1}};
    assert(shared_commute_shortcut(p,e,0,1).first==15);
}
~~~
{% endraw %}
