---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_additive_tree_reconstruction.cpp
    title: tests/daily_additive_tree_reconstruction.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/tree/AdditiveTreeReconstruction.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/tree/AdditiveTreeReconstruction.hpp
  bundledCode: "#line 2 \"daily/tree/AdditiveTreeReconstruction.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/tree/AdditiveTreeReconstruction.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\nstruct AdditiveTreeEdge { int u,v;\
    \ std::uint64_t twice_length; };\nstruct AdditiveTree { int vertex_count; std::vector<AdditiveTreeEdge>\
    \ edges; };\n\n// Labels 0..n-1 remain vertices; new unlabeled branch points follow\
    \ them.\ninline std::optional<AdditiveTree> reconstruct_additive_tree(\n    std::span<const\
    \ std::vector<std::int64_t>> distance) {\n    using U=std::uint64_t;\n    using\
    \ Id=std::size_t;\n    if(distance.size()>static_cast<Id>(std::numeric_limits<int>::max()/2))\n\
    \        throw std::length_error(\"additive tree vertex count\");\n    const int\
    \ n=static_cast<int>(distance.size());\n    for(const auto& row:distance) if(row.size()!=distance.size())\n\
    \        throw std::invalid_argument(\"additive tree matrix must be square\");\n\
    \    for(int i=0;i<n;++i) {\n        if(distance[i][i]!=0) return std::nullopt;\n\
    \        for(int j=0;j<i;++j) if(distance[i][j]<0 || distance[i][j]!=distance[j][i])\
    \ return std::nullopt;\n    }\n    if(!n) return AdditiveTree{0,{}};\n    std::vector<int>\
    \ parent(n,-1);\n    std::vector<U> depth(n);\n    for(int x=1;x<n;++x) {\n  \
    \      // Each candidate is twice the depth of the projection onto root->i.\n\
    \        // One old root-to-label path contains the actual attachment point.\n\
    \        const U dx=distance[0][x];\n        U at_depth=0;\n        int reference=0;\n\
    \        for(int i=0;i<x;++i) {\n            const U di=distance[0][i],dix=distance[i][x];\n\
    \            if(dx+di<dix) return std::nullopt;\n            const U candidate=dx+di-dix;\n\
    \            if(candidate>2*std::min(dx,di)) return std::nullopt;\n          \
    \  if(candidate>at_depth) {at_depth=candidate;reference=i;}\n        }\n     \
    \   int p=reference;\n        while(depth[p]>at_depth && depth[parent[p]]>=at_depth)\
    \ p=parent[p];\n        if(depth[p]>at_depth) {\n            const int split=static_cast<int>(parent.size());\n\
    \            const int above=parent[p];\n            parent.push_back(above);\n\
    \            depth.push_back(at_depth);\n            parent[p]=split;p=split;\n\
    \        }\n        parent[x]=p;depth[x]=2*dx;\n    }\n    const int count=static_cast<int>(parent.size());\n\
    \    AdditiveTree out{count,{}};\n    out.edges.reserve(count-1);\n    std::vector<std::vector<std::pair<int,U>>>\
    \ g(count);\n    for(int i=1;i<count;++i) {\n        const int p=parent[i];\n\
    \        const U w=depth[i]-depth[p];\n        out.edges.push_back({p,i,w});\n\
    \        g[p].emplace_back(i,w);g[i].emplace_back(p,w);\n    }\n    // For nonadditive\
    \ input the projection can still build a tree. Verify\n    // the reconstructed\
    \ distances, saturating above any representable target.\n    constexpr U inf=std::numeric_limits<U>::max();\n\
    \    std::vector<U> dist(count);\n    std::vector<std::pair<int,int>> queue;\n\
    \    for(int s=0;s<n;++s) {\n        queue.assign(1,{s,-1});dist[s]=0;\n     \
    \   for(Id i=0;i<queue.size();++i) {\n            const auto [u,p]=queue[i];\n\
    \            for(auto [v,w]:g[u]) if(v!=p) {\n                dist[v]=w>inf-dist[u]?inf:dist[u]+w;\n\
    \                queue.emplace_back(v,u);\n            }\n        }\n        for(int\
    \ v=0;v<s;++v) if(dist[v]!=2*U(distance[s][v])) return std::nullopt;\n    }\n\
    \    return out;\n}\n\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/tree/AdditiveTreeReconstruction.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/tree/AdditiveTreeReconstruction.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\nstruct AdditiveTreeEdge { int u,v;\
    \ std::uint64_t twice_length; };\nstruct AdditiveTree { int vertex_count; std::vector<AdditiveTreeEdge>\
    \ edges; };\n\n// Labels 0..n-1 remain vertices; new unlabeled branch points follow\
    \ them.\ninline std::optional<AdditiveTree> reconstruct_additive_tree(\n    std::span<const\
    \ std::vector<std::int64_t>> distance) {\n    using U=std::uint64_t;\n    using\
    \ Id=std::size_t;\n    if(distance.size()>static_cast<Id>(std::numeric_limits<int>::max()/2))\n\
    \        throw std::length_error(\"additive tree vertex count\");\n    const int\
    \ n=static_cast<int>(distance.size());\n    for(const auto& row:distance) if(row.size()!=distance.size())\n\
    \        throw std::invalid_argument(\"additive tree matrix must be square\");\n\
    \    for(int i=0;i<n;++i) {\n        if(distance[i][i]!=0) return std::nullopt;\n\
    \        for(int j=0;j<i;++j) if(distance[i][j]<0 || distance[i][j]!=distance[j][i])\
    \ return std::nullopt;\n    }\n    if(!n) return AdditiveTree{0,{}};\n    std::vector<int>\
    \ parent(n,-1);\n    std::vector<U> depth(n);\n    for(int x=1;x<n;++x) {\n  \
    \      // Each candidate is twice the depth of the projection onto root->i.\n\
    \        // One old root-to-label path contains the actual attachment point.\n\
    \        const U dx=distance[0][x];\n        U at_depth=0;\n        int reference=0;\n\
    \        for(int i=0;i<x;++i) {\n            const U di=distance[0][i],dix=distance[i][x];\n\
    \            if(dx+di<dix) return std::nullopt;\n            const U candidate=dx+di-dix;\n\
    \            if(candidate>2*std::min(dx,di)) return std::nullopt;\n          \
    \  if(candidate>at_depth) {at_depth=candidate;reference=i;}\n        }\n     \
    \   int p=reference;\n        while(depth[p]>at_depth && depth[parent[p]]>=at_depth)\
    \ p=parent[p];\n        if(depth[p]>at_depth) {\n            const int split=static_cast<int>(parent.size());\n\
    \            const int above=parent[p];\n            parent.push_back(above);\n\
    \            depth.push_back(at_depth);\n            parent[p]=split;p=split;\n\
    \        }\n        parent[x]=p;depth[x]=2*dx;\n    }\n    const int count=static_cast<int>(parent.size());\n\
    \    AdditiveTree out{count,{}};\n    out.edges.reserve(count-1);\n    std::vector<std::vector<std::pair<int,U>>>\
    \ g(count);\n    for(int i=1;i<count;++i) {\n        const int p=parent[i];\n\
    \        const U w=depth[i]-depth[p];\n        out.edges.push_back({p,i,w});\n\
    \        g[p].emplace_back(i,w);g[i].emplace_back(p,w);\n    }\n    // For nonadditive\
    \ input the projection can still build a tree. Verify\n    // the reconstructed\
    \ distances, saturating above any representable target.\n    constexpr U inf=std::numeric_limits<U>::max();\n\
    \    std::vector<U> dist(count);\n    std::vector<std::pair<int,int>> queue;\n\
    \    for(int s=0;s<n;++s) {\n        queue.assign(1,{s,-1});dist[s]=0;\n     \
    \   for(Id i=0;i<queue.size();++i) {\n            const auto [u,p]=queue[i];\n\
    \            for(auto [v,w]:g[u]) if(v!=p) {\n                dist[v]=w>inf-dist[u]?inf:dist[u]+w;\n\
    \                queue.emplace_back(v,u);\n            }\n        }\n        for(int\
    \ v=0;v<s;++v) if(dist[v]!=2*U(distance[s][v])) return std::nullopt;\n    }\n\
    \    return out;\n}\n\n}  // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/tree/AdditiveTreeReconstruction.hpp
  requiredBy:
  - tests/daily_additive_tree_reconstruction.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/tree/AdditiveTreeReconstruction.hpp
