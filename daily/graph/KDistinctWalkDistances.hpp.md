---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_k_distinct_walk_distances.cpp
    title: tests/daily_k_distinct_walk_distances.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/graph/KDistinctWalkDistances.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/graph/KDistinctWalkDistances.hpp
  bundledCode: "#line 2 \"daily/graph/KDistinctWalkDistances.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/KDistinctWalkDistances.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <queue>\n#include <span>\n#include <stdexcept>\n\
    #include <vector>\n\nnamespace eez::daily {\n\nstruct DistinctWalkArc { int from,to;\
    \ std::uint64_t length; };\n\nclass KDistinctWalkDistances {\n    using W = std::uint64_t;\n\
    \    using Id = std::size_t;\n    static constexpr Id absent = std::numeric_limits<Id>::max();\n\
    \    struct Label { W distance; Id prev,edge; };\n    std::vector<std::vector<Id>>\
    \ accepted;\n    std::vector<Label> labels;\n\n    void check(int v) const {\n\
    \        if (v < 0 || static_cast<Id>(v) >= accepted.size())\n            throw\
    \ std::out_of_range(\"distinct walk distance vertex\");\n    }\npublic:\n    KDistinctWalkDistances(int\
    \ n,std::span<const DistinctWalkArc> arcs,int source,Id k) {\n        if (n <\
    \ 0) throw std::invalid_argument(\"negative distinct walk graph size\");\n   \
    \     accepted.resize(n);\n        check(source);\n        std::vector<std::vector<Id>>\
    \ graph(n);\n        for (Id e = 0; e < arcs.size(); ++e) {\n            const\
    \ auto [u,v,w] = arcs[e];\n            check(u); check(v);\n            graph[u].push_back(e);\n\
    \        }\n        if (!k) return;\n        struct Candidate { W distance; int\
    \ vertex; Id prev,edge; };\n        auto compare = [](const Candidate& a,const\
    \ Candidate& b) { return a.distance > b.distance; };\n        std::priority_queue<Candidate,std::vector<Candidate>,decltype(compare)>\
    \ todo(compare);\n        todo.push({0,source,absent,absent});\n        while\
    \ (!todo.empty()) {\n            const auto [d,u,p,edge] = todo.top(); todo.pop();\n\
    \            auto& row = accepted[u];\n            if (row.size() == k || (!row.empty()\
    \ && labels[row.back()].distance == d)) continue;\n            const Id id = labels.size();\n\
    \            row.push_back(id);\n            labels.push_back({d,p,edge});\n \
    \           for (Id e : graph[u]) {\n                const auto [_,v,w] = arcs[e];\n\
    \                if (accepted[v].size() < k && w <= std::numeric_limits<W>::max()-d)\n\
    \                    todo.push({d+w,v,id,e});\n            }\n        }\n    }\n\
    \    Id count(int v) const { check(v); return accepted[v].size(); }\n    std::optional<W>\
    \ distance(int v,Id rank) const {\n        check(v);\n        if (rank >= accepted[v].size())\
    \ return std::nullopt;\n        return labels[accepted[v][rank]].distance;\n \
    \   }\n    std::optional<std::vector<Id>> walk(int v,Id rank) const {\n      \
    \  check(v);\n        if (rank >= accepted[v].size()) return std::nullopt;\n \
    \       std::vector<Id> answer;\n        for (Id a = accepted[v][rank]; labels[a].prev\
    \ != absent; a = labels[a].prev)\n            answer.push_back(labels[a].edge);\n\
    \        std::reverse(answer.begin(),answer.end());\n        return answer;\n\
    \    }\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/KDistinctWalkDistances.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/graph/KDistinctWalkDistances.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <queue>\n#include <span>\n#include <stdexcept>\n\
    #include <vector>\n\nnamespace eez::daily {\n\nstruct DistinctWalkArc { int from,to;\
    \ std::uint64_t length; };\n\nclass KDistinctWalkDistances {\n    using W = std::uint64_t;\n\
    \    using Id = std::size_t;\n    static constexpr Id absent = std::numeric_limits<Id>::max();\n\
    \    struct Label { W distance; Id prev,edge; };\n    std::vector<std::vector<Id>>\
    \ accepted;\n    std::vector<Label> labels;\n\n    void check(int v) const {\n\
    \        if (v < 0 || static_cast<Id>(v) >= accepted.size())\n            throw\
    \ std::out_of_range(\"distinct walk distance vertex\");\n    }\npublic:\n    KDistinctWalkDistances(int\
    \ n,std::span<const DistinctWalkArc> arcs,int source,Id k) {\n        if (n <\
    \ 0) throw std::invalid_argument(\"negative distinct walk graph size\");\n   \
    \     accepted.resize(n);\n        check(source);\n        std::vector<std::vector<Id>>\
    \ graph(n);\n        for (Id e = 0; e < arcs.size(); ++e) {\n            const\
    \ auto [u,v,w] = arcs[e];\n            check(u); check(v);\n            graph[u].push_back(e);\n\
    \        }\n        if (!k) return;\n        struct Candidate { W distance; int\
    \ vertex; Id prev,edge; };\n        auto compare = [](const Candidate& a,const\
    \ Candidate& b) { return a.distance > b.distance; };\n        std::priority_queue<Candidate,std::vector<Candidate>,decltype(compare)>\
    \ todo(compare);\n        todo.push({0,source,absent,absent});\n        while\
    \ (!todo.empty()) {\n            const auto [d,u,p,edge] = todo.top(); todo.pop();\n\
    \            auto& row = accepted[u];\n            if (row.size() == k || (!row.empty()\
    \ && labels[row.back()].distance == d)) continue;\n            const Id id = labels.size();\n\
    \            row.push_back(id);\n            labels.push_back({d,p,edge});\n \
    \           for (Id e : graph[u]) {\n                const auto [_,v,w] = arcs[e];\n\
    \                if (accepted[v].size() < k && w <= std::numeric_limits<W>::max()-d)\n\
    \                    todo.push({d+w,v,id,e});\n            }\n        }\n    }\n\
    \    Id count(int v) const { check(v); return accepted[v].size(); }\n    std::optional<W>\
    \ distance(int v,Id rank) const {\n        check(v);\n        if (rank >= accepted[v].size())\
    \ return std::nullopt;\n        return labels[accepted[v][rank]].distance;\n \
    \   }\n    std::optional<std::vector<Id>> walk(int v,Id rank) const {\n      \
    \  check(v);\n        if (rank >= accepted[v].size()) return std::nullopt;\n \
    \       std::vector<Id> answer;\n        for (Id a = accepted[v][rank]; labels[a].prev\
    \ != absent; a = labels[a].prev)\n            answer.push_back(labels[a].edge);\n\
    \        std::reverse(answer.begin(),answer.end());\n        return answer;\n\
    \    }\n};\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/graph/KDistinctWalkDistances.hpp
  requiredBy:
  - tests/daily_k_distinct_walk_distances.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/graph/KDistinctWalkDistances.hpp
