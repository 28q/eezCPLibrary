---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/graph/KCoreDecomposition.hpp
    title: "k-core \u3068\u9000\u5316\u9806\u5E8F"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: benchmarks/edge_trussness.cpp
    title: benchmarks/edge_trussness.cpp
  - icon: ':warning:'
    path: tests/edge_trussness.cpp
    title: tests/edge_trussness.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/fast/graph/EdgeTrussness.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/fast/graph/EdgeTrussness.hpp
  bundledCode: "#line 2 \"fast/graph/EdgeTrussness.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/graph/EdgeTrussness.hpp.html\n\
    #line 2 \"daily/graph/KCoreDecomposition.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/KCoreDecomposition.hpp.html\n\
    #include <algorithm>\n#include <limits>\n#include <span>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\nstruct KCoreDecomposition\
    \ {\n    std::vector<int> core,order;\n    int degeneracy=0;\n};\n\ninline KCoreDecomposition\
    \ k_core_decomposition(\n    int n,std::span<const std::pair<int,int>> edges)\
    \ {\n    if (n<0) throw std::invalid_argument(\"negative graph size\");\n    if\
    \ (edges.size()>std::size_t(std::numeric_limits<int>::max()/2))\n        throw\
    \ std::length_error(\"too many core decomposition edges\");\n    std::vector<std::vector<int>>\
    \ adj(n);\n    for (auto [u,v]:edges) {\n        if (u<0 || u>=n || v<0 || v>=n)\
    \ throw std::out_of_range(\"core decomposition vertex\");\n        if (u==v) throw\
    \ std::invalid_argument(\"core decomposition self-loop\");\n        adj[u].push_back(v);\
    \ adj[v].push_back(u);\n    }\n    KCoreDecomposition r{std::vector<int>(n),std::vector<int>(n)};\n\
    \    auto& d=r.core; auto& order=r.order;\n    int max_deg=0;\n    for (int u=0;u<n;++u)\
    \ { d[u]=int(adj[u].size()); max_deg=std::max(max_deg,d[u]); }\n    std::vector<int>\
    \ first(std::size_t(max_deg)+1),pos(n);\n    for (int x:d) ++first[x];\n    for\
    \ (int x=0,i=0;x<=max_deg;++x) { int count=first[x]; first[x]=i; i+=count; }\n\
    \    auto next=first;\n    for (int u=0;u<n;++u) { pos[u]=next[d[u]]++; order[pos[u]]=u;\
    \ }\n    for (int u:order) {\n        for (int v:adj[u]) if (d[v]>d[u]) {\n  \
    \          const int j=first[d[v]]++, w=order[j];\n            std::swap(order[pos[v]],order[j]);\
    \ std::swap(pos[v],pos[w]);\n            --d[v];\n        }\n        r.degeneracy=std::max(r.degeneracy,d[u]);\n\
    \    }\n    return r;\n}\n\n} // namespace eez::daily\n#line 5 \"fast/graph/EdgeTrussness.hpp\"\
    \n#include <cstddef>\n#line 10 \"fast/graph/EdgeTrussness.hpp\"\n\nnamespace eez::fast\
    \ {\n\n// Per input edge, the largest k such that it survives (k-2)-triangle-support\
    \ peeling.\ninline std::vector<int> edge_trussness(int n, std::span<const std::pair<int,int>>\
    \ edges) {\n    using Arc = std::pair<int,int>; // (vertex, original edge id)\n\
    \    std::vector<std::vector<Arc>> out;\n    {\n        const auto kcore = eez::daily::k_core_decomposition(n,edges);\
    \ // also validates endpoints\n        std::vector<int> rank(n);\n        for\
    \ (int i=0; i<n; ++i) rank[kcore.order[i]]=i;\n        out.resize(n);\n      \
    \  for (int i=0; i<static_cast<int>(edges.size()); ++i) {\n            auto [u,v]\
    \ = edges[i];\n            if (rank[u]>rank[v]) std::swap(u,v);\n            out[u].push_back({v,i});\n\
    \        }\n    }\n    std::vector<int> mark(n,-1);\n    for (int u=0; u<n; ++u)\
    \ for (auto [v,id] : out[u]) {\n        (void)id;\n        if (mark[v]==u) throw\
    \ std::invalid_argument(\"parallel truss edges\");\n        mark[v]=u;\n    }\n\
    \    std::fill(mark.begin(),mark.end(),-1);\n    // Every triangle has a unique\
    \ first, middle and last vertex in degeneracy order.\n    auto triangles = [&](auto\
    \ emit) {\n        for (const auto& a : out) if (a.size()>1) {\n            for\
    \ (auto [v,id] : a) mark[v]=id;\n            for (auto [v,uv] : a) for (auto [w,vw]\
    \ : out[v])\n                if (mark[w]!=-1) emit(uv,vw,mark[w]);\n         \
    \   for (auto [v,id] : a) { (void)id; mark[v]=-1; }\n        }\n    };\n    const\
    \ int m=static_cast<int>(edges.size());\n    std::vector<int> support(m);\n  \
    \  triangles([&](int a,int b,int c) { ++support[a]; ++support[b]; ++support[c];\
    \ });\n    const int high = m ? *std::max_element(support.begin(),support.end())\
    \ : 0;\n    if (!high) return std::vector<int>(m,2);\n\n    using Partners = std::pair<int,int>;\n\
    \    std::vector<Partners> partner;\n    std::vector<std::size_t> start(edges.size()+1);\n\
    \    for (int i=0;i<m;++i) {\n        if (static_cast<std::size_t>(support[i])>partner.max_size()-start[i])\n\
    \            throw std::length_error(\"too many triangle incidences\");\n    \
    \    start[i+1]=start[i]+static_cast<std::size_t>(support[i]);\n    }\n    partner.resize(start.back());\n\
    \    {\n        auto at=start;\n        triangles([&](int a,int b,int c) {\n \
    \           partner[at[a]++]={b,c}; partner[at[b]++]={a,c}; partner[at[c]++]={a,b};\n\
    \        });\n    }\n\n    // The array order consists of buckets of nondecreasing\
    \ (clamped) support.\n    std::vector<int> first(static_cast<std::size_t>(high)+1),pos(m),order(m);\n\
    \    for (int s : support) ++first[s];\n    int prefix=0;\n    for (int& count\
    \ : first) { int size=count; count=prefix; prefix+=size; }\n    {\n        auto\
    \ at=first;\n        for (int e=0; e<m; ++e) { pos[e]=at[support[e]]++; order[pos[e]]=e;\
    \ }\n    }\n    for (int i=0;i<m;++i) {\n        const int e=order[i], level=support[e];\n\
    \        pos[e]=-1;\n        auto drop = [&](int a) {\n            const int s=support[a];\n\
    \            if (s<=level) return;\n            const int dst=first[s]++, old=pos[a],\
    \ b=order[dst];\n            std::swap(order[old],order[dst]);\n            pos[a]=dst;\
    \ pos[b]=old;\n            --support[a];\n        };\n        for (auto j=start[e];\
    \ j<start[e+1]; ++j) {\n            const auto [a,b]=partner[j];\n           \
    \ if (pos[a]!=-1 && pos[b]!=-1) { drop(a); drop(b); }\n        }\n    }\n    for\
    \ (int& s:support) s+=2;\n    return support;\n}\n\n} // namespace eez::fast\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/graph/EdgeTrussness.hpp\n\
    // https://28q.github.io/eezCPLibrary/fast/graph/EdgeTrussness.hpp.html\n#include\
    \ \"../../daily/graph/KCoreDecomposition.hpp\"\n#include <algorithm>\n#include\
    \ <cstddef>\n#include <span>\n#include <stdexcept>\n#include <utility>\n#include\
    \ <vector>\n\nnamespace eez::fast {\n\n// Per input edge, the largest k such that\
    \ it survives (k-2)-triangle-support peeling.\ninline std::vector<int> edge_trussness(int\
    \ n, std::span<const std::pair<int,int>> edges) {\n    using Arc = std::pair<int,int>;\
    \ // (vertex, original edge id)\n    std::vector<std::vector<Arc>> out;\n    {\n\
    \        const auto kcore = eez::daily::k_core_decomposition(n,edges); // also\
    \ validates endpoints\n        std::vector<int> rank(n);\n        for (int i=0;\
    \ i<n; ++i) rank[kcore.order[i]]=i;\n        out.resize(n);\n        for (int\
    \ i=0; i<static_cast<int>(edges.size()); ++i) {\n            auto [u,v] = edges[i];\n\
    \            if (rank[u]>rank[v]) std::swap(u,v);\n            out[u].push_back({v,i});\n\
    \        }\n    }\n    std::vector<int> mark(n,-1);\n    for (int u=0; u<n; ++u)\
    \ for (auto [v,id] : out[u]) {\n        (void)id;\n        if (mark[v]==u) throw\
    \ std::invalid_argument(\"parallel truss edges\");\n        mark[v]=u;\n    }\n\
    \    std::fill(mark.begin(),mark.end(),-1);\n    // Every triangle has a unique\
    \ first, middle and last vertex in degeneracy order.\n    auto triangles = [&](auto\
    \ emit) {\n        for (const auto& a : out) if (a.size()>1) {\n            for\
    \ (auto [v,id] : a) mark[v]=id;\n            for (auto [v,uv] : a) for (auto [w,vw]\
    \ : out[v])\n                if (mark[w]!=-1) emit(uv,vw,mark[w]);\n         \
    \   for (auto [v,id] : a) { (void)id; mark[v]=-1; }\n        }\n    };\n    const\
    \ int m=static_cast<int>(edges.size());\n    std::vector<int> support(m);\n  \
    \  triangles([&](int a,int b,int c) { ++support[a]; ++support[b]; ++support[c];\
    \ });\n    const int high = m ? *std::max_element(support.begin(),support.end())\
    \ : 0;\n    if (!high) return std::vector<int>(m,2);\n\n    using Partners = std::pair<int,int>;\n\
    \    std::vector<Partners> partner;\n    std::vector<std::size_t> start(edges.size()+1);\n\
    \    for (int i=0;i<m;++i) {\n        if (static_cast<std::size_t>(support[i])>partner.max_size()-start[i])\n\
    \            throw std::length_error(\"too many triangle incidences\");\n    \
    \    start[i+1]=start[i]+static_cast<std::size_t>(support[i]);\n    }\n    partner.resize(start.back());\n\
    \    {\n        auto at=start;\n        triangles([&](int a,int b,int c) {\n \
    \           partner[at[a]++]={b,c}; partner[at[b]++]={a,c}; partner[at[c]++]={a,b};\n\
    \        });\n    }\n\n    // The array order consists of buckets of nondecreasing\
    \ (clamped) support.\n    std::vector<int> first(static_cast<std::size_t>(high)+1),pos(m),order(m);\n\
    \    for (int s : support) ++first[s];\n    int prefix=0;\n    for (int& count\
    \ : first) { int size=count; count=prefix; prefix+=size; }\n    {\n        auto\
    \ at=first;\n        for (int e=0; e<m; ++e) { pos[e]=at[support[e]]++; order[pos[e]]=e;\
    \ }\n    }\n    for (int i=0;i<m;++i) {\n        const int e=order[i], level=support[e];\n\
    \        pos[e]=-1;\n        auto drop = [&](int a) {\n            const int s=support[a];\n\
    \            if (s<=level) return;\n            const int dst=first[s]++, old=pos[a],\
    \ b=order[dst];\n            std::swap(order[old],order[dst]);\n            pos[a]=dst;\
    \ pos[b]=old;\n            --support[a];\n        };\n        for (auto j=start[e];\
    \ j<start[e+1]; ++j) {\n            const auto [a,b]=partner[j];\n           \
    \ if (pos[a]!=-1 && pos[b]!=-1) { drop(a); drop(b); }\n        }\n    }\n    for\
    \ (int& s:support) s+=2;\n    return support;\n}\n\n} // namespace eez::fast\n"
  dependsOn:
  - daily/graph/KCoreDecomposition.hpp
  isVerificationFile: false
  path: fast/graph/EdgeTrussness.hpp
  requiredBy:
  - benchmarks/edge_trussness.cpp
  - tests/edge_trussness.cpp
  timestamp: '2026-12-22 12:15:46+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: fast/graph/EdgeTrussness.hpp
