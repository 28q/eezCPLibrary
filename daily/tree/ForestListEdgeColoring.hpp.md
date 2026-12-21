---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/graph/BipartiteMatching.hpp
    title: "\u4E8C\u90E8\u6700\u5927\u30DE\u30C3\u30C1\u30F3\u30B0\u30FB\u6700\u5C0F\
      \u9802\u70B9\u88AB\u8986"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_forest_list_edge_coloring.cpp
    title: tests/daily_forest_list_edge_coloring.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/tree/ForestListEdgeColoring.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/tree/ForestListEdgeColoring.hpp
  bundledCode: "#line 2 \"daily/tree/ForestListEdgeColoring.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/tree/ForestListEdgeColoring.hpp.html\n\
    #line 2 \"daily/graph/BipartiteMatching.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/BipartiteMatching.hpp.html\n\
    \n#include <algorithm>\n#include <cstddef>\n#include <limits>\n#include <span>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\nstruct BipartiteMatching {\n    // Edge ID at each vertex, or -1 if it\
    \ is unmatched.\n    std::vector<int> left_edge, right_edge;\n    std::vector<int>\
    \ edge_ids, left_cover, right_cover;\n};\n\ninline BipartiteMatching bipartite_matching(\n\
    \    int nl,int nr,std::span<const std::pair<int,int>> edges) {\n    constexpr\
    \ int inf=std::numeric_limits<int>::max();\n    if(nl<0 || nr<0) throw std::invalid_argument(\"\
    negative bipartite size\");\n    if (nl==inf || edges.size()>std::size_t(inf))\n\
    \        throw std::length_error(\"bipartite graph too large\");\n    std::vector<std::vector<int>>\
    \ adj(nl);\n    for(int id=0;id<int(edges.size());++id) {\n        auto [u,v]=edges[id];\n\
    \        if(u<0 || u>=nl || v<0 || v>=nr)\n            throw std::out_of_range(\"\
    invalid bipartite endpoint\");\n        adj[u].push_back(id);\n    }\n\n    std::vector<int>\
    \ left(nl,-1),right(nr,-1),dist(nl),queue,stack,path;\n    std::vector<std::size_t>\
    \ cursor(nl);\n    // Hopcroft-Karp; find the shortest augmenting length in left-vertex\
    \ layers.\n    for (;;) {\n        std::fill(dist.begin(),dist.end(),inf);\n \
    \       queue.clear();\n        for(int u=0;u<nl;++u) if(left[u]==-1) {dist[u]=0;queue.push_back(u);}\n\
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
    }\n\n} // namespace eez::daily\n#line 6 \"daily/tree/ForestListEdgeColoring.hpp\"\
    \n#include <cstdint>\n#line 8 \"daily/tree/ForestListEdgeColoring.hpp\"\n#include\
    \ <optional>\n#line 13 \"daily/tree/ForestListEdgeColoring.hpp\"\n\nnamespace\
    \ eez::daily {\n\n// Each edge is assigned one of its listed colors; incident\
    \ edges have distinct colors.\ninline std::optional<std::vector<std::int64_t>>\
    \ color_forest_edges_from_lists(\n    int n,std::span<const std::pair<int,int>>\
    \ edges,\n    std::span<const std::vector<std::int64_t>> allowed) {\n    using\
    \ Id=std::size_t;\n    using Color=std::int64_t;\n    if(n<0 || edges.size()!=allowed.size())\
    \ throw std::invalid_argument(\"forest list coloring size\");\n    const Id nil=edges.size();\n\
    \    std::vector<std::vector<Id>> adj(n),children(n);\n    for(Id id=0;id<edges.size();++id)\
    \ {\n        const auto [u,v]=edges[id];\n        if(u<0 || u>=n || v<0 || v>=n)\
    \ throw std::out_of_range(\"forest list coloring endpoint\");\n        adj[u].push_back(id);adj[v].push_back(id);\n\
    \    }\n    std::vector<bool> seen(n);\n    std::vector<int> order;\n    std::vector<Id>\
    \ incoming(n,nil);\n    for(int s=0;s<n;++s) if(!seen[s]) {\n        const Id\
    \ start=order.size();\n        order.push_back(s);seen[s]=true;\n        for(Id\
    \ j=start;j<order.size();++j) {\n            const int u=order[j];\n         \
    \   for(Id id:adj[u]) if(id!=incoming[u]) {\n                const auto [a,b]=edges[id];\n\
    \                const int v=a==u?b:a;\n                if(seen[v]) throw std::invalid_argument(\"\
    list coloring requires a forest\");\n                seen[v]=true;incoming[v]=id;children[u].push_back(id);order.push_back(v);\n\
    \            }\n        }\n    }\n    std::vector<std::vector<Color>> feasible(allowed.begin(),allowed.end());\n\
    \    for(auto& row:feasible) {\n        if(row.empty()) return std::nullopt;\n\
    \        std::sort(row.begin(),row.end());row.erase(std::unique(row.begin(),row.end()),row.end());\n\
    \    }\n\n    struct Local {\n        std::vector<Color> palette;\n        std::vector<std::pair<int,int>>\
    \ candidate;\n        BipartiteMatching matching;\n    };\n    auto match_children=[&](int\
    \ u,std::optional<Color> unavailable)->std::optional<Local> {\n        Local local;\n\
    \        const auto& child=children[u];\n        auto valid=[&](Color c) {return\
    \ !unavailable || c!=*unavailable;};\n        for(Id id:child) for(Color c:feasible[id])\
    \ if(valid(c)) local.palette.push_back(c);\n        std::sort(local.palette.begin(),local.palette.end());\n\
    \        local.palette.erase(std::unique(local.palette.begin(),local.palette.end()),local.palette.end());\n\
    \        if(local.palette.size()<child.size()) return std::nullopt;\n        constexpr\
    \ Id id_limit=std::numeric_limits<int>::max();\n        if(local.palette.size()>=id_limit\
    \ || child.size()>=id_limit)\n            throw std::length_error(\"forest list\
    \ coloring matching size\");\n        for(int i=0;i<static_cast<int>(child.size());++i)\n\
    \            for(Color c:feasible[child[i]]) if(valid(c)) {\n                if(local.candidate.size()==id_limit)\
    \ throw std::length_error(\"forest list coloring candidate count\");\n       \
    \         int j=static_cast<int>(std::lower_bound(local.palette.begin(),local.palette.end(),c)-local.palette.begin());\n\
    \                local.candidate.emplace_back(i,j);\n            }\n        local.matching=bipartite_matching(static_cast<int>(child.size()),\n\
    \            static_cast<int>(local.palette.size()),local.candidate);\n      \
    \  if(local.matching.edge_ids.size()!=child.size()) return std::nullopt;\n   \
    \     return local;\n    };\n    for(auto it=order.rbegin();it!=order.rend();++it)\
    \ {\n        const int u=*it;\n        if(children[u].empty()) continue;\n   \
    \     const auto local=match_children(u,std::nullopt);\n        if(!local) return\
    \ std::nullopt;\n        if(incoming[u]==nil) continue;\n        // Color r can\
    \ be made unused iff it is reachable from an initially unused\n        // color\
    \ along alternating paths, with all child edges still matched.\n        std::vector<std::vector<int>>\
    \ left_by_color(local->palette.size());\n        for(auto [i,j]:local->candidate)\
    \ left_by_color[j].push_back(i);\n        std::vector<bool> freeable(local->palette.size());\n\
    \        std::vector<int> queue;\n        for(int j=0;j<static_cast<int>(local->palette.size());++j)\n\
    \            if(local->matching.right_edge[j]<0) {queue.push_back(j);freeable[j]=true;}\n\
    \        for(Id j=0;j<queue.size();++j) for(int i:left_by_color[queue[j]]) {\n\
    \            const int other=local->candidate[local->matching.left_edge[i]].second;\n\
    \            if(!freeable[other]) {queue.push_back(other);freeable[other]=true;}\n\
    \        }\n        auto& parent_colors=feasible[incoming[u]];\n        parent_colors.erase(std::remove_if(parent_colors.begin(),parent_colors.end(),[&](Color\
    \ c) {\n            const auto p=std::lower_bound(local->palette.begin(),local->palette.end(),c);\n\
    \            return p!=local->palette.end() && *p==c && !freeable[p-local->palette.begin()];\n\
    \        }),parent_colors.end());\n        if(parent_colors.empty()) return std::nullopt;\n\
    \    }\n\n    std::vector<Color> output(edges.size());\n    for(int u:order) if(!children[u].empty())\
    \ {\n        const auto local=match_children(u,incoming[u]==nil?std::nullopt:std::optional<Color>{output[incoming[u]]});\n\
    \        if(!local) throw std::logic_error(\"forest list coloring witness invariant\"\
    );\n        for(int id:local->matching.edge_ids) {\n            const auto [i,j]=local->candidate[id];\n\
    \            output[children[u][i]]=local->palette[j];\n        }\n    }\n   \
    \ return output;\n}\n\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/tree/ForestListEdgeColoring.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/tree/ForestListEdgeColoring.hpp.html\n\
    #include \"../graph/BipartiteMatching.hpp\"\n#include <algorithm>\n#include <cstddef>\n\
    #include <cstdint>\n#include <limits>\n#include <optional>\n#include <span>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\n// Each edge is assigned one of its listed colors; incident edges have\
    \ distinct colors.\ninline std::optional<std::vector<std::int64_t>> color_forest_edges_from_lists(\n\
    \    int n,std::span<const std::pair<int,int>> edges,\n    std::span<const std::vector<std::int64_t>>\
    \ allowed) {\n    using Id=std::size_t;\n    using Color=std::int64_t;\n    if(n<0\
    \ || edges.size()!=allowed.size()) throw std::invalid_argument(\"forest list coloring\
    \ size\");\n    const Id nil=edges.size();\n    std::vector<std::vector<Id>> adj(n),children(n);\n\
    \    for(Id id=0;id<edges.size();++id) {\n        const auto [u,v]=edges[id];\n\
    \        if(u<0 || u>=n || v<0 || v>=n) throw std::out_of_range(\"forest list\
    \ coloring endpoint\");\n        adj[u].push_back(id);adj[v].push_back(id);\n\
    \    }\n    std::vector<bool> seen(n);\n    std::vector<int> order;\n    std::vector<Id>\
    \ incoming(n,nil);\n    for(int s=0;s<n;++s) if(!seen[s]) {\n        const Id\
    \ start=order.size();\n        order.push_back(s);seen[s]=true;\n        for(Id\
    \ j=start;j<order.size();++j) {\n            const int u=order[j];\n         \
    \   for(Id id:adj[u]) if(id!=incoming[u]) {\n                const auto [a,b]=edges[id];\n\
    \                const int v=a==u?b:a;\n                if(seen[v]) throw std::invalid_argument(\"\
    list coloring requires a forest\");\n                seen[v]=true;incoming[v]=id;children[u].push_back(id);order.push_back(v);\n\
    \            }\n        }\n    }\n    std::vector<std::vector<Color>> feasible(allowed.begin(),allowed.end());\n\
    \    for(auto& row:feasible) {\n        if(row.empty()) return std::nullopt;\n\
    \        std::sort(row.begin(),row.end());row.erase(std::unique(row.begin(),row.end()),row.end());\n\
    \    }\n\n    struct Local {\n        std::vector<Color> palette;\n        std::vector<std::pair<int,int>>\
    \ candidate;\n        BipartiteMatching matching;\n    };\n    auto match_children=[&](int\
    \ u,std::optional<Color> unavailable)->std::optional<Local> {\n        Local local;\n\
    \        const auto& child=children[u];\n        auto valid=[&](Color c) {return\
    \ !unavailable || c!=*unavailable;};\n        for(Id id:child) for(Color c:feasible[id])\
    \ if(valid(c)) local.palette.push_back(c);\n        std::sort(local.palette.begin(),local.palette.end());\n\
    \        local.palette.erase(std::unique(local.palette.begin(),local.palette.end()),local.palette.end());\n\
    \        if(local.palette.size()<child.size()) return std::nullopt;\n        constexpr\
    \ Id id_limit=std::numeric_limits<int>::max();\n        if(local.palette.size()>=id_limit\
    \ || child.size()>=id_limit)\n            throw std::length_error(\"forest list\
    \ coloring matching size\");\n        for(int i=0;i<static_cast<int>(child.size());++i)\n\
    \            for(Color c:feasible[child[i]]) if(valid(c)) {\n                if(local.candidate.size()==id_limit)\
    \ throw std::length_error(\"forest list coloring candidate count\");\n       \
    \         int j=static_cast<int>(std::lower_bound(local.palette.begin(),local.palette.end(),c)-local.palette.begin());\n\
    \                local.candidate.emplace_back(i,j);\n            }\n        local.matching=bipartite_matching(static_cast<int>(child.size()),\n\
    \            static_cast<int>(local.palette.size()),local.candidate);\n      \
    \  if(local.matching.edge_ids.size()!=child.size()) return std::nullopt;\n   \
    \     return local;\n    };\n    for(auto it=order.rbegin();it!=order.rend();++it)\
    \ {\n        const int u=*it;\n        if(children[u].empty()) continue;\n   \
    \     const auto local=match_children(u,std::nullopt);\n        if(!local) return\
    \ std::nullopt;\n        if(incoming[u]==nil) continue;\n        // Color r can\
    \ be made unused iff it is reachable from an initially unused\n        // color\
    \ along alternating paths, with all child edges still matched.\n        std::vector<std::vector<int>>\
    \ left_by_color(local->palette.size());\n        for(auto [i,j]:local->candidate)\
    \ left_by_color[j].push_back(i);\n        std::vector<bool> freeable(local->palette.size());\n\
    \        std::vector<int> queue;\n        for(int j=0;j<static_cast<int>(local->palette.size());++j)\n\
    \            if(local->matching.right_edge[j]<0) {queue.push_back(j);freeable[j]=true;}\n\
    \        for(Id j=0;j<queue.size();++j) for(int i:left_by_color[queue[j]]) {\n\
    \            const int other=local->candidate[local->matching.left_edge[i]].second;\n\
    \            if(!freeable[other]) {queue.push_back(other);freeable[other]=true;}\n\
    \        }\n        auto& parent_colors=feasible[incoming[u]];\n        parent_colors.erase(std::remove_if(parent_colors.begin(),parent_colors.end(),[&](Color\
    \ c) {\n            const auto p=std::lower_bound(local->palette.begin(),local->palette.end(),c);\n\
    \            return p!=local->palette.end() && *p==c && !freeable[p-local->palette.begin()];\n\
    \        }),parent_colors.end());\n        if(parent_colors.empty()) return std::nullopt;\n\
    \    }\n\n    std::vector<Color> output(edges.size());\n    for(int u:order) if(!children[u].empty())\
    \ {\n        const auto local=match_children(u,incoming[u]==nil?std::nullopt:std::optional<Color>{output[incoming[u]]});\n\
    \        if(!local) throw std::logic_error(\"forest list coloring witness invariant\"\
    );\n        for(int id:local->matching.edge_ids) {\n            const auto [i,j]=local->candidate[id];\n\
    \            output[children[u][i]]=local->palette[j];\n        }\n    }\n   \
    \ return output;\n}\n\n}  // namespace eez::daily\n"
  dependsOn:
  - daily/graph/BipartiteMatching.hpp
  isVerificationFile: false
  path: daily/tree/ForestListEdgeColoring.hpp
  requiredBy:
  - tests/daily_forest_list_edge_coloring.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/tree/ForestListEdgeColoring.hpp
layout: document
title: "\u68EE\u306E\u30EA\u30B9\u30C8\u8FBA\u5F69\u8272 (ForestListEdgeColoring)"
---

無向森と各辺で使える色のリストが与えられる。同じ頂点に接する辺の色がすべて異なるように、各辺の色を求める。

## 問題例

木状の配線で各区間が使える周波数が異なるとき、同じ中継点に集まる配線の周波数が重ならないように割り当てる。

## API

- `color_forest_edges_from_lists(n,edges,allowed)`。辺は端点の組、`allowed[i]` は入力辺 $i$ に使える符号付き 64 ビットの色 ID。
- 成功時は入力辺順の色列、どの割当も条件を満たさないときは `nullopt`。辺が 0 本なら成功した空列（孤立頂点は色を消費しない）。各連結成分は独立なので、別成分で同じ色を使える。
  リストから制約を満たす一例を返し、使用色数や色列の辞書順を最小化するわけではない。
- リスト中の重複は無視する。空リストを持つ辺は彩色不可。固定色は要素一つのリストで表す。
- 入力は森に限る。自己ループ・平行辺・閉路やリスト件数の不一致は std::invalid_argument。範囲外端点は std::out_of_range。
  これらは、正しい森とリストに有効な彩色が存在しない場合とは区別する。局所マッチングの左右を合わせた頂点数・候補辺数に `int` の上限があり、超過を検出すると `std::length_error`。

## 計算量

時間 $O((N+L)(\log(L+2)+\sqrt{D+1}))$、領域 $O(N+L)$。
$N$ は頂点数、$L$ は全候補リストの要素数の合計、$D$ は一つの局所マッチングの左右頂点数の最大合計とする。$N=L=0$ では時間・領域とも定数。子辺すべてをマッチさせた後、使わない色から交互路で到達できる色は、交互路を反転して未使用にできます。親辺の色が決まったら、それを除外して局所マッチングを再計算し、割当を復元します。 C++20、AVX2 不要です。

各頂点で子辺を色へ割り当てる二部マッチングを解く。未使用色からの交互路で、親辺に譲れる色を一度の走査で求める。

```cpp
#include "daily/tree/ForestListEdgeColoring.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
    const std::vector<std::pair<int,int>> edges{ {0, 1}, {1, 2} };
    const std::vector<std::vector<std::int64_t>> allowed{ {2, 3}, {2} };
    const auto colors = color_forest_edges_from_lists(3, edges, allowed);
    assert((colors == std::vector<std::int64_t>{3, 2}));
}
```
