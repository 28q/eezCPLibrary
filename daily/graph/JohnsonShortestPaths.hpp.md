---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_structured_graph.cpp
    title: tests/daily_structured_graph.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/graph/JohnsonShortestPaths.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/graph/JohnsonShortestPaths.hpp
  bundledCode: "#line 2 \"daily/graph/JohnsonShortestPaths.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/JohnsonShortestPaths.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <functional>\n#include <limits>\n\
    #include <optional>\n#include <queue>\n#include <span>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\n// Preprocess\
    \ one potential, then query only the required source rows.\nclass JohnsonShortestPaths\
    \ {\n    using Int=long long;\n    using Id=std::size_t;\n    static constexpr\
    \ Int lo=std::numeric_limits<Int>::min(),hi=std::numeric_limits<Int>::max();\n\
    \    struct Arc { int to; Int reduced; Id id; };\n    std::vector<Int> h_;\n \
    \   std::vector<std::vector<Arc>> adj_;\n\n    static Int add(Int a,Int b) {\n\
    \        if ((b>0 && a>hi-b) || (b<0 && a<lo-b)) throw std::overflow_error(\"\
    Johnson sum overflow\");\n        return a+b;\n    }\n    static Int sub(Int a,Int\
    \ b) {\n        if ((b>0 && a<lo+b) || (b<0 && a>hi+b)) throw std::overflow_error(\"\
    Johnson difference overflow\");\n        return a-b;\n    }\n    void check(int\
    \ v) const {\n        if (v<0 || Id(v)>=adj_.size()) throw std::out_of_range(\"\
    Johnson vertex\");\n    }\n\npublic:\n    struct Edge { int from,to; Int cost;\
    \ };\n    struct Row {\n        int source;\n        std::vector<std::optional<Int>>\
    \ distance;\n        std::vector<int> parent;\n        std::vector<Id> parent_edge;\n\
    \n        std::vector<Id> edge_path(int target) const {\n            if (!distance.at(target))\
    \ return {};\n            std::vector<Id> p;\n            for (int v=target;v!=source;v=parent[v])\
    \ p.push_back(parent_edge[v]);\n            std::reverse(p.begin(),p.end());\n\
    \            return p;\n        }\n    };\n\n    JohnsonShortestPaths(int n,std::span<const\
    \ Edge> edges) {\n        if (n<0) throw std::invalid_argument(\"negative graph\
    \ size\");\n        adj_.resize(n); h_.resize(n);\n        bool has_negative=false;\n\
    \        for (auto [u,v,w]:edges) { check(u); check(v); has_negative|=w<0; }\n\
    \        if (has_negative) for (int i=0;i<n;++i) {\n            bool changed=false;\n\
    \            for (auto [u,v,w]:edges) {\n                Int d=add(h_[u],w);\n\
    \                if (d<h_[v]) {\n                    if (i==n-1) throw std::invalid_argument(\"\
    negative cycle in Johnson graph\");\n                    h_[v]=d; changed=true;\n\
    \                }\n            }\n            if (!changed) break;\n        }\n\
    \        for (Id i=0;i<edges.size();++i) {\n            auto [u,v,w]=edges[i];\n\
    \            // Bellman-Ford has checked h[u]+w. Computing h[u]-h[v]\n       \
    \     // first could overflow even when the reduced cost is zero.\n          \
    \  adj_[u].push_back({v,sub(add(h_[u],w),h_[v]),i});\n        }\n    }\n\n   \
    \ Row from(int s) const {\n        check(s);\n        Row r{s,std::vector<std::optional<Int>>(adj_.size()),std::vector<int>(adj_.size(),-1),\n\
    \              std::vector<Id>(adj_.size(),std::numeric_limits<Id>::max())};\n\
    \        using Node=std::pair<Int,int>;\n        std::priority_queue<Node,std::vector<Node>,std::greater<Node>>\
    \ q;\n        q.emplace(0,s); r.distance[s]=0;\n        while (!q.empty()) {\n\
    \            auto [d,u]=q.top(); q.pop();\n            if (d!=*r.distance[u])\
    \ continue;\n            for (auto [v,w,id]:adj_[u]) {\n                Int nd=add(d,w);\n\
    \                if (!r.distance[v] || nd<*r.distance[v]) {\n                \
    \    r.distance[v]=nd; r.parent[v]=u; r.parent_edge[v]=id;\n                 \
    \   q.emplace(nd,v);\n                }\n            }\n        }\n        for\
    \ (Id v=0;v<adj_.size();++v) if (r.distance[v])\n            r.distance[v]=sub(add(*r.distance[v],h_[v]),h_[s]);\n\
    \        return r;\n    }\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/JohnsonShortestPaths.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/graph/JohnsonShortestPaths.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <functional>\n#include <limits>\n\
    #include <optional>\n#include <queue>\n#include <span>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\n// Preprocess\
    \ one potential, then query only the required source rows.\nclass JohnsonShortestPaths\
    \ {\n    using Int=long long;\n    using Id=std::size_t;\n    static constexpr\
    \ Int lo=std::numeric_limits<Int>::min(),hi=std::numeric_limits<Int>::max();\n\
    \    struct Arc { int to; Int reduced; Id id; };\n    std::vector<Int> h_;\n \
    \   std::vector<std::vector<Arc>> adj_;\n\n    static Int add(Int a,Int b) {\n\
    \        if ((b>0 && a>hi-b) || (b<0 && a<lo-b)) throw std::overflow_error(\"\
    Johnson sum overflow\");\n        return a+b;\n    }\n    static Int sub(Int a,Int\
    \ b) {\n        if ((b>0 && a<lo+b) || (b<0 && a>hi+b)) throw std::overflow_error(\"\
    Johnson difference overflow\");\n        return a-b;\n    }\n    void check(int\
    \ v) const {\n        if (v<0 || Id(v)>=adj_.size()) throw std::out_of_range(\"\
    Johnson vertex\");\n    }\n\npublic:\n    struct Edge { int from,to; Int cost;\
    \ };\n    struct Row {\n        int source;\n        std::vector<std::optional<Int>>\
    \ distance;\n        std::vector<int> parent;\n        std::vector<Id> parent_edge;\n\
    \n        std::vector<Id> edge_path(int target) const {\n            if (!distance.at(target))\
    \ return {};\n            std::vector<Id> p;\n            for (int v=target;v!=source;v=parent[v])\
    \ p.push_back(parent_edge[v]);\n            std::reverse(p.begin(),p.end());\n\
    \            return p;\n        }\n    };\n\n    JohnsonShortestPaths(int n,std::span<const\
    \ Edge> edges) {\n        if (n<0) throw std::invalid_argument(\"negative graph\
    \ size\");\n        adj_.resize(n); h_.resize(n);\n        bool has_negative=false;\n\
    \        for (auto [u,v,w]:edges) { check(u); check(v); has_negative|=w<0; }\n\
    \        if (has_negative) for (int i=0;i<n;++i) {\n            bool changed=false;\n\
    \            for (auto [u,v,w]:edges) {\n                Int d=add(h_[u],w);\n\
    \                if (d<h_[v]) {\n                    if (i==n-1) throw std::invalid_argument(\"\
    negative cycle in Johnson graph\");\n                    h_[v]=d; changed=true;\n\
    \                }\n            }\n            if (!changed) break;\n        }\n\
    \        for (Id i=0;i<edges.size();++i) {\n            auto [u,v,w]=edges[i];\n\
    \            // Bellman-Ford has checked h[u]+w. Computing h[u]-h[v]\n       \
    \     // first could overflow even when the reduced cost is zero.\n          \
    \  adj_[u].push_back({v,sub(add(h_[u],w),h_[v]),i});\n        }\n    }\n\n   \
    \ Row from(int s) const {\n        check(s);\n        Row r{s,std::vector<std::optional<Int>>(adj_.size()),std::vector<int>(adj_.size(),-1),\n\
    \              std::vector<Id>(adj_.size(),std::numeric_limits<Id>::max())};\n\
    \        using Node=std::pair<Int,int>;\n        std::priority_queue<Node,std::vector<Node>,std::greater<Node>>\
    \ q;\n        q.emplace(0,s); r.distance[s]=0;\n        while (!q.empty()) {\n\
    \            auto [d,u]=q.top(); q.pop();\n            if (d!=*r.distance[u])\
    \ continue;\n            for (auto [v,w,id]:adj_[u]) {\n                Int nd=add(d,w);\n\
    \                if (!r.distance[v] || nd<*r.distance[v]) {\n                \
    \    r.distance[v]=nd; r.parent[v]=u; r.parent_edge[v]=id;\n                 \
    \   q.emplace(nd,v);\n                }\n            }\n        }\n        for\
    \ (Id v=0;v<adj_.size();++v) if (r.distance[v])\n            r.distance[v]=sub(add(*r.distance[v],h_[v]),h_[s]);\n\
    \        return r;\n    }\n};\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/graph/JohnsonShortestPaths.hpp
  requiredBy:
  - tests/daily_structured_graph.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/graph/JohnsonShortestPaths.hpp
