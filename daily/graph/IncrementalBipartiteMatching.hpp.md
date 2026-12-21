---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_incremental_bipartite_matching.cpp
    title: tests/daily_incremental_bipartite_matching.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/graph/IncrementalBipartiteMatching.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/graph/IncrementalBipartiteMatching.hpp
  bundledCode: "#line 2 \"daily/graph/IncrementalBipartiteMatching.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/IncrementalBipartiteMatching.hpp.html\n\
    #include <cstddef>\n#include <limits>\n#include <optional>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\nstruct IncrementalMatchingInsertion\
    \ { std::size_t edge_id; bool grew; };\nstruct IncrementalBipartiteCover { std::vector<int>\
    \ left,right; };\n\nclass IncrementalBipartiteMatching {\n    using Id = std::size_t;\n\
    \    static constexpr Id absent = std::numeric_limits<Id>::max();\n    std::vector<std::pair<int,int>>\
    \ edges;\n    std::vector<std::vector<Id>> adjacency;\n    std::vector<int> mate_l,mate_r,frontier,roots;\n\
    \    std::vector<Id> matched,pred,seen_l,seen_r,root_slot;\n    Id epoch = 1;\n\
    \    int cardinality = 0;\n\n    static std::size_t checked(int size) {\n    \
    \    if (size < 0) throw std::invalid_argument(\"negative bipartite matching side\
    \ size\");\n        return size;\n    }\n    void check_left(int v) const {\n\
    \        if (v < 0 || static_cast<Id>(v) >= mate_l.size())\n            throw\
    \ std::out_of_range(\"incremental matching left vertex\");\n    }\n    void check_right(int\
    \ v) const {\n        if (v < 0 || static_cast<Id>(v) >= mate_r.size())\n    \
    \        throw std::out_of_range(\"incremental matching right vertex\");\n   \
    \ }\n    bool reachable(int u) const { return mate_l[u] < 0 || seen_l[u] == epoch;\
    \ }\n    void remove_root(int u) {\n        const Id slot = root_slot[u];\n  \
    \      roots[slot] = roots.back();\n        root_slot[roots[slot]] = slot;\n \
    \       roots.pop_back(); root_slot[u] = absent;\n    }\n    int visit_right(Id\
    \ id,int v) {\n        if (seen_r[v] == epoch) return -1;\n        seen_r[v] =\
    \ epoch; pred[v] = id;\n        const int u = mate_r[v];\n        if (u < 0) return\
    \ v;\n        if (!reachable(u)) { seen_l[u] = epoch; frontier.push_back(u); }\n\
    \        return -1;\n    }\n    int explore() {\n        for (Id i = 0; i < frontier.size();\
    \ ++i) {\n            const int u = frontier[i];\n            for (Id e : adjacency[u])\
    \ if (e != matched[u]) {\n                const int v = visit_right(e,edges[e].second);\n\
    \                if (v >= 0) return v;\n            }\n        }\n        return\
    \ -1;\n    }\n    void rebuild() {\n        ++epoch;\n        frontier = roots;\
    \ // Skip free left vertices that have no edges.\n        if (explore() >= 0)\
    \ throw std::logic_error(\"nonmaximum incremental matching\");\n        frontier.clear();\n\
    \    }\n    void augment(int v) {\n        while (v >= 0) {\n            const\
    \ Id e = pred[v];\n            const int u = edges[e].first, next = mate_l[u];\n\
    \            if (next < 0) remove_root(u);\n            mate_l[u] = v; mate_r[v]\
    \ = u; matched[u] = e;\n            v = next;\n        }\n        ++cardinality;\n\
    \        rebuild();\n    }\n\npublic:\n    IncrementalBipartiteMatching(int left,int\
    \ right)\n        : adjacency(checked(left)),mate_l(left,-1),mate_r(checked(right),-1),\n\
    \          matched(left,absent),pred(right,absent),seen_l(left),seen_r(right),root_slot(left,absent)\
    \ {}\n\n    int size() const { return cardinality; }\n    int mate_left(int u)\
    \ const { check_left(u); return mate_l[u]; }\n    int mate_right(int v) const\
    \ { check_right(v); return mate_r[v]; }\n    std::optional<Id> matched_edge(int\
    \ u) const {\n        check_left(u);\n        return matched[u] == absent ? std::nullopt\
    \ : std::optional{matched[u]};\n    }\n    IncrementalMatchingInsertion insert(int\
    \ u,int v) {\n        check_left(u); check_right(v);\n        const Id id = edges.size();\n\
    \        if (adjacency[u].empty() && mate_l[u] < 0) {\n            root_slot[u]\
    \ = roots.size(); roots.push_back(u);\n        }\n        edges.emplace_back(u,v);\
    \ adjacency[u].push_back(id);\n        if (!reachable(u) || seen_r[v] == epoch)\
    \ return {id,false};\n        int end = visit_right(id,v);\n        if (end <\
    \ 0) end = explore();\n        frontier.clear();\n        if (end >= 0) { augment(end);\
    \ return {id,true}; }\n        return {id,false};\n    }\n    IncrementalBipartiteCover\
    \ minimum_vertex_cover() const {\n        IncrementalBipartiteCover answer;\n\
    \        for (Id u = 0; u < mate_l.size(); ++u)\n            if (!reachable(static_cast<int>(u)))\
    \ answer.left.push_back(static_cast<int>(u));\n        for (Id v = 0; v < mate_r.size();\
    \ ++v)\n            if (seen_r[v] == epoch) answer.right.push_back(static_cast<int>(v));\n\
    \        return answer;\n    }\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/IncrementalBipartiteMatching.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/graph/IncrementalBipartiteMatching.hpp.html\n\
    #include <cstddef>\n#include <limits>\n#include <optional>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\nstruct IncrementalMatchingInsertion\
    \ { std::size_t edge_id; bool grew; };\nstruct IncrementalBipartiteCover { std::vector<int>\
    \ left,right; };\n\nclass IncrementalBipartiteMatching {\n    using Id = std::size_t;\n\
    \    static constexpr Id absent = std::numeric_limits<Id>::max();\n    std::vector<std::pair<int,int>>\
    \ edges;\n    std::vector<std::vector<Id>> adjacency;\n    std::vector<int> mate_l,mate_r,frontier,roots;\n\
    \    std::vector<Id> matched,pred,seen_l,seen_r,root_slot;\n    Id epoch = 1;\n\
    \    int cardinality = 0;\n\n    static std::size_t checked(int size) {\n    \
    \    if (size < 0) throw std::invalid_argument(\"negative bipartite matching side\
    \ size\");\n        return size;\n    }\n    void check_left(int v) const {\n\
    \        if (v < 0 || static_cast<Id>(v) >= mate_l.size())\n            throw\
    \ std::out_of_range(\"incremental matching left vertex\");\n    }\n    void check_right(int\
    \ v) const {\n        if (v < 0 || static_cast<Id>(v) >= mate_r.size())\n    \
    \        throw std::out_of_range(\"incremental matching right vertex\");\n   \
    \ }\n    bool reachable(int u) const { return mate_l[u] < 0 || seen_l[u] == epoch;\
    \ }\n    void remove_root(int u) {\n        const Id slot = root_slot[u];\n  \
    \      roots[slot] = roots.back();\n        root_slot[roots[slot]] = slot;\n \
    \       roots.pop_back(); root_slot[u] = absent;\n    }\n    int visit_right(Id\
    \ id,int v) {\n        if (seen_r[v] == epoch) return -1;\n        seen_r[v] =\
    \ epoch; pred[v] = id;\n        const int u = mate_r[v];\n        if (u < 0) return\
    \ v;\n        if (!reachable(u)) { seen_l[u] = epoch; frontier.push_back(u); }\n\
    \        return -1;\n    }\n    int explore() {\n        for (Id i = 0; i < frontier.size();\
    \ ++i) {\n            const int u = frontier[i];\n            for (Id e : adjacency[u])\
    \ if (e != matched[u]) {\n                const int v = visit_right(e,edges[e].second);\n\
    \                if (v >= 0) return v;\n            }\n        }\n        return\
    \ -1;\n    }\n    void rebuild() {\n        ++epoch;\n        frontier = roots;\
    \ // Skip free left vertices that have no edges.\n        if (explore() >= 0)\
    \ throw std::logic_error(\"nonmaximum incremental matching\");\n        frontier.clear();\n\
    \    }\n    void augment(int v) {\n        while (v >= 0) {\n            const\
    \ Id e = pred[v];\n            const int u = edges[e].first, next = mate_l[u];\n\
    \            if (next < 0) remove_root(u);\n            mate_l[u] = v; mate_r[v]\
    \ = u; matched[u] = e;\n            v = next;\n        }\n        ++cardinality;\n\
    \        rebuild();\n    }\n\npublic:\n    IncrementalBipartiteMatching(int left,int\
    \ right)\n        : adjacency(checked(left)),mate_l(left,-1),mate_r(checked(right),-1),\n\
    \          matched(left,absent),pred(right,absent),seen_l(left),seen_r(right),root_slot(left,absent)\
    \ {}\n\n    int size() const { return cardinality; }\n    int mate_left(int u)\
    \ const { check_left(u); return mate_l[u]; }\n    int mate_right(int v) const\
    \ { check_right(v); return mate_r[v]; }\n    std::optional<Id> matched_edge(int\
    \ u) const {\n        check_left(u);\n        return matched[u] == absent ? std::nullopt\
    \ : std::optional{matched[u]};\n    }\n    IncrementalMatchingInsertion insert(int\
    \ u,int v) {\n        check_left(u); check_right(v);\n        const Id id = edges.size();\n\
    \        if (adjacency[u].empty() && mate_l[u] < 0) {\n            root_slot[u]\
    \ = roots.size(); roots.push_back(u);\n        }\n        edges.emplace_back(u,v);\
    \ adjacency[u].push_back(id);\n        if (!reachable(u) || seen_r[v] == epoch)\
    \ return {id,false};\n        int end = visit_right(id,v);\n        if (end <\
    \ 0) end = explore();\n        frontier.clear();\n        if (end >= 0) { augment(end);\
    \ return {id,true}; }\n        return {id,false};\n    }\n    IncrementalBipartiteCover\
    \ minimum_vertex_cover() const {\n        IncrementalBipartiteCover answer;\n\
    \        for (Id u = 0; u < mate_l.size(); ++u)\n            if (!reachable(static_cast<int>(u)))\
    \ answer.left.push_back(static_cast<int>(u));\n        for (Id v = 0; v < mate_r.size();\
    \ ++v)\n            if (seen_r[v] == epoch) answer.right.push_back(static_cast<int>(v));\n\
    \        return answer;\n    }\n};\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/graph/IncrementalBipartiteMatching.hpp
  requiredBy:
  - tests/daily_incremental_bipartite_matching.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/graph/IncrementalBipartiteMatching.hpp
