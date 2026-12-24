---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  - icon: ':heavy_check_mark:'
    path: daily/graph/BipartiteMatching.hpp
    title: "\u4E8C\u90E8\u6700\u5927\u30DE\u30C3\u30C1\u30F3\u30B0\u30FB\u6700\u5C0F\
      \u9802\u70B9\u88AB\u8986"
  - icon: ':warning:'
    path: daily/graph/DAGPathCover.hpp
    title: "DAG \u306E\u6700\u5C0F\u9802\u70B9\u7D20\u30D1\u30B9\u88AB\u8986"
  - icon: ':heavy_check_mark:'
    path: daily/graph/TopologicalSort.hpp
    title: "\u30C8\u30DD\u30ED\u30B8\u30AB\u30EB\u9806\u5E8F\u3068\u6709\u5411\u9589\
      \u8DEF"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch05.cpp
    title: tests/sequence_transport/batch05.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/TaxiFleetChains.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TaxiFleetChains.hpp
  bundledCode: "#line 2 \"daily/algorithm/TaxiFleetChains.hpp\"\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TaxiFleetChains.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/TaxiFleetChains.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 2 \"daily/graph/DAGPathCover.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/graph/DAGPathCover.hpp.html\n#line\
    \ 2 \"daily/graph/BipartiteMatching.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/BipartiteMatching.hpp.html\n\
    \n#line 5 \"daily/graph/BipartiteMatching.hpp\"\n#include <cstddef>\n#line 9 \"\
    daily/graph/BipartiteMatching.hpp\"\n#include <utility>\n#line 11 \"daily/graph/BipartiteMatching.hpp\"\
    \n\nnamespace eez::daily {\n\nstruct BipartiteMatching {\n    // Edge ID at each\
    \ vertex, or -1 if it is unmatched.\n    std::vector<int> left_edge, right_edge;\n\
    \    std::vector<int> edge_ids, left_cover, right_cover;\n};\n\ninline BipartiteMatching\
    \ bipartite_matching(\n    int nl,int nr,std::span<const std::pair<int,int>> edges)\
    \ {\n    constexpr int inf=std::numeric_limits<int>::max();\n    if(nl<0 || nr<0)\
    \ throw std::invalid_argument(\"negative bipartite size\");\n    if (nl==inf ||\
    \ edges.size()>std::size_t(inf))\n        throw std::length_error(\"bipartite\
    \ graph too large\");\n    std::vector<std::vector<int>> adj(nl);\n    for(int\
    \ id=0;id<int(edges.size());++id) {\n        auto [u,v]=edges[id];\n        if(u<0\
    \ || u>=nl || v<0 || v>=nr)\n            throw std::out_of_range(\"invalid bipartite\
    \ endpoint\");\n        adj[u].push_back(id);\n    }\n\n    std::vector<int> left(nl,-1),right(nr,-1),dist(nl),queue,stack,path;\n\
    \    std::vector<std::size_t> cursor(nl);\n    // Hopcroft-Karp; find the shortest\
    \ augmenting length in left-vertex layers.\n    for (;;) {\n        std::fill(dist.begin(),dist.end(),inf);\n\
    \        queue.clear();\n        for(int u=0;u<nl;++u) if(left[u]==-1) {dist[u]=0;queue.push_back(u);}\n\
    \        int limit=inf;\n        for(std::size_t i=0;i<queue.size();++i) {\n \
    \           int u=queue[i];\n            if(dist[u]>=limit) break;\n         \
    \   for(int id:adj[u]) {\n                int other=right[edges[id].second];\n\
    \                if(other==-1) limit=dist[u]+1;\n                else {\n    \
    \                int w=edges[other].first;\n                    if(dist[w]==inf)\
    \ {dist[w]=dist[u]+1;queue.push_back(w);}\n                }\n            }\n\
    \        }\n        if(limit==inf) break;\n        std::fill(cursor.begin(),cursor.end(),0);\n\
    \        for(int start=0;start<nl;++start) if(left[start]==-1 && dist[start]==0)\
    \ {\n            stack.clear(); path.clear(); stack.push_back(start);\n      \
    \      while(!stack.empty()) {\n                int u=stack.back();\n        \
    \        if(cursor[u]==adj[u].size()) {\n                    dist[u]=inf;\n  \
    \                  stack.pop_back();\n                    if(!path.empty()) path.pop_back();\n\
    \                    continue;\n                }\n                int id=adj[u][cursor[u]++],\
    \ other=right[edges[id].second];\n                if(other==-1) {\n          \
    \          if(dist[u]+1!=limit) continue;\n                    path.push_back(id);\n\
    \                    for(int e:path) {\n                        auto [a,b]=edges[e];\n\
    \                        left[a]=right[b]=e;\n                    }\n        \
    \            break;\n                }\n                const int w=edges[other].first;\n\
    \                if(dist[u]+1<limit && dist[w]==dist[u]+1) {\n               \
    \     path.push_back(id);\n                    stack.push_back(w);\n         \
    \       }\n            }\n        }\n    }\n\n    // From free left vertices,\
    \ traverse unmatched L->R and matched R->L arcs.\n    std::vector<bool> reach_l(nl),\
    \ reach_r(nr);\n    queue.clear();\n    for (int u=0;u<nl;++u) if (left[u]==-1)\
    \ {\n        reach_l[u]=true;\n        queue.push_back(u);\n    }\n    for (std::size_t\
    \ i=0;i<queue.size();++i) {\n        int u=queue[i];\n        for (int e:adj[u])\
    \ {\n            int v=edges[e].second;\n            if (e==left[u] || reach_r[v])\
    \ continue;\n            reach_r[v]=true;\n            if (right[v]!=-1) {\n \
    \               int w=edges[right[v]].first;\n                if (!reach_l[w])\
    \ { reach_l[w]=true; queue.push_back(w); }\n            }\n        }\n    }\n\
    \    BipartiteMatching result{std::move(left), std::move(right), {}, {}, {}};\n\
    \    for (int u=0;u<nl;++u) {\n        if (result.left_edge[u]!=-1) result.edge_ids.push_back(result.left_edge[u]);\n\
    \        if (!reach_l[u]) result.left_cover.push_back(u);\n    }\n    for (int\
    \ v=0;v<nr;++v) if (reach_r[v]) result.right_cover.push_back(v);\n    return result;\n\
    }\n\n} // namespace eez::daily\n#line 2 \"daily/graph/TopologicalSort.hpp\"\n\
    // https://28q.github.io/eezCPLibrary/daily/graph/TopologicalSort.hpp.html\n#line\
    \ 5 \"daily/graph/TopologicalSort.hpp\"\n#include <functional>\n#include <queue>\n\
    #line 8 \"daily/graph/TopologicalSort.hpp\"\n\nnamespace eez::daily {\nstruct\
    \ TopologicalOrder {\n    std::vector<int> order, cycle; // cycle omits the repeated\
    \ closing vertex\n    bool unique; // false if the graph is cyclic\n    bool acyclic()\
    \ const { return cycle.empty(); }\n};\n\ninline TopologicalOrder topological_sort(const\
    \ std::vector<std::vector<int>>& g,\n                                        \
    \ bool lexicographic = false) {\n    int n = static_cast<int>(g.size());\n   \
    \ std::vector<std::size_t> deg(n);\n    for (const auto& row : g) for (int v :\
    \ row) ++deg.at(v);\n    TopologicalOrder r{ {}, {}, true };\n    auto kahn =\
    \ [&](auto& q, auto top) {\n        for (int v = 0; v < n; ++v) if (!deg[v]) q.push(v);\n\
    \        while (!q.empty()) {\n            r.unique &= q.size() == 1;\n      \
    \      int v = top(q); q.pop(); r.order.push_back(v);\n            for (int w\
    \ : g[v]) if (!--deg[w]) q.push(w);\n        }\n    };\n    if (lexicographic)\
    \ {\n        std::priority_queue<int,std::vector<int>,std::greater<int>> q;\n\
    \        kahn(q, [](auto& h){return h.top();});\n    } else {\n        std::queue<int>\
    \ q;\n        kahn(q, [](auto& h){return h.front();});\n    }\n    if (static_cast<int>(r.order.size())\
    \ != n) {\n        r.unique = false;\n        // Every remaining vertex has a\
    \ remaining predecessor. Follow them to a cycle.\n        std::vector<int> pred(n,\
    \ -1), seen(n, -1);\n        int v = -1;\n        for (int u = 0; u < n; ++u)\
    \ if (deg[u]) {\n            v = u;\n            for (int w : g[u]) if (deg[w])\
    \ pred[w] = u;\n        }\n        while (seen[v] < 0) {\n            seen[v]\
    \ = static_cast<int>(r.cycle.size());\n            r.cycle.push_back(v); v = pred[v];\n\
    \        }\n        r.cycle.erase(r.cycle.begin(), r.cycle.begin()+seen[v]);\n\
    \        std::reverse(r.cycle.begin(), r.cycle.end());\n    }\n    return r;\n\
    }\n} // namespace eez::daily\n#line 9 \"daily/graph/DAGPathCover.hpp\"\n\nnamespace\
    \ eez::daily {\n\nstruct DAGPathCover {\n    std::vector<std::vector<int>> paths;\n\
    \    std::vector<int> path_of;\n    // Chosen outgoing edge ID at each vertex,\
    \ or -1 at path ends.\n    std::vector<int> next_edge;\n};\n\ninline DAGPathCover\
    \ minimum_dag_path_cover(int n,std::span<const std::pair<int,int>> edges) {\n\
    \    if (n<0) throw std::invalid_argument(\"negative DAG size\");\n    std::vector<std::vector<int>>\
    \ g(n);\n    for (auto [u,v]:edges) {\n        if (u<0 || u>=n || v<0 || v>=n)\
    \ throw std::out_of_range(\"path cover vertex\");\n        g[u].push_back(v);\n\
    \    }\n    if (!topological_sort(g).acyclic()) throw std::invalid_argument(\"\
    path cover input is not a DAG\");\n    auto m=bipartite_matching(n,n,edges);\n\
    \    DAGPathCover result{{},std::vector<int>(n),std::move(m.left_edge)};\n   \
    \ for (int u=0;u<n;++u) if (m.right_edge[u]==-1) {\n        auto c=int(result.paths.size());\n\
    \        auto& path=result.paths.emplace_back();\n        for (int v=u;v!=-1;)\
    \ {\n            path.push_back(v); result.path_of[v]=c;\n            int e=result.next_edge[v];\n\
    \            v=e==-1 ? -1:edges[e].second;\n        }\n    }\n    return result;\n\
    }\n\n} // namespace eez::daily\n#line 6 \"daily/algorithm/TaxiFleetChains.hpp\"\
    \nnamespace eez::daily {\nstruct TaxiAppointment {\n    std::int32_t begin, end,\
    \ pick_x, pick_y, drop_x, drop_y;\n};\n// Bookings are fixed in time. Between\
    \ one drop and the next pickup a taxi travels at unit Manhattan\n// speed.\ninline\
    \ std::vector<std::vector<int>> taxi_fleet_chains(std::span<const TaxiAppointment>\
    \ rides) {\n    using I = std::int64_t;\n    using namespace transport_detail;\n\
    \    int n = size(rides.size());\n    std::vector<std::pair<int, int>> edges;\n\
    \    auto d = [](I a, I b) { return std::max(a - b, b - a); };\n    for (int i\
    \ = 0; i < n; ++i) {\n        auto r = rides[i];\n        check(r.begin < r.end\
    \ && d(r.pick_x, r.drop_x) + d(r.pick_y, r.drop_y) <= I(r.end) - r.begin);\n \
    \       for (int j = 0; j < n; ++j) {\n            auto s = rides[j];\n      \
    \      if (I(r.end) + d(r.drop_x, s.pick_x) + d(r.drop_y, s.pick_y) <= s.begin)\n\
    \                edges.emplace_back(i, j);\n        }\n    }\n    size(edges.size());\n\
    \    return minimum_dag_path_cover(n, edges).paths;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TaxiFleetChains.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/TaxiFleetChains.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include \"../graph/DAGPathCover.hpp\"\n\
    namespace eez::daily {\nstruct TaxiAppointment {\n    std::int32_t begin, end,\
    \ pick_x, pick_y, drop_x, drop_y;\n};\n// Bookings are fixed in time. Between\
    \ one drop and the next pickup a taxi travels at unit Manhattan\n// speed.\ninline\
    \ std::vector<std::vector<int>> taxi_fleet_chains(std::span<const TaxiAppointment>\
    \ rides) {\n    using I = std::int64_t;\n    using namespace transport_detail;\n\
    \    int n = size(rides.size());\n    std::vector<std::pair<int, int>> edges;\n\
    \    auto d = [](I a, I b) { return std::max(a - b, b - a); };\n    for (int i\
    \ = 0; i < n; ++i) {\n        auto r = rides[i];\n        check(r.begin < r.end\
    \ && d(r.pick_x, r.drop_x) + d(r.pick_y, r.drop_y) <= I(r.end) - r.begin);\n \
    \       for (int j = 0; j < n; ++j) {\n            auto s = rides[j];\n      \
    \      if (I(r.end) + d(r.drop_x, s.pick_x) + d(r.drop_y, s.pick_y) <= s.begin)\n\
    \                edges.emplace_back(i, j);\n        }\n    }\n    size(edges.size());\n\
    \    return minimum_dag_path_cover(n, edges).paths;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  - daily/graph/DAGPathCover.hpp
  - daily/graph/BipartiteMatching.hpp
  - daily/graph/TopologicalSort.hpp
  isVerificationFile: false
  path: daily/algorithm/TaxiFleetChains.hpp
  requiredBy:
  - tests/sequence_transport/batch05.cpp
  timestamp: '2026-12-25 02:14:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/TaxiFleetChains.hpp
