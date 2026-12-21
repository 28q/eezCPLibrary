---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_incremental_shortest_paths.cpp
    title: tests/daily_incremental_shortest_paths.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/graph/IncrementalShortestPaths.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/graph/IncrementalShortestPaths.hpp
  bundledCode: "#line 2 \"daily/graph/IncrementalShortestPaths.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/IncrementalShortestPaths.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <optional>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\nstruct IncrementalShortestArc { int from,to; std::uint64_t weight; };\n\
    struct IncrementalShortestMetric { std::uint64_t distance; int hops; };\nstruct\
    \ IncrementalShortestWalk {\n    IncrementalShortestMetric metric;\n    std::vector<std::size_t>\
    \ edge_ids;\n};\n\nclass IncrementalShortestPaths {\n    using W = std::uint64_t;\n\
    \    using Id = std::size_t;\n    struct Entry { W distance = 0; Id edge = 0;\
    \ int hops = -1,next = -1; };\n    static constexpr W max = std::numeric_limits<W>::max();\n\
    \    int n;\n    Id next_id = 0;\n    std::vector<Entry> d, column, row;\n\n \
    \   void check(int v) const {\n        if (v < 0 || v >= n) throw std::out_of_range(\"\
    incremental shortest path vertex\");\n    }\n    Entry& at(int u,int v) { return\
    \ d[static_cast<Id>(u)*n+v]; }\n    const Entry& at(int u,int v) const { return\
    \ d[static_cast<Id>(u)*n+v]; }\n    static bool improves(const Entry& old,W weight,int\
    \ hops) {\n        return old.hops < 0 || weight < old.distance || (weight ==\
    \ old.distance && hops < old.hops);\n    }\n\npublic:\n    IncrementalShortestPaths(int\
    \ vertices,std::span<const IncrementalShortestArc> initial = {}) : n(vertices)\
    \ {\n        if (n < 0) throw std::invalid_argument(\"negative incremental shortest\
    \ path size\");\n        if (n && static_cast<Id>(n) > d.max_size()/n)\n     \
    \       throw std::length_error(\"incremental shortest path matrix\");\n     \
    \   d.resize(static_cast<Id>(n)*n);\n        column.resize(n); row.resize(n);\n\
    \        for (int u = 0; u < n; ++u) at(u,u) = {0,0,0,u};\n        for (const\
    \ auto [u,v,w] : initial) {\n            check(u); check(v);\n            auto&\
    \ x = at(u,v);\n            if (improves(x,w,1)) x = {w,next_id,1,v};\n      \
    \      ++next_id;\n        }\n        if (!initial.empty()) for (int k = 0; k\
    \ < n; ++k) for (int u = 0; u < n; ++u) if (u != k) {\n            const auto\
    \ a = at(u,k);\n            if (a.hops < 0) continue;\n            for (int v\
    \ = 0; v < n; ++v) {\n                const auto b = at(k,v);\n              \
    \  if (b.hops < 0 || b.distance > max-a.distance || b.hops >= n-a.hops) continue;\n\
    \                const W weight = a.distance+b.distance;\n                const\
    \ int hops = a.hops+b.hops;\n                auto& target = at(u,v);\n       \
    \         if (improves(target,weight,hops)) target = {weight,a.edge,hops,a.next};\n\
    \            }\n        }\n    }\n\n    // Arc IDs are assigned in input/insert\
    \ chronology, including dominated arcs.\n    Id insert(int u,int v,W w) {\n  \
    \      check(u); check(v);\n        if (next_id == std::numeric_limits<Id>::max())\
    \ throw std::length_error(\"too many shortest path insertions\");\n        const\
    \ Id id = next_id++;\n        if (!improves(at(u,v),w,1)) return id;\n       \
    \ for (int i = 0; i < n; ++i) { column[i] = at(i,u); row[i] = at(v,i); }\n   \
    \     for (int i = 0; i < n; ++i) {\n            const auto a = column[i];\n \
    \           if (a.hops < 0 || w > max-a.distance || a.hops >= n-1) continue;\n\
    \            const W prefix = a.distance+w;\n            for (int j = 0; j < n;\
    \ ++j) {\n                const auto b = row[j];\n                if (b.hops <\
    \ 0 || b.distance > max-prefix || b.hops >= n-1-a.hops) continue;\n          \
    \      const W weight = prefix+b.distance;\n                const int hops = a.hops+1+b.hops;\n\
    \                auto& target = at(i,j);\n                if (improves(target,weight,hops))\n\
    \                    target = {weight,i == u ? id : a.edge,hops,i == u ? v : a.next};\n\
    \            }\n        }\n        return id;\n    }\n\n    std::optional<IncrementalShortestMetric>\
    \ metric(int u,int v) const {\n        check(u); check(v);\n        const auto\
    \ x = at(u,v);\n        if (x.hops < 0) return std::nullopt;\n        return IncrementalShortestMetric{x.distance,x.hops};\n\
    \    }\n    std::optional<IncrementalShortestWalk> walk(int u,int v) const {\n\
    \        const auto m = metric(u,v);\n        if (!m) return std::nullopt;\n \
    \       IncrementalShortestWalk result{*m,{}};\n        result.edge_ids.reserve(m->hops);\n\
    \        while (u != v) {\n            const auto x = at(u,v);\n            result.edge_ids.push_back(x.edge);\n\
    \            u = x.next;\n        }\n        return result;\n    }\n};\n\n} //\
    \ namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/IncrementalShortestPaths.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/graph/IncrementalShortestPaths.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <optional>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\nstruct IncrementalShortestArc { int from,to; std::uint64_t weight; };\n\
    struct IncrementalShortestMetric { std::uint64_t distance; int hops; };\nstruct\
    \ IncrementalShortestWalk {\n    IncrementalShortestMetric metric;\n    std::vector<std::size_t>\
    \ edge_ids;\n};\n\nclass IncrementalShortestPaths {\n    using W = std::uint64_t;\n\
    \    using Id = std::size_t;\n    struct Entry { W distance = 0; Id edge = 0;\
    \ int hops = -1,next = -1; };\n    static constexpr W max = std::numeric_limits<W>::max();\n\
    \    int n;\n    Id next_id = 0;\n    std::vector<Entry> d, column, row;\n\n \
    \   void check(int v) const {\n        if (v < 0 || v >= n) throw std::out_of_range(\"\
    incremental shortest path vertex\");\n    }\n    Entry& at(int u,int v) { return\
    \ d[static_cast<Id>(u)*n+v]; }\n    const Entry& at(int u,int v) const { return\
    \ d[static_cast<Id>(u)*n+v]; }\n    static bool improves(const Entry& old,W weight,int\
    \ hops) {\n        return old.hops < 0 || weight < old.distance || (weight ==\
    \ old.distance && hops < old.hops);\n    }\n\npublic:\n    IncrementalShortestPaths(int\
    \ vertices,std::span<const IncrementalShortestArc> initial = {}) : n(vertices)\
    \ {\n        if (n < 0) throw std::invalid_argument(\"negative incremental shortest\
    \ path size\");\n        if (n && static_cast<Id>(n) > d.max_size()/n)\n     \
    \       throw std::length_error(\"incremental shortest path matrix\");\n     \
    \   d.resize(static_cast<Id>(n)*n);\n        column.resize(n); row.resize(n);\n\
    \        for (int u = 0; u < n; ++u) at(u,u) = {0,0,0,u};\n        for (const\
    \ auto [u,v,w] : initial) {\n            check(u); check(v);\n            auto&\
    \ x = at(u,v);\n            if (improves(x,w,1)) x = {w,next_id,1,v};\n      \
    \      ++next_id;\n        }\n        if (!initial.empty()) for (int k = 0; k\
    \ < n; ++k) for (int u = 0; u < n; ++u) if (u != k) {\n            const auto\
    \ a = at(u,k);\n            if (a.hops < 0) continue;\n            for (int v\
    \ = 0; v < n; ++v) {\n                const auto b = at(k,v);\n              \
    \  if (b.hops < 0 || b.distance > max-a.distance || b.hops >= n-a.hops) continue;\n\
    \                const W weight = a.distance+b.distance;\n                const\
    \ int hops = a.hops+b.hops;\n                auto& target = at(u,v);\n       \
    \         if (improves(target,weight,hops)) target = {weight,a.edge,hops,a.next};\n\
    \            }\n        }\n    }\n\n    // Arc IDs are assigned in input/insert\
    \ chronology, including dominated arcs.\n    Id insert(int u,int v,W w) {\n  \
    \      check(u); check(v);\n        if (next_id == std::numeric_limits<Id>::max())\
    \ throw std::length_error(\"too many shortest path insertions\");\n        const\
    \ Id id = next_id++;\n        if (!improves(at(u,v),w,1)) return id;\n       \
    \ for (int i = 0; i < n; ++i) { column[i] = at(i,u); row[i] = at(v,i); }\n   \
    \     for (int i = 0; i < n; ++i) {\n            const auto a = column[i];\n \
    \           if (a.hops < 0 || w > max-a.distance || a.hops >= n-1) continue;\n\
    \            const W prefix = a.distance+w;\n            for (int j = 0; j < n;\
    \ ++j) {\n                const auto b = row[j];\n                if (b.hops <\
    \ 0 || b.distance > max-prefix || b.hops >= n-1-a.hops) continue;\n          \
    \      const W weight = prefix+b.distance;\n                const int hops = a.hops+1+b.hops;\n\
    \                auto& target = at(i,j);\n                if (improves(target,weight,hops))\n\
    \                    target = {weight,i == u ? id : a.edge,hops,i == u ? v : a.next};\n\
    \            }\n        }\n        return id;\n    }\n\n    std::optional<IncrementalShortestMetric>\
    \ metric(int u,int v) const {\n        check(u); check(v);\n        const auto\
    \ x = at(u,v);\n        if (x.hops < 0) return std::nullopt;\n        return IncrementalShortestMetric{x.distance,x.hops};\n\
    \    }\n    std::optional<IncrementalShortestWalk> walk(int u,int v) const {\n\
    \        const auto m = metric(u,v);\n        if (!m) return std::nullopt;\n \
    \       IncrementalShortestWalk result{*m,{}};\n        result.edge_ids.reserve(m->hops);\n\
    \        while (u != v) {\n            const auto x = at(u,v);\n            result.edge_ids.push_back(x.edge);\n\
    \            u = x.next;\n        }\n        return result;\n    }\n};\n\n} //\
    \ namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/graph/IncrementalShortestPaths.hpp
  requiredBy:
  - tests/daily_incremental_shortest_paths.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/graph/IncrementalShortestPaths.hpp
