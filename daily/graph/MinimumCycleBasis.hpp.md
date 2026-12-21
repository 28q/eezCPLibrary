---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/UnionFind.hpp
    title: "Union-Find\uFF08\u9023\u7D50\u6210\u5206\u30FB\u30B5\u30A4\u30BA\u30FB\
      \u6210\u5206\u4E00\u89A7\uFF09"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_minimum_cycle_basis.cpp
    title: tests/daily_minimum_cycle_basis.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/graph/MinimumCycleBasis.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/graph/MinimumCycleBasis.hpp
  bundledCode: "#line 2 \"daily/graph/MinimumCycleBasis.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/MinimumCycleBasis.hpp.html\n\
    #line 2 \"daily/data-structure/UnionFind.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/UnionFind.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nstruct UnionFind {\n    explicit UnionFind(std::uint32_t\
    \ n) : parent_(checked(n), -1), components_(n) {}\n\n    std::int32_t leader(std::int32_t\
    \ x) noexcept {\n        while (parent_[x] >= 0) {\n            const auto p =\
    \ parent_[x];\n            if (parent_[p] >= 0) parent_[x] = parent_[p];\n   \
    \         x = p;\n        }\n        return x;\n    }\n    bool same(std::int32_t\
    \ x, std::int32_t y) noexcept { return leader(x) == leader(y); }\n    bool merge(std::int32_t\
    \ x, std::int32_t y) noexcept {\n        x = leader(x); y = leader(y);\n     \
    \   if (x == y) return false;\n        if (parent_[x] > parent_[y]) std::swap(x,\
    \ y);\n        parent_[x] += parent_[y];\n        parent_[y] = x;\n        --components_;\n\
    \        return true;\n    }\n    std::int32_t size(std::int32_t x) noexcept {\
    \ return -parent_[leader(x)]; }\n    std::uint32_t component_count() const noexcept\
    \ { return components_; }\n\n    std::vector<std::vector<std::int32_t>> groups()\
    \ {\n        std::vector<std::vector<std::int32_t>> result;\n        result.reserve(components_);\n\
    \        std::vector<std::int32_t> id(parent_.size(), -1);\n        for (std::int32_t\
    \ v = 0; std::size_t(v) < parent_.size(); ++v) {\n            const auto r = leader(v);\n\
    \            if (id[r] < 0) {\n                id[r] = static_cast<std::int32_t>(result.size());\n\
    \                result.emplace_back().reserve(-parent_[r]);\n            }\n\
    \            result[id[r]].push_back(v);\n        }\n        return result;\n\
    \    }\n\nprivate:\n    static std::size_t checked(std::uint32_t n) {\n      \
    \  if (n > std::uint32_t(std::numeric_limits<std::int32_t>::max()))\n        \
    \    throw std::length_error(\"UnionFind size\");\n        return n;\n    }\n\
    \    std::vector<std::int32_t> parent_;\n    std::uint32_t components_;\n};\n\n\
    namespace eez::daily { using ::UnionFind; }\n#line 4 \"daily/graph/MinimumCycleBasis.hpp\"\
    \n#include <algorithm>\n#include <bit>\n#line 8 \"daily/graph/MinimumCycleBasis.hpp\"\
    \n#include <functional>\n#line 10 \"daily/graph/MinimumCycleBasis.hpp\"\n#include\
    \ <queue>\n#include <span>\n#line 13 \"daily/graph/MinimumCycleBasis.hpp\"\n#include\
    \ <tuple>\n#line 16 \"daily/graph/MinimumCycleBasis.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct CycleBasisEdge { int u,v; std::uint64_t weight; };\nstruct MinimumBasisCycle\
    \ {\n    std::uint64_t weight;\n    std::vector<int> vertices; // First vertex\
    \ is repeated at the end.\n    std::vector<std::size_t> edges;\n};\n\ninline std::vector<MinimumBasisCycle>\
    \ minimum_cycle_basis(\n    int n,std::span<const CycleBasisEdge> edges) {\n \
    \   using Id=std::size_t;\n    using U=std::uint64_t;\n    using Score=std::pair<U,int>;\n\
    \    if(n<0) throw std::invalid_argument(\"negative cycle basis size\");\n   \
    \ if(n>std::numeric_limits<int>::max()/2) throw std::length_error(\"cycle basis\
    \ doubled vertex count\");\n    constexpr U limit=std::numeric_limits<std::int64_t>::max();\n\
    \    const Id missing=edges.size();\n    U total=0;\n    UnionFind forest(n);\n\
    \    std::vector<std::vector<Id>> adj(n);\n    std::vector<Id> cotree,coordinate(edges.size(),missing);\n\
    \    for(Id e=0;e<edges.size();++e) {\n        const auto [u,v,w]=edges[e];\n\
    \        if(u<0 || u>=n || v<0 || v>=n) throw std::out_of_range(\"cycle basis\
    \ endpoint\");\n        if(w>limit-total) throw std::overflow_error(\"cycle basis\
    \ edge weight sum\");\n        total+=w;\n        adj[u].push_back(e);\n     \
    \   if(u!=v) adj[v].push_back(e);\n        if(!forest.merge(u,v)) {coordinate[e]=cotree.size();cotree.push_back(e);}\n\
    \    }\n    const Id rank=cotree.size(),words=rank/64+Id(rank%64!=0);\n    if(!rank)\
    \ return {};\n    auto bit=[](Id x){return U{1}<<(x%64);};\n    auto active=[&](const\
    \ std::vector<U>& s,Id x){return (s[x/64]&bit(x))!=0;};\n    std::vector<std::vector<U>>\
    \ support(rank,std::vector<U>(words));\n    for(Id i=0;i<rank;++i) support[i][i/64]|=bit(i);\n\
    \    std::vector<MinimumBasisCycle> out;\n    out.reserve(rank);\n    const Score\
    \ inf{std::numeric_limits<U>::max(),0};\n    std::vector<Score> dist(2*n);\n \
    \   std::vector<int> predecessor(2*n);\n    std::vector<Id> previous_edge(2*n);\n\
    \    for(Id i=0;i<rank;++i) {\n        const auto& s=support[i];\n        std::vector<bool>\
    \ root(n);\n        for(Id j=0;j<rank;++j) if(active(s,j)) {\n            auto\
    \ [u,v,w]=edges[cotree[j]];(void)w;\n            root[u]=root[v]=true;\n     \
    \   }\n        Score best=inf;\n        MinimumBasisCycle cycle{};\n        //\
    \ An odd cycle contains a supported edge, so one of these roots lies on it.\n\
    \        for(int r=0;r<n;++r) if(root[r]) {\n            std::fill(dist.begin(),dist.end(),inf);\n\
    \            using Entry=std::tuple<U,int,int>;\n            std::priority_queue<Entry,std::vector<Entry>,std::greater<Entry>>\
    \ queue;\n            const int start=2*r,goal=start+1;\n            dist[start]={0,0};queue.emplace(0,0,start);\n\
    \            while(!queue.empty()) {\n                const auto [cost,steps,x]=queue.top();queue.pop();\n\
    \                const Score score{cost,steps};\n                if(score!=dist[x])\
    \ continue;\n                if(score>=best) break;\n                if(x==goal)\
    \ {\n                    best=score;cycle={cost,{},{}};\n                    for(int\
    \ y=goal;y!=start;y=predecessor[y]) {\n                        cycle.vertices.push_back(y/2);\n\
    \                        cycle.edges.push_back(previous_edge[y]);\n          \
    \          }\n                    cycle.vertices.push_back(r);\n             \
    \       std::reverse(cycle.vertices.begin(),cycle.vertices.end());\n         \
    \           std::reverse(cycle.edges.begin(),cycle.edges.end());\n           \
    \         break;\n                }\n                const int u=x/2;\n      \
    \          for(Id e:adj[u]) {\n                    const auto [a,b,w]=edges[e];\n\
    \                    const bool toggle=coordinate[e]!=missing && active(s,coordinate[e]);\n\
    \                    const int y=2*(a==u?b:a)+((x&1)^int(toggle));\n         \
    \           const Score d{cost+w,steps+1}; // cost and w are each <= INT64_MAX.\n\
    \                    if(d.first<=total && d<dist[y] && d<best) {\n           \
    \             dist[y]=d;predecessor[y]=x;previous_edge[y]=e;\n               \
    \         queue.emplace(d.first,d.second,y);\n                    }\n        \
    \        }\n            }\n        }\n        if(best==inf) throw std::logic_error(\"\
    missing odd cycle for nonzero support\");\n        std::vector<U> signature(words);\n\
    \        for(Id e:cycle.edges) if(coordinate[e]!=missing) {\n            const\
    \ Id j=coordinate[e];\n            signature[j/64]^=bit(j);\n        }\n     \
    \   for(Id j=i+1;j<rank;++j) {\n            unsigned parity=0;\n            for(Id\
    \ k=0;k<words;++k) parity^=std::popcount(signature[k]&support[j][k])&1U;\n   \
    \         if(parity) for(Id k=0;k<words;++k) support[j][k]^=s[k];\n        }\n\
    \        out.push_back(std::move(cycle));\n    }\n    return out;\n}\n}  // namespace\
    \ eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/MinimumCycleBasis.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/graph/MinimumCycleBasis.hpp.html\n\
    #include \"../data-structure/UnionFind.hpp\"\n#include <algorithm>\n#include <bit>\n\
    #include <cstddef>\n#include <cstdint>\n#include <functional>\n#include <limits>\n\
    #include <queue>\n#include <span>\n#include <stdexcept>\n#include <tuple>\n#include\
    \ <utility>\n#include <vector>\n\nnamespace eez::daily {\nstruct CycleBasisEdge\
    \ { int u,v; std::uint64_t weight; };\nstruct MinimumBasisCycle {\n    std::uint64_t\
    \ weight;\n    std::vector<int> vertices; // First vertex is repeated at the end.\n\
    \    std::vector<std::size_t> edges;\n};\n\ninline std::vector<MinimumBasisCycle>\
    \ minimum_cycle_basis(\n    int n,std::span<const CycleBasisEdge> edges) {\n \
    \   using Id=std::size_t;\n    using U=std::uint64_t;\n    using Score=std::pair<U,int>;\n\
    \    if(n<0) throw std::invalid_argument(\"negative cycle basis size\");\n   \
    \ if(n>std::numeric_limits<int>::max()/2) throw std::length_error(\"cycle basis\
    \ doubled vertex count\");\n    constexpr U limit=std::numeric_limits<std::int64_t>::max();\n\
    \    const Id missing=edges.size();\n    U total=0;\n    UnionFind forest(n);\n\
    \    std::vector<std::vector<Id>> adj(n);\n    std::vector<Id> cotree,coordinate(edges.size(),missing);\n\
    \    for(Id e=0;e<edges.size();++e) {\n        const auto [u,v,w]=edges[e];\n\
    \        if(u<0 || u>=n || v<0 || v>=n) throw std::out_of_range(\"cycle basis\
    \ endpoint\");\n        if(w>limit-total) throw std::overflow_error(\"cycle basis\
    \ edge weight sum\");\n        total+=w;\n        adj[u].push_back(e);\n     \
    \   if(u!=v) adj[v].push_back(e);\n        if(!forest.merge(u,v)) {coordinate[e]=cotree.size();cotree.push_back(e);}\n\
    \    }\n    const Id rank=cotree.size(),words=rank/64+Id(rank%64!=0);\n    if(!rank)\
    \ return {};\n    auto bit=[](Id x){return U{1}<<(x%64);};\n    auto active=[&](const\
    \ std::vector<U>& s,Id x){return (s[x/64]&bit(x))!=0;};\n    std::vector<std::vector<U>>\
    \ support(rank,std::vector<U>(words));\n    for(Id i=0;i<rank;++i) support[i][i/64]|=bit(i);\n\
    \    std::vector<MinimumBasisCycle> out;\n    out.reserve(rank);\n    const Score\
    \ inf{std::numeric_limits<U>::max(),0};\n    std::vector<Score> dist(2*n);\n \
    \   std::vector<int> predecessor(2*n);\n    std::vector<Id> previous_edge(2*n);\n\
    \    for(Id i=0;i<rank;++i) {\n        const auto& s=support[i];\n        std::vector<bool>\
    \ root(n);\n        for(Id j=0;j<rank;++j) if(active(s,j)) {\n            auto\
    \ [u,v,w]=edges[cotree[j]];(void)w;\n            root[u]=root[v]=true;\n     \
    \   }\n        Score best=inf;\n        MinimumBasisCycle cycle{};\n        //\
    \ An odd cycle contains a supported edge, so one of these roots lies on it.\n\
    \        for(int r=0;r<n;++r) if(root[r]) {\n            std::fill(dist.begin(),dist.end(),inf);\n\
    \            using Entry=std::tuple<U,int,int>;\n            std::priority_queue<Entry,std::vector<Entry>,std::greater<Entry>>\
    \ queue;\n            const int start=2*r,goal=start+1;\n            dist[start]={0,0};queue.emplace(0,0,start);\n\
    \            while(!queue.empty()) {\n                const auto [cost,steps,x]=queue.top();queue.pop();\n\
    \                const Score score{cost,steps};\n                if(score!=dist[x])\
    \ continue;\n                if(score>=best) break;\n                if(x==goal)\
    \ {\n                    best=score;cycle={cost,{},{}};\n                    for(int\
    \ y=goal;y!=start;y=predecessor[y]) {\n                        cycle.vertices.push_back(y/2);\n\
    \                        cycle.edges.push_back(previous_edge[y]);\n          \
    \          }\n                    cycle.vertices.push_back(r);\n             \
    \       std::reverse(cycle.vertices.begin(),cycle.vertices.end());\n         \
    \           std::reverse(cycle.edges.begin(),cycle.edges.end());\n           \
    \         break;\n                }\n                const int u=x/2;\n      \
    \          for(Id e:adj[u]) {\n                    const auto [a,b,w]=edges[e];\n\
    \                    const bool toggle=coordinate[e]!=missing && active(s,coordinate[e]);\n\
    \                    const int y=2*(a==u?b:a)+((x&1)^int(toggle));\n         \
    \           const Score d{cost+w,steps+1}; // cost and w are each <= INT64_MAX.\n\
    \                    if(d.first<=total && d<dist[y] && d<best) {\n           \
    \             dist[y]=d;predecessor[y]=x;previous_edge[y]=e;\n               \
    \         queue.emplace(d.first,d.second,y);\n                    }\n        \
    \        }\n            }\n        }\n        if(best==inf) throw std::logic_error(\"\
    missing odd cycle for nonzero support\");\n        std::vector<U> signature(words);\n\
    \        for(Id e:cycle.edges) if(coordinate[e]!=missing) {\n            const\
    \ Id j=coordinate[e];\n            signature[j/64]^=bit(j);\n        }\n     \
    \   for(Id j=i+1;j<rank;++j) {\n            unsigned parity=0;\n            for(Id\
    \ k=0;k<words;++k) parity^=std::popcount(signature[k]&support[j][k])&1U;\n   \
    \         if(parity) for(Id k=0;k<words;++k) support[j][k]^=s[k];\n        }\n\
    \        out.push_back(std::move(cycle));\n    }\n    return out;\n}\n}  // namespace\
    \ eez::daily\n"
  dependsOn:
  - daily/data-structure/UnionFind.hpp
  isVerificationFile: false
  path: daily/graph/MinimumCycleBasis.hpp
  requiredBy:
  - tests/daily_minimum_cycle_basis.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/graph/MinimumCycleBasis.hpp
