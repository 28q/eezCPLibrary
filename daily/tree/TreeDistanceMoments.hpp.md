---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_graph_pareto_and_moments.cpp
    title: tests/daily_graph_pareto_and_moments.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/tree/TreeDistanceMoments.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/tree/TreeDistanceMoments.hpp
  bundledCode: "#line 2 \"daily/tree/TreeDistanceMoments.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/tree/TreeDistanceMoments.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <span>\n#include\
    \ <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\
    struct MomentTreeEdge { int u,v; std::int64_t length; };\n\ntemplate<class Ring>\n\
    std::vector<std::vector<Ring>> tree_distance_moments(\n    std::span<const Ring>\
    \ mass,std::span<const MomentTreeEdge> edges,std::size_t degree) {\n    using\
    \ Size=std::size_t;\n    if (mass.size()>static_cast<Size>(std::numeric_limits<int>::max())\
    \ || degree==std::numeric_limits<Size>::max())\n        throw std::length_error(\"\
    tree moment size\");\n    const int n=static_cast<int>(mass.size());\n    std::vector<std::vector<std::pair<int,std::int64_t>>>\
    \ g(n);\n    for (auto [u,v,d]:edges) {\n        if (u<0 || u>=n || v<0 || v>=n)\
    \ throw std::out_of_range(\"tree moment endpoint\");\n        if (d<0) throw std::invalid_argument(\"\
    negative tree distance\");\n        g[u].emplace_back(v,d); g[v].emplace_back(u,d);\n\
    \    }\n    std::vector<int> parent(n,-2),order;\n    std::vector<std::int64_t>\
    \ upward(n);\n    for (int root=0;root<n;++root) if (parent[root]==-2) {\n   \
    \     Size first=order.size(); order.push_back(root); parent[root]=-1;\n     \
    \   for (Size i=first;i<order.size();++i) {\n            const int u=order[i];\n\
    \            for (auto [v,d]:g[u]) if (v!=parent[u]) {\n                if (parent[v]!=-2)\
    \ throw std::invalid_argument(\"expected a forest\");\n                parent[v]=u;\
    \ upward[v]=d; order.push_back(v);\n            }\n        }\n    }\n    if (!n)\
    \ return {};\n    std::vector<std::vector<Ring>> binom(degree+1);\n    for (Size\
    \ i=0;i<=degree;++i) {\n        binom[i].assign(i+1,Ring{1});\n        for (Size\
    \ j=1;j<i;++j) binom[i][j]=binom[i-1][j-1]+binom[i-1][j];\n    }\n    std::vector<Ring>\
    \ power(degree+1),shift(degree+1),other(degree+1);\n    auto translate=[&](const\
    \ std::vector<Ring>& a,std::int64_t d) {\n        power[0]=Ring{1};\n        for\
    \ (Size k=1;k<=degree;++k) power[k]=power[k-1]*Ring(d);\n        for (Size k=0;k<=degree;++k)\
    \ {\n            shift[k]=Ring{};\n            for (Size j=0;j<=k;++j) shift[k]=shift[k]+binom[k][j]*power[k-j]*a[j];\n\
    \        }\n    };\n    std::vector<std::vector<Ring>> sub(n,std::vector<Ring>(degree+1));\n\
    \    for (int v=0;v<n;++v) sub[v][0]=mass[v];\n    for (Size i=order.size();i-->0;)\
    \ {\n        const int v=order[i],p=parent[v];\n        if (p<0) continue;\n \
    \       translate(sub[v],upward[v]);\n        for (Size k=0;k<=degree;++k) sub[p][k]=sub[p][k]+shift[k];\n\
    \    }\n    auto answer=sub;\n    for (int v:order) if (parent[v]>=0) {\n    \
    \    translate(sub[v],upward[v]);\n        for (Size k=0;k<=degree;++k) other[k]=answer[parent[v]][k]-shift[k];\n\
    \        translate(other,upward[v]);\n        for (Size k=0;k<=degree;++k) answer[v][k]=sub[v][k]+shift[k];\n\
    \    }\n    return answer;\n}\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/tree/TreeDistanceMoments.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/tree/TreeDistanceMoments.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <span>\n#include\
    \ <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\
    struct MomentTreeEdge { int u,v; std::int64_t length; };\n\ntemplate<class Ring>\n\
    std::vector<std::vector<Ring>> tree_distance_moments(\n    std::span<const Ring>\
    \ mass,std::span<const MomentTreeEdge> edges,std::size_t degree) {\n    using\
    \ Size=std::size_t;\n    if (mass.size()>static_cast<Size>(std::numeric_limits<int>::max())\
    \ || degree==std::numeric_limits<Size>::max())\n        throw std::length_error(\"\
    tree moment size\");\n    const int n=static_cast<int>(mass.size());\n    std::vector<std::vector<std::pair<int,std::int64_t>>>\
    \ g(n);\n    for (auto [u,v,d]:edges) {\n        if (u<0 || u>=n || v<0 || v>=n)\
    \ throw std::out_of_range(\"tree moment endpoint\");\n        if (d<0) throw std::invalid_argument(\"\
    negative tree distance\");\n        g[u].emplace_back(v,d); g[v].emplace_back(u,d);\n\
    \    }\n    std::vector<int> parent(n,-2),order;\n    std::vector<std::int64_t>\
    \ upward(n);\n    for (int root=0;root<n;++root) if (parent[root]==-2) {\n   \
    \     Size first=order.size(); order.push_back(root); parent[root]=-1;\n     \
    \   for (Size i=first;i<order.size();++i) {\n            const int u=order[i];\n\
    \            for (auto [v,d]:g[u]) if (v!=parent[u]) {\n                if (parent[v]!=-2)\
    \ throw std::invalid_argument(\"expected a forest\");\n                parent[v]=u;\
    \ upward[v]=d; order.push_back(v);\n            }\n        }\n    }\n    if (!n)\
    \ return {};\n    std::vector<std::vector<Ring>> binom(degree+1);\n    for (Size\
    \ i=0;i<=degree;++i) {\n        binom[i].assign(i+1,Ring{1});\n        for (Size\
    \ j=1;j<i;++j) binom[i][j]=binom[i-1][j-1]+binom[i-1][j];\n    }\n    std::vector<Ring>\
    \ power(degree+1),shift(degree+1),other(degree+1);\n    auto translate=[&](const\
    \ std::vector<Ring>& a,std::int64_t d) {\n        power[0]=Ring{1};\n        for\
    \ (Size k=1;k<=degree;++k) power[k]=power[k-1]*Ring(d);\n        for (Size k=0;k<=degree;++k)\
    \ {\n            shift[k]=Ring{};\n            for (Size j=0;j<=k;++j) shift[k]=shift[k]+binom[k][j]*power[k-j]*a[j];\n\
    \        }\n    };\n    std::vector<std::vector<Ring>> sub(n,std::vector<Ring>(degree+1));\n\
    \    for (int v=0;v<n;++v) sub[v][0]=mass[v];\n    for (Size i=order.size();i-->0;)\
    \ {\n        const int v=order[i],p=parent[v];\n        if (p<0) continue;\n \
    \       translate(sub[v],upward[v]);\n        for (Size k=0;k<=degree;++k) sub[p][k]=sub[p][k]+shift[k];\n\
    \    }\n    auto answer=sub;\n    for (int v:order) if (parent[v]>=0) {\n    \
    \    translate(sub[v],upward[v]);\n        for (Size k=0;k<=degree;++k) other[k]=answer[parent[v]][k]-shift[k];\n\
    \        translate(other,upward[v]);\n        for (Size k=0;k<=degree;++k) answer[v][k]=sub[v][k]+shift[k];\n\
    \    }\n    return answer;\n}\n}  // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/tree/TreeDistanceMoments.hpp
  requiredBy:
  - tests/daily_graph_pareto_and_moments.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/tree/TreeDistanceMoments.hpp
