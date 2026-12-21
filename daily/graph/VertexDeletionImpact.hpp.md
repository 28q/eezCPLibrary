---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_vertex_deletion_impact.cpp
    title: tests/daily_vertex_deletion_impact.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/graph/VertexDeletionImpact.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/graph/VertexDeletionImpact.hpp
  bundledCode: "#line 2 \"daily/graph/VertexDeletionImpact.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/VertexDeletionImpact.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct VertexDeletionPiece { int size;std::uint64_t\
    \ mass; };\nstruct VertexDeletionImpact {\n    int remaining_components=0,largest_remaining=0;\n\
    \    std::uint64_t largest_remaining_mass=0,newly_separated_pairs=0;\n    std::vector<VertexDeletionPiece>\
    \ pieces;\n};\n\ninline std::vector<VertexDeletionImpact> vertex_deletion_impact(\n\
    \    int n,std::span<const std::pair<int,int>> edges,std::span<const std::uint64_t>\
    \ vertex_mass={}) {\n    using U=std::uint64_t;\n    using Id=std::size_t;\n \
    \   if(n<0 || (!vertex_mass.empty() && vertex_mass.size()!=static_cast<Id>(n)))\n\
    \        throw std::invalid_argument(\"invalid vertex-deletion size\");\n    U\
    \ sum=0;\n    auto mass=[&](int v){return vertex_mass.empty()?U{1}:vertex_mass[v];};\n\
    \    for(int v=0;v<n;++v) {\n        const U x=mass(v);\n        if(x>std::numeric_limits<U>::max()-sum)\
    \ throw std::overflow_error(\"vertex-deletion mass sum\");\n        sum+=x;\n\
    \    }\n    std::vector<std::vector<Id>> g(n);\n    for(Id i=0;i<edges.size();++i)\
    \ {\n        const auto [u,v]=edges[i];\n        if(u<0 || u>=n || v<0 || v>=n)\
    \ throw std::out_of_range(\"vertex-deletion edge endpoint\");\n        if(u!=v)\
    \ {g[u].push_back(i);g[v].push_back(i);}\n    }\n    struct Frame {int v;Id next;};\n\
    \    std::vector<Frame> stack;\n    std::vector<int> tin(n,-1),low(n),size(n,1),root(n),parent(n,-1);\n\
    \    std::vector<Id> incoming(n,edges.size());\n    std::vector<U> subtree_mass(n);\n\
    \    std::vector<VertexDeletionImpact> result(n);\n    int time=0,components=0,largest_size=0,second_size=0,size_root=-1,mass_root=-1;\n\
    \    U largest_mass=0,second_mass=0;\n    for(int s=0;s<n;++s) if(tin[s]<0) {\n\
    \        ++components;\n        low[s]=tin[s]=time++;root[s]=s;subtree_mass[s]=mass(s);\n\
    \        stack.push_back({s,0});\n        while(!stack.empty()) {\n          \
    \  auto& [u,j]=stack.back();\n            if(j<g[u].size()) {\n              \
    \  const Id id=g[u][j++];\n                if(id==incoming[u]) continue;\n   \
    \             const auto [a,b]=edges[id];\n                const int v=a==u?b:a;\n\
    \                if(tin[v]>=0) {low[u]=std::min(low[u],tin[v]);continue;}\n  \
    \              low[v]=tin[v]=time++;root[v]=s;parent[v]=u;incoming[v]=id;\n  \
    \              subtree_mass[v]=mass(v);stack.push_back({v,0});\n            }\
    \ else {\n                const int v=u,p=parent[v];\n                stack.pop_back();\n\
    \                if(p<0) continue;\n                if(low[v]>=tin[p]) result[p].pieces.push_back({size[v],subtree_mass[v]});\n\
    \                size[p]+=size[v];subtree_mass[p]+=subtree_mass[v];\n        \
    \        low[p]=std::min(low[p],low[v]);\n            }\n        }\n        if(size[s]>largest_size)\
    \ {second_size=largest_size;largest_size=size[s];size_root=s;}\n        else second_size=std::max(second_size,size[s]);\n\
    \        if(subtree_mass[s]>largest_mass) {\n            second_mass=largest_mass;largest_mass=subtree_mass[s];mass_root=s;\n\
    \        } else second_mass=std::max(second_mass,subtree_mass[s]);\n    }\n  \
    \  for(int v=0;v<n;++v) {\n        auto& x=result[v];\n        const int s=root[v];\n\
    \        int remainder=size[s]-1;\n        U remaining_mass=subtree_mass[s]-mass(v);\n\
    \        for(auto p:x.pieces) {remainder-=p.size;remaining_mass-=p.mass;}\n  \
    \      if(remainder) x.pieces.push_back({remainder,remaining_mass});\n       \
    \ x.remaining_components=components-1+static_cast<int>(x.pieces.size());\n   \
    \     x.largest_remaining=s==size_root?second_size:largest_size;\n        x.largest_remaining_mass=s==mass_root?second_mass:largest_mass;\n\
    \        U processed=0;\n        for(auto p:x.pieces) {\n            x.largest_remaining=std::max(x.largest_remaining,p.size);\n\
    \            x.largest_remaining_mass=std::max(x.largest_remaining_mass,p.mass);\n\
    \            x.newly_separated_pairs+=processed*static_cast<U>(p.size);\n    \
    \        processed+=p.size;\n        }\n    }\n    return result;\n}\n}  // namespace\
    \ eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/VertexDeletionImpact.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/graph/VertexDeletionImpact.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct VertexDeletionPiece { int size;std::uint64_t\
    \ mass; };\nstruct VertexDeletionImpact {\n    int remaining_components=0,largest_remaining=0;\n\
    \    std::uint64_t largest_remaining_mass=0,newly_separated_pairs=0;\n    std::vector<VertexDeletionPiece>\
    \ pieces;\n};\n\ninline std::vector<VertexDeletionImpact> vertex_deletion_impact(\n\
    \    int n,std::span<const std::pair<int,int>> edges,std::span<const std::uint64_t>\
    \ vertex_mass={}) {\n    using U=std::uint64_t;\n    using Id=std::size_t;\n \
    \   if(n<0 || (!vertex_mass.empty() && vertex_mass.size()!=static_cast<Id>(n)))\n\
    \        throw std::invalid_argument(\"invalid vertex-deletion size\");\n    U\
    \ sum=0;\n    auto mass=[&](int v){return vertex_mass.empty()?U{1}:vertex_mass[v];};\n\
    \    for(int v=0;v<n;++v) {\n        const U x=mass(v);\n        if(x>std::numeric_limits<U>::max()-sum)\
    \ throw std::overflow_error(\"vertex-deletion mass sum\");\n        sum+=x;\n\
    \    }\n    std::vector<std::vector<Id>> g(n);\n    for(Id i=0;i<edges.size();++i)\
    \ {\n        const auto [u,v]=edges[i];\n        if(u<0 || u>=n || v<0 || v>=n)\
    \ throw std::out_of_range(\"vertex-deletion edge endpoint\");\n        if(u!=v)\
    \ {g[u].push_back(i);g[v].push_back(i);}\n    }\n    struct Frame {int v;Id next;};\n\
    \    std::vector<Frame> stack;\n    std::vector<int> tin(n,-1),low(n),size(n,1),root(n),parent(n,-1);\n\
    \    std::vector<Id> incoming(n,edges.size());\n    std::vector<U> subtree_mass(n);\n\
    \    std::vector<VertexDeletionImpact> result(n);\n    int time=0,components=0,largest_size=0,second_size=0,size_root=-1,mass_root=-1;\n\
    \    U largest_mass=0,second_mass=0;\n    for(int s=0;s<n;++s) if(tin[s]<0) {\n\
    \        ++components;\n        low[s]=tin[s]=time++;root[s]=s;subtree_mass[s]=mass(s);\n\
    \        stack.push_back({s,0});\n        while(!stack.empty()) {\n          \
    \  auto& [u,j]=stack.back();\n            if(j<g[u].size()) {\n              \
    \  const Id id=g[u][j++];\n                if(id==incoming[u]) continue;\n   \
    \             const auto [a,b]=edges[id];\n                const int v=a==u?b:a;\n\
    \                if(tin[v]>=0) {low[u]=std::min(low[u],tin[v]);continue;}\n  \
    \              low[v]=tin[v]=time++;root[v]=s;parent[v]=u;incoming[v]=id;\n  \
    \              subtree_mass[v]=mass(v);stack.push_back({v,0});\n            }\
    \ else {\n                const int v=u,p=parent[v];\n                stack.pop_back();\n\
    \                if(p<0) continue;\n                if(low[v]>=tin[p]) result[p].pieces.push_back({size[v],subtree_mass[v]});\n\
    \                size[p]+=size[v];subtree_mass[p]+=subtree_mass[v];\n        \
    \        low[p]=std::min(low[p],low[v]);\n            }\n        }\n        if(size[s]>largest_size)\
    \ {second_size=largest_size;largest_size=size[s];size_root=s;}\n        else second_size=std::max(second_size,size[s]);\n\
    \        if(subtree_mass[s]>largest_mass) {\n            second_mass=largest_mass;largest_mass=subtree_mass[s];mass_root=s;\n\
    \        } else second_mass=std::max(second_mass,subtree_mass[s]);\n    }\n  \
    \  for(int v=0;v<n;++v) {\n        auto& x=result[v];\n        const int s=root[v];\n\
    \        int remainder=size[s]-1;\n        U remaining_mass=subtree_mass[s]-mass(v);\n\
    \        for(auto p:x.pieces) {remainder-=p.size;remaining_mass-=p.mass;}\n  \
    \      if(remainder) x.pieces.push_back({remainder,remaining_mass});\n       \
    \ x.remaining_components=components-1+static_cast<int>(x.pieces.size());\n   \
    \     x.largest_remaining=s==size_root?second_size:largest_size;\n        x.largest_remaining_mass=s==mass_root?second_mass:largest_mass;\n\
    \        U processed=0;\n        for(auto p:x.pieces) {\n            x.largest_remaining=std::max(x.largest_remaining,p.size);\n\
    \            x.largest_remaining_mass=std::max(x.largest_remaining_mass,p.mass);\n\
    \            x.newly_separated_pairs+=processed*static_cast<U>(p.size);\n    \
    \        processed+=p.size;\n        }\n    }\n    return result;\n}\n}  // namespace\
    \ eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/graph/VertexDeletionImpact.hpp
  requiredBy:
  - tests/daily_vertex_deletion_impact.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/graph/VertexDeletionImpact.hpp
