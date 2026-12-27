---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/graph/TopologicalSort.hpp
    title: "\u30C8\u30DD\u30ED\u30B8\u30AB\u30EB\u9806\u5E8F\u3068\u6709\u5411\u9589\
      \u8DEF"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: benchmarks/path_cover_reachability.cpp
    title: benchmarks/path_cover_reachability.cpp
  - icon: ':warning:'
    path: tests/path_cover_reachability.cpp
    title: tests/path_cover_reachability.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/fast/graph/PathCoverReachability.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/fast/graph/PathCoverReachability.hpp
  bundledCode: "#line 2 \"fast/graph/PathCoverReachability.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/graph/PathCoverReachability.hpp.html\n\
    #line 2 \"daily/graph/TopologicalSort.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/TopologicalSort.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <functional>\n#include <queue>\n\
    #include <vector>\n\nnamespace eez::daily {\nstruct TopologicalOrder {\n    std::vector<int>\
    \ order, cycle; // cycle omits the repeated closing vertex\n    bool unique; //\
    \ false if the graph is cyclic\n    bool acyclic() const { return cycle.empty();\
    \ }\n};\n\ninline TopologicalOrder topological_sort(const std::vector<std::vector<int>>&\
    \ g,\n                                         bool lexicographic = false) {\n\
    \    int n = static_cast<int>(g.size());\n    std::vector<std::size_t> deg(n);\n\
    \    for (const auto& row : g) for (int v : row) ++deg.at(v);\n    TopologicalOrder\
    \ r{ {}, {}, true };\n    auto kahn = [&](auto& q, auto top) {\n        for (int\
    \ v = 0; v < n; ++v) if (!deg[v]) q.push(v);\n        while (!q.empty()) {\n \
    \           r.unique &= q.size() == 1;\n            int v = top(q); q.pop(); r.order.push_back(v);\n\
    \            for (int w : g[v]) if (!--deg[w]) q.push(w);\n        }\n    };\n\
    \    if (lexicographic) {\n        std::priority_queue<int,std::vector<int>,std::greater<int>>\
    \ q;\n        kahn(q, [](auto& h){return h.top();});\n    } else {\n        std::queue<int>\
    \ q;\n        kahn(q, [](auto& h){return h.front();});\n    }\n    if (static_cast<int>(r.order.size())\
    \ != n) {\n        r.unique = false;\n        // Every remaining vertex has a\
    \ remaining predecessor. Follow them to a cycle.\n        std::vector<int> pred(n,\
    \ -1), seen(n, -1);\n        int v = -1;\n        for (int u = 0; u < n; ++u)\
    \ if (deg[u]) {\n            v = u;\n            for (int w : g[u]) if (deg[w])\
    \ pred[w] = u;\n        }\n        while (seen[v] < 0) {\n            seen[v]\
    \ = static_cast<int>(r.cycle.size());\n            r.cycle.push_back(v); v = pred[v];\n\
    \        }\n        r.cycle.erase(r.cycle.begin(), r.cycle.begin()+seen[v]);\n\
    \        std::reverse(r.cycle.begin(), r.cycle.end());\n    }\n    return r;\n\
    }\n} // namespace eez::daily\n#line 6 \"fast/graph/PathCoverReachability.hpp\"\
    \n#include <limits>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #line 11 \"fast/graph/PathCoverReachability.hpp\"\n\nnamespace eez::fast {\n\n\
    // Reflexive reachability in a DAG partitioned into supplied directed paths.\n\
    // For each (source,path) store the first reachable position on that path.\nclass\
    \ PathCoverReachability {\n    int k_=0;\n    std::vector<int> path_, pos_, start_,\
    \ vertices_, first_, count_;\n    std::vector<std::pair<int,int>> reduction_;\n\
    \    static constexpr int none=std::numeric_limits<int>::max();\n    void vertex(int\
    \ u) const {\n        if (u<0 || static_cast<std::size_t>(u)>=path_.size())\n\
    \            throw std::out_of_range(\"path reachability vertex\");\n    }\n \
    \   std::size_t row(int u) const { return static_cast<std::size_t>(u)*k_; }\n\n\
    public:\n    PathCoverReachability(int n,std::span<const std::pair<int,int>> edges,\n\
    \                          std::span<const std::vector<int>> paths,\n        \
    \                  std::size_t max_table_bytes=std::numeric_limits<std::size_t>::max())\
    \ {\n        if (n<0 || paths.size()>static_cast<std::size_t>(n))\n          \
    \  throw std::invalid_argument(\"invalid DAG size or path count\");\n        k_=static_cast<int>(paths.size());\
    \ path_.assign(n,-1); pos_.resize(n);\n        std::vector<int> successor(n,-1);\n\
    \        start_.push_back(0);\n        for (int c=0;c<k_;++c) {\n            if\
    \ (paths[c].empty()) throw std::invalid_argument(\"empty cover path\");\n    \
    \        int previous=-1;\n            for (int v:paths[c]) {\n              \
    \  vertex(v);\n                if (path_[v]!=-1) throw std::invalid_argument(\"\
    duplicate cover vertex\");\n                path_[v]=c; pos_[v]=static_cast<int>(vertices_.size())-start_.back();\n\
    \                if (previous!=-1) successor[previous]=v;\n                vertices_.push_back(v);\
    \ previous=v;\n            }\n            start_.push_back(static_cast<int>(vertices_.size()));\n\
    \        }\n        if (vertices_.size()!=static_cast<std::size_t>(n))\n     \
    \       throw std::invalid_argument(\"incomplete path partition\");\n\n      \
    \  std::vector<std::vector<int>> out(n);\n        std::vector<int> backwards;\n\
    \        {\n            std::vector<std::vector<int>> incoming(n);\n         \
    \   for (auto [u,v]:edges) {\n                vertex(u); vertex(v); incoming[v].push_back(u);\n\
    \                if (successor[u]==v) successor[u]=-1;\n            }\n      \
    \      if (std::any_of(successor.begin(),successor.end(),[](int x){return x!=-1;}))\n\
    \                throw std::invalid_argument(\"missing cover path arc\");\n  \
    \          auto topo=eez::daily::topological_sort(incoming);\n            if (!topo.acyclic())\
    \ throw std::invalid_argument(\"cyclic path reachability input\");\n         \
    \   backwards=std::move(topo.order);\n            // Append destinations in topological\
    \ order, deduplicating equal arcs.\n            for (auto i=backwards.rbegin();i!=backwards.rend();++i)\
    \ for(int u:incoming[*i])\n                if (out[u].empty() || out[u].back()!=*i)\
    \ out[u].push_back(*i);\n        }\n        const std::size_t limit=std::min(first_.max_size(),max_table_bytes/sizeof(int));\n\
    \        if (k_ && static_cast<std::size_t>(n)>limit/static_cast<std::size_t>(k_))\n\
    \            throw std::length_error(\"path reachability table exceeds budget\"\
    );\n        first_.assign(static_cast<std::size_t>(n)*k_,none);\n        count_.resize(n);\n\
    \        for (int u:backwards) {\n            int* dest=first_.data()+row(u);\n\
    \            for (int v:out[u]) {\n                if (dest[path_[v]]<=pos_[v])\
    \ continue; // reached via earlier neighbor\n                reduction_.emplace_back(u,v);\n\
    \                const int* source=first_.data()+row(v);\n                for(int\
    \ c=0;c<k_;++c) dest[c]=std::min(dest[c],source[c]);\n            }\n        \
    \    // Adding the self-position too early would skip an essential own-path arc.\n\
    \            dest[path_[u]]=pos_[u];\n            for (int c=0;c<k_;++c) if (dest[c]!=none)\n\
    \                count_[u]+=start_[c+1]-start_[c]-dest[c];\n        }\n    }\n\
    \n    int path_count() const noexcept { return k_; }\n    bool reachable(int u,int\
    \ v) const {\n        vertex(u); vertex(v);\n        return first_[row(u)+path_[v]]<=pos_[v];\n\
    \    }\n    int reachable_count(int u) const { vertex(u); return count_[u]; }\n\
    \    std::span<const int> reachable_suffix(int u,int c) const {\n        vertex(u);\n\
    \        if (c<0 || c>=k_) throw std::out_of_range(\"cover path\");\n        const\
    \ int p=first_[row(u)+c];\n        if (p==none) return {};\n        return std::span<const\
    \ int>(vertices_).subspan(\n            static_cast<std::size_t>(start_[c]+p),static_cast<std::size_t>(start_[c+1]-start_[c]-p));\n\
    \    }\n    const std::vector<std::pair<int,int>>& reduction_edges() const noexcept\
    \ { return reduction_; }\n};\n\n} // namespace eez::fast\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/graph/PathCoverReachability.hpp\n\
    // https://28q.github.io/eezCPLibrary/fast/graph/PathCoverReachability.hpp.html\n\
    #include \"../../daily/graph/TopologicalSort.hpp\"\n#include <algorithm>\n#include\
    \ <cstddef>\n#include <limits>\n#include <span>\n#include <stdexcept>\n#include\
    \ <utility>\n#include <vector>\n\nnamespace eez::fast {\n\n// Reflexive reachability\
    \ in a DAG partitioned into supplied directed paths.\n// For each (source,path)\
    \ store the first reachable position on that path.\nclass PathCoverReachability\
    \ {\n    int k_=0;\n    std::vector<int> path_, pos_, start_, vertices_, first_,\
    \ count_;\n    std::vector<std::pair<int,int>> reduction_;\n    static constexpr\
    \ int none=std::numeric_limits<int>::max();\n    void vertex(int u) const {\n\
    \        if (u<0 || static_cast<std::size_t>(u)>=path_.size())\n            throw\
    \ std::out_of_range(\"path reachability vertex\");\n    }\n    std::size_t row(int\
    \ u) const { return static_cast<std::size_t>(u)*k_; }\n\npublic:\n    PathCoverReachability(int\
    \ n,std::span<const std::pair<int,int>> edges,\n                          std::span<const\
    \ std::vector<int>> paths,\n                          std::size_t max_table_bytes=std::numeric_limits<std::size_t>::max())\
    \ {\n        if (n<0 || paths.size()>static_cast<std::size_t>(n))\n          \
    \  throw std::invalid_argument(\"invalid DAG size or path count\");\n        k_=static_cast<int>(paths.size());\
    \ path_.assign(n,-1); pos_.resize(n);\n        std::vector<int> successor(n,-1);\n\
    \        start_.push_back(0);\n        for (int c=0;c<k_;++c) {\n            if\
    \ (paths[c].empty()) throw std::invalid_argument(\"empty cover path\");\n    \
    \        int previous=-1;\n            for (int v:paths[c]) {\n              \
    \  vertex(v);\n                if (path_[v]!=-1) throw std::invalid_argument(\"\
    duplicate cover vertex\");\n                path_[v]=c; pos_[v]=static_cast<int>(vertices_.size())-start_.back();\n\
    \                if (previous!=-1) successor[previous]=v;\n                vertices_.push_back(v);\
    \ previous=v;\n            }\n            start_.push_back(static_cast<int>(vertices_.size()));\n\
    \        }\n        if (vertices_.size()!=static_cast<std::size_t>(n))\n     \
    \       throw std::invalid_argument(\"incomplete path partition\");\n\n      \
    \  std::vector<std::vector<int>> out(n);\n        std::vector<int> backwards;\n\
    \        {\n            std::vector<std::vector<int>> incoming(n);\n         \
    \   for (auto [u,v]:edges) {\n                vertex(u); vertex(v); incoming[v].push_back(u);\n\
    \                if (successor[u]==v) successor[u]=-1;\n            }\n      \
    \      if (std::any_of(successor.begin(),successor.end(),[](int x){return x!=-1;}))\n\
    \                throw std::invalid_argument(\"missing cover path arc\");\n  \
    \          auto topo=eez::daily::topological_sort(incoming);\n            if (!topo.acyclic())\
    \ throw std::invalid_argument(\"cyclic path reachability input\");\n         \
    \   backwards=std::move(topo.order);\n            // Append destinations in topological\
    \ order, deduplicating equal arcs.\n            for (auto i=backwards.rbegin();i!=backwards.rend();++i)\
    \ for(int u:incoming[*i])\n                if (out[u].empty() || out[u].back()!=*i)\
    \ out[u].push_back(*i);\n        }\n        const std::size_t limit=std::min(first_.max_size(),max_table_bytes/sizeof(int));\n\
    \        if (k_ && static_cast<std::size_t>(n)>limit/static_cast<std::size_t>(k_))\n\
    \            throw std::length_error(\"path reachability table exceeds budget\"\
    );\n        first_.assign(static_cast<std::size_t>(n)*k_,none);\n        count_.resize(n);\n\
    \        for (int u:backwards) {\n            int* dest=first_.data()+row(u);\n\
    \            for (int v:out[u]) {\n                if (dest[path_[v]]<=pos_[v])\
    \ continue; // reached via earlier neighbor\n                reduction_.emplace_back(u,v);\n\
    \                const int* source=first_.data()+row(v);\n                for(int\
    \ c=0;c<k_;++c) dest[c]=std::min(dest[c],source[c]);\n            }\n        \
    \    // Adding the self-position too early would skip an essential own-path arc.\n\
    \            dest[path_[u]]=pos_[u];\n            for (int c=0;c<k_;++c) if (dest[c]!=none)\n\
    \                count_[u]+=start_[c+1]-start_[c]-dest[c];\n        }\n    }\n\
    \n    int path_count() const noexcept { return k_; }\n    bool reachable(int u,int\
    \ v) const {\n        vertex(u); vertex(v);\n        return first_[row(u)+path_[v]]<=pos_[v];\n\
    \    }\n    int reachable_count(int u) const { vertex(u); return count_[u]; }\n\
    \    std::span<const int> reachable_suffix(int u,int c) const {\n        vertex(u);\n\
    \        if (c<0 || c>=k_) throw std::out_of_range(\"cover path\");\n        const\
    \ int p=first_[row(u)+c];\n        if (p==none) return {};\n        return std::span<const\
    \ int>(vertices_).subspan(\n            static_cast<std::size_t>(start_[c]+p),static_cast<std::size_t>(start_[c+1]-start_[c]-p));\n\
    \    }\n    const std::vector<std::pair<int,int>>& reduction_edges() const noexcept\
    \ { return reduction_; }\n};\n\n} // namespace eez::fast\n"
  dependsOn:
  - daily/graph/TopologicalSort.hpp
  isVerificationFile: false
  path: fast/graph/PathCoverReachability.hpp
  requiredBy:
  - benchmarks/path_cover_reachability.cpp
  - tests/path_cover_reachability.cpp
  timestamp: '2026-12-22 12:15:46+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: fast/graph/PathCoverReachability.hpp
