---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_bottleneck_shortest_routes.cpp
    title: tests/daily_bottleneck_shortest_routes.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/graph/BottleneckShortestRoutes.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/graph/BottleneckShortestRoutes.hpp
  bundledCode: "#line 2 \"daily/graph/BottleneckShortestRoutes.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/BottleneckShortestRoutes.hpp.html\n\
    \n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <functional>\n\
    #include <limits>\n#include <map>\n#include <optional>\n#include <queue>\n#include\
    \ <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace\
    \ eez::daily {\n\nclass BottleneckShortestRoutes {\npublic:\n    using Value =\
    \ std::uint64_t;\n    struct Arc { int from, to; Value risk, length; };\n    struct\
    \ Route {\n        Value risk;\n        // nullopt means reachable, but the optimal\
    \ length exceeds Value.\n        std::optional<Value> length;\n        std::vector<std::size_t>\
    \ edges;\n    };\n\n    BottleneckShortestRoutes(int n, std::span<const Arc> arcs,\
    \ int source) : source_(source) {\n        if (n <= 0 || source < 0 || source\
    \ >= n)\n            throw std::invalid_argument(\"BottleneckShortestRoutes: invalid\
    \ source\");\n        arcs_.assign(arcs.begin(), arcs.end());\n        out_.resize(n);\n\
    \        for (std::size_t i = 0; i < arcs_.size(); ++i) {\n            check(arcs_[i].from);\n\
    \            check(arcs_[i].to);\n            out_[arcs_[i].from].push_back(i);\n\
    \        }\n        bottleneck_ = dijkstra([](Value current, const Arc& e) ->\
    \ std::optional<Value> {\n            return std::max(current, e.risk);\n    \
    \    });\n    }\n\n    std::optional<Value> minimum_risk(int target) const {\n\
    \        check(target);\n        return bottleneck_.distance[target];\n    }\n\
    \n    std::optional<std::vector<std::size_t>> minimum_risk_path(int target) const\
    \ {\n        if (!minimum_risk(target)) return std::nullopt;\n        return recover(bottleneck_,\
    \ target);\n    }\n\n    std::optional<Route> shortest_at_minimum_risk(int target)\
    \ const {\n        const auto risk = minimum_risk(target);\n        if (!risk)\
    \ return std::nullopt;\n        return shortest(materialize(*risk), target, *risk);\n\
    \    }\n\n    // One length-Dijkstra per distinct minimum risk of a reachable\
    \ target.\n    std::vector<std::optional<Route>> shortest_batch(std::span<const\
    \ int> targets) const {\n        std::map<Value, std::vector<std::size_t>> buckets;\n\
    \        std::vector<std::optional<Route>> result(targets.size());\n        for\
    \ (std::size_t i = 0; i < targets.size(); ++i)\n            if (const auto risk\
    \ = minimum_risk(targets[i])) buckets[*risk].push_back(i);\n        for (const\
    \ auto& [risk, ids] : buckets) {\n            const auto search = materialize(risk);\n\
    \            for (auto i : ids) result[i] = shortest(search, targets[i], risk);\n\
    \        }\n        return result;\n    }\n\nprivate:\n    struct Search {\n \
    \       std::vector<std::optional<Value>> distance;\n        std::vector<std::size_t>\
    \ parent_edge;\n    };\n    int source_;\n    std::vector<Arc> arcs_;\n    std::vector<std::vector<std::size_t>>\
    \ out_;\n    Search bottleneck_;\n\n    void check(int v) const {\n        if\
    \ (v < 0 || static_cast<std::size_t>(v) >= out_.size())\n            throw std::invalid_argument(\"\
    BottleneckShortestRoutes: vertex out of range\");\n    }\n\n    template<class\
    \ Extend>\n    Search dijkstra(Extend extend) const {\n        Search s{std::vector<std::optional<Value>>(out_.size()),\
    \ std::vector<std::size_t>(out_.size())};\n        using Key = std::pair<Value,\
    \ int>;\n        std::priority_queue<Key, std::vector<Key>, std::greater<Key>>\
    \ heap;\n        s.distance[source_] = 0;\n        heap.emplace(0, source_);\n\
    \        while (!heap.empty()) {\n            const auto [d, u] = heap.top();\n\
    \            heap.pop();\n            if (s.distance[u] != d) continue;\n    \
    \        for (auto id : out_[u]) {\n                const auto& e = arcs_[id];\n\
    \                const auto nd = extend(d, e);\n                if (!nd || (s.distance[e.to]\
    \ && *s.distance[e.to] <= *nd)) continue;\n                s.distance[e.to] =\
    \ nd;\n                s.parent_edge[e.to] = id;\n                heap.emplace(*nd,\
    \ e.to);\n            }\n        }\n        return s;\n    }\n\n    Search materialize(Value\
    \ cap) const {\n        return dijkstra([cap](Value current, const Arc& e) ->\
    \ std::optional<Value> {\n            if (e.risk > cap || e.length > std::numeric_limits<Value>::max()\
    \ - current)\n                return std::nullopt;\n            return current\
    \ + e.length;\n        });\n    }\n\n    std::vector<std::size_t> recover(const\
    \ Search& s, int target) const {\n        std::vector<std::size_t> path;\n   \
    \     for (int v = target; v != source_;) {\n            auto id = s.parent_edge[v];\n\
    \            path.push_back(id);\n            v = arcs_[id].from;\n        }\n\
    \        std::reverse(path.begin(), path.end());\n        return path;\n    }\n\
    \n    Route shortest(const Search& s, int target, Value risk) const {\n      \
    \  if (!s.distance[target]) return {risk, std::nullopt, {}};\n        return {risk,\
    \ s.distance[target], recover(s, target)};\n    }\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/BottleneckShortestRoutes.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/graph/BottleneckShortestRoutes.hpp.html\n\
    \n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <functional>\n\
    #include <limits>\n#include <map>\n#include <optional>\n#include <queue>\n#include\
    \ <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace\
    \ eez::daily {\n\nclass BottleneckShortestRoutes {\npublic:\n    using Value =\
    \ std::uint64_t;\n    struct Arc { int from, to; Value risk, length; };\n    struct\
    \ Route {\n        Value risk;\n        // nullopt means reachable, but the optimal\
    \ length exceeds Value.\n        std::optional<Value> length;\n        std::vector<std::size_t>\
    \ edges;\n    };\n\n    BottleneckShortestRoutes(int n, std::span<const Arc> arcs,\
    \ int source) : source_(source) {\n        if (n <= 0 || source < 0 || source\
    \ >= n)\n            throw std::invalid_argument(\"BottleneckShortestRoutes: invalid\
    \ source\");\n        arcs_.assign(arcs.begin(), arcs.end());\n        out_.resize(n);\n\
    \        for (std::size_t i = 0; i < arcs_.size(); ++i) {\n            check(arcs_[i].from);\n\
    \            check(arcs_[i].to);\n            out_[arcs_[i].from].push_back(i);\n\
    \        }\n        bottleneck_ = dijkstra([](Value current, const Arc& e) ->\
    \ std::optional<Value> {\n            return std::max(current, e.risk);\n    \
    \    });\n    }\n\n    std::optional<Value> minimum_risk(int target) const {\n\
    \        check(target);\n        return bottleneck_.distance[target];\n    }\n\
    \n    std::optional<std::vector<std::size_t>> minimum_risk_path(int target) const\
    \ {\n        if (!minimum_risk(target)) return std::nullopt;\n        return recover(bottleneck_,\
    \ target);\n    }\n\n    std::optional<Route> shortest_at_minimum_risk(int target)\
    \ const {\n        const auto risk = minimum_risk(target);\n        if (!risk)\
    \ return std::nullopt;\n        return shortest(materialize(*risk), target, *risk);\n\
    \    }\n\n    // One length-Dijkstra per distinct minimum risk of a reachable\
    \ target.\n    std::vector<std::optional<Route>> shortest_batch(std::span<const\
    \ int> targets) const {\n        std::map<Value, std::vector<std::size_t>> buckets;\n\
    \        std::vector<std::optional<Route>> result(targets.size());\n        for\
    \ (std::size_t i = 0; i < targets.size(); ++i)\n            if (const auto risk\
    \ = minimum_risk(targets[i])) buckets[*risk].push_back(i);\n        for (const\
    \ auto& [risk, ids] : buckets) {\n            const auto search = materialize(risk);\n\
    \            for (auto i : ids) result[i] = shortest(search, targets[i], risk);\n\
    \        }\n        return result;\n    }\n\nprivate:\n    struct Search {\n \
    \       std::vector<std::optional<Value>> distance;\n        std::vector<std::size_t>\
    \ parent_edge;\n    };\n    int source_;\n    std::vector<Arc> arcs_;\n    std::vector<std::vector<std::size_t>>\
    \ out_;\n    Search bottleneck_;\n\n    void check(int v) const {\n        if\
    \ (v < 0 || static_cast<std::size_t>(v) >= out_.size())\n            throw std::invalid_argument(\"\
    BottleneckShortestRoutes: vertex out of range\");\n    }\n\n    template<class\
    \ Extend>\n    Search dijkstra(Extend extend) const {\n        Search s{std::vector<std::optional<Value>>(out_.size()),\
    \ std::vector<std::size_t>(out_.size())};\n        using Key = std::pair<Value,\
    \ int>;\n        std::priority_queue<Key, std::vector<Key>, std::greater<Key>>\
    \ heap;\n        s.distance[source_] = 0;\n        heap.emplace(0, source_);\n\
    \        while (!heap.empty()) {\n            const auto [d, u] = heap.top();\n\
    \            heap.pop();\n            if (s.distance[u] != d) continue;\n    \
    \        for (auto id : out_[u]) {\n                const auto& e = arcs_[id];\n\
    \                const auto nd = extend(d, e);\n                if (!nd || (s.distance[e.to]\
    \ && *s.distance[e.to] <= *nd)) continue;\n                s.distance[e.to] =\
    \ nd;\n                s.parent_edge[e.to] = id;\n                heap.emplace(*nd,\
    \ e.to);\n            }\n        }\n        return s;\n    }\n\n    Search materialize(Value\
    \ cap) const {\n        return dijkstra([cap](Value current, const Arc& e) ->\
    \ std::optional<Value> {\n            if (e.risk > cap || e.length > std::numeric_limits<Value>::max()\
    \ - current)\n                return std::nullopt;\n            return current\
    \ + e.length;\n        });\n    }\n\n    std::vector<std::size_t> recover(const\
    \ Search& s, int target) const {\n        std::vector<std::size_t> path;\n   \
    \     for (int v = target; v != source_;) {\n            auto id = s.parent_edge[v];\n\
    \            path.push_back(id);\n            v = arcs_[id].from;\n        }\n\
    \        std::reverse(path.begin(), path.end());\n        return path;\n    }\n\
    \n    Route shortest(const Search& s, int target, Value risk) const {\n      \
    \  if (!s.distance[target]) return {risk, std::nullopt, {}};\n        return {risk,\
    \ s.distance[target], recover(s, target)};\n    }\n};\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/graph/BottleneckShortestRoutes.hpp
  requiredBy:
  - tests/daily_bottleneck_shortest_routes.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/graph/BottleneckShortestRoutes.hpp
