---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/graph/BipartiteMatching.hpp
    title: "\u4E8C\u90E8\u6700\u5927\u30DE\u30C3\u30C1\u30F3\u30B0\u30FB\u6700\u5C0F\
      \u9802\u70B9\u88AB\u8986"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_rooted_tree_pattern_embedding.cpp
    title: tests/daily_rooted_tree_pattern_embedding.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/tree/RootedTreePatternEmbedding.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/tree/RootedTreePatternEmbedding.hpp
  bundledCode: "#line 2 \"daily/tree/RootedTreePatternEmbedding.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/tree/RootedTreePatternEmbedding.hpp.html\n\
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
    }\n\n} // namespace eez::daily\n#line 4 \"daily/tree/RootedTreePatternEmbedding.hpp\"\
    \n#include <concepts>\n#line 6 \"daily/tree/RootedTreePatternEmbedding.hpp\"\n\
    #include <functional>\n#line 8 \"daily/tree/RootedTreePatternEmbedding.hpp\"\n\
    #include <optional>\n#line 13 \"daily/tree/RootedTreePatternEmbedding.hpp\"\n\n\
    namespace eez::daily {\nstruct TreeEmbeddingAnyLabel { bool operator()(int,int)\
    \ const {return true;} };\n\ntemplate<class Compatible=TreeEmbeddingAnyLabel>\n\
    \    requires std::predicate<Compatible&,int,int>\nstd::optional<std::vector<int>>\
    \ embed_rooted_tree_pattern(\n    std::span<const int> pattern_parent,std::span<const\
    \ int> host_parent,\n    std::optional<int> host_anchor=std::nullopt,Compatible\
    \ compatible={}) {\n    using Id=std::size_t;\n    constexpr Id max_size=std::numeric_limits<int>::max()-1;\n\
    \    if(pattern_parent.size()>max_size || host_parent.size()>max_size)\n     \
    \   throw std::length_error(\"tree embedding vertex count\");\n    struct Forest\
    \ {\n        std::vector<std::vector<int>> children;\n        std::vector<int>\
    \ order,subtree;\n        int roots=0;\n    };\n    auto make_forest=[](std::span<const\
    \ int> parents) {\n        const int n=static_cast<int>(parents.size());\n   \
    \     Forest forest{std::vector<std::vector<int>>(n),{},std::vector<int>(n,1),0};\n\
    \        for(int v=0;v<n;++v) {\n            const int p=parents[v];\n       \
    \     if(p==-1) forest.order.push_back(v);\n            else {\n             \
    \   if(p<0 || p>=n) throw std::out_of_range(\"tree embedding parent ID\");\n \
    \               forest.children[p].push_back(v);\n            }\n        }\n \
    \       forest.roots=static_cast<int>(forest.order.size());\n        for(Id i=0;i<forest.order.size();++i)\
    \ {\n            const int u=forest.order[i];\n            for(int v:forest.children[u])\
    \ forest.order.push_back(v);\n        }\n        if(forest.order.size()!=parents.size())\
    \ throw std::invalid_argument(\"tree embedding cyclic parents\");\n        for(auto\
    \ it=forest.order.rbegin();it!=forest.order.rend();++it) {\n            if(parents[*it]>=0)\
    \ forest.subtree[parents[*it]]+=forest.subtree[*it];\n        }\n        return\
    \ forest;\n    };\n    const auto pattern=make_forest(pattern_parent),host=make_forest(host_parent);\n\
    \    const int p=static_cast<int>(pattern_parent.size()),h=static_cast<int>(host_parent.size());\n\
    \    if(host_anchor && (*host_anchor<0 || *host_anchor>=h)) throw std::out_of_range(\"\
    tree embedding anchor\");\n    if(p && pattern.roots!=1) throw std::invalid_argument(\"\
    pattern must be one rooted tree\");\n    if(!p) return std::vector<int>{};\n \
    \   if(p>h) return std::nullopt;\n    const int root=pattern.order.front();\n\
    \    std::vector<std::vector<bool>> ok(p,std::vector<bool>(h));\n    std::vector<std::pair<int,int>>\
    \ edges;\n    auto pair_children=[&](int u,int v) {\n        const auto& l=pattern.children[u];\n\
    \        const auto& r=host.children[v];\n        edges.clear();\n        using\
    \ Limit=std::numeric_limits<int>;\n        for(int i=0;i<static_cast<int>(l.size());++i)\n\
    \            for(int j=0;j<static_cast<int>(r.size());++j) if(ok[l[i]][r[j]])\
    \ {\n                if(edges.size()==static_cast<Id>(Limit::max())) throw std::length_error(\"\
    tree embedding matching size\");\n                edges.emplace_back(i,j);\n \
    \           }\n        return bipartite_matching(static_cast<int>(l.size()),static_cast<int>(r.size()),edges);\n\
    \    };\n    for(auto it=pattern.order.rbegin();it!=pattern.order.rend();++it)\
    \ {\n        const int u=*it;\n        for(int v=0;v<h;++v) {\n            if(u==root\
    \ && host_anchor && v!=*host_anchor) continue;\n            if(pattern.subtree[u]>host.subtree[v]\
    \ || pattern.children[u].size()>host.children[v].size() ||\n                !std::invoke(compatible,u,v))\
    \ continue;\n            if(pattern.children[u].empty()) ok[u][v]=true;\n    \
    \        else ok[u][v]=pair_children(u,v).edge_ids.size()==pattern.children[u].size();\n\
    \        }\n    }\n    int anchor=-1;\n    for(int v=0;v<h;++v) if(ok[root][v])\
    \ {anchor=v;break;}\n    if(anchor<0) return std::nullopt;\n    std::vector<int>\
    \ image(p,-1);\n    image[root]=anchor;\n    // Distinct matched host children\
    \ have disjoint subtrees, so local witnesses compose.\n    for(int u:pattern.order)\
    \ {\n        if(pattern.children[u].empty()) continue;\n        const int v=image[u];\n\
    \        const auto matching=pair_children(u,v);\n        for(int e:matching.edge_ids)\
    \ {\n            auto [a,b]=edges[e];\n            image[pattern.children[u][a]]=host.children[v][b];\n\
    \        }\n    }\n    return image;\n}\n\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/tree/RootedTreePatternEmbedding.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/tree/RootedTreePatternEmbedding.hpp.html\n\
    #include \"../graph/BipartiteMatching.hpp\"\n#include <concepts>\n#include <cstddef>\n\
    #include <functional>\n#include <limits>\n#include <optional>\n#include <span>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nstruct TreeEmbeddingAnyLabel { bool operator()(int,int) const {return true;}\
    \ };\n\ntemplate<class Compatible=TreeEmbeddingAnyLabel>\n    requires std::predicate<Compatible&,int,int>\n\
    std::optional<std::vector<int>> embed_rooted_tree_pattern(\n    std::span<const\
    \ int> pattern_parent,std::span<const int> host_parent,\n    std::optional<int>\
    \ host_anchor=std::nullopt,Compatible compatible={}) {\n    using Id=std::size_t;\n\
    \    constexpr Id max_size=std::numeric_limits<int>::max()-1;\n    if(pattern_parent.size()>max_size\
    \ || host_parent.size()>max_size)\n        throw std::length_error(\"tree embedding\
    \ vertex count\");\n    struct Forest {\n        std::vector<std::vector<int>>\
    \ children;\n        std::vector<int> order,subtree;\n        int roots=0;\n \
    \   };\n    auto make_forest=[](std::span<const int> parents) {\n        const\
    \ int n=static_cast<int>(parents.size());\n        Forest forest{std::vector<std::vector<int>>(n),{},std::vector<int>(n,1),0};\n\
    \        for(int v=0;v<n;++v) {\n            const int p=parents[v];\n       \
    \     if(p==-1) forest.order.push_back(v);\n            else {\n             \
    \   if(p<0 || p>=n) throw std::out_of_range(\"tree embedding parent ID\");\n \
    \               forest.children[p].push_back(v);\n            }\n        }\n \
    \       forest.roots=static_cast<int>(forest.order.size());\n        for(Id i=0;i<forest.order.size();++i)\
    \ {\n            const int u=forest.order[i];\n            for(int v:forest.children[u])\
    \ forest.order.push_back(v);\n        }\n        if(forest.order.size()!=parents.size())\
    \ throw std::invalid_argument(\"tree embedding cyclic parents\");\n        for(auto\
    \ it=forest.order.rbegin();it!=forest.order.rend();++it) {\n            if(parents[*it]>=0)\
    \ forest.subtree[parents[*it]]+=forest.subtree[*it];\n        }\n        return\
    \ forest;\n    };\n    const auto pattern=make_forest(pattern_parent),host=make_forest(host_parent);\n\
    \    const int p=static_cast<int>(pattern_parent.size()),h=static_cast<int>(host_parent.size());\n\
    \    if(host_anchor && (*host_anchor<0 || *host_anchor>=h)) throw std::out_of_range(\"\
    tree embedding anchor\");\n    if(p && pattern.roots!=1) throw std::invalid_argument(\"\
    pattern must be one rooted tree\");\n    if(!p) return std::vector<int>{};\n \
    \   if(p>h) return std::nullopt;\n    const int root=pattern.order.front();\n\
    \    std::vector<std::vector<bool>> ok(p,std::vector<bool>(h));\n    std::vector<std::pair<int,int>>\
    \ edges;\n    auto pair_children=[&](int u,int v) {\n        const auto& l=pattern.children[u];\n\
    \        const auto& r=host.children[v];\n        edges.clear();\n        using\
    \ Limit=std::numeric_limits<int>;\n        for(int i=0;i<static_cast<int>(l.size());++i)\n\
    \            for(int j=0;j<static_cast<int>(r.size());++j) if(ok[l[i]][r[j]])\
    \ {\n                if(edges.size()==static_cast<Id>(Limit::max())) throw std::length_error(\"\
    tree embedding matching size\");\n                edges.emplace_back(i,j);\n \
    \           }\n        return bipartite_matching(static_cast<int>(l.size()),static_cast<int>(r.size()),edges);\n\
    \    };\n    for(auto it=pattern.order.rbegin();it!=pattern.order.rend();++it)\
    \ {\n        const int u=*it;\n        for(int v=0;v<h;++v) {\n            if(u==root\
    \ && host_anchor && v!=*host_anchor) continue;\n            if(pattern.subtree[u]>host.subtree[v]\
    \ || pattern.children[u].size()>host.children[v].size() ||\n                !std::invoke(compatible,u,v))\
    \ continue;\n            if(pattern.children[u].empty()) ok[u][v]=true;\n    \
    \        else ok[u][v]=pair_children(u,v).edge_ids.size()==pattern.children[u].size();\n\
    \        }\n    }\n    int anchor=-1;\n    for(int v=0;v<h;++v) if(ok[root][v])\
    \ {anchor=v;break;}\n    if(anchor<0) return std::nullopt;\n    std::vector<int>\
    \ image(p,-1);\n    image[root]=anchor;\n    // Distinct matched host children\
    \ have disjoint subtrees, so local witnesses compose.\n    for(int u:pattern.order)\
    \ {\n        if(pattern.children[u].empty()) continue;\n        const int v=image[u];\n\
    \        const auto matching=pair_children(u,v);\n        for(int e:matching.edge_ids)\
    \ {\n            auto [a,b]=edges[e];\n            image[pattern.children[u][a]]=host.children[v][b];\n\
    \        }\n    }\n    return image;\n}\n\n}  // namespace eez::daily\n"
  dependsOn:
  - daily/graph/BipartiteMatching.hpp
  isVerificationFile: false
  path: daily/tree/RootedTreePatternEmbedding.hpp
  requiredBy:
  - tests/daily_rooted_tree_pattern_embedding.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/tree/RootedTreePatternEmbedding.hpp
layout: document
title: "\u6839\u4ED8\u304D\u6728\u30D1\u30BF\u30FC\u30F3\u306E\u57CB\u3081\u8FBC\u307F\
  \ (RootedTreePatternEmbedding)"
---

根付きのパターン木と探索先の根付き森が与えられる。すべての親子辺を保つ、パターンから探索先への頂点の単射を求める。

## 問題例

部署の階層図に、指定した役割と直属関係を満たす小さなパターンを見つけ、対応する部署を列挙する。

## API

- `embed_rooted_tree_pattern(pattern_parent, host_parent, host_anchor = nullopt, compatible = ...)`。
- 親 ID は 0 始まりで、各位置が子の ID。親が子より大きい ID でもよい。根の親は `-1`。パターンは木一つまたは空、探索先は森。
- `host_anchor` を指定するとパターンの根をその頂点に固定する。未指定なら探索先の根以外にも置け、実現可能なパターン根の像のうち ID 最小を使う。子孫の像の辞書順は保証しない。
- `compatible(p,h)` はパターン頂点と探索先頂点の適合性。省略時はすべて適合する。ラベル比較などを渡せる。同じ頂点対では呼び出し順に依存しない判定を返すこと。木構造、部分木の大きさ、固定した根の位置だけで棄却できる組では、コールバックを呼ばない。
- 成功時は各パターン頂点の対応先 ID の列、失敗時は `nullopt`。空パターンは成功した空列。ただし入力の親配列やアンカーは空パターンでも検査する。範囲外の親・アンカーは std::out_of_range、親に閉路がある場合や非空パターンの根が複数なら std::invalid_argument。
- 余分な枝は無視するが、辺を長さ 2 以上の経路に置き換えることはできない。両親配列の長さはそれぞれ `INT_MAX - 1` 以下、各マッチング状態の候補辺数は `INT_MAX` 以下。超過は `std::length_error`。

## 計算量

空でない二つの木では時間 $O(PH\sqrt{P+H})$、領域 $O(PH)$。
$P,H$ はそれぞれパターン・探索先の頂点数で、適合判定を定数時間とします。空パターンまたは $P>H$ なら、親配列とアンカーを検査してから時間・領域 $O(P+H)$ で返る。一般には多くの頂点対を扱うため、大きな木同士には向かない。 C++20、AVX2 不要です。

部分木の組ごとに、パターン側の各子を互いに異なる探索先側の子へ割り当てられるかを二部マッチングで判定する。異なる子の部分木は互いに交わらないため、局所的な割当を連結できる。

```cpp
#include "daily/tree/RootedTreePatternEmbedding.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
    const std::vector<int> pattern{-1, 0};
    const std::vector<int> host{-1, 0, 0, 1};
    const auto map = embed_rooted_tree_pattern(pattern, host, 1);
    assert((map == std::vector<int>{1, 3}));
}
```