layout: document
title: "\u5C11\u6570\u306E\u30D1\u30B9\u306B\u5206\u304B\u308C\u305F DAG \u306E\u5230\
  \u9054\u5224\u5B9A\u30FB\u63A8\u79FB\u7C21\u7D04"
---

## 問題

依存関係を表す DAG と、全頂点をちょうど一度ずつ覆う有向パスが与えられる。頂点 $u$ から $v$ に到達できるか、$u$ から各パスの**どこ以降**に到達できるかを求める。たとえば複数の工程表がそれぞれ時間順のパスなら、ある作業から影響を受ける作業は、各工程表でひと続きの末尾になる。

## API

- `eez::fast::PathCoverReachability idx(n, edges, paths[, max_table_bytes])`：頂点は 0 始まり。`paths[c]` は空でない頂点列で、連続する 2 頂点間には実際の入力辺が必要。最小パス被覆でなくてよい。空グラフには空の被覆を渡す。
- `reachable(u,v)`：到達できるなら真。長さ 0 のパスも含む。`reachable_count(u)` は自分を含む到達頂点数。
- `path_count()`：パス数。`reachable_suffix(u,c)` はパス $c$ の到達可能な末尾を元の順序で参照する `span<const int>`。何も到達できなければ空。
- `reduction_edges()`：到達関係を保つために必要な辺（推移簡約）を端点の組で返す。平行辺はまとめる。返る参照・ビューは索引の存続中だけ使う。
- 不完全・不正な被覆や有向閉路は `invalid_argument`、範囲外の番号は `out_of_range`。任意の `max_table_bytes` は $N K$ 個の `int` の表**だけ**の予算。超過時は `length_error`。総メモリ制限ではない。