layout: document
title: "\u6700\u5927\u8FBA\u30EA\u30B9\u30AF\u3092\u6700\u5C0F\u5316\u3059\u308B\u6700\
  \u77ED\u7D4C\u8DEF (BottleneckShortestRoutes)"
---

各辺に非負のリスクと長さが付いた有向グラフと始点が与えられる。各終点に対し、経路上の最大リスクを最小化し、その条件を満たす経路のうち長さの和が最小のものを求める。

## 問題例

通る道路の最大難易度を最小化し、同じ最大難易度なら総移動時間を最小化する。

## API
- `BottleneckShortestRoutes(n, arcs, source)`: 各 `Arc{from, to, risk, length}` を登録する。有向多重辺と自己ループを許す。
- `minimum_risk(t)` / `minimum_risk_path(t)`: 最小リスクまたはそれを達成する入力辺 ID 列。長さを最小化するとは限らない。
- `shortest_at_minimum_risk(t)` / `shortest_batch(targets)`: 最小リスクと、その条件下での最短長および入力辺 ID 列。バッチの結果は入力順。

到達不能は `nullopt`。始点への空経路はリスク・長さとも 0。最適な長さが `uint64_t` を超える場合、外側の値は存在し、`Route::length` が `nullopt`、辺列は空になる。範囲外頂点は例外。
## 計算量

