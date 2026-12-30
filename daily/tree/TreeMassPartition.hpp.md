---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_graph_constrained_spanning.cpp
    title: tests/daily_graph_constrained_spanning.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/tree/TreeMassPartition.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/tree/TreeMassPartition.hpp
  bundledCode: "#line 2 \"daily/tree/TreeMassPartition.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/tree/TreeMassPartition.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct MassCutEdge { int u,v; std::uint64_t cost; };\n\
    struct MassPartition { std::uint64_t cost; std::vector<std::size_t> cut_edges;\
    \ std::vector<int> component; };\n\ninline std::optional<MassPartition> partition_tree_mass(std::span<const\
    \ std::size_t> mass,\n    std::span<const MassCutEdge> edges,std::size_t capacity)\
    \ {\n    using Id=std::size_t;\n    using W=std::uint64_t;\n    if (mass.size()>static_cast<Id>(std::numeric_limits<int>::max())\
    \ ||\n        capacity==std::numeric_limits<Id>::max()) throw std::length_error(\"\
    mass partition size\");\n    const int n=static_cast<int>(mass.size());\n    const\
    \ Id width=capacity+1,nil=edges.size();\n    std::vector<std::vector<Id>> adj(n);\n\
    \    W max_cost=0;\n    for (Id i=0;i<edges.size();++i) {\n        const auto\
    \ [u,v,w]=edges[i];\n        if (u<0 || u>=n || v<0 || v>=n) throw std::out_of_range(\"\
    mass partition edge\");\n        if (w>std::numeric_limits<W>::max()-max_cost)\
    \ throw std::overflow_error(\"mass cut cost sum\");\n        max_cost+=w;\n  \
    \      adj[u].push_back(i); adj[v].push_back(i);\n    }\n    auto other=[&](Id\
    \ e,int a) { return edges[e].u==a ? edges[e].v : edges[e].u; };\n    std::vector<int>\
    \ parent(n,-2),order,roots;\n    std::vector<Id> incoming(n,nil);\n    for (int\
    \ s=0;s<n;++s) if (parent[s]==-2) {\n        Id start=order.size();parent[s]=-1;roots.push_back(s);order.push_back(s);\n\
    \        for (Id i=start;i<order.size();++i) {\n            const int u=order[i];\n\
    \            for (Id e:adj[u]) if (e!=incoming[u]) {\n                const int\
    \ v=other(e,u);\n                if (parent[v]!=-2) throw std::invalid_argument(\"\
    mass partition requires a forest\");\n                parent[v]=u;incoming[v]=e;order.push_back(v);\n\
    \            }\n        }\n    }\n    for (Id w:mass) if (w>capacity) return std::nullopt;\n\
    \    struct Record { Id child_mass; bool cut; };\n    std::vector<std::vector<std::optional<W>>>\
    \ dp(n);\n    std::vector<std::vector<Record>> choice(n);\n    std::vector<Id>\
    \ best(n);\n    for (Id i=order.size();i-->0;) {\n        const int u=order[i];\n\
    \        auto& d=dp[u];\n        d.resize(width); d[mass[u]]=0;\n        for (Id\
    \ e:adj[u]) if (e!=incoming[u]) {\n            const int v=other(e,u);\n     \
    \       const auto& h=dp[v];\n            std::vector<std::optional<W>> next(width);\n\
    \            choice[v].resize(width);\n            auto relax=[&](Id at,W val,Id\
    \ child,bool cut) {\n                if (!next[at] || val<*next[at]) { next[at]=val;choice[v][at]={child,cut};\
    \ }\n            };\n            for (Id a=0;a<width;++a) if (d[a]) {\n      \
    \          relax(a,*d[a]+*h[best[v]]+edges[e].cost,best[v],true);\n          \
    \      for (Id b=0;b<=capacity-a;++b) if (h[b]) relax(a+b,*d[a]+*h[b],b,false);\n\
    \            }\n            d.swap(next);\n        }\n        Id j=0;\n      \
    \  while (!d[j]) ++j; // Cutting all child edges is always feasible.\n       \
    \ best[u]=j;\n        for (;j<width;++j) if (d[j] && *d[j]<*d[best[u]]) best[u]=j;\n\
    \    }\n    MassPartition result{0,{},std::vector<int>(n)};\n    std::vector<bool>\
    \ cut(edges.size());\n    std::vector<std::pair<int,Id>> jobs;\n    for (int r:roots)\
    \ { jobs.emplace_back(r,best[r]);result.cost+=*dp[r][best[r]]; }\n    for (Id\
    \ i=0;i<jobs.size();++i) {\n        auto [u,s]=jobs[i];\n        for (auto it=adj[u].rbegin();it!=adj[u].rend();++it)\
    \ if (*it!=incoming[u]) {\n            const int v=other(*it,u);\n           \
    \ const auto [mass_v,separate]=choice[v][s];\n            jobs.emplace_back(v,mass_v);\n\
    \            if (separate) cut[*it]=true; else s-=mass_v;\n        }\n    }\n\
    \    int components=0;\n    for (int u:order)\n        result.component[u]=parent[u]==-1\
    \ || cut[incoming[u]] ? components++ : result.component[parent[u]];\n    for (Id\
    \ e=0;e<cut.size();++e) if (cut[e]) result.cut_edges.push_back(e);\n    return\
    \ result;\n}\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/tree/TreeMassPartition.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/tree/TreeMassPartition.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct MassCutEdge { int u,v; std::uint64_t cost; };\n\
    struct MassPartition { std::uint64_t cost; std::vector<std::size_t> cut_edges;\
    \ std::vector<int> component; };\n\ninline std::optional<MassPartition> partition_tree_mass(std::span<const\
    \ std::size_t> mass,\n    std::span<const MassCutEdge> edges,std::size_t capacity)\
    \ {\n    using Id=std::size_t;\n    using W=std::uint64_t;\n    if (mass.size()>static_cast<Id>(std::numeric_limits<int>::max())\
    \ ||\n        capacity==std::numeric_limits<Id>::max()) throw std::length_error(\"\
    mass partition size\");\n    const int n=static_cast<int>(mass.size());\n    const\
    \ Id width=capacity+1,nil=edges.size();\n    std::vector<std::vector<Id>> adj(n);\n\
    \    W max_cost=0;\n    for (Id i=0;i<edges.size();++i) {\n        const auto\
    \ [u,v,w]=edges[i];\n        if (u<0 || u>=n || v<0 || v>=n) throw std::out_of_range(\"\
    mass partition edge\");\n        if (w>std::numeric_limits<W>::max()-max_cost)\
    \ throw std::overflow_error(\"mass cut cost sum\");\n        max_cost+=w;\n  \
    \      adj[u].push_back(i); adj[v].push_back(i);\n    }\n    auto other=[&](Id\
    \ e,int a) { return edges[e].u==a ? edges[e].v : edges[e].u; };\n    std::vector<int>\
    \ parent(n,-2),order,roots;\n    std::vector<Id> incoming(n,nil);\n    for (int\
    \ s=0;s<n;++s) if (parent[s]==-2) {\n        Id start=order.size();parent[s]=-1;roots.push_back(s);order.push_back(s);\n\
    \        for (Id i=start;i<order.size();++i) {\n            const int u=order[i];\n\
    \            for (Id e:adj[u]) if (e!=incoming[u]) {\n                const int\
    \ v=other(e,u);\n                if (parent[v]!=-2) throw std::invalid_argument(\"\
    mass partition requires a forest\");\n                parent[v]=u;incoming[v]=e;order.push_back(v);\n\
    \            }\n        }\n    }\n    for (Id w:mass) if (w>capacity) return std::nullopt;\n\
    \    struct Record { Id child_mass; bool cut; };\n    std::vector<std::vector<std::optional<W>>>\
    \ dp(n);\n    std::vector<std::vector<Record>> choice(n);\n    std::vector<Id>\
    \ best(n);\n    for (Id i=order.size();i-->0;) {\n        const int u=order[i];\n\
    \        auto& d=dp[u];\n        d.resize(width); d[mass[u]]=0;\n        for (Id\
    \ e:adj[u]) if (e!=incoming[u]) {\n            const int v=other(e,u);\n     \
    \       const auto& h=dp[v];\n            std::vector<std::optional<W>> next(width);\n\
    \            choice[v].resize(width);\n            auto relax=[&](Id at,W val,Id\
    \ child,bool cut) {\n                if (!next[at] || val<*next[at]) { next[at]=val;choice[v][at]={child,cut};\
    \ }\n            };\n            for (Id a=0;a<width;++a) if (d[a]) {\n      \
    \          relax(a,*d[a]+*h[best[v]]+edges[e].cost,best[v],true);\n          \
    \      for (Id b=0;b<=capacity-a;++b) if (h[b]) relax(a+b,*d[a]+*h[b],b,false);\n\
    \            }\n            d.swap(next);\n        }\n        Id j=0;\n      \
    \  while (!d[j]) ++j; // Cutting all child edges is always feasible.\n       \
    \ best[u]=j;\n        for (;j<width;++j) if (d[j] && *d[j]<*d[best[u]]) best[u]=j;\n\
    \    }\n    MassPartition result{0,{},std::vector<int>(n)};\n    std::vector<bool>\
    \ cut(edges.size());\n    std::vector<std::pair<int,Id>> jobs;\n    for (int r:roots)\
    \ { jobs.emplace_back(r,best[r]);result.cost+=*dp[r][best[r]]; }\n    for (Id\
    \ i=0;i<jobs.size();++i) {\n        auto [u,s]=jobs[i];\n        for (auto it=adj[u].rbegin();it!=adj[u].rend();++it)\
    \ if (*it!=incoming[u]) {\n            const int v=other(*it,u);\n           \
    \ const auto [mass_v,separate]=choice[v][s];\n            jobs.emplace_back(v,mass_v);\n\
    \            if (separate) cut[*it]=true; else s-=mass_v;\n        }\n    }\n\
    \    int components=0;\n    for (int u:order)\n        result.component[u]=parent[u]==-1\
    \ || cut[incoming[u]] ? components++ : result.component[parent[u]];\n    for (Id\
    \ e=0;e<cut.size();++e) if (cut[e]) result.cut_edges.push_back(e);\n    return\
    \ result;\n}\n}  // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/tree/TreeMassPartition.hpp
  requiredBy:
  - tests/daily_graph_constrained_spanning.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/tree/TreeMassPartition.hpp
