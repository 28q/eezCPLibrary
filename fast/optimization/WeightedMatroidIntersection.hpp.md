---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/weighted_matroid_intersection.cpp
    title: tests/weighted_matroid_intersection.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/fast/optimization/WeightedMatroidIntersection.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/fast/optimization/WeightedMatroidIntersection.hpp
  bundledCode: "#line 2 \"fast/optimization/WeightedMatroidIntersection.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/fast/optimization/WeightedMatroidIntersection.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::fast::matroid\
    \ {\nstruct Exchange {\n    bool addable = false;\n    std::vector<int> remove;\n\
    };\nstruct WeightedSet {\n    __int128_t weight;\n    std::vector<int> ids;\n\
    };\n\n// Each oracle returns n rows for a common independent set I. For x outside\
    \ I,\n// addable indicates I+x independent, else remove lists y in I with I-y+x\n\
    // independent. All exchanges are implicit when addable is true.\ntemplate<class\
    \ Oracle1, class Oracle2>\nstd::vector<WeightedSet> weighted_intersection(\n \
    \   const std::vector<long long>& weight, Oracle1 oracle1, Oracle2 oracle2,\n\
    \    int cap = std::numeric_limits<int>::max()) {\n    if (cap < 0) throw std::invalid_argument(\"\
    negative cardinality cap\");\n    if (weight.size() > std::size_t(std::numeric_limits<int>::max()))\n\
    \        throw std::length_error(\"too many matroid elements\");\n    using Wide\
    \ = __int128_t;\n    constexpr Wide inf = Wide(1) << 120;\n    const int n = static_cast<int>(weight.size());\n\
    \    std::vector<WeightedSet> history(1, WeightedSet{0, {}});\n    if (!cap ||\
    \ !n) return history;\n    std::vector<unsigned char> chosen(n), sink(n);\n  \
    \  std::vector<Wide> cost(n), dist(n);\n    std::vector<std::int64_t> steps(n);\n\
    \    std::vector<int> pred(n);\n    using Arc = std::pair<int, int>;\n    std::vector<Arc>\
    \ to_in, to_out;\n    for (int rank = 0; rank < std::min(cap, n); ++rank) {\n\
    \        const auto& current = history.back().ids;\n        to_in.clear();\n \
    \       to_out.clear();\n        for (int i = 0; i < n; ++i) cost[i] = chosen[i]\
    \ ? Wide(weight[i]) : -Wide(weight[i]);\n        std::fill(dist.begin(), dist.end(),\
    \ inf);\n        std::fill(pred.begin(), pred.end(), -1);\n        std::fill(sink.begin(),\
    \ sink.end(), 0);\n        bool source_exists = false, sink_exists = false;\n\
    \        auto load = [&](const std::vector<Exchange>& table, bool first) {\n \
    \           if (table.size() != weight.size()) throw std::invalid_argument(\"\
    wrong exchange table size\");\n            for (int x = 0; x < n; ++x) if (!chosen[x])\
    \ {\n                const auto& row = table[x];\n                if (row.addable)\
    \ {\n                    if (first) {\n                        source_exists =\
    \ true;\n                        dist[x] = cost[x];\n                        steps[x]\
    \ = 0;\n                    } else {\n                        sink_exists = true;\n\
    \                        sink[x] = 1;\n                    }\n               \
    \     // A proper prefix before a second source closes a circuit\n           \
    \         // via the first source, since that exchange is always\n           \
    \         // allowed. Its cost is nonnegative and dropping it improves\n     \
    \               // the lexicographic path. Symmetrically skip leaving sinks.\n\
    \                    continue;\n                }\n                for (int y\
    \ : row.remove) {\n                    if (y < 0 || y >= n || !chosen[y]) throw\
    \ std::invalid_argument(\"invalid exchange removal\");\n                    if\
    \ (first) to_out.emplace_back(y, x);\n                    else to_in.emplace_back(x,\
    \ y);\n                }\n            }\n        };\n        load(oracle1(current,\
    \ n), true);\n        if (!source_exists) break;\n        load(oracle2(current,\
    \ n), false);\n        if (!sink_exists) break;\n\n        // Vertex length counts\
    \ removed weights positively, added weights\n        // negatively. Initialize\
    \ the length of a single-vertex path.\n        auto relax = [&](const std::vector<Arc>&\
    \ arcs) {\n            bool changed = false;\n            for (auto [u, v] : arcs)\
    \ if (dist[u] != inf) {\n                const Wide d = dist[u] + cost[v];\n \
    \               const auto s = steps[u] + 1;\n                if (d < dist[v]\
    \ || (d == dist[v] && s < steps[v])) {\n                    dist[v] = d;\n   \
    \                 steps[v] = s;\n                    pred[v] = u;\n          \
    \          changed = true;\n                }\n            }\n            return\
    \ changed;\n        };\n        // Every simple path from an excluded vertex uses\
    \ at most rank selected\n        // vertices. A sweep propagates two edges (excluded->selected->excluded).\n\
    \        for (int pass = 0; pass < rank; ++pass) {\n            const bool a =\
    \ relax(to_in);\n            const bool b = relax(to_out);\n            if (!a\
    \ && !b) break;\n        }\n\n        int target = -1;\n        for (int i = 0;\
    \ i < n; ++i) if (sink[i] && dist[i] != inf &&\n            (target < 0 || dist[i]\
    \ < dist[target] ||\n             (dist[i] == dist[target] && steps[i] < steps[target])))\
    \ target = i;\n        if (target < 0) break;\n\n        // Schrijver, Combinatorial\
    \ Optimization, \xA741.3 Theorems 41.5\u201341.7:\n        // the current set\
    \ is extreme; a lexicographically shortest path\n        // (length, number of\
    \ arcs) augments to another extreme set.\n        for (int v = target; v >= 0;\
    \ v = pred[v]) {\n            const int u = pred[v];\n            if (u >= 0 &&\
    \ (steps[u] + 1 != steps[v] || dist[u] + cost[v] != dist[v]))\n              \
    \  throw std::logic_error(\"inconsistent matroid exchange table\");\n        \
    \    chosen[v] ^= 1;\n        }\n        WeightedSet next{0, {}};\n        next.ids.reserve(static_cast<std::size_t>(rank)\
    \ + 1);\n        for (int i = 0; i < n; ++i) if (chosen[i]) {\n            next.weight\
    \ += weight[i];\n            next.ids.push_back(i);\n        }\n        if (next.ids.size()\
    \ != static_cast<std::size_t>(rank) + 1)\n            throw std::logic_error(\"\
    invalid matroid augmenting path\");\n        history.push_back(std::move(next));\n\
    \    }\n    return history;\n}\n\ntemplate<class Predicate>\nauto from_independent(Predicate\
    \ predicate) {\n    return [predicate = std::move(predicate)](const std::vector<int>&\
    \ chosen, int n) mutable {\n        if (n < 0) throw std::invalid_argument(\"\
    negative ground-set size\");\n        std::vector<Exchange> result(n);\n     \
    \   std::vector<unsigned char> used(n);\n        for (int y : chosen) {\n    \
    \        if (y < 0 || y >= n || used[y]) throw std::invalid_argument(\"invalid\
    \ chosen element\");\n            used[y] = 1;\n        }\n        auto test =\
    \ chosen;\n        test.push_back(-1);\n        for (int x = 0; x < n; ++x) if\
    \ (!used[x]) {\n            test.back() = x;\n            auto& row = result[x];\n\
    \            row.addable = predicate(std::as_const(test));\n            if (row.addable)\
    \ continue;\n            test.pop_back();\n            for (std::size_t i = 0;\
    \ i < chosen.size(); ++i) {\n                test[i] = x;\n                if\
    \ (predicate(std::as_const(test))) row.remove.push_back(chosen[i]);\n        \
    \        test[i] = chosen[i];\n            }\n            test.push_back(-1);\n\
    \        }\n        return result;\n    };\n}\n} // namespace eez::fast::matroid\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/optimization/WeightedMatroidIntersection.hpp\n\
    // https://28q.github.io/eezCPLibrary/fast/optimization/WeightedMatroidIntersection.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::fast::matroid\
    \ {\nstruct Exchange {\n    bool addable = false;\n    std::vector<int> remove;\n\
    };\nstruct WeightedSet {\n    __int128_t weight;\n    std::vector<int> ids;\n\
    };\n\n// Each oracle returns n rows for a common independent set I. For x outside\
    \ I,\n// addable indicates I+x independent, else remove lists y in I with I-y+x\n\
    // independent. All exchanges are implicit when addable is true.\ntemplate<class\
    \ Oracle1, class Oracle2>\nstd::vector<WeightedSet> weighted_intersection(\n \
    \   const std::vector<long long>& weight, Oracle1 oracle1, Oracle2 oracle2,\n\
    \    int cap = std::numeric_limits<int>::max()) {\n    if (cap < 0) throw std::invalid_argument(\"\
    negative cardinality cap\");\n    if (weight.size() > std::size_t(std::numeric_limits<int>::max()))\n\
    \        throw std::length_error(\"too many matroid elements\");\n    using Wide\
    \ = __int128_t;\n    constexpr Wide inf = Wide(1) << 120;\n    const int n = static_cast<int>(weight.size());\n\
    \    std::vector<WeightedSet> history(1, WeightedSet{0, {}});\n    if (!cap ||\
    \ !n) return history;\n    std::vector<unsigned char> chosen(n), sink(n);\n  \
    \  std::vector<Wide> cost(n), dist(n);\n    std::vector<std::int64_t> steps(n);\n\
    \    std::vector<int> pred(n);\n    using Arc = std::pair<int, int>;\n    std::vector<Arc>\
    \ to_in, to_out;\n    for (int rank = 0; rank < std::min(cap, n); ++rank) {\n\
    \        const auto& current = history.back().ids;\n        to_in.clear();\n \
    \       to_out.clear();\n        for (int i = 0; i < n; ++i) cost[i] = chosen[i]\
    \ ? Wide(weight[i]) : -Wide(weight[i]);\n        std::fill(dist.begin(), dist.end(),\
    \ inf);\n        std::fill(pred.begin(), pred.end(), -1);\n        std::fill(sink.begin(),\
    \ sink.end(), 0);\n        bool source_exists = false, sink_exists = false;\n\
    \        auto load = [&](const std::vector<Exchange>& table, bool first) {\n \
    \           if (table.size() != weight.size()) throw std::invalid_argument(\"\
    wrong exchange table size\");\n            for (int x = 0; x < n; ++x) if (!chosen[x])\
    \ {\n                const auto& row = table[x];\n                if (row.addable)\
    \ {\n                    if (first) {\n                        source_exists =\
    \ true;\n                        dist[x] = cost[x];\n                        steps[x]\
    \ = 0;\n                    } else {\n                        sink_exists = true;\n\
    \                        sink[x] = 1;\n                    }\n               \
    \     // A proper prefix before a second source closes a circuit\n           \
    \         // via the first source, since that exchange is always\n           \
    \         // allowed. Its cost is nonnegative and dropping it improves\n     \
    \               // the lexicographic path. Symmetrically skip leaving sinks.\n\
    \                    continue;\n                }\n                for (int y\
    \ : row.remove) {\n                    if (y < 0 || y >= n || !chosen[y]) throw\
    \ std::invalid_argument(\"invalid exchange removal\");\n                    if\
    \ (first) to_out.emplace_back(y, x);\n                    else to_in.emplace_back(x,\
    \ y);\n                }\n            }\n        };\n        load(oracle1(current,\
    \ n), true);\n        if (!source_exists) break;\n        load(oracle2(current,\
    \ n), false);\n        if (!sink_exists) break;\n\n        // Vertex length counts\
    \ removed weights positively, added weights\n        // negatively. Initialize\
    \ the length of a single-vertex path.\n        auto relax = [&](const std::vector<Arc>&\
    \ arcs) {\n            bool changed = false;\n            for (auto [u, v] : arcs)\
    \ if (dist[u] != inf) {\n                const Wide d = dist[u] + cost[v];\n \
    \               const auto s = steps[u] + 1;\n                if (d < dist[v]\
    \ || (d == dist[v] && s < steps[v])) {\n                    dist[v] = d;\n   \
    \                 steps[v] = s;\n                    pred[v] = u;\n          \
    \          changed = true;\n                }\n            }\n            return\
    \ changed;\n        };\n        // Every simple path from an excluded vertex uses\
    \ at most rank selected\n        // vertices. A sweep propagates two edges (excluded->selected->excluded).\n\
    \        for (int pass = 0; pass < rank; ++pass) {\n            const bool a =\
    \ relax(to_in);\n            const bool b = relax(to_out);\n            if (!a\
    \ && !b) break;\n        }\n\n        int target = -1;\n        for (int i = 0;\
    \ i < n; ++i) if (sink[i] && dist[i] != inf &&\n            (target < 0 || dist[i]\
    \ < dist[target] ||\n             (dist[i] == dist[target] && steps[i] < steps[target])))\
    \ target = i;\n        if (target < 0) break;\n\n        // Schrijver, Combinatorial\
    \ Optimization, \xA741.3 Theorems 41.5\u201341.7:\n        // the current set\
    \ is extreme; a lexicographically shortest path\n        // (length, number of\
    \ arcs) augments to another extreme set.\n        for (int v = target; v >= 0;\
    \ v = pred[v]) {\n            const int u = pred[v];\n            if (u >= 0 &&\
    \ (steps[u] + 1 != steps[v] || dist[u] + cost[v] != dist[v]))\n              \
    \  throw std::logic_error(\"inconsistent matroid exchange table\");\n        \
    \    chosen[v] ^= 1;\n        }\n        WeightedSet next{0, {}};\n        next.ids.reserve(static_cast<std::size_t>(rank)\
    \ + 1);\n        for (int i = 0; i < n; ++i) if (chosen[i]) {\n            next.weight\
    \ += weight[i];\n            next.ids.push_back(i);\n        }\n        if (next.ids.size()\
    \ != static_cast<std::size_t>(rank) + 1)\n            throw std::logic_error(\"\
    invalid matroid augmenting path\");\n        history.push_back(std::move(next));\n\
    \    }\n    return history;\n}\n\ntemplate<class Predicate>\nauto from_independent(Predicate\
    \ predicate) {\n    return [predicate = std::move(predicate)](const std::vector<int>&\
    \ chosen, int n) mutable {\n        if (n < 0) throw std::invalid_argument(\"\
    negative ground-set size\");\n        std::vector<Exchange> result(n);\n     \
    \   std::vector<unsigned char> used(n);\n        for (int y : chosen) {\n    \
    \        if (y < 0 || y >= n || used[y]) throw std::invalid_argument(\"invalid\
    \ chosen element\");\n            used[y] = 1;\n        }\n        auto test =\
    \ chosen;\n        test.push_back(-1);\n        for (int x = 0; x < n; ++x) if\
    \ (!used[x]) {\n            test.back() = x;\n            auto& row = result[x];\n\
    \            row.addable = predicate(std::as_const(test));\n            if (row.addable)\
    \ continue;\n            test.pop_back();\n            for (std::size_t i = 0;\
    \ i < chosen.size(); ++i) {\n                test[i] = x;\n                if\
    \ (predicate(std::as_const(test))) row.remove.push_back(chosen[i]);\n        \
    \        test[i] = chosen[i];\n            }\n            test.push_back(-1);\n\
    \        }\n        return result;\n    };\n}\n} // namespace eez::fast::matroid\n"
  dependsOn: []
  isVerificationFile: false
  path: fast/optimization/WeightedMatroidIntersection.hpp
  requiredBy:
  - tests/weighted_matroid_intersection.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: fast/optimization/WeightedMatroidIntersection.hpp
