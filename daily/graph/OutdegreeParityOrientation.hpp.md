---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: daily/graph/BoundedOutdegreeOrientation.hpp
    title: "\u51FA\u6B21\u6570\u4E0A\u9650\u4ED8\u304D\u306E\u8FBA\u306E\u5411\u304D\
      \u4ED8\u3051 (BoundedOutdegreeOrientation)"
  - icon: ':warning:'
    path: tests/daily_bounded_outdegree_orientation.cpp
    title: tests/daily_bounded_outdegree_orientation.cpp
  - icon: ':warning:'
    path: tests/daily_outdegree_parity_orientation.cpp
    title: tests/daily_outdegree_parity_orientation.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/graph/OutdegreeParityOrientation.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/graph/OutdegreeParityOrientation.hpp
  bundledCode: "#line 2 \"daily/graph/OutdegreeParityOrientation.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/OutdegreeParityOrientation.hpp.html\n\
    #include <cstddef>\n#include <limits>\n#include <span>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\nenum class EdgeOrientation\
    \ { Free, Forward, Backward };\nstruct ParityOrientationEdge { int u,v; EdgeOrientation\
    \ fixed=EdgeOrientation::Free; };\nstruct OutdegreeParityOrientation {\n    bool\
    \ feasible;\n    std::vector<bool> reversed;\n    // An entire free-edge component\
    \ with incompatible total parity.\n    std::vector<int> obstruction;\n};\n\ninline\
    \ OutdegreeParityOrientation orient_outdegree_parity(\n    std::span<const unsigned\
    \ char> desired,std::span<const ParityOrientationEdge> edges) {\n    using Id=std::size_t;\n\
    \    if(desired.size()>static_cast<Id>(std::numeric_limits<int>::max()))\n   \
    \     throw std::length_error(\"parity orientation vertex count\");\n    const\
    \ int n=static_cast<int>(desired.size());\n    std::vector<unsigned char> need(desired.begin(),desired.end());\n\
    \    for(auto x:need) if(x>1) throw std::invalid_argument(\"nonbinary outdegree\
    \ parity\");\n    std::vector<std::vector<Id>> graph(n);\n    std::vector<bool>\
    \ reversed(edges.size());\n    for(Id id=0;id<edges.size();++id) {\n        const\
    \ auto [u,v,fixed]=edges[id];\n        if(u<0 || u>=n || v<0 || v>=n) throw std::out_of_range(\"\
    parity orientation edge\");\n        switch(fixed) {\n            case EdgeOrientation::Free:\n\
    \                if(u!=v) {graph[u].push_back(id);graph[v].push_back(id);}\n \
    \               [[fallthrough]];\n            case EdgeOrientation::Forward:\n\
    \                need[u]^=1;break;\n            case EdgeOrientation::Backward:\n\
    \                reversed[id]=true;need[v]^=1;break;\n            default: throw\
    \ std::invalid_argument(\"invalid edge orientation flag\");\n        }\n    }\n\
    \    std::vector<Id> parent_edge(n,edges.size());\n    std::vector<bool> seen(n);\n\
    \    std::vector<int> component;\n    auto other=[&](Id id,int v) {return edges[id].u==v?edges[id].v:edges[id].u;};\n\
    \    for(int root=0;root<n;++root) if(!seen[root]) {\n        component.assign(1,root);seen[root]=true;\n\
    \        for(Id i=0;i<component.size();++i) {\n            const int u=component[i];\n\
    \            for(Id id:graph[u]) {\n                const int v=other(id,u);\n\
    \                if(seen[v]) continue;\n                seen[v]=true;parent_edge[v]=id;component.push_back(v);\n\
    \            }\n        }\n        for(Id i=component.size();i-->1;) {\n     \
    \       const int u=component[i];\n            if(!need[u]) continue;\n      \
    \      const Id id=parent_edge[u];\n            reversed[id]=true;\n         \
    \   need[other(id,u)]^=1;\n        }\n        if(need[root]) return {false,{},std::move(component)};\n\
    \    }\n    return {true,std::move(reversed),{}};\n}\n\ninline OutdegreeParityOrientation\
    \ orient_even_outdegree(\n    int n,std::span<const ParityOrientationEdge> edges)\
    \ {\n    if(n<0) throw std::invalid_argument(\"negative parity orientation size\"\
    );\n    return orient_outdegree_parity(std::vector<unsigned char>(n),edges);\n\
    }\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/OutdegreeParityOrientation.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/graph/OutdegreeParityOrientation.hpp.html\n\
    #include <cstddef>\n#include <limits>\n#include <span>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\nenum class EdgeOrientation\
    \ { Free, Forward, Backward };\nstruct ParityOrientationEdge { int u,v; EdgeOrientation\
    \ fixed=EdgeOrientation::Free; };\nstruct OutdegreeParityOrientation {\n    bool\
    \ feasible;\n    std::vector<bool> reversed;\n    // An entire free-edge component\
    \ with incompatible total parity.\n    std::vector<int> obstruction;\n};\n\ninline\
    \ OutdegreeParityOrientation orient_outdegree_parity(\n    std::span<const unsigned\
    \ char> desired,std::span<const ParityOrientationEdge> edges) {\n    using Id=std::size_t;\n\
    \    if(desired.size()>static_cast<Id>(std::numeric_limits<int>::max()))\n   \
    \     throw std::length_error(\"parity orientation vertex count\");\n    const\
    \ int n=static_cast<int>(desired.size());\n    std::vector<unsigned char> need(desired.begin(),desired.end());\n\
    \    for(auto x:need) if(x>1) throw std::invalid_argument(\"nonbinary outdegree\
    \ parity\");\n    std::vector<std::vector<Id>> graph(n);\n    std::vector<bool>\
    \ reversed(edges.size());\n    for(Id id=0;id<edges.size();++id) {\n        const\
    \ auto [u,v,fixed]=edges[id];\n        if(u<0 || u>=n || v<0 || v>=n) throw std::out_of_range(\"\
    parity orientation edge\");\n        switch(fixed) {\n            case EdgeOrientation::Free:\n\
    \                if(u!=v) {graph[u].push_back(id);graph[v].push_back(id);}\n \
    \               [[fallthrough]];\n            case EdgeOrientation::Forward:\n\
    \                need[u]^=1;break;\n            case EdgeOrientation::Backward:\n\
    \                reversed[id]=true;need[v]^=1;break;\n            default: throw\
    \ std::invalid_argument(\"invalid edge orientation flag\");\n        }\n    }\n\
    \    std::vector<Id> parent_edge(n,edges.size());\n    std::vector<bool> seen(n);\n\
    \    std::vector<int> component;\n    auto other=[&](Id id,int v) {return edges[id].u==v?edges[id].v:edges[id].u;};\n\
    \    for(int root=0;root<n;++root) if(!seen[root]) {\n        component.assign(1,root);seen[root]=true;\n\
    \        for(Id i=0;i<component.size();++i) {\n            const int u=component[i];\n\
    \            for(Id id:graph[u]) {\n                const int v=other(id,u);\n\
    \                if(seen[v]) continue;\n                seen[v]=true;parent_edge[v]=id;component.push_back(v);\n\
    \            }\n        }\n        for(Id i=component.size();i-->1;) {\n     \
    \       const int u=component[i];\n            if(!need[u]) continue;\n      \
    \      const Id id=parent_edge[u];\n            reversed[id]=true;\n         \
    \   need[other(id,u)]^=1;\n        }\n        if(need[root]) return {false,{},std::move(component)};\n\
    \    }\n    return {true,std::move(reversed),{}};\n}\n\ninline OutdegreeParityOrientation\
    \ orient_even_outdegree(\n    int n,std::span<const ParityOrientationEdge> edges)\
    \ {\n    if(n<0) throw std::invalid_argument(\"negative parity orientation size\"\
    );\n    return orient_outdegree_parity(std::vector<unsigned char>(n),edges);\n\
    }\n}  // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/graph/OutdegreeParityOrientation.hpp
  requiredBy:
  - daily/graph/BoundedOutdegreeOrientation.hpp
  - tests/daily_outdegree_parity_orientation.cpp
  - tests/daily_bounded_outdegree_orientation.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/graph/OutdegreeParityOrientation.hpp