構築と長さ探索 1 回$O(N+M\log M)$、最小リスク$O(1)$、復元（返す辺数を $P$ とする）$O(P)$、作業領域（出力を除く）$O(N+M+Q)$。辺数が $1$以下なら、その整列費用は入力走査に含まれる。
バッチは到達可能な終点の最小リスクの種類数だけ長さ探索を行う。終点数 $Q$、種類数 $B$ に対し、振り分けは $O(Q\log(B+2))$。最大リスクと合計長を単一の辞書順ラベルとしてダイクストラ法で更新すると、後から大きいリスクの辺を通る際に順位が逆転し得るので、二段階で求める。 C++20、AVX2 不要です。

最大リスクだけをダイクストラ法で求め、その値以下の辺に限定して長さを最小化する。同じリスクの終点をまとめて処理できる。

```cpp
#include "daily/graph/BottleneckShortestRoutes.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
    using R = BottleneckShortestRoutes;
    const std::vector<R::Arc> arcs{ {0,1,1,100}, {0,1,2,1}, {1,2,4,1} };
    const R index(3, arcs, 0);
    assert(index.minimum_risk(1) == 1);
    const auto answer = index.shortest_at_minimum_risk(2);
    assert(answer && answer->risk == 4 && answer->length == 2);
}
```
