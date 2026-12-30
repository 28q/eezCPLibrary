---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_graph_resilience_and_cover.cpp
    title: tests/daily_graph_resilience_and_cover.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-graph/yosupo-shortest-path-canonical.test.cpp
    title: verify/verify-yosupo-graph/yosupo-shortest-path-canonical.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/graph/CanonicalShortestRoutes.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/graph/CanonicalShortestRoutes.hpp
  bundledCode: "#line 2 \"daily/graph/CanonicalShortestRoutes.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/CanonicalShortestRoutes.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <functional>\n#include <limits>\n\
    #include <optional>\n#include <queue>\n#include <span>\n#include <stdexcept>\n\
    #include <tuple>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nstruct CanonicalRouteArc { int from,to; std::uint64_t weight; };\nstruct\
    \ CanonicalRouteMetric { std::uint64_t weight; int hops; };\nstruct CanonicalRoute\
    \ { CanonicalRouteMetric metric; std::vector<int> vertices; std::vector<std::size_t>\
    \ edges; };\n\nclass CanonicalShortestRoutes {\n    using Size=std::size_t;\n\
    \    using W=std::uint64_t;\n    using Pair=std::pair<W,int>;\n    static constexpr\
    \ Size nil=std::numeric_limits<Size>::max();\n    int target_;\n    std::vector<std::optional<Pair>>\
    \ dist_;\n    std::vector<Size> next_edge_;\n    std::vector<int> next_;\n   \
    \ void check(int v) const {\n        if (v<0 || static_cast<Size>(v)>=dist_.size())\
    \ throw std::out_of_range(\"route vertex\");\n    }\n\npublic:\n    CanonicalShortestRoutes(int\
    \ n,std::span<const CanonicalRouteArc> edges,int target):target_(target) {\n \
    \       if (n<0) throw std::invalid_argument(\"negative route size\");\n     \
    \   dist_.resize(n); next_edge_.assign(n,nil); next_.assign(n,-1);\n        check(target);\n\
    \        std::vector<std::vector<Size>> rev(n);\n        for (Size i=0;i<edges.size();++i)\
    \ {\n            check(edges[i].from); check(edges[i].to); rev[edges[i].to].push_back(i);\n\
    \        }\n        using Item=std::tuple<W,int,int>;\n        std::priority_queue<Item,std::vector<Item>,std::greater<Item>>\
    \ queue;\n        dist_[target]=Pair{0,0}; queue.emplace(0,0,target);\n      \
    \  while (!queue.empty()) {\n            const auto [d,k,v]=queue.top(); queue.pop();\n\
    \            if (*dist_[v]!=Pair{d,k}) continue;\n            for (Size i:rev[v])\
    \ {\n                const auto [u,w,c]=edges[i]; (void)w;\n                if\
    \ (c>std::numeric_limits<W>::max()-d) continue;\n                const Pair p{d+c,k+1};\n\
    \                if (!dist_[u] || p<*dist_[u]) { dist_[u]=p; queue.emplace(p.first,p.second,u);\
    \ }\n            }\n        }\n        for (Size i=0;i<edges.size();++i) {\n \
    \           const auto [u,v,w]=edges[i];\n            if (!dist_[u] || !dist_[v])\
    \ continue;\n            const auto [a,h]=*dist_[u]; const auto [b,k]=*dist_[v];\n\
    \            if (h!=k+1 || a<b || a-b!=w) continue;\n            if (next_[u]<0\
    \ || std::pair{v,i}<std::pair{next_[u],next_edge_[u]}) {\n                next_[u]=v;\
    \ next_edge_[u]=i;\n            }\n        }\n    }\n    std::optional<CanonicalRouteMetric>\
    \ metric(int source) const {\n        check(source);\n        if (!dist_[source])\
    \ return std::nullopt;\n        return CanonicalRouteMetric{dist_[source]->first,dist_[source]->second};\n\
    \    }\n    std::optional<CanonicalRoute> route(int source) const {\n        const\
    \ auto d=metric(source);\n        if (!d) return std::nullopt;\n        CanonicalRoute\
    \ result{*d,{source},{}};\n        while (source!=target_) {\n            result.edges.push_back(next_edge_[source]);\n\
    \            source=next_[source]; result.vertices.push_back(source);\n      \
    \  }\n        return result;\n    }\n};\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/CanonicalShortestRoutes.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/graph/CanonicalShortestRoutes.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <functional>\n#include <limits>\n\
    #include <optional>\n#include <queue>\n#include <span>\n#include <stdexcept>\n\
    #include <tuple>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nstruct CanonicalRouteArc { int from,to; std::uint64_t weight; };\nstruct\
    \ CanonicalRouteMetric { std::uint64_t weight; int hops; };\nstruct CanonicalRoute\
    \ { CanonicalRouteMetric metric; std::vector<int> vertices; std::vector<std::size_t>\
    \ edges; };\n\nclass CanonicalShortestRoutes {\n    using Size=std::size_t;\n\
    \    using W=std::uint64_t;\n    using Pair=std::pair<W,int>;\n    static constexpr\
    \ Size nil=std::numeric_limits<Size>::max();\n    int target_;\n    std::vector<std::optional<Pair>>\
    \ dist_;\n    std::vector<Size> next_edge_;\n    std::vector<int> next_;\n   \
    \ void check(int v) const {\n        if (v<0 || static_cast<Size>(v)>=dist_.size())\
    \ throw std::out_of_range(\"route vertex\");\n    }\n\npublic:\n    CanonicalShortestRoutes(int\
    \ n,std::span<const CanonicalRouteArc> edges,int target):target_(target) {\n \
    \       if (n<0) throw std::invalid_argument(\"negative route size\");\n     \
    \   dist_.resize(n); next_edge_.assign(n,nil); next_.assign(n,-1);\n        check(target);\n\
    \        std::vector<std::vector<Size>> rev(n);\n        for (Size i=0;i<edges.size();++i)\
    \ {\n            check(edges[i].from); check(edges[i].to); rev[edges[i].to].push_back(i);\n\
    \        }\n        using Item=std::tuple<W,int,int>;\n        std::priority_queue<Item,std::vector<Item>,std::greater<Item>>\
    \ queue;\n        dist_[target]=Pair{0,0}; queue.emplace(0,0,target);\n      \
    \  while (!queue.empty()) {\n            const auto [d,k,v]=queue.top(); queue.pop();\n\
    \            if (*dist_[v]!=Pair{d,k}) continue;\n            for (Size i:rev[v])\
    \ {\n                const auto [u,w,c]=edges[i]; (void)w;\n                if\
    \ (c>std::numeric_limits<W>::max()-d) continue;\n                const Pair p{d+c,k+1};\n\
    \                if (!dist_[u] || p<*dist_[u]) { dist_[u]=p; queue.emplace(p.first,p.second,u);\
    \ }\n            }\n        }\n        for (Size i=0;i<edges.size();++i) {\n \
    \           const auto [u,v,w]=edges[i];\n            if (!dist_[u] || !dist_[v])\
    \ continue;\n            const auto [a,h]=*dist_[u]; const auto [b,k]=*dist_[v];\n\
    \            if (h!=k+1 || a<b || a-b!=w) continue;\n            if (next_[u]<0\
    \ || std::pair{v,i}<std::pair{next_[u],next_edge_[u]}) {\n                next_[u]=v;\
    \ next_edge_[u]=i;\n            }\n        }\n    }\n    std::optional<CanonicalRouteMetric>\
    \ metric(int source) const {\n        check(source);\n        if (!dist_[source])\
    \ return std::nullopt;\n        return CanonicalRouteMetric{dist_[source]->first,dist_[source]->second};\n\
    \    }\n    std::optional<CanonicalRoute> route(int source) const {\n        const\
    \ auto d=metric(source);\n        if (!d) return std::nullopt;\n        CanonicalRoute\
    \ result{*d,{source},{}};\n        while (source!=target_) {\n            result.edges.push_back(next_edge_[source]);\n\
    \            source=next_[source]; result.vertices.push_back(source);\n      \
    \  }\n        return result;\n    }\n};\n}  // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/graph/CanonicalShortestRoutes.hpp
  requiredBy:
  - tests/daily_graph_resilience_and_cover.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-graph/yosupo-shortest-path-canonical.test.cpp