layout: document
title: "k-truss \u5206\u89E3\uFF1A\u5404\u8FBA\u3092\u652F\u3048\u308B\u4E09\u89D2\
  \u5F62"
---

## 問題

単純無向グラフが与えられる。各辺 $e$ に対して、次を満たす最大の整数 $k$ を求める：$e$ を含む部分グラフを取り、その**すべての辺**が、部分グラフの中の少なくとも $k-2$ 個の三角形に属するようにできる。

元のグラフで辺ごとに三角形を数えるだけでは足りない。たとえば 2 個の三角形が 1 辺を共有する場合、共有辺は最初 2 個の三角形に属するが、どの辺も 4-truss には残らない。

## API

- `eez::fast::edge_trussness(n, edges)`：0 始まりの端点番号の組を渡す。入力辺と同じ順序の `vector<int>` が返る。三角形に属さない辺の値は 2。
- $k\ge2$ に対し、返値が $k$ 以上の辺だけを選ぶと $k$-truss に残る全辺になる。必要ならその後に連結成分に分ける。
- 負の頂点数、自己ループ、平行辺（端点を逆順にした重複を含む）は `invalid_argument`、頂点番号の範囲外は `out_of_range`。`KCoreDecomposition` と同じく辺数は `INT_MAX/2` 以下。