layout: document
title: "\u6728\u306E\u9802\u70B9\u5225\u306E\u91CD\u307F\u4ED8\u304D\u8DDD\u96E2\u30E2\
  \u30FC\u30E1\u30F3\u30C8"
---

頂点に質量、辺に長さを持つ森に対し、各頂点から同じ成分の頂点への距離の冪を、相手の質量で重み付けして合計する。

頂点 $v$ の $k$ 次モーメントは、同じ連結成分 $C(v)$ にある頂点の重み $m_u$ を用いて
$$\sum_{u\in C(v)} m_u\,d(v,u)^k$$ です。自身も含め、$k=0$ では距離 $0$ の冪も $1$ とします。

辺長は非負。重みは負でも構いません。型は加減乗算ができ、長さと $0,1$ を表せる環とします。
整数型では、累積値・二項係数・冪などの中間値も型に収まることが必要です。

## 問題例

各地区に人口があり、木状道路に長さがある。各候補地から、人口で重み付けした距離の合計と距離の二乗和を求める。

## API

`tree_distance_moments<Ring>(mass, edges, degree)` に `MomentTreeEdge{u,v,length}` の列を渡す。明示した最高次数までを計算し、`result[v][k]` に $k$ 次モーメントを返します。
空の森なら結果も空で、二項係数の表は作りません。範囲外の辺端点は `std::out_of_range`。負の辺長や、自己ループ・平行辺を含む閉路は `std::invalid_argument`。

## 計算量

非空の森について、頂点数 $N$、辺数 $M$、最高次数 $D$ として、時間 $O(N(D+1)+(M+1)(D+1)^2)$、領域 $O(N(D+1)+(D+1)^2)$。
各辺で二項展開を行い、孤立頂点では各次数の答えを初期化するだけです。空の森では時間・領域とも定数です。距離を辺の長さだけずらす変換を二項展開し、子側と親側の寄与を全根 DP で合成する。

```cpp
#include "daily/tree/TreeDistanceMoments.hpp"
int main() {
    std::vector<long long> m={1,2};
    std::vector<eez::daily::MomentTreeEdge> e={ {0,1,3} };
    auto a=eez::daily::tree_distance_moments<long long>(m,e,2);
    return !(a[0][0]==3 && a[0][1]==6 && a[0][2]==18);
}
```