~~~cpp
#include "fast/graph/PathCoverReachability.hpp"
#include <cassert>
int main() {
    using Edge=std::pair<int,int>;
    const Edge edges[]{ {0,1}, {1,2}, {3,4}, {1,4}, {0,4} };
    const std::vector<int> paths[]{ {0,1,2}, {3,4} };
    eez::fast::PathCoverReachability g(5,edges,paths);
    assert(g.reachable(0,4) && !g.reachable(0,3));
    assert(g.reachable_count(0)==4);
    const auto s=g.reachable_suffix(0,1);
    assert(s.size()==1 && s.front()==4);
    assert(g.reduction_edges().size()==4); // 0→4 は 0→1→4 で代用できる
}
~~~

## 計算量・仕組み

頂点数 $N$、入力辺数 $M$、パス数 $K$、推移簡約の辺数 $R$ とする。

| 操作 | 計算量 |
|---|---|
| 被覆の検証・索引構築 | $O(N+M+K(N+R))$ 時間、$O(N+M+NK)$ 空間 |
| 到達判定・到達数・末尾の取得 | $O(1)$（末尾を列挙する時間はその長さに比例） |
| 簡約の取得 | $O(1)$ の参照。全辺の列挙は $O(R)$ |

各パス上で 1 頂点に届けば、それより後ろにも届く。そこで各頂点は、パスごとの「最初に届く位置」だけを持つ。逆トポロジカル順に頂点を処理し、出辺の行き先をトポロジカル順に調べる。すでに届く行き先なら、その辺は不要。未到達なら後の行き先から逆にそこへは戻れないため、その辺は簡約に必要で、行き先の表を成分ごとの最小値で併合する。その後で自分自身を加える。行き先順は入辺を逆引きして線形時間で作れる。