layout: document
title: "\u758E\u306A\u6709\u5411\u30B0\u30E9\u30D5\u306E\u8CA0\u8FBA\u3064\u304D\u6700\
  \u77ED\u8DEF"
---

負辺を許し、負閉路のない有向グラフに対し、指定した各始点から全頂点までの最短距離と経路を求める。

頂点・辺番号は 0 始まり。グラフ中のどこにも負閉路がないことを前提とする。辺長は `long long`。

## API

- `JohnsonShortestPaths(n,edges)` に `JohnsonShortestPaths::Edge{from,to,cost}` の列を渡す。
- `from(s)`: 始点 $s$ から各頂点までの `distance`、経路上の直前頂点 `parent` と直前の入力辺番号 `parent_edge` を返す。
  未到達の距離は `nullopt`。始点と未到達頂点では `parent` は $-1$、`parent_edge` は `std::size_t` の最大値です。
- `row.edge_path(t)`: $s$ から $t$ までの最短路の入力辺番号列。未到達と始点への空経路では空列。`from` と `edge_path` に範囲外の頂点を渡すと `std::out_of_range`。

負閉路を検出したときは `std::invalid_argument`。ポテンシャル、変換後の辺長、探索中に試す候補距離などの中間値が `long long` の表現範囲を超える場合は `std::overflow_error`。
  最終的な最短距離がすべて範囲内でも、中間値の条件は必要です。負閉路の影響を分類する場合は `BellmanFord` を使う。

## 計算量

頂点数 $N$、辺数 $M$。前処理は Bellman–Ford 法で $O(NM+N+M)$。負辺がない場合は $O(N+M)$。
始点ごとに Dijkstra 法を実行し、時間 $O(N+M\log M)$（$M\le1$ では $O(N)$）。
構築済みグラフと一行分の作業領域は $O(N+M)$。
行は保存せず必要なものだけ計算する。経路復元は辺数に比例する。

```cpp
#include "daily/graph/JohnsonShortestPaths.hpp"
int main() {
    using G=eez::daily::JohnsonShortestPaths;
    std::vector<G::Edge> e = { {0,1,2}, {1,2,-3}, {0,2,0} };
    G g(3,e);
    auto r=g.from(0);
    return !(r.distance[2]==-1 && r.edge_path(2).size()==2 && !g.from(2).distance[0]);
}
```
