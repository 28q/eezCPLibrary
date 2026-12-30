---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: daily/graph/GraphAdapters.hpp
    title: "\u5171\u901A\u30B0\u30E9\u30D5\u306E\u8CA0\u8FBA\u6700\u77ED\u8DEF\u30FB\
      \u5168\u70B9\u5BFE\u6700\u77ED\u8DEF\u30FB\u30D5\u30ED\u30FC\u7528\u30A2\u30C0\
      \u30D7\u30BF"
  - icon: ':warning:'
    path: tests/daily_graph_toolbox.cpp
    title: tests/daily_graph_toolbox.cpp
  - icon: ':warning:'
    path: tests/daily_required_edge_walk.cpp
    title: tests/daily_required_edge_walk.cpp
  - icon: ':warning:'
    path: tests/graph_template.cpp
    title: tests/graph_template.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/graph/FloydWarshall.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/graph/FloydWarshall.hpp
  bundledCode: "#line 2 \"daily/graph/FloydWarshall.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/FloydWarshall.hpp.html\n\
    #include <cstddef>\n#include <limits>\n#include <optional>\n#include <span>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\n\nclass FloydWarshall\
    \ {\npublic:\n    struct Edge { int from, to; long long cost; };\n    enum class\
    \ State { unreachable, finite, negative_infinity };\n\nprivate:\n    std::vector<std::vector<std::optional<long\
    \ long>>> dist_;\n    std::vector<std::vector<int>> next_;\n    void check(int\
    \ u, int v) const {\n        if (u < 0 || v < 0 || u >= size() || v >= size())\n\
    \            throw std::out_of_range(\"Floyd-Warshall vertex\");\n    }\n    static\
    \ long long add(long long x,long long y) {\n        if ((y > 0 && x > std::numeric_limits<long\
    \ long>::max()-y) ||\n            (y < 0 && x < std::numeric_limits<long long>::min()-y))\n\
    \            throw std::overflow_error(\"Floyd-Warshall distance overflow\");\n\
    \        return x+y;\n    }\n\npublic:\n    FloydWarshall(int n, std::span<const\
    \ Edge> edges) {\n        if (n < 0) throw std::invalid_argument(\"negative graph\
    \ size\");\n        dist_.assign(n, std::vector<std::optional<long long>>(n));\n\
    \        next_.assign(n, std::vector<int>(n,-1));\n        for (int i=0;i<n;++i)\
    \ { dist_[i][i]=0; next_[i][i]=i; }\n        for (auto [u,v,w]:edges) {\n    \
    \        check(u,v);\n            if (!dist_[u][v] || w < *dist_[u][v]) {\n  \
    \              dist_[u][v]=w; next_[u][v]=v;\n            }\n        }\n     \
    \   std::vector<std::vector<int>> adj(n), rev(n);\n        for (int u=0;u<n;++u)\
    \ for (int v=0;v<n;++v) if (u!=v && dist_[u][v]) {\n            adj[u].push_back(v);\
    \ rev[v].push_back(u);\n        }\n        std::vector<int> bad;\n        for\
    \ (int k=0;k<n;++k) {\n            // Do not use a negative closed walk as an\
    \ intermediate pivot:\n            // repeatedly reusing it would amplify distances\
    \ spuriously.\n            if (*dist_[k][k]<0) { bad.push_back(k); continue; }\n\
    \            for (int u=0;u<n;++u) if (dist_[u][k]) {\n                const auto\
    \ a=*dist_[u][k];\n                for (int v=0;v<n;++v) if (dist_[k][v]) {\n\
    \                    auto d=add(a,*dist_[k][v]);\n                    if (!dist_[u][v]\
    \ || d < *dist_[u][v]) {\n                        dist_[u][v]=d; next_[u][v]=next_[u][k];\n\
    \                    }\n                }\n            }\n        }\n        const\
    \ auto reachable=[&](int s,const auto& g) {\n            std::vector<bool> seen(n);\n\
    \            std::vector<int> queue{s};\n            seen[s]=true;\n         \
    \   for (std::size_t i=0;i<queue.size();++i)\n                for (int v:g[queue[i]])\
    \ if (!seen[v]) {\n                    seen[v]=true; queue.push_back(v);\n   \
    \             }\n            return seen;\n        };\n        for (int k:bad)\
    \ {\n            auto from=reachable(k,adj), to=reachable(k,rev);\n          \
    \  for (int u=0;u<n;++u) if (to[u])\n                for (int v=0;v<n;++v) if\
    \ (from[v]) next_[u][v]=-2;\n        }\n    }\n\n    int size() const { return\
    \ int(dist_.size()); }\n\n    State state(int u,int v) const {\n        check(u,v);\n\
    \        return next_[u][v]==-2 ? State::negative_infinity :\n               next_[u][v]==-1\
    \ ? State::unreachable : State::finite;\n    }\n\n    std::optional<long long>\
    \ distance(int u,int v) const {\n        return state(u,v)==State::finite ? dist_[u][v]\
    \ : std::nullopt;\n    }\n\n    std::vector<int> path(int u,int v) const {\n \
    \       if (state(u,v)!=State::finite) return {};\n        std::vector<int> p{u};\n\
    \        while (u!=v) { u=next_[u][v]; p.push_back(u); }\n        return p;\n\
    \    }\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/FloydWarshall.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/graph/FloydWarshall.hpp.html\n#include\
    \ <cstddef>\n#include <limits>\n#include <optional>\n#include <span>\n#include\
    \ <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\n\nclass FloydWarshall\
    \ {\npublic:\n    struct Edge { int from, to; long long cost; };\n    enum class\
    \ State { unreachable, finite, negative_infinity };\n\nprivate:\n    std::vector<std::vector<std::optional<long\
    \ long>>> dist_;\n    std::vector<std::vector<int>> next_;\n    void check(int\
    \ u, int v) const {\n        if (u < 0 || v < 0 || u >= size() || v >= size())\n\
    \            throw std::out_of_range(\"Floyd-Warshall vertex\");\n    }\n    static\
    \ long long add(long long x,long long y) {\n        if ((y > 0 && x > std::numeric_limits<long\
    \ long>::max()-y) ||\n            (y < 0 && x < std::numeric_limits<long long>::min()-y))\n\
    \            throw std::overflow_error(\"Floyd-Warshall distance overflow\");\n\
    \        return x+y;\n    }\n\npublic:\n    FloydWarshall(int n, std::span<const\
    \ Edge> edges) {\n        if (n < 0) throw std::invalid_argument(\"negative graph\
    \ size\");\n        dist_.assign(n, std::vector<std::optional<long long>>(n));\n\
    \        next_.assign(n, std::vector<int>(n,-1));\n        for (int i=0;i<n;++i)\
    \ { dist_[i][i]=0; next_[i][i]=i; }\n        for (auto [u,v,w]:edges) {\n    \
    \        check(u,v);\n            if (!dist_[u][v] || w < *dist_[u][v]) {\n  \
    \              dist_[u][v]=w; next_[u][v]=v;\n            }\n        }\n     \
    \   std::vector<std::vector<int>> adj(n), rev(n);\n        for (int u=0;u<n;++u)\
    \ for (int v=0;v<n;++v) if (u!=v && dist_[u][v]) {\n            adj[u].push_back(v);\
    \ rev[v].push_back(u);\n        }\n        std::vector<int> bad;\n        for\
    \ (int k=0;k<n;++k) {\n            // Do not use a negative closed walk as an\
    \ intermediate pivot:\n            // repeatedly reusing it would amplify distances\
    \ spuriously.\n            if (*dist_[k][k]<0) { bad.push_back(k); continue; }\n\
    \            for (int u=0;u<n;++u) if (dist_[u][k]) {\n                const auto\
    \ a=*dist_[u][k];\n                for (int v=0;v<n;++v) if (dist_[k][v]) {\n\
    \                    auto d=add(a,*dist_[k][v]);\n                    if (!dist_[u][v]\
    \ || d < *dist_[u][v]) {\n                        dist_[u][v]=d; next_[u][v]=next_[u][k];\n\
    \                    }\n                }\n            }\n        }\n        const\
    \ auto reachable=[&](int s,const auto& g) {\n            std::vector<bool> seen(n);\n\
    \            std::vector<int> queue{s};\n            seen[s]=true;\n         \
    \   for (std::size_t i=0;i<queue.size();++i)\n                for (int v:g[queue[i]])\
    \ if (!seen[v]) {\n                    seen[v]=true; queue.push_back(v);\n   \
    \             }\n            return seen;\n        };\n        for (int k:bad)\
    \ {\n            auto from=reachable(k,adj), to=reachable(k,rev);\n          \
    \  for (int u=0;u<n;++u) if (to[u])\n                for (int v=0;v<n;++v) if\
    \ (from[v]) next_[u][v]=-2;\n        }\n    }\n\n    int size() const { return\
    \ int(dist_.size()); }\n\n    State state(int u,int v) const {\n        check(u,v);\n\
    \        return next_[u][v]==-2 ? State::negative_infinity :\n               next_[u][v]==-1\
    \ ? State::unreachable : State::finite;\n    }\n\n    std::optional<long long>\
    \ distance(int u,int v) const {\n        return state(u,v)==State::finite ? dist_[u][v]\
    \ : std::nullopt;\n    }\n\n    std::vector<int> path(int u,int v) const {\n \
    \       if (state(u,v)!=State::finite) return {};\n        std::vector<int> p{u};\n\
    \        while (u!=v) { u=next_[u][v]; p.push_back(u); }\n        return p;\n\
    \    }\n};\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/graph/FloydWarshall.hpp
  requiredBy:
  - daily/graph/GraphAdapters.hpp
  - tests/graph_template.cpp
  - tests/daily_required_edge_walk.cpp
  - tests/daily_graph_toolbox.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/graph/FloydWarshall.hpp