表の併合は簡約辺ごとに 1 回。同じパスへ 2 本の簡約辺は伸びないので $R \le NK$。被覆を別途求める時間は含まない。$K$ が大きいと表が重いので、[ビット集合版 DAGReachability](https://28q.github.io/eezCPLibrary/daily/graph/DAGReachability.hpp.html) の方が適する場合がある。

参考：[Kritikakis–Tollis, Fast Reachability Using DAG Decomposition (SEA 2023)](https://doi.org/10.4230/LIPIcs.SEA.2023.2)。

## 実測例

GCC 14.2、`-O3 -DNDEBUG -mno-avx -mno-avx2`、1 コア固定で 5 回交互に測った中央値。既存 `DAGReachability` と同じ到達判定 5 万組と全頂点の到達数を処理し、構築（本実装では渡された被覆の検証を含む）から数えた。被覆を探す時間は含まない。

| 頂点 / パス / 形状 | ビット集合版 | 本実装 |
|---|---:|---:|
| 18,000 / 8 / 均等 | 79.2 ms | 14.1 ms |
| 18,000 / 8 / 不均等 | 59.0 ms | 11.2 ms |
| 2,400 / 8 / 均等 | 1.16 ms | 1.25 ms |
| 2,400 / 300 / 均等 | 1.14 ms | 4.67 ms |

[再現用コード](https://github.com/28q/eezCPLibrary/blob/main/benchmarks/path_cover_reachability.cpp)。5 頂点 DAG の全列挙のほか、頂点番号とパス順をシャッフルしたケースで、到達判定・数・末尾・推移簡約を照合した。