layout: document
title: "\u7121\u5411\u30B0\u30E9\u30D5\u306E\u6700\u5C0F\u91CD\u307F\u30B5\u30A4\u30AF\
  \u30EB\u57FA\u5E95 (MinimumCycleBasis)"
---

非負重み付き無向多重グラフが与えられる。辺集合の排他的論理和で全閉路を表せる独立な単純閉路の組のうち、重みの総和が最小のものを求める。

## 問題例

配線網の任意の閉ループを、合計長さの短い独立ループの組から合成できるようにする。

## API

- `minimum_cycle_basis(n,edges)`: 無向辺 `CycleBasisEdge{u,v,weight}` の列。重みは `uint64_t`、全入力辺の重みの総和は `INT64_MAX` 以下（超過は `std::overflow_error`）。頂点は $0$ 始まり、頂点数の上限は `INT_MAX/2`。
- `MinimumBasisCycle{weight,vertices,edges}` の列を返す。各閉路で始点を頂点列の最後にも置く。長さ $L$ の閉路なら、頂点列は $L+1$、入力辺 ID 列は $L$。第 $i$ 辺が第 $i$・第 $i+1$ 頂点を結ぶ。
- 平行辺を使う 2 辺閉路、自己ループ、非連結グラフを扱う。閉路がなければ空。最適基底が複数ならその一つ。返す閉路数は $M-N+C$（$C$ は孤立点を含む連結成分数）で、全閉路を列挙するものではない。
- 基底全体の重みを足す場合、同じ辺が複数閉路に現れるため、必要なら別の桁幅を使う。