layout: document
title: "\u68EE\u306E\u6210\u5206\u91CD\u91CF\u5236\u7D04\u4ED8\u304D\u6700\u5C0F\u5207\
  \u65AD"
---

各頂点に非負整数の重さ、各辺に非負の切断費用を持つ無向森が与えられる。各成分の重さの和が上限 $B$ 以下となる最小費用の切断を求める。

## 問題例

重み付き森から辺を削除し、各連結成分の頂点重み和が上限以下となるよう削除費用の総和を最小化する。

親につながる成分の重さを状態とし、辺を残す・切る二通りを木 DP で比較する。

## API

`partition_tree_mass(mass, edges, capacity)`: 頂点重量列、`MassCutEdge{u,v,cost}`、成分上限を受け取ります。
戻り値は `optional<MassPartition>`。解の `cost`、`cut_edges`、`component` は最小切断費用、切断した辺の入力番号の昇順列、頂点ごとの成分番号です。
入力の森と辺費用を検査した後、一つでも重量が上限を超える頂点があれば `nullopt`。全頂点が上限以下なら、全辺を切れば必ず実現できます。
重さや費用 $0$、空の森も許します。自己ループ・平行辺を含む森でない入力は例外です。
辺費用の総和は `uint64_t` に収まる必要があり、超過は `std::overflow_error`。頂点重量と上限は `size_t` で、上限には `SIZE_MAX` を指定できない（`std::length_error`）。

## 計算量

頂点数を $N$、辺数を $M$ として、DP を行う場合の時間 $O(N(B+1)+M(B+1)^2)$、領域 $O(N(B+1))$。重さの実測総和で上限を縮めず、各頂点で長さ $B+1$ の表を持つので、上限が小さい入力向け。
重すぎる頂点がある場合は DP を作らず、検査だけで時間・領域 $O(N+M)$。

```cpp
#include "daily/tree/TreeMassPartition.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
    const std::vector<std::size_t> mass{2, 1, 2};
    const std::vector<MassCutEdge> edges{ {0, 1, 7}, {1, 2, 3} };
    assert(partition_tree_mass(mass, edges, 3)->cost == 3);
}
```