layout: document
title: "\u8FBA\u8FFD\u52A0\u306B\u5BFE\u5FDC\u3059\u308B\u4E8C\u90E8\u6700\u5927\u30DE\
  \u30C3\u30C1\u30F3\u30B0 (IncrementalBipartiteMatching)"
---

辺のない二部グラフに左頂点と右頂点を結ぶ辺を順に追加する。各追加の後、最大マッチングと最小頂点被覆を求める。

## 問題例

作業と担当者の割り当て候補が順に増える。現在の候補で同時に割り当てられる作業数の最大値と、その割り当てを確認する。

## API

- `IncrementalBipartiteMatching(left,right)`: 左右の頂点数を指定する。それぞれ 0 始まり。辺は最初はない。負の頂点数は `std::invalid_argument`、照会・挿入で頂点が範囲外なら `std::out_of_range`。
- `insert(u,v)`: 左 `u` と右 `v` を結ぶ辺を追加する。`edge_id` は追加順の $0$ 始まり ID。マッチングが増えない場合も辺は追加され、ID が割り当てられる。`grew` は最大サイズが 1 増えたか。多重辺を許す。
- `size()` は最大マッチングの辺数。`mate_left(u)` と `mate_right(v)` は相手頂点（未対応なら -1）、`matched_edge(u)` は選ばれた元の辺 ID（未対応なら `nullopt`）。`matched_edge` の引数は左頂点。平行辺も ID で区別する。
- `minimum_vertex_cover()` は最小頂点被覆を `left`・`right` の頂点番号列として返す。各列は昇順で、要素数の和は `size()` に等しい。過去の証拠は後続挿入で有効とは限らない。辺の削除・重み付けは扱わない。

## 計算量

全追加の時間 $O((N+M)(F+1))$、最小被覆 $O(N)$、領域 $O(N+M)$。左右とも頂点がない場合の初期化・空被覆の取得は定数時間。
$N$ は左右あわせた頂点数、$M$ は辺追加数、$F$ は最終的な最大マッチングの辺数。サイズ・マッチ相手の取得は定数時間。 C++20、AVX2 不要です。

未マッチの左頂点から、交互パスで到達できる頂点を記憶する。辺を追加しても増加パスが見つからなければ探索結果を使い回し、見つかれば一度だけ反転して探索状態を作り直す。

```cpp
#include "daily/graph/IncrementalBipartiteMatching.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
        IncrementalBipartiteMatching a(2,2);
        a.insert(0,0);
        a.insert(0,1);
        assert(a.insert(1,0).grew);
        assert(a.size()==2 && a.mate_left(0)==1);
}
```