layout: document
title: "\u91CD\u307F\u4ED8\u304D\u30DE\u30C8\u30ED\u30A4\u30C9\u4EA4\u5DEE\u306E\u8981\
  \u7D20\u6570\u5225\u6700\u5927\u91CD\u307F"
---

同じ台集合に定義した 2 個のマトロイドに対し、両方で独立な集合の
最大重みと実際の要素 ID を、実現可能な個数ごとに求めます。
負の重みがあっても、全体で最大の重みを取る個数で打ち切ることはありません。
二部マッチングなら、両側の「各頂点に接する辺を高々 1 本選ぶ」分割マトロイドを使えます。

## API

ヘッダー: `fast/optimization/WeightedMatroidIntersection.hpp`
名前空間: `eez::fast::matroid`

- `weighted_intersection(weight, oracle1, oracle2, cap = INT_MAX)`:
  `weight` は `const std::vector<long long>&`、要素 ID は `[0, weight.size())` です。
  結果は `std::vector<WeightedSet>` で、添字が要素数です。
  各要素は `weight`（`__int128_t`）と `ids`（昇順の `std::vector<int>`）を持ちます。
  要素数 0 の結果を必ず含み、最大実現数または `cap` まで連続して返します。
- 各オラクルは `oracle(const std::vector<int>& chosen, int n)` で呼ばれ、
  要素 ID 順の長さ n の `std::vector<Exchange>` を返します。
  `chosen` は現在の共通独立集合です。すでに選ばれている ID の行は無視します。
  未選択 x の行で `addable` は「x を足すだけで独立」、`remove` は
  「x を足す代わりに取り除けば独立になる、選択済み ID 全部」です。
  `addable=true` のときは任意の選択済み ID と交換できるので
  `remove` は使いません。単独でも選べないループは両方を空にします。
