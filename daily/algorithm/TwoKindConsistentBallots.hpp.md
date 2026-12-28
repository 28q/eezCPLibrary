---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/graph/BipartiteMatching.hpp
    title: "\u4E8C\u90E8\u6700\u5927\u30DE\u30C3\u30C1\u30F3\u30B0\u30FB\u6700\u5C0F\
      \u9802\u70B9\u88AB\u8986"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_30.cpp
    title: tests/multiset_expansion_30.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_30_samples.cpp
    title: tests/multiset_expansion_30_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/TwoKindConsistentBallots.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoKindConsistentBallots.hpp
  bundledCode: "#line 2 \"daily/algorithm/TwoKindConsistentBallots.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/TwoKindConsistentBallots.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <span>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\n#line 2 \"daily/graph/BipartiteMatching.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/graph/BipartiteMatching.hpp.html\n\
    \n#include <algorithm>\n#line 6 \"daily/graph/BipartiteMatching.hpp\"\n#include\
    \ <limits>\n#line 11 \"daily/graph/BipartiteMatching.hpp\"\n\nnamespace eez::daily\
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
    }\n\n} // namespace eez::daily\n#line 11 \"daily/algorithm/TwoKindConsistentBallots.hpp\"\
    \n\nnamespace eez::daily {\nstruct KeepRejectBallot {\n    bool keep_first;\n\
    \    std::uint32_t keep, discard;\n};\ninline std::vector<std::size_t> two_kind_consistent_ballots(std::span<const\
    \ KeepRejectBallot> v) {\n    if (v.size() > 2000)\n        throw std::length_error(\"\
    ballots\");\n    std::vector<std::size_t> a, b;\n    for (std::size_t i = 0; i\
    \ < v.size(); ++i)\n        (v[i].keep_first ? a : b).push_back(i);\n    std::vector<std::pair<int,\
    \ int>> edges;\n    for (int i = 0; i < int(a.size()); ++i)\n        for (int\
    \ j = 0; j < int(b.size()); ++j)\n            if (v[a[i]].keep == v[b[j]].discard\
    \ || v[a[i]].discard == v[b[j]].keep)\n                edges.emplace_back(i, j);\n\
    \    auto m = bipartite_matching(static_cast<int>(a.size()), static_cast<int>(b.size()),\
    \ edges);\n    std::vector<bool> omit(v.size());\n    for (auto i : m.left_cover)\n\
    \        omit[a[i]] = true;\n    for (auto j : m.right_cover)\n        omit[b[j]]\
    \ = true;\n    std::vector<std::size_t> out;\n    for (std::size_t i = 0; i <\
    \ v.size(); ++i)\n        if (!omit[i])\n            out.push_back(i);\n    return\
    \ out;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoKindConsistentBallots.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/TwoKindConsistentBallots.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <span>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\n#include \"../graph/BipartiteMatching.hpp\"\
    \n\nnamespace eez::daily {\nstruct KeepRejectBallot {\n    bool keep_first;\n\
    \    std::uint32_t keep, discard;\n};\ninline std::vector<std::size_t> two_kind_consistent_ballots(std::span<const\
    \ KeepRejectBallot> v) {\n    if (v.size() > 2000)\n        throw std::length_error(\"\
    ballots\");\n    std::vector<std::size_t> a, b;\n    for (std::size_t i = 0; i\
    \ < v.size(); ++i)\n        (v[i].keep_first ? a : b).push_back(i);\n    std::vector<std::pair<int,\
    \ int>> edges;\n    for (int i = 0; i < int(a.size()); ++i)\n        for (int\
    \ j = 0; j < int(b.size()); ++j)\n            if (v[a[i]].keep == v[b[j]].discard\
    \ || v[a[i]].discard == v[b[j]].keep)\n                edges.emplace_back(i, j);\n\
    \    auto m = bipartite_matching(static_cast<int>(a.size()), static_cast<int>(b.size()),\
    \ edges);\n    std::vector<bool> omit(v.size());\n    for (auto i : m.left_cover)\n\
    \        omit[a[i]] = true;\n    for (auto j : m.right_cover)\n        omit[b[j]]\
    \ = true;\n    std::vector<std::size_t> out;\n    for (std::size_t i = 0; i <\
    \ v.size(); ++i)\n        if (!omit[i])\n            out.push_back(i);\n    return\
    \ out;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/graph/BipartiteMatching.hpp
  isVerificationFile: false
  path: daily/algorithm/TwoKindConsistentBallots.hpp
  requiredBy:
  - tests/multiset_expansion_30_samples.cpp
  - tests/multiset_expansion_30.cpp
  timestamp: '2026-12-28 17:11:29+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/TwoKindConsistentBallots.hpp
layout: document
title: "\u4E00\u65B9\u306E\u7A2E\u985E\u306E\u54C1\u3092\u6B8B\u3057\u4ED6\u65B9\u3092\
  \u5916\u3059\u4E8C\u6761\u4EF6\u3092\u3001\u540C\u6642\u306B\u6E80\u305F\u305B\u308B\
  \u6700\u591A\u7968\u3092\u6C42\u3081\u308B"
---

各投票者は二種類のうち一方の品を残し、他種類の品を外すことを要求する。同じ品を残すか外すかは全員に共通。 矛盾なく全条件を満たせる投票者の最大集合を返す。

## API

`two_kind_consistent_ballots(votes)`。KeepRejectBallotのkeep_firstは第一種類の品を残すか、keepとdiscardは各種類内の品ID。投票2000件以下。

~~~cpp
#include "daily/algorithm/TwoKindConsistentBallots.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<KeepRejectBallot> v{ {true,1,2},{false,2,1} };assert(two_kind_consistent_ballots(v).size()==1);
}
~~~

## 正当性と計算量

同じ種類を残す投票同士は矛盾しない。反対の投票のどちらかのkeepが他方のdiscardに一致するときだけ辺を張ると、満たせる集合は二部グラフの独立集合になる。既存の二部マッチングから最小頂点被覆を求め、その補集合を返す。

票数 $N$、矛盾辺数 $E$ で時間 $O(N^2+E\sqrt N)$、空間 $O(N+E)$。
