---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/graph/BipartiteMatching.hpp
    title: "\u4E8C\u90E8\u6700\u5927\u30DE\u30C3\u30C1\u30F3\u30B0\u30FB\u6700\u5C0F\
      \u9802\u70B9\u88AB\u8986"
  - icon: ':heavy_check_mark:'
    path: daily/graph/StronglyConnectedComponents.hpp
    title: "\u5F37\u9023\u7D50\u6210\u5206\u5206\u89E3\u3068\u7E2E\u7D04 DAG"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_bipartite_tools.cpp
    title: tests/daily_bipartite_tools.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-graph/dulmage-mendelsohn-matching.test.cpp
    title: verify/verify-yosupo-graph/dulmage-mendelsohn-matching.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/graph/DulmageMendelsohn.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/graph/DulmageMendelsohn.hpp
  bundledCode: "#line 2 \"daily/graph/DulmageMendelsohn.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/DulmageMendelsohn.hpp.html\n\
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
    }\n\n} // namespace eez::daily\n#line 2 \"daily/graph/StronglyConnectedComponents.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/graph/StronglyConnectedComponents.hpp.html\n\
    #line 7 \"daily/graph/StronglyConnectedComponents.hpp\"\n\nnamespace eez::daily\
    \ {\n// Vertices are 0..n-1. IDs increase along every edge between distinct SCCs.\n\
    struct SCCIds { int count; std::vector<int> id; };\n\ninline SCCIds scc_ids(const\
    \ std::vector<std::vector<int>>& g) {\n    const int n = static_cast<int>(g.size());\n\
    \    std::vector<std::vector<int>> rev(n);\n    for (int v = 0; v < n; ++v) for\
    \ (int u : g[v]) rev.at(u).push_back(v);\n    std::vector<int> order, stack, id(n,\
    \ -1);\n    std::vector<unsigned char> seen(n);\n    std::vector<std::size_t>\
    \ next(n);\n    for (int s = 0; s < n; ++s) if (!seen[s]) {\n        seen[s] =\
    \ 1; stack.push_back(s);\n        while (!stack.empty()) {\n            int v\
    \ = stack.back();\n            if (next[v] == g[v].size()) { order.push_back(v);\
    \ stack.pop_back(); }\n            else if (int u = g[v][next[v]++]; !seen[u])\
    \ {\n                seen[u] = 1; stack.push_back(u);\n            }\n       \
    \ }\n    }\n    int k = 0;\n    std::reverse(order.begin(), order.end());\n  \
    \  for (int s : order) if (id[s] < 0) {\n        id[s] = k; stack.push_back(s);\n\
    \        while (!stack.empty()) {\n            int v = stack.back(); stack.pop_back();\n\
    \            for (int u : rev[v]) if (id[u] < 0) { id[u] = k; stack.push_back(u);\
    \ }\n        }\n        ++k;\n    }\n    return {k, std::move(id)};\n}\n\nstruct\
    \ SCCDecomposition {\n    std::vector<int> id;\n    std::vector<std::vector<int>>\
    \ groups, dag;\n};\n\ninline SCCDecomposition strongly_connected_components(const\
    \ std::vector<std::vector<int>>& g) {\n    auto [k, id] = scc_ids(g);\n    std::vector<std::vector<int>>\
    \ groups(k), dag(k);\n    for (int v = 0; v < static_cast<int>(g.size()); ++v)\
    \ groups[id[v]].push_back(v);\n    std::vector<int> last(k, -1);\n    for (int\
    \ i = 0; i < k; ++i) for (int v : groups[i]) for (int u : g[v]) {\n        int\
    \ j = id[u];\n        if (j != i && last[j] != i) { dag[i].push_back(j); last[j]\
    \ = i; }\n    }\n    return {std::move(id), std::move(groups), std::move(dag)};\n\
    }\n} // namespace eez::daily\n#line 11 \"daily/graph/DulmageMendelsohn.hpp\"\n\
    \nnamespace eez::daily {\n\nstruct DulmageMendelsohn {\n    enum Kind { RightDeficient,\
    \ Balanced, LeftDeficient };\n    struct Block { Kind kind; std::vector<int> left,right;\
    \ };\n    std::vector<int> matching,left_block,right_block;\n    std::vector<Block>\
    \ blocks;\n};\n\ninline DulmageMendelsohn dulmage_mendelsohn(int nl,int nr,std::span<const\
    \ std::pair<int,int>> edges) {\n    if(nl<0 || nr<0) throw std::invalid_argument(\"\
    negative bipartite size\");\n    if(nl>std::numeric_limits<int>::max()-nr-2) throw\
    \ std::length_error(\"bipartite block size\");\n    const int n=nl+nr;\n    const\
    \ auto matching=bipartite_matching(nl,nr,edges);\n    // Orient every edge L->R\
    \ and add the reverse arcs of a maximum matching.\n    std::vector<std::vector<int>>\
    \ graph(n),reverse(n);\n    auto arc=[&](int u,int v){graph[u].push_back(v);reverse[v].push_back(u);};\n\
    \    for(auto [l,r]:edges) arc(l,nl+r);\n    for(int e:matching.edge_ids) { auto\
    \ [l,r]=edges[e];arc(nl+r,l); }\n    std::vector<int> free_left,free_right;\n\
    \    for(int l=0;l<nl;++l) if(matching.left_edge[l]<0) free_left.push_back(l);\n\
    \    for(int r=0;r<nr;++r) if(matching.right_edge[r]<0) free_right.push_back(nl+r);\n\
    \    auto reachable=[&](const auto& g,std::vector<int> seeds) {\n        std::vector<bool>\
    \ seen(n);\n        for(int s:seeds) seen[s]=true;\n        for(std::size_t i=0;i<seeds.size();++i)\
    \ for(int v:g[seeds[i]]) if(!seen[v]) {\n            seen[v]=true;seeds.push_back(v);\n\
    \        }\n        return seen;\n    };\n    auto left_deficient=reachable(graph,free_left);\n\
    \    auto right_deficient=reachable(reverse,free_right);\n    auto ids=scc_ids(graph);\n\
    \    DulmageMendelsohn result{matching.edge_ids,std::vector<int>(nl),std::vector<int>(nr),{}};\n\
    \    auto block=[&](DulmageMendelsohn::Kind kind) {\n        int i=static_cast<int>(result.blocks.size());\n\
    \        result.blocks.push_back({kind,{},{}});\n        return i;\n    };\n \
    \   const int first=free_right.empty()?-1:block(DulmageMendelsohn::RightDeficient);\n\
    \    std::vector<bool> is_core(ids.count);\n    for(int v=0;v<n;++v)\n       \
    \ if(!left_deficient[v] && !right_deficient[v]) is_core[ids.id[v]]=true;\n   \
    \ std::vector<int> core(ids.count,-1);\n    for(int c=0;c<ids.count;++c) if(is_core[c])\
    \ core[c]=block(DulmageMendelsohn::Balanced);\n    const int last=free_left.empty()?-1:block(DulmageMendelsohn::LeftDeficient);\n\
    \    for(int v=0;v<n;++v) {\n        int i=left_deficient[v]?last:right_deficient[v]?first:core[ids.id[v]];\n\
    \        if(v<nl) { result.left_block[v]=i;result.blocks[i].left.push_back(v);\
    \ }\n        else { result.right_block[v-nl]=i;result.blocks[i].right.push_back(v-nl);\
    \ }\n    }\n    return result;\n}\n\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/DulmageMendelsohn.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/graph/DulmageMendelsohn.hpp.html\n\
    #include \"BipartiteMatching.hpp\"\n#include \"StronglyConnectedComponents.hpp\"\
    \n#include <cstddef>\n#include <limits>\n#include <span>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\nstruct DulmageMendelsohn\
    \ {\n    enum Kind { RightDeficient, Balanced, LeftDeficient };\n    struct Block\
    \ { Kind kind; std::vector<int> left,right; };\n    std::vector<int> matching,left_block,right_block;\n\
    \    std::vector<Block> blocks;\n};\n\ninline DulmageMendelsohn dulmage_mendelsohn(int\
    \ nl,int nr,std::span<const std::pair<int,int>> edges) {\n    if(nl<0 || nr<0)\
    \ throw std::invalid_argument(\"negative bipartite size\");\n    if(nl>std::numeric_limits<int>::max()-nr-2)\
    \ throw std::length_error(\"bipartite block size\");\n    const int n=nl+nr;\n\
    \    const auto matching=bipartite_matching(nl,nr,edges);\n    // Orient every\
    \ edge L->R and add the reverse arcs of a maximum matching.\n    std::vector<std::vector<int>>\
    \ graph(n),reverse(n);\n    auto arc=[&](int u,int v){graph[u].push_back(v);reverse[v].push_back(u);};\n\
    \    for(auto [l,r]:edges) arc(l,nl+r);\n    for(int e:matching.edge_ids) { auto\
    \ [l,r]=edges[e];arc(nl+r,l); }\n    std::vector<int> free_left,free_right;\n\
    \    for(int l=0;l<nl;++l) if(matching.left_edge[l]<0) free_left.push_back(l);\n\
    \    for(int r=0;r<nr;++r) if(matching.right_edge[r]<0) free_right.push_back(nl+r);\n\
    \    auto reachable=[&](const auto& g,std::vector<int> seeds) {\n        std::vector<bool>\
    \ seen(n);\n        for(int s:seeds) seen[s]=true;\n        for(std::size_t i=0;i<seeds.size();++i)\
    \ for(int v:g[seeds[i]]) if(!seen[v]) {\n            seen[v]=true;seeds.push_back(v);\n\
    \        }\n        return seen;\n    };\n    auto left_deficient=reachable(graph,free_left);\n\
    \    auto right_deficient=reachable(reverse,free_right);\n    auto ids=scc_ids(graph);\n\
    \    DulmageMendelsohn result{matching.edge_ids,std::vector<int>(nl),std::vector<int>(nr),{}};\n\
    \    auto block=[&](DulmageMendelsohn::Kind kind) {\n        int i=static_cast<int>(result.blocks.size());\n\
    \        result.blocks.push_back({kind,{},{}});\n        return i;\n    };\n \
    \   const int first=free_right.empty()?-1:block(DulmageMendelsohn::RightDeficient);\n\
    \    std::vector<bool> is_core(ids.count);\n    for(int v=0;v<n;++v)\n       \
    \ if(!left_deficient[v] && !right_deficient[v]) is_core[ids.id[v]]=true;\n   \
    \ std::vector<int> core(ids.count,-1);\n    for(int c=0;c<ids.count;++c) if(is_core[c])\
    \ core[c]=block(DulmageMendelsohn::Balanced);\n    const int last=free_left.empty()?-1:block(DulmageMendelsohn::LeftDeficient);\n\
    \    for(int v=0;v<n;++v) {\n        int i=left_deficient[v]?last:right_deficient[v]?first:core[ids.id[v]];\n\
    \        if(v<nl) { result.left_block[v]=i;result.blocks[i].left.push_back(v);\
    \ }\n        else { result.right_block[v-nl]=i;result.blocks[i].right.push_back(v-nl);\
    \ }\n    }\n    return result;\n}\n\n}  // namespace eez::daily\n"
  dependsOn:
  - daily/graph/BipartiteMatching.hpp
  - daily/graph/StronglyConnectedComponents.hpp
  isVerificationFile: false
  path: daily/graph/DulmageMendelsohn.hpp
  requiredBy:
  - tests/daily_bipartite_tools.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-graph/dulmage-mendelsohn-matching.test.cpp
documentation_of: daily/graph/DulmageMendelsohn.hpp
layout: document
title: "\u4E8C\u90E8\u30B0\u30E9\u30D5\u306E\u30C0\u30EB\u30E1\u30FC\u30B8\u30FB\u30E1\
  \u30F3\u30C7\u30EB\u30BD\u30FC\u30F3\u5206\u89E3 (DulmageMendelsohn)"
---

二部グラフが与えられる。余り得る頂点を含む左右の不均衡ブロックと、完全マッチングを持つ中核ブロックを求める。

## 問題例

非零パターンだけから疎な長方形行列の行・列を並べ替え、ブロック上三角構造を抽出する。

## API

- `dulmage_mendelsohn(nl,nr,edges)`: 左右の頂点数と、左右別々に 0 始まりの端点を受け取る。
- `matching`: 最大マッチング一つの入力辺 ID。`left_block`・`right_block`: 各頂点のブロック ID。
- `blocks[i]` は `left` と `right` に頂点 ID の列を持つ。各入力辺の左ブロック ID は右ブロック ID 以下。
- 最初の `RightDeficient` には右側で未マッチになり得るすべての頂点と、その左の隣接頂点を入れる。
- 最後の `LeftDeficient` は逆側。中央の `Balanced` は個別に完全マッチングを持つ。不均衡領域が空なら対応するブロックはない。各 `Balanced` ブロックの頂点は、どの最大マッチングでも未マッチにならない。
- 平行辺は matching の入力 ID では区別するが、重複で到達構造は変わらない。頂点のない側も許し、左右とも空なら全出力が空。
- 中核ブロックのうち順序に制約がないものの並びは未規定。不均衡ブロックは同じ側の非連結な領域をまとめたもので、各ブロックが連結とは限らない。ブロック内の各側の頂点 ID は昇順。

左右の頂点数の和は `INT_MAX - 2` 以下、入力辺数は `INT_MAX` 以下。負の頂点数は `std::invalid_argument`、範囲外の辺端点は `std::out_of_range`。

## 計算量

時間 $O((N+M)\sqrt N)$、領域 $O(N+M)$。
$N$ は左右の頂点数の和、$M$ は辺数です。 C++20、AVX2 不要です。

最大マッチングの交互グラフで未マッチ頂点から届く領域を分け、残りを強連結成分に分解する。

```cpp
#include "daily/graph/DulmageMendelsohn.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
    const std::vector<std::pair<int,int>> e{ {0, 0}, {1, 0}, {2, 1} };
    const auto d = dulmage_mendelsohn(3, 2, e);
    assert(d.matching.size() == 2 && d.left_block[0] == d.left_block[1]);
    assert(d.blocks[d.left_block[2]].kind == DulmageMendelsohn::Balanced);
}
```