- `from_independent(predicate)`: ID ベクトルを受けて独立なら真を返す
  述語からオラクルを作ります。述語に渡る ID の順序は一定ではありません。
  追加を先に試し、追加できない場合だけ各要素を 1 個交換して調べます。
  単独で呼ぶときも `chosen` はそのマトロイドの独立集合である必要があります。

オラクルは**本物のマトロイド**を定義し、除去候補を重複なくすべて返す必要があります。
これは一般の独立性制約の交差には使えません。
負の `cap`、違う行数、扱われる除去行に選択されていない ID や範囲外 ID が
含まれる場合は `std::invalid_argument` です。
`n > INT_MAX` は `std::length_error` です。
マトロイドの公理そのものや交換可能性の正しさは検査しません。
同じ重みの複数の最適解からどれを選ぶかは保証しません。

GCC / Clang の符号付き 128 bit 整数拡張を使います。
重みには負値や `LLONG_MIN`、`LLONG_MAX` を指定できます。
負号を取る前に拡張するため、経路コストと集合の和は 128 bit で正確に計算します。

## 使用例

重み付き二部マッチングの個数別最大重みです。辺番号が要素 ID になります。

```cpp
#include "fast/optimization/WeightedMatroidIntersection.hpp"
#include <array>
#include <cassert>

int main() {
    using namespace eez::fast::matroid;
    const std::vector<long long> weight = {9, 6, 5, -20};
    auto at_most_one = [](std::array<int, 4> side) {
        return from_independent([side](const std::vector<int>& ids) {
            std::array<bool, 2> used = {false, false};
            for (int id : ids) {
                if (used[side[id]]) return false;
                used[side[id]] = true;
            }
            return true;
        });
    };
    const auto answers = weighted_intersection(
        weight, at_most_one({0, 0, 1, 1}), at_most_one({0, 1, 0, 1}));
    assert(answers.size() == 3 && answers[1].weight == 9);
    assert(answers[2].weight == 11 && answers[2].ids == std::vector<int>({1, 2}));
}
```

