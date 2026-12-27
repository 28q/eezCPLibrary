---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/graph/MaxFlow.hpp
    title: "\u6700\u5927\u6D41\u30FB\u6700\u5C0F\u30AB\u30C3\u30C8"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: daily/graph/MinimumCostDisjointPaths.hpp
    title: "\u6307\u5B9A\u672C\u6570\u306E\u8FBA\u7D20\u30FB\u5185\u90E8\u9802\u70B9\
      \u7D20\u30D1\u30B9\u306E\u6700\u5C0F\u8CBB\u7528 (MinimumCostDisjointPaths)"
  - icon: ':warning:'
    path: tests/daily_graph_games_and_forests.cpp
    title: tests/daily_graph_games_and_forests.cpp
  - icon: ':warning:'
    path: tests/daily_minimum_cost_disjoint_paths.cpp
    title: tests/daily_minimum_cost_disjoint_paths.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/graph/DisjointDirectedPaths.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/graph/DisjointDirectedPaths.hpp
  bundledCode: "#line 2 \"daily/graph/DisjointDirectedPaths.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/DisjointDirectedPaths.hpp.html\n\
    #line 2 \"daily/graph/MaxFlow.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/MaxFlow.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <limits>\n#include <queue>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\n\n// Dinic's\
    \ algorithm with an explicit DFS stack.\nclass MaxFlow {\n    struct Arc { int\
    \ to; long long cap; };\n    std::vector<std::vector<std::size_t>> adj_;\n   \
    \ std::vector<Arc> arcs_;\n\n    void check(int v) const {\n        if (v < 0\
    \ || static_cast<std::size_t>(v) >= adj_.size())\n            throw std::out_of_range(\"\
    max-flow vertex\");\n    }\n\npublic:\n    struct Edge { int from, to; long long\
    \ capacity, flow; };\n\n    explicit MaxFlow(int n) {\n        if (n < 0) throw\
    \ std::invalid_argument(\"negative graph size\");\n        adj_.resize(n);\n \
    \   }\n\n    std::size_t add_edge(int u, int v, long long cap) {\n        check(u);\
    \ check(v);\n        if (cap < 0) throw std::invalid_argument(\"negative capacity\"\
    );\n        const auto i = arcs_.size();\n        adj_[u].push_back(i); adj_[v].push_back(i\
    \ + 1);\n        arcs_.push_back({v, cap}); arcs_.push_back({u, 0});\n       \
    \ return i / 2;\n    }\n\n    std::size_t edge_count() const { return arcs_.size()\
    \ / 2; }\n    Edge edge(std::size_t i) const {\n        if (i >= edge_count())\
    \ throw std::out_of_range(\"max-flow edge\");\n        const auto &a = arcs_[2\
    \ * i], &b = arcs_[2 * i + 1];\n        return {b.to, a.to, a.cap + b.cap, b.cap};\n\
    \    }\n\n    // Returns the additional flow, up to limit, in the current residual\
    \ network.\n    long long flow(int s, int t, long long limit = std::numeric_limits<long\
    \ long>::max()) {\n        check(s); check(t);\n        if (s == t || limit <\
    \ 0) throw std::invalid_argument(\"invalid max-flow terminals or limit\");\n \
    \       std::vector<int> level(adj_.size());\n        std::vector<std::size_t>\
    \ next(adj_.size()), path;\n        std::vector<long long> cap;\n        long\
    \ long sent = 0;\n        while (sent < limit) {\n            std::fill(level.begin(),\
    \ level.end(), -1);\n            std::queue<int> q;\n            q.push(s); level[s]\
    \ = 0;\n            while (!q.empty()) {\n                const int u = q.front();\
    \ q.pop();\n                for (auto i : adj_[u]) {\n                    auto\
    \ [v, c] = arcs_[i];\n                    if (c > 0 && level[v] == -1) {\n   \
    \                     level[v] = level[u] + 1;\n                        q.push(v);\n\
    \                    }\n                }\n            }\n            if (level[t]\
    \ == -1) break;\n            std::fill(next.begin(), next.end(), 0);\n       \
    \     while (sent < limit) {\n                path.clear(); cap.clear(); cap.push_back(limit\
    \ - sent);\n                int u = s;\n                while (u != t) {\n   \
    \                 auto& p = next[u];\n                    while (p < adj_[u].size())\
    \ {\n                        auto [v, c] = arcs_[adj_[u][p]];\n              \
    \          if (c > 0 && level[v] == level[u] + 1) break;\n                   \
    \     ++p;\n                    }\n                    if (p == adj_[u].size())\
    \ {\n                        if (path.empty()) break;\n                      \
    \  u = arcs_[path.back() ^ 1].to;\n                        path.pop_back(); cap.pop_back();\n\
    \                        ++next[u];\n                    } else {\n          \
    \              auto i = adj_[u][p];\n                        path.push_back(i);\n\
    \                        cap.push_back(std::min(cap.back(), arcs_[i].cap));\n\
    \                        u = arcs_[i].to;\n                    }\n           \
    \     }\n                if (u != t) break;\n                const auto f = cap.back();\n\
    \                for (auto i : path) {\n                    arcs_[i].cap -= f;\n\
    \                    arcs_[i ^ 1].cap += f;\n                }\n             \
    \   sent += f;\n            }\n        }\n        return sent;\n    }\n\n    //\
    \ Source-side reachability in the current residual graph.\n    std::vector<bool>\
    \ min_cut(int s) const {\n        check(s);\n        std::vector<bool> reachable(adj_.size());\n\
    \        std::queue<int> q;\n        q.push(s); reachable[s] = true;\n       \
    \ while (!q.empty()) {\n            int u = q.front(); q.pop();\n            for\
    \ (auto i : adj_[u]) {\n                auto [v, c] = arcs_[i];\n            \
    \    if (c > 0 && !reachable[v]) {\n                    reachable[v] = true;\n\
    \                    q.push(v);\n                }\n            }\n        }\n\
    \        return reachable;\n    }\n};\n\n} // namespace eez::daily\n#line 6 \"\
    daily/graph/DisjointDirectedPaths.hpp\"\n#include <span>\n#line 8 \"daily/graph/DisjointDirectedPaths.hpp\"\
    \n#include <utility>\n#line 10 \"daily/graph/DisjointDirectedPaths.hpp\"\n\nnamespace\
    \ eez::daily {\nenum class PathDisjointness { edge, internal_vertex };\nstruct\
    \ DisjointPath { std::vector<int> vertices; std::vector<std::size_t> edge_ids;\
    \ };\nstruct DisjointPathCertificate {\n    std::vector<DisjointPath> paths;\n\
    \    std::vector<int> cut_vertices;\n    std::vector<std::size_t> cut_edges;\n\
    };\n\ninline DisjointPathCertificate maximum_disjoint_directed_paths(\n    int\
    \ n,std::span<const std::pair<int,int>> edges,int source,int target,\n    PathDisjointness\
    \ mode=PathDisjointness::edge) {\n    using Id=std::size_t;\n    if (n<0) throw\
    \ std::invalid_argument(\"negative disjoint graph size\");\n    auto check=[&](int\
    \ x) { if (x<0 || x>=n) throw std::out_of_range(\"disjoint path endpoint\"); };\n\
    \    check(source); check(target);\n    if (source==target) throw std::invalid_argument(\"\
    expected distinct terminals\");\n    const bool split=mode==PathDisjointness::internal_vertex;\n\
    \    if (split && n>std::numeric_limits<int>::max()/2) throw std::length_error(\"\
    split graph too large\");\n    auto in=[&](int v) { return split ? 2*v : v; };\n\
    \    auto out=[&](int v) { return split ? 2*v+1 : v; };\n    MaxFlow network(split\
    \ ? 2*n : n);\n    if (split) for (int v=0;v<n;++v) if (v!=source && v!=target)\
    \ network.add_edge(in(v),out(v),1);\n    const Id unused=std::numeric_limits<Id>::max();\n\
    \    std::vector<Id> flow_id(edges.size(),unused);\n    for (Id e=0;e<edges.size();++e)\
    \ {\n        const auto [u,v]=edges[e]; check(u); check(v);\n        if (u!=v\
    \ && v!=source && u!=target) flow_id[e]=network.add_edge(out(u),in(v),1);\n  \
    \  }\n    const auto value=network.flow(out(source),in(target));\n    const auto\
    \ side=network.min_cut(out(source));\n    DisjointPathCertificate result;\n  \
    \  if (split) for (int v=0;v<n;++v) if (v!=source && v!=target && side[in(v)]\
    \ && !side[out(v)])\n        result.cut_vertices.push_back(v);\n    std::vector<std::vector<Id>>\
    \ used(n);\n    for (Id e=0;e<edges.size();++e) if (flow_id[e]!=unused) {\n  \
    \      const auto [u,v]=edges[e];\n        if (side[out(u)] && !side[in(v)]) result.cut_edges.push_back(e);\n\
    \        if (network.edge(flow_id[e]).flow) used[u].push_back(e);\n    }\n   \
    \ std::vector<int> position(n,-1);\n    std::vector<int> path;\n    std::vector<Id>\
    \ path_edges;\n    for (long long k=0;k<value;++k) {\n        position[source]=0;\
    \ path.push_back(source);\n        while (path.back()!=target) {\n           \
    \ const int u=path.back();\n            const Id e=used[u].back(); used[u].pop_back();\n\
    \            const int v=edges[e].second;\n            if (position[v]<0) {\n\
    \                position[v]=static_cast<int>(path.size());\n                path.push_back(v);\
    \ path_edges.push_back(e);\n            } else {\n                while (path.back()!=v)\
    \ {\n                    position[path.back()]=-1;\n                    path.pop_back();\
    \ path_edges.pop_back();\n                }\n            }\n        }\n      \
    \  result.paths.push_back({path,path_edges});\n        for (int v:path) position[v]=-1;\n\
    \        path.clear(); path_edges.clear();\n    }\n    return result;\n}\n}  //\
    \ namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/DisjointDirectedPaths.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/graph/DisjointDirectedPaths.hpp.html\n\
    #include \"MaxFlow.hpp\"\n#include <cstddef>\n#include <limits>\n#include <span>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nenum class PathDisjointness { edge, internal_vertex };\nstruct DisjointPath\
    \ { std::vector<int> vertices; std::vector<std::size_t> edge_ids; };\nstruct DisjointPathCertificate\
    \ {\n    std::vector<DisjointPath> paths;\n    std::vector<int> cut_vertices;\n\
    \    std::vector<std::size_t> cut_edges;\n};\n\ninline DisjointPathCertificate\
    \ maximum_disjoint_directed_paths(\n    int n,std::span<const std::pair<int,int>>\
    \ edges,int source,int target,\n    PathDisjointness mode=PathDisjointness::edge)\
    \ {\n    using Id=std::size_t;\n    if (n<0) throw std::invalid_argument(\"negative\
    \ disjoint graph size\");\n    auto check=[&](int x) { if (x<0 || x>=n) throw\
    \ std::out_of_range(\"disjoint path endpoint\"); };\n    check(source); check(target);\n\
    \    if (source==target) throw std::invalid_argument(\"expected distinct terminals\"\
    );\n    const bool split=mode==PathDisjointness::internal_vertex;\n    if (split\
    \ && n>std::numeric_limits<int>::max()/2) throw std::length_error(\"split graph\
    \ too large\");\n    auto in=[&](int v) { return split ? 2*v : v; };\n    auto\
    \ out=[&](int v) { return split ? 2*v+1 : v; };\n    MaxFlow network(split ? 2*n\
    \ : n);\n    if (split) for (int v=0;v<n;++v) if (v!=source && v!=target) network.add_edge(in(v),out(v),1);\n\
    \    const Id unused=std::numeric_limits<Id>::max();\n    std::vector<Id> flow_id(edges.size(),unused);\n\
    \    for (Id e=0;e<edges.size();++e) {\n        const auto [u,v]=edges[e]; check(u);\
    \ check(v);\n        if (u!=v && v!=source && u!=target) flow_id[e]=network.add_edge(out(u),in(v),1);\n\
    \    }\n    const auto value=network.flow(out(source),in(target));\n    const\
    \ auto side=network.min_cut(out(source));\n    DisjointPathCertificate result;\n\
    \    if (split) for (int v=0;v<n;++v) if (v!=source && v!=target && side[in(v)]\
    \ && !side[out(v)])\n        result.cut_vertices.push_back(v);\n    std::vector<std::vector<Id>>\
    \ used(n);\n    for (Id e=0;e<edges.size();++e) if (flow_id[e]!=unused) {\n  \
    \      const auto [u,v]=edges[e];\n        if (side[out(u)] && !side[in(v)]) result.cut_edges.push_back(e);\n\
    \        if (network.edge(flow_id[e]).flow) used[u].push_back(e);\n    }\n   \
    \ std::vector<int> position(n,-1);\n    std::vector<int> path;\n    std::vector<Id>\
    \ path_edges;\n    for (long long k=0;k<value;++k) {\n        position[source]=0;\
    \ path.push_back(source);\n        while (path.back()!=target) {\n           \
    \ const int u=path.back();\n            const Id e=used[u].back(); used[u].pop_back();\n\
    \            const int v=edges[e].second;\n            if (position[v]<0) {\n\
    \                position[v]=static_cast<int>(path.size());\n                path.push_back(v);\
    \ path_edges.push_back(e);\n            } else {\n                while (path.back()!=v)\
    \ {\n                    position[path.back()]=-1;\n                    path.pop_back();\
    \ path_edges.pop_back();\n                }\n            }\n        }\n      \
    \  result.paths.push_back({path,path_edges});\n        for (int v:path) position[v]=-1;\n\
    \        path.clear(); path_edges.clear();\n    }\n    return result;\n}\n}  //\
    \ namespace eez::daily\n"
  dependsOn:
  - daily/graph/MaxFlow.hpp
  isVerificationFile: false
  path: daily/graph/DisjointDirectedPaths.hpp
  requiredBy:
  - tests/daily_minimum_cost_disjoint_paths.cpp
  - tests/daily_graph_games_and_forests.cpp
  - daily/graph/MinimumCostDisjointPaths.hpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/graph/DisjointDirectedPaths.hpp