layout: document
title: "\u51FA\u6B21\u6570\u306E\u5076\u5947\u3092\u6307\u5B9A\u3059\u308B\u8FBA\u306E\
  \u5411\u304D\u4ED8\u3051 (OutdegreeParityOrientation)"
---

無向多重グラフと各頂点の出次数の偶奇が与えられる。一部の辺の固定方向を守りながら、指定した偶奇を満たす全辺の向き付けを求める。

## 問題例

一部の辺の向きが固定された無向グラフに対し、全頂点の出次数の偶奇を指定通りにする向き付けを求める。

## API

- `orient_outdegree_parity(desired,edges)`: `desired[v]` は `unsigned char` の 0（偶数）か 1（奇数）。
- `ParityOrientationEdge{u,v,fixed}` の `fixed` は既定 `EdgeOrientation::Free` または `Forward`（u から v）、`Backward`（v から u）。
- `orient_even_outdegree(n,edges)`: 全頂点の出次数を偶数とする版。
- `feasible` が真なら `reversed[i]` が辺 $i$ を v から u に向けるかを返す。自己ループも出次数に 1 を寄与し、向きを変えても偶奇は変わらない。成功時の obstruction は空。
- 実現不能なら reversed は空。`obstruction` は、自由な辺だけで作る無向グラフの連結成分一つの頂点 ID 列。孤立点一つの場合もあり、昇順とは限らない。
  その成分の内部辺数（固定辺と自己ループも含む）に、成分から外へ向く固定辺の本数を足した偶奇が、指定された出次数の和の偶奇と異なる。
  外から成分へ入る固定辺は数えない。範囲外端点は std::out_of_range、0/1 以外の指定、不明な固定方向、偶数版の負の頂点数は `std::invalid_argument`。

## 計算量

時間 $O(N+M)$、領域 $O(N+M)$。
$N,M$ は頂点数・辺数です。全辺が自由で全頂点の出次数を偶数にする場合は、[AGC035 B](https://atcoder.jp/contests/agc035/tasks/agc035_b) に対応します。 C++20、AVX2 不要です。

自由な辺だけの全域森を取り、葉側から出次数の偶奇が合わない頂点の親辺を反転する。最後に根で偶奇が合わなければ、その成分全体が不可能性の証明になる。

```cpp
#include "daily/graph/OutdegreeParityOrientation.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
    const std::vector<ParityOrientationEdge> e{ {0, 1}, {1, 2} };
    const auto answer = orient_even_outdegree(3, e);
    assert(answer.feasible && answer.reversed[0] && !answer.reversed[1]);
}
```