documentation_of: daily/graph/CanonicalShortestRoutes.hpp
layout: document
title: "\u56FA\u5B9A\u7D42\u70B9\u6700\u77ED\u8DEF\uFF08\u8DDD\u96E2\u30FB\u8FBA\u6570\
  \u30FB\u9802\u70B9\u5217\u30FB\u8FBA ID \u5217\u306E\u8F9E\u66F8\u9806\uFF09"
---

非負重み付き有向多重グラフと固定した終点に対し、指定した始点からの経路を求める。
優先順位は、重み和、辺数、頂点列の辞書順、入力辺番号列の辞書順です。

自己ループ、並行辺、重み 0 の辺を許す。距離は符号なし 64 ビットに収まる路だけを扱います。上限ちょうどは有効です。最短路の辺数を最小にすることで閉路を含まない。

## 問題例

固定終点への最短経路のうち最少辺数、さらに頂点列・入力辺 ID 列の辞書順が最小の経路を求める。

## API

`CanonicalShortestRoutes(n, edges, target)`。辺型は `CanonicalRouteArc{from,to,weight}`。重みの型は `uint64_t`。範囲外の頂点 ID は構築・照会ともに `std::out_of_range`。
- `metric(source)`：距離 `weight` と辺数 `hops`。
- `route(source)`：上の指標 `metric`、頂点列 `vertices`、入力の辺番号列 `edges`。
- 符号なし 64 ビットに収まる経路がなければ、どちらも `nullopt`。
  始点が終点自身なら距離・辺数は $0$、頂点列はその一点だけになります。

## 計算量

構築時間 $O(N+M\log M)$、領域 $O(N+M)$。指標の照会は $O(1)$。経路復元は返す頂点数 $L$ に対し $O(L)$、経路がなければ $O(1)$。逆辺で距離・辺数を順に最適化し、値が一致する進行先で辞書順最小のものを選ぶ。辺数が $1$以下なら、その整列費用は入力走査に含まれる。

```cpp
#include "daily/graph/CanonicalShortestRoutes.hpp"
int main() {
    std::vector<eez::daily::CanonicalRouteArc> e={ {0,1,0},{1,2,3},{0,2,3} };
    eez::daily::CanonicalShortestRoutes x(3,e,2);
    auto p=x.route(0);
    return !(p && p->metric.hops==1 && p->edges.front()==2);
}
```