layout: document
title: "\u76F8\u7570\u306A\u308B\u6B69\u9053\u9577\u306E\u5C0F\u3055\u3044\u65B9\u304B\
  \u3089 K \u500B (KDistinctWalkDistances)"
---

非負長の有向辺を持つグラフ、始点、整数 $K$ が与えられる。各頂点へ到達する歩道の長さを重複なしで並べ、小さい方から高々 $K$ 個求める。

## 問題例

最短距離と、それより厳密に長い次の距離を求める。最短経路が複数あっても、同じ距離は一度だけ数える。長さ 0 の閉路があっても、距離の順位は変わらない。

## API

- `KDistinctWalkDistances(n,arcs,source,k)`: 長さは非負の `uint64_t`。頂点や辺を繰り返し使用可。$K>0$ なら始点の第 0 位は長さ 0 の空歩道。$K=0$ なら全頂点で結果は空。
- `count(v)` は得られた異なる長さの個数。`distance(v,rank)` と `walk(v,rank)` は 0 始まりの順位で、長さまたはその実現例の入力順辺 ID 列。順位範囲外なら `nullopt`。頂点番号が範囲外なら `std::out_of_range`（$K=0$ でも始点と辺の端点を検査）。
- `uint64_t` に収まる長さだけを対象とする。同じ長さの歩道が複数ある場合は一つを返すが、同長の候補間で辺 ID 順などの優先順位は保証しない。歩道そのものを重複込みで列挙する用途とは異なる。

## 計算量

時間 $O(N+M+KM\log(KM+2))$、構築領域 $O(N+M+KN+KM)$、保持領域 $O(N+KN)$、復元 $O(L)$。
$N$ は頂点数、$M$ は辺数、$K$ は希望個数、$L$ は復元する歩道の辺数。長さ・個数の取得は定数時間。 C++20、AVX2 不要です。

Dijkstra 法を拡張し、各頂点で異なる距離を高々 $K$ 個確定する。ある接頭歩道に異なる短い長さが既に $K$ 個あれば、同じ接尾歩道を付けた結果も順位の対象外になる。

```cpp
#include "daily/graph/KDistinctWalkDistances.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
        const std::vector<DistinctWalkArc> edges{ {0,0,0}, {0,1,3}, {0,1,3}, {1,1,2} };
        const KDistinctWalkDistances x(2,edges,0,3);
        assert(x.distance(1,0)==3 && x.distance(1,1)==5 && x.distance(1,2)==7);
}
```