## 計算量

頂点数 $N$、辺数 $M$、閉路空間の次元 $R$、$B=\lceil R/64\rceil$ とする。最短路探索を実行する始点の延べ数を $P$、復元した全閉路の長さの総和を $L$ とすると、時間 $O((N+M)\alpha(N+1)+P(N+M)\log(N+M+2)+R^2B)$、領域 $O(N+M+RB+L)$。$P\le RN$、$L\le RN$。
$R=0$ なら入力検査と Union-Find による全域森構築だけで、探索は行わない。小～中規模向け。重み同値なら歩数を最小にし、投影した閉歩道に余分な閉路が残らないようにします。参考：[Kavitha ほかの最小サイクル基底論文](https://link.springer.com/article/10.1007/s00453-007-9064-z)。 C++20、AVX2 不要です。

全域森外の辺を閉路空間の座標として、選択済み閉路と直交する支持ベクトルを管理する。支持との内積が奇数になる最短閉路を、偶奇で頂点を二層に分けた最短路から求める。

```cpp
#include "daily/graph/MinimumCycleBasis.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
    const std::vector<CycleBasisEdge> edges{ {0, 1, 3}, {1, 2, 2}, {2, 0, 1}, {2, 2, 4} };
    const auto basis = minimum_cycle_basis(3, edges);
    assert(basis.size() == 2 && basis[0].weight + basis[1].weight == 10);
}
```