~~~cpp
#include "fast/graph/EdgeTrussness.hpp"
#include <cassert>
int main() {
    using Edge = std::pair<int,int>;
    const Edge e[]{ {0,1}, {1,2}, {2,0}, {0,3}, {1,3}, {3,4} };
    const auto k = eez::fast::edge_trussness(5,e);
    assert(k == std::vector<int>({3,3,3,3,3,2}));
}
~~~

## 計算量・仕組み

頂点数 $N$、辺数 $M$、退化度 $d$、三角形数 $T$ に対し、時間 $O(N+Md)$、空間 $O(N+M+T)$。完全グラフでは三角形が $\Theta(N^3)$ 個あり、省メモリ版ではない。接続表だけで三角形ごとに整数 6 個を使う。

1. [退化順序](https://28q.github.io/eezCPLibrary/daily/graph/KCoreDecomposition.hpp.html) の前から後ろへ辺を向けると、どの頂点からも出る辺は高々 $d$ 本。$u\to v\to w$ に対し $u\to w$ の有無をマークで調べると、各三角形を順序通りに一度だけ列挙できる。
2. 列挙を 2 回行い、辺ごとの三角形数と、各三角形の残り 2 辺の ID を隙間のない配列に保存する。$T\le Md$ である。
3. 三角形数の小さい辺からバケット順に除く。他の 2 辺がまだ残っていれば、三角形を壊すのは今回が最初。その 2 辺の支持数を 1 減らす。ただし現在のレベル $s$ より下には下げない。$s$ 未満の辺を取り終えた直後の部分グラフでは全辺が $s$ 個以上に支持されていたので、この段階で除かれる辺には $s+2$ を返す。$s+3$ 以上を維持できる辺は、このレベルの連鎖削除では失われない。辺の移動は 1 回 $O(1)$、全接続を 1 回ずつ読む。

参考：[Wang–Cheng, Truss Decomposition in Massive Networks](https://vldb.org/pvldb/vol5/p812_jiawang_vldb2012.pdf)、[Chiba–Nishizeki, Arboricity and Subgraph Listing Algorithms](https://doi.org/10.1137/0214017)。本実装はインメモリ版で、外部記憶向けアルゴリズムではない。

## 実測例

GCC 14.2、`-O3 -DNDEBUG -mno-avx -mno-avx2`、1 コア固定、5 回中央値。次数順で三角形を列挙し、ヒープで支持数を更新する比較実装に対して、全辺の出力が一致することを確認した。入力生成を除き前処理も含む。

| 入力 | 頂点 / 辺 | 比較実装 | 本実装 |
|---|---:|---:|---:|
| 規則的な疎グラフ | 9,000 / 81,000 | 80.8 ms | 41.1 ms |
| 密度を混ぜたグラフ | 6,500 / 137,502 | 158 ms | 89.5 ms |
| 重なるクリーク | 235 / 21,995 | 90.2 ms | 71.3 ms |
| 三角形のない二部グラフ | 15,000 / 129,846 | 13.3 ms | 20.4 ms |

[再現用コード](https://github.com/28q/eezCPLibrary/blob/main/benchmarks/edge_trussness.cpp)。退化順序の構築にも費用がかかるので、一律に高速なわけではない。