layout: document
title: "\u5168\u70B9\u5BFE\u6700\u77ED\u8DEF\u30FB\u8CA0\u9589\u8DEF\u5224\u5B9A"
---

辺長が負でもよい有向グラフに対し、全頂点対の最短距離と経路を求める。到達不能と、負閉路によって距離が下に非有界な場合を区別する。

頂点は $0$ 始まり。辺長は `long long`。平行辺、自己ループ、非連結グラフを扱います。
負閉路の影響があるのは、始点からその閉路に到達でき、閉路から終点まで到達できる対だけです。

## API

- `FloydWarshall(n,edges)`: 有向辺 `FloydWarshall::Edge{from,to,cost}` の列を渡す。
- `size()`：頂点数。空グラフも構築できます。空グラフを含め、頂点対の照会に範囲外の頂点を渡すと `std::out_of_range`。
- `state(u,v)`：`FloydWarshall::State` の `finite`・`unreachable`・`negative_infinity` のいずれか。
- `distance(u,v)`: 有限なら最短距離、それ以外は空の `std::optional`。
- `path(u,v)`: 有限なら最短路の頂点列。有限の同一頂点では `{u}`、有限でないときは空列。

候補距離の和が `long long` の範囲外なら `std::overflow_error`。
  その候補が採用されるかどうかにかかわらず、試した和には表現可能であることが必要です。

## 計算量

頂点数 $N$、辺数 $M$ として、構築 $O(N^3+M)$、領域 $O(N^2)$。
状態と距離は $O(1)$。経路の復元は返す頂点数 $L$ に対し $O(L)$、経路がない場合は $O(1)$。
負閉路を見つけた中継点は距離更新に使わず、その頂点に到達でき、そこからさらに目的地に到達できる頂点対を負の無限大に分類する。

```cpp
#include "daily/graph/FloydWarshall.hpp"
int main() {
    using F=eez::daily::FloydWarshall;
    std::vector<F::Edge> e = { {0,1,2}, {1,2,-1}, {0,2,5} };
    F g(3,e);
    return !(g.distance(0,2)==1 && g.path(0,2).size()==3);
}
```