## 仕組みと計算量

今の個数で重み最大の独立集合を保ちます。交換グラフでは第 1 マトロイドの交換を
選択済み→未選択、第 2 を未選択→選択済みの有向辺にします。
第 1 に単独追加できる要素が始点、第 2 に単独追加できる要素が終点です。
頂点コストは選択済みなら重み、未選択なら重みの負値です。
負閉路は存在せず、最小コストの中で**辺数最小**の増加路を反転すると、
1 個多い個数で重み最大の共通独立集合になります。単独の要素も増加路です。
同コストで長い路を選ぶと独立性を壊す場合があるため、辺数の比較は必須です。

始点に入る辺と終点から出る辺は構築しません。別の始点へ入る前の接頭路は
最初の始点への交換が常に可能なので閉路にでき、負閉路がないことから
その接頭辞のコストは非負です。そこを省くとコストが下がるか辺数が減ります。
終点を通り過ぎる接尾路も対称的に不要です。
これは単独追加可能な要素が**どの選択済み要素とも交換できる**ことを使った省略です。

参考: Alexander Schrijver,
[*Combinatorial Optimization*, §§41.2–41.3, Theorems 41.3, 41.5–41.7](https://page.math.tu-berlin.de/~felsner/Lehre/SemMatS/Literatur/Schrijver-41%3AMatIntersection.pdf)。

n を台集合の大きさ、R を到達した個数、i を増加前の個数、
`E_i` を実際に作る交換辺数とします。Bellman–Ford の 1 回の二方向走査で
2 辺ぶん進み、各増加は最悪 i 回の走査で終わります。
オラクル自身のコストを除き 1 回の増加は `O(n + (i+1)E_i)`。
`E_i = O(i(n-i))` のため、総時間の最悪は `O(n(R+1)^3)`、
保持する証明用集合を含む領域は `O(n(R+1))` です。
`from_independent` は 1 回の増加で最大 `O(n(i+1))` 回の述語呼び出しがあり、
大きい入力では一括交換オラクルを推奨します。

## ローカル計測

分割マトロイドとグラフの森を表すマトロイドを組み合わせ、無作為な重みで
全個数の最適解と証明用集合を求めました。GCC C++20、
`-O3 -mno-avx -mno-avx2` の Linux 上での参考値です。

| 要素数 / 到達個数 | 一括オラクル | 比較対象 |
| --- | ---: | --- |
| 180 / 54 | 約 1.4 ms | 述語を使う版は約 30 ms |
| 1,200 / 274 | 約 0.07–0.08 秒 | 交換辺を省かない同構成は約 0.57 秒 |
| 2,400 / 549 | 約 0.35–0.41 秒 | 交換辺を省かない同構成は約 4.75 秒 |

速度はオラクルの実装・交換グラフの密度・到達個数に依存します。
