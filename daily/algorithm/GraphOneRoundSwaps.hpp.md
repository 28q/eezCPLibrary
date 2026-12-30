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
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch07.cpp
    title: tests/sequence_transport/batch07.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/GraphOneRoundSwaps.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/GraphOneRoundSwaps.hpp
  bundledCode: "#line 2 \"daily/algorithm/GraphOneRoundSwaps.hpp\"\n// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/GraphOneRoundSwaps.hpp\
    \ |\n// https://28q.github.io/eezCPLibrary/daily/algorithm/GraphOneRoundSwaps.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 2 \"daily/graph/BipartiteMatching.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/graph/BipartiteMatching.hpp.html\n\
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
    }\n\n} // namespace eez::daily\n#line 6 \"daily/algorithm/GraphOneRoundSwaps.hpp\"\
    \n#include <optional>\nnamespace eez::daily {\ninline std::optional<std::vector<int>>\n\
    graph_one_round_swaps(std::span<const int> p, std::span<const int> q,\n      \
    \                std::span<const std::pair<int, int>> edges) {\n    using namespace\
    \ transport_detail;\n    check(p.size() == q.size());\n    int n = size(p.size());\n\
    \    int m = size(edges.size());\n    std::vector<int> idx(n, -1);\n    int l\
    \ = 0, r = 0;\n    for (int i = 0; i < n; ++i)\n        if (p[i] != q[i])\n  \
    \          idx[i] = p[i] < q[i] ? l++ : r++;\n    std::vector<std::pair<int, int>>\
    \ e;\n    std::vector<int> eid;\n    for (int i = 0; i < m; ++i) {\n        auto\
    \ [a, b] = edges[i];\n        check(a >= 0 && a < n && b >= 0 && b < n);\n   \
    \     if (p[a] == q[a] || p[a] != q[b] || q[a] != p[b])\n            continue;\n\
    \        if (p[a] > q[a])\n            std::swap(a, b);\n        e.emplace_back(idx[a],\
    \ idx[b]);\n        eid.push_back(i);\n    }\n    if (l != r)\n        return\
    \ std::nullopt;\n    auto match = bipartite_matching(l, r, e);\n    if (int(match.edge_ids.size())\
    \ != l)\n        return std::nullopt;\n    for (auto &id : match.edge_ids)\n \
    \       id = eid[id];\n    return match.edge_ids;\n}\n} // namespace eez::daily\n"
  code: "#pragma once\n// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/GraphOneRoundSwaps.hpp\
    \ |\n// https://28q.github.io/eezCPLibrary/daily/algorithm/GraphOneRoundSwaps.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include \"../graph/BipartiteMatching.hpp\"\
    \n#include <optional>\nnamespace eez::daily {\ninline std::optional<std::vector<int>>\n\
    graph_one_round_swaps(std::span<const int> p, std::span<const int> q,\n      \
    \                std::span<const std::pair<int, int>> edges) {\n    using namespace\
    \ transport_detail;\n    check(p.size() == q.size());\n    int n = size(p.size());\n\
    \    int m = size(edges.size());\n    std::vector<int> idx(n, -1);\n    int l\
    \ = 0, r = 0;\n    for (int i = 0; i < n; ++i)\n        if (p[i] != q[i])\n  \
    \          idx[i] = p[i] < q[i] ? l++ : r++;\n    std::vector<std::pair<int, int>>\
    \ e;\n    std::vector<int> eid;\n    for (int i = 0; i < m; ++i) {\n        auto\
    \ [a, b] = edges[i];\n        check(a >= 0 && a < n && b >= 0 && b < n);\n   \
    \     if (p[a] == q[a] || p[a] != q[b] || q[a] != p[b])\n            continue;\n\
    \        if (p[a] > q[a])\n            std::swap(a, b);\n        e.emplace_back(idx[a],\
    \ idx[b]);\n        eid.push_back(i);\n    }\n    if (l != r)\n        return\
    \ std::nullopt;\n    auto match = bipartite_matching(l, r, e);\n    if (int(match.edge_ids.size())\
    \ != l)\n        return std::nullopt;\n    for (auto &id : match.edge_ids)\n \
    \       id = eid[id];\n    return match.edge_ids;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  - daily/graph/BipartiteMatching.hpp
  isVerificationFile: false
  path: daily/algorithm/GraphOneRoundSwaps.hpp
  requiredBy:
  - tests/sequence_transport/batch07.cpp
  timestamp: '2026-12-25 02:28:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/GraphOneRoundSwaps.hpp
layout: document
title: "\u7AEF\u70B9\u7D20\u306A\u8FBA\u96C6\u5408\u306E\u4E00\u62EC\u4EA4\u63DB\u306B\
  \u3088\u308B\u9802\u70B9\u5024\u5217\u5909\u63DB"
---

## 問題

グラフの頂点の値列 $P,Q$ が与えられる。端点が重ならない辺集合（マッチング）を選び、各辺の両端の値を一度ずつ同時交換して $P$ を $Q$ にできるか求める。

## API

`graph_one_round_swaps(p,q,edges)` は使う辺番号列、不能なら `nullopt`を返す。

ラウンドは空でもよい。値の重複・多重辺可。

## 計算量

N は頂点数、M は辺数。 時間 $O(N+M\sqrt N)$、領域 $O(N+M)$。

## なぜ正しいか

不一致頂点は目標と現在値の向きが逆の頂点と交換するしかない。値の大小で二分でき、この二部グラフの完全マッチングが必要十分。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/GraphOneRoundSwaps.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto a=graph_one_round_swaps(std::vector<int>{1,2},std::vector<int>{2,1},std::vector<std::pair<int,int>>{ {0,1} }); assert(a && a->size()==1);
}
~~~
{% endraw %}