layout: document
title: "\u8DDD\u96E2\u884C\u5217\u304B\u3089\u306E\u91CD\u307F\u4ED8\u304D\u6728\u306E\
  \u5FA9\u5143 (AdditiveTreeReconstruction)"
---

ラベル付き頂点どうしの整数距離行列が与えられる。この距離をすべて実現する非負長さ付きの木を、必要に応じて補助頂点を追加して求める。

## 問題例

観測地点どうしの距離だけが与えられたとき、観測していない分岐点を含む木状ネットワークを復元する。

## API

- `reconstruct_additive_tree(distance)`: 正方の `int64_t` 行列を渡す。正方でも、負の距離・非対称・対角の非零があれば `nullopt`。
- 実現可能なら `AdditiveTree{vertex_count,edges}`、不可能なら `nullopt`。ラベル付き頂点は入力順の ID を保ち、補助頂点はその後の ID を使う。
- 各 `AdditiveTreeEdge{u,v,twice_length}` は実際の辺長の 2 倍を `uint64_t` で保持する。奇数値は半整数の長さを表す。
- 距離 0 の別ラベルも許し、長さ 0 の辺で表せる。ラベル付き頂点が葉である、あるいは補助頂点が最少であるとは限らない。
- 空行列では頂点数 $0$・辺列が空の解。行列の形が正方でなければ `std::invalid_argument`。

## 計算量

時間 $O(N^2)$、追加領域 $O(N)$。
$N$ はラベル付き頂点数です。なお木距離は [Buneman の四点条件](https://homepages.inf.ed.ac.uk/opb/homepagefiles/phylogeny-scans/manuscripts.pdf) を満たします。本実装は木を構成して、その距離が入力に一致することまで確かめます。 C++20、AVX2 不要です。

根を固定してラベルを一つずつ挿入する。新点の根からの距離と既存点への距離から、根と既存点を結ぶ道への射影を求め、最も深い射影に枝をつなぐ。最後に全距離を照合する。

```cpp
#include "daily/tree/AdditiveTreeReconstruction.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
    const std::vector<std::vector<std::int64_t>> distance{ {0, 1, 1}, {1, 0, 1}, {1, 1, 0} };
    const auto tree = reconstruct_additive_tree(distance);
    assert(tree && tree->vertex_count == 4);
    for(auto e:tree->edges) assert(e.twice_length == 1);
}
```