layout: document
title: "\u5404\u9802\u70B9\u306E\u524A\u9664\u306B\u3088\u308B\u9023\u7D50\u6210\u5206\
  \u306E\u5909\u5316 (VertexDeletionImpact)"
---

頂点に非負の質量を持つ無向多重グラフが与えられる。各頂点を一つだけ削除した場合について、分裂した成分のサイズと質量、残る最大成分、新たに分離する頂点対数を求める。

## 問題例

通信拠点一つが停止する場合をすべて比較し、孤立する地域の規模や、停止前に通信できたのに通信できなくなる端末ペア数を調べる。

## API

- `vertex_deletion_impact(n,edges,vertex_mass={})` は各削除頂点の結果を頂点 ID 順に返す。質量を省略するか空列を渡すとすべて 1。空でなければ長さは $N$。自己ループ・平行辺を許す。
- `pieces` は削除点の元の成分から残った非空成分の `{size,mass}` の列。順序は未規定。影響のない他成分を含まない。
- `remaining_components`・`largest_remaining`・`largest_remaining_mass` は、影響のない成分も含めたグラフ全体の残存成分数・最大サイズ・最大質量。
- `newly_separated_pairs`: 削除前は連結、削除後は非連結な、残った異なる頂点の順序なし対の数。削除点自身は含めない。
- 削除前の全頂点の質量の総和が `uint64_t` を超えると `std::overflow_error`。頂点が残らなければ最大サイズ・質量は 0。

## 計算量

時間・領域 $O(N+M)$。
$N,M$ は頂点数・辺数。各 DFS 木辺は削除結果の片を高々一つ作るため、全 `pieces` の長さの和は $O(N)$ です。特定二頂点の削除後連結性には `BlockCutForest` を使えます。 C++20、AVX2 不要です。

DFS の lowlink で、親頂点を消すと独立する子部分木を見つける。各片の頂点数と質量を積み上げ、残り側と影響を受けない連結成分も加味する。

```cpp
#include "daily/graph/VertexDeletionImpact.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
    const std::vector<std::pair<int,int>> edges{ {0, 1}, {1, 2}, {1, 3} };
    const auto impact = vertex_deletion_impact(4, edges);
    assert(impact[1].remaining_components == 3 && impact[1].newly_separated_pairs == 3);
}
```