layout: document
title: "\u8FBA\u7D20\u30FB\u5185\u90E8\u9802\u70B9\u7D20\u306A\u6709\u5411\u30D1\u30B9\
  \u306E\u6700\u5927\u96C6\u5408"
---

有向多重グラフと異なる二つの端点に対し、始点から終点への互いに辺素または内部頂点素なパスを最大本数求める。

頂点と辺番号は 0 始まり。平行辺は別の辺として扱い、各パスは単純。自己ループ・始点に入る辺・終点から出る辺は端点を検査した上で候補から除く。内部頂点素の定義だけでは同じ直通辺を重ねても内部頂点を共有しないが、
ここでは各入力辺は高々一度使用する。異なる平行直通辺はそれぞれ独立したパスになる。

## 問題例

同じ道路や中継地点を共用しない配送経路を最大本数求め、全経路を止める最小資源の集合も求める。

## API

`maximum_disjoint_directed_paths(n, edges, source, target, mode)`。既定の `PathDisjointness::edge` では辺素、`internal_vertex` では内部頂点素を求める。
- `paths`: 各パスの `vertices` と入力辺番号 `edge_ids`。
- `cut_vertices, cut_edges`: 両方の列を合わせると、全経路を遮断する最小資源カット。要素数の合計はパス本数に等しい。
  辺素モードでは辺だけを返す。内部頂点素モードでは始点・終点を除く頂点と辺を混ぜて返せる。
  直通辺は内部頂点を持たないので、カットに辺として必ず入る。ほかの辺が返ることもある。
- 経路がなければパスもカットも空。範囲外の始点・終点・入力辺端点は `std::out_of_range`。頂点数が負、または始点と終点が同じなら `std::invalid_argument`。内部頂点素モードでは分割後の頂点数が `INT_MAX` 以下であること。

## 計算量

時間 $O(N^2(N+M))$（Dinic 法の一般上界）、領域 $O(N+M)$。単位容量で最大流を解き、正の流量の辺を単純パスに分解する。カットと証拠パスの抽出は合計 $O(N+M)$（各使用辺は高々一度たどり、復元したパスの総辺数も $M$ 以下）。内部頂点に容量を持たせる場合は頂点を入出力に分割する。

```cpp
#include "daily/graph/DisjointDirectedPaths.hpp"
int main() {
    std::vector<std::pair<int,int>> e={ {0,1},{1,2},{0,2} };
    auto a=eez::daily::maximum_disjoint_directed_paths(3,e,0,2);
    return !(a.paths.size()==2 && a.cut_edges.size()==2);
}
```