layout: document
title: "\u4E88\u7D04\u6E08\u307F\u306E\u4E57\u964D\u3092\u62C5\u5F53\u3059\u308B\u6700\
  \u5C11\u30BF\u30AF\u30B7\u30FC\u53F0\u6570\u3092\u6C42\u3081\u308B"
---

## 問題

各予約の開始・終了時刻と乗降位置が与えられる。予約間をマンハッタン距離だけ空車走行するとき、全予約をこなす最少台数と各車の担当順を求める。

## API

`taxi_fleet_chains(rides)` は最少台数分の予約番号列を返す。

予約は正時間で、乗降点間を指定時間内に移動できること。初回は任意の場所から開始できる。前件の終了＋空車移動時間が次件開始と等しければ乗り継いでよい。

## 計算量

$N$ は予約数、$E$ は接続可能な順序対数。 時間 $O(N^2+E\sqrt N)$、領域 $O(N+E)$。

## なぜ正しいか

終了後、次の開始場所に間に合う予約対だけを辺にすると、予約時間が正なのでDAGになる。1車の仕事列がDAG上の1本の道になり、全予約をちょうど1度担当する最少台数は最小パス被覆に等しい。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/TaxiFleetChains.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<TaxiAppointment> jobs{ {0,2,0,0,1,0},{3,5,2,0,3,0}};
    auto s=taxi_fleet_chains(jobs);assert(s.size()==1 && s[0].size()==2);
}
~~~
{% endraw %}