layout: document
title: "\u8FBA\u8FFD\u52A0\u306B\u5BFE\u5FDC\u3059\u308B\u5168\u70B9\u5BFE\u6700\u77ED\
  \u7D4C\u8DEF (IncrementalShortestPaths)"
---

非負重みの有向グラフに辺を追加しながら、任意の始点・終点間の最短距離を求める。同じ最短距離なら、辺数が最小の経路を復元する。

## 問題例

道路を追加するたびに全ての地点間の距離を更新し、その時点の通行経路を問い合わせる。長さ 0 の辺や多重辺も含められる。

## API

- `IncrementalShortestPaths(n,initial={})`: 有向グラフを構築する。辺は `IncrementalShortestArc{from,to,weight}`、重みは非負の `uint64_t`。
- `insert(u,v,w)`: 有向辺を追加し、辺 ID を返す。初期辺と追加辺の入力順で ID を振り、点対の $(距離,辺数)$ を改善しない辺にも ID を振り、その場合は行列を更新しない。
- `metric(u,v)` は `distance,hops`、`walk(u,v)` はさらに辺 ID 列を返す。到達不能または最短距離が `uint64_t` に収まらない場合は `nullopt`。最短距離が `UINT64_MAX` ちょうどなら有効。$u=v$ は距離・辺数とも $0$、辺列は空。頂点が範囲外なら `std::out_of_range`。
- 辺の削除や重みの増加は扱わない。辺を重複して追加でき、以前の辺も候補とした結果を保つ。ただし入力辺の一覧を保存する API はなく、必要なら呼び出し側で辺 ID と対応づける。

## 計算量

初期化（辺なし） $O(N^2)$、初期化（辺あり） $O(N^3+M)$。追加は最悪 $O(N^2)$、追加辺が両端間の最適値を改善しなければ $O(1)$。距離取得 $O(1)$、復元 $O(L)$、保持領域 $O(N^2)$。辺を含まない経路の復元と、経路なしの判定は定数時間。
$N$ は頂点数、$M$ は初期辺数、$L$ は復元する経路の辺数。 C++20、AVX2 不要です。

新しい最短経路は追加辺を高々一度使う。旧距離の始点側の列と終点側の行を保存し、その組を比較して全点対を更新する。距離が同じときは辺数を比較する。

```cpp
#include "daily/graph/IncrementalShortestPaths.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
        const std::vector<IncrementalShortestArc> arcs{ {0,1,7}, {1,2,8} };
        IncrementalShortestPaths x(3,arcs);
        assert(x.metric(0,2)->distance == 15);
        const auto id = x.insert(0,2,15);
        assert(x.metric(0,2)->hops == 1);
        assert(x.walk(0,2)->edge_ids[0] == id);
}
```
