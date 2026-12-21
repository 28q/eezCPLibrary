---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/tree/TreeDiameter.hpp
    title: "\u6728\u306E\u76F4\u5F84\u30FB\u5404\u9802\u70B9\u306E\u6700\u9060\u8DDD\
      \u96E2"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_graph_resilience_and_cover.cpp
    title: tests/daily_graph_resilience_and_cover.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/tree/TreeDiameterPartition.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/tree/TreeDiameterPartition.hpp
  bundledCode: "#line 2 \"daily/tree/TreeDiameterPartition.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/tree/TreeDiameterPartition.hpp.html\n\
    #line 2 \"daily/tree/TreeDiameter.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/tree/TreeDiameter.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <limits>\n#include <span>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\nstruct TreeLengthEdge { int u, v; std::int64_t length = 1; };\nstruct TreeDiameter\
    \ {\n    std::int64_t length = 0, radius = 0;\n    std::vector<int> path, centers;\n\
    \    std::vector<std::int64_t> eccentricity;\n};\n\n// Nonnegative lengths. A\
    \ zero-edge path is allowed; centers are vertices.\ninline TreeDiameter tree_diameter(int\
    \ n, std::span<const TreeLengthEdge> edges) {\n    if (n < 0 || edges.size() !=\
    \ (n ? std::size_t(n - 1) : 0))\n        throw std::invalid_argument(\"expected\
    \ a tree\");\n    if (!n) return {};\n    std::vector<std::vector<std::pair<int,\
    \ std::int64_t>>> adj(n);\n    for (auto [u, v, w] : edges) {\n        if (u <\
    \ 0 || u >= n || v < 0 || v >= n) throw std::out_of_range(\"tree endpoint\");\n\
    \        if (w < 0) throw std::invalid_argument(\"negative tree length\");\n \
    \       adj[u].push_back({v, w}); adj[v].push_back({u, w});\n    }\n    std::vector<int>\
    \ parent(n), order;\n    auto sweep = [&](int s, std::vector<std::int64_t>& d)\
    \ {\n        std::fill(parent.begin(), parent.end(), -2);\n        parent[s] =\
    \ -1; d[s] = 0; order.assign(1, s);\n        int far = s;\n        for (std::size_t\
    \ i = 0; i < order.size(); ++i) {\n            int u = order[i];\n           \
    \ if (d[u] > d[far]) far = u;\n            for (auto [v, w] : adj[u]) if (parent[v]\
    \ == -2) {\n                if (d[u] > std::numeric_limits<std::int64_t>::max()\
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
    \    return ans;\n}\n\n} // namespace eez::daily\n#line 5 \"daily/tree/TreeDiameterPartition.hpp\"\
    \n#include <cstddef>\n#line 11 \"daily/tree/TreeDiameterPartition.hpp\"\n\nnamespace\
    \ eez::daily {\n\nstruct DiameterPartition { int components; std::vector<std::size_t>\
    \ cut_edges; std::vector<int> component; };\n\n// Minimize the number of cuts\
    \ subject to the bound in each remaining component.\ninline DiameterPartition\
    \ partition_tree_diameter(\n    int n,std::span<const TreeLengthEdge> edges,std::int64_t\
    \ max_diameter) {\n    using Id=std::size_t;\n    using W=std::int64_t;\n    if\
    \ (n<0 || max_diameter<0) throw std::invalid_argument(\"negative diameter partition\
    \ parameter\");\n    std::vector<std::vector<Id>> adj(n);\n    for (Id i=0;i<edges.size();++i)\
    \ {\n        auto [u,v,w]=edges[i];\n        if (u<0 || u>=n || v<0 || v>=n) throw\
    \ std::out_of_range(\"diameter partition vertex\");\n        if (w<0) throw std::invalid_argument(\"\
    negative diameter edge length\");\n        adj[u].push_back(i); adj[v].push_back(i);\n\
    \    }\n    std::vector<int> parent(n,-2),order;\n    std::vector<Id> incoming(n,edges.size());\n\
    \    for (int r=0;r<n;++r) if (parent[r]==-2) {\n        auto start=order.size();\n\
    \        parent[r]=-1; order.push_back(r);\n        for (Id j=start;j<order.size();++j)\
    \ {\n            const int u=order[j];\n            for (Id e:adj[u]) if (e!=incoming[u])\
    \ {\n                const auto& edge=edges[e];\n                const int v=edge.u==u\
    \ ? edge.v : edge.u;\n                if (parent[v]!=-2) throw std::invalid_argument(\"\
    diameter partition requires forest\");\n                parent[v]=u; incoming[v]=e;\
    \ order.push_back(v);\n            }\n        }\n    }\n    std::vector<W> depth(n);\n\
    \    std::vector<bool> cut(edges.size());\n    std::vector<std::pair<W,Id>> branches;\n\
    \    for (Id i=order.size();i-->0;) {\n        const int u=order[i];\n       \
    \ branches.clear();\n        for (Id e:adj[u]) if (e!=incoming[u]) {\n       \
    \     const auto [a,b,w]=edges[e];\n            const int v=a==u ? b : a;\n  \
    \          if (w>max_diameter-depth[v]) cut[e]=true;\n            else branches.emplace_back(w+depth[v],e);\n\
    \        }\n        std::sort(branches.begin(),branches.end());\n        while\
    \ (branches.size()>=2 && branches.back().first>max_diameter-branches[branches.size()-2].first)\
    \ {\n            cut[branches.back().second]=true; branches.pop_back();\n    \
    \    }\n        if (!branches.empty()) depth[u]=branches.back().first;\n    }\n\
    \    DiameterPartition result{0,{},std::vector<int>(n)};\n    for (int u:order)\n\
    \        result.component[u]=parent[u]==-1 || cut[incoming[u]] ? result.components++\
    \ : result.component[parent[u]];\n    for (Id e=0;e<edges.size();++e) if (cut[e])\
    \ result.cut_edges.push_back(e);\n    return result;\n}\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/tree/TreeDiameterPartition.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/tree/TreeDiameterPartition.hpp.html\n\
    #include \"TreeDiameter.hpp\"\n#include <algorithm>\n#include <cstddef>\n#include\
    \ <cstdint>\n#include <span>\n#include <stdexcept>\n#include <utility>\n#include\
    \ <vector>\n\nnamespace eez::daily {\n\nstruct DiameterPartition { int components;\
    \ std::vector<std::size_t> cut_edges; std::vector<int> component; };\n\n// Minimize\
    \ the number of cuts subject to the bound in each remaining component.\ninline\
    \ DiameterPartition partition_tree_diameter(\n    int n,std::span<const TreeLengthEdge>\
    \ edges,std::int64_t max_diameter) {\n    using Id=std::size_t;\n    using W=std::int64_t;\n\
    \    if (n<0 || max_diameter<0) throw std::invalid_argument(\"negative diameter\
    \ partition parameter\");\n    std::vector<std::vector<Id>> adj(n);\n    for (Id\
    \ i=0;i<edges.size();++i) {\n        auto [u,v,w]=edges[i];\n        if (u<0 ||\
    \ u>=n || v<0 || v>=n) throw std::out_of_range(\"diameter partition vertex\");\n\
    \        if (w<0) throw std::invalid_argument(\"negative diameter edge length\"\
    );\n        adj[u].push_back(i); adj[v].push_back(i);\n    }\n    std::vector<int>\
    \ parent(n,-2),order;\n    std::vector<Id> incoming(n,edges.size());\n    for\
    \ (int r=0;r<n;++r) if (parent[r]==-2) {\n        auto start=order.size();\n \
    \       parent[r]=-1; order.push_back(r);\n        for (Id j=start;j<order.size();++j)\
    \ {\n            const int u=order[j];\n            for (Id e:adj[u]) if (e!=incoming[u])\
    \ {\n                const auto& edge=edges[e];\n                const int v=edge.u==u\
    \ ? edge.v : edge.u;\n                if (parent[v]!=-2) throw std::invalid_argument(\"\
    diameter partition requires forest\");\n                parent[v]=u; incoming[v]=e;\
    \ order.push_back(v);\n            }\n        }\n    }\n    std::vector<W> depth(n);\n\
    \    std::vector<bool> cut(edges.size());\n    std::vector<std::pair<W,Id>> branches;\n\
    \    for (Id i=order.size();i-->0;) {\n        const int u=order[i];\n       \
    \ branches.clear();\n        for (Id e:adj[u]) if (e!=incoming[u]) {\n       \
    \     const auto [a,b,w]=edges[e];\n            const int v=a==u ? b : a;\n  \
    \          if (w>max_diameter-depth[v]) cut[e]=true;\n            else branches.emplace_back(w+depth[v],e);\n\
    \        }\n        std::sort(branches.begin(),branches.end());\n        while\
    \ (branches.size()>=2 && branches.back().first>max_diameter-branches[branches.size()-2].first)\
    \ {\n            cut[branches.back().second]=true; branches.pop_back();\n    \
    \    }\n        if (!branches.empty()) depth[u]=branches.back().first;\n    }\n\
    \    DiameterPartition result{0,{},std::vector<int>(n)};\n    for (int u:order)\n\
    \        result.component[u]=parent[u]==-1 || cut[incoming[u]] ? result.components++\
    \ : result.component[parent[u]];\n    for (Id e=0;e<edges.size();++e) if (cut[e])\
    \ result.cut_edges.push_back(e);\n    return result;\n}\n}  // namespace eez::daily\n"
  dependsOn:
  - daily/tree/TreeDiameter.hpp
  isVerificationFile: false
  path: daily/tree/TreeDiameterPartition.hpp
  requiredBy:
  - tests/daily_graph_resilience_and_cover.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/tree/TreeDiameterPartition.hpp
layout: document
title: "\u76F4\u5F84\u4E0A\u9650\u3092\u6E80\u305F\u3059\u6700\u5C11\u8FBA\u5207\u65AD"
---

非負辺長付きの森と直径上限に対し、残る全ての連結成分の直径が上限以下になる最少本数の切断辺を求める。

辺長・上限は非負の `int64_t` で、$0$ を許します。
元の森の直径が `INT64_MAX` を超える場合も、枝を残せるかは和を作らず差で判定します。

## 問題例

木状の通信網を分割し、同じ分割内のどの二地点間の距離も上限以下にしながら、切断する回線数を最小化する。

## API

`partition_tree_diameter(n, edges, max_diameter)` に `TreeLengthEdge` の列を渡す。結果は切断後の成分数 `components`、入力の $0$ 始まりの辺番号を昇順に並べた `cut_edges`、頂点ごとの $0$ 始まりの成分番号 `component`。成分番号の具体的な並びは規定しない。
初めから非連結なら各木を独立に分割します。空の森では成分数 $0$、両方の列は空です。
範囲外の端点は `std::out_of_range`。自己ループ、平行辺、閉路、負の頂点数・辺長・上限は `std::invalid_argument`。最小本数で同着の切断集合のうち、どれを返すかは規定しない。

## 計算量

頂点数 $N$、根付き森にしたとき頂点 $v$ で整列する候補の枝数 $D_v$ とすると、時間 $O(N+\sum_{v:D_v\ge2} D_v\log D_v)$、領域 $O(N)$。最悪時間は $O(N\log N)$、すべての頂点の子が高々一つなら線形時間。子部分木の処理後に、頂点から残す枝のうち高さが最大の二本の和を調べる。許容されない間は、最も高い枝を切る。

```cpp
#include "daily/tree/TreeDiameterPartition.hpp"
int main() {
    std::vector<eez::daily::TreeLengthEdge> e={ {0,1,3},{1,2,3} };
    auto a=eez::daily::partition_tree_diameter(3,e,4);
    return !(a.cut_edges.size()==1 && a.components==2);
}
```
