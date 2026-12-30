---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_strict_neighbor_absorption.cpp
    title: tests/daily_strict_neighbor_absorption.cpp
  - icon: ':warning:'
    path: verification/cf733c_strict_absorption.cpp
    title: verification/cf733c_strict_absorption.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/StrictNeighborAbsorption.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/StrictNeighborAbsorption.hpp
  bundledCode: "#line 2 \"daily/algorithm/StrictNeighborAbsorption.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/StrictNeighborAbsorption.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <optional>\n\
    #include <stdexcept>\n#include <type_traits>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\n// One step: a strictly larger positive weight absorbs a smaller neighbor.\n\
    struct StrictNeighborAbsorptionPlan {\n    struct Block {\n        std::size_t\
    \ first, last, pivot; // original half-open [first,last)\n        std::size_t\
    \ target;            // index of this block in Q\n        bool left_first;\n \
    \   };\n    struct Step {\n        std::size_t eater_index; // index in the CURRENT\
    \ sequence, zero-based\n        std::size_t eater_id, eaten_id; // indices in\
    \ the ORIGINAL sequence\n        char direction; // 'L' or 'R' relative to the\
    \ eater\n    };\n    std::size_t count = 0; // N-M, forced for every witness\n\
    \    std::vector<Block> blocks; // only nonsingleton blocks, left to right\n\n\
    \    template<class Visit>\n    void for_each_step(Visit visit) const {\n    \
    \    for (const auto& b : blocks) {\n            auto index = b.target + (b.pivot\
    \ - b.first);\n            auto left = [&] {\n                for (auto victim\
    \ = b.pivot; victim > b.first;) {\n                    visit(Step{index, b.pivot,\
    \ --victim, 'L'});\n                    --index;\n                }\n        \
    \    };\n            auto right = [&] {\n                for (auto victim = b.pivot\
    \ + 1; victim < b.last; ++victim)\n                    visit(Step{index, b.pivot,\
    \ victim, 'R'});\n            };\n            if (b.left_first) { left(); right();\
    \ }\n            else { right(); left(); }\n        }\n    }\n};\n\nnamespace\
    \ strict_neighbor_absorption_detail {\ntemplate<class Seq>\nvoid validate(const\
    \ Seq& v) {\n    using T = std::remove_cvref_t<decltype(v[std::size_t{}])>;\n\
    \    static_assert(std::is_integral_v<T> && !std::is_same_v<T, bool>\n       \
    \           && std::numeric_limits<T>::digits <= 64,\n                  \"weights\
    \ must be integer values up to 64 bits (not bool)\");\n    for (std::size_t i\
    \ = 0; i < v.size(); ++i)\n        if (v[i] <= 0) throw std::invalid_argument(\"\
    weights must be positive\");\n}\ntemplate<class P, class Q, class Emit>\nbool\
    \ scan(const P& p, const Q& q, Emit emit) {\n    validate(p); validate(q);\n \
    \   if (q.size() > p.size()) return false;\n    std::size_t end = 0;\n    for\
    \ (std::size_t t = 0; t < q.size(); ++t) {\n        std::uint64_t remaining =\
    \ static_cast<std::uint64_t>(q[t]);\n        const auto first = end;\n       \
    \ auto pivot = first; // leftmost maximum in this block\n        while (remaining)\
    \ {\n            if (end == p.size()) return false;\n            const auto w\
    \ = static_cast<std::uint64_t>(p[end]);\n            if (w > remaining) return\
    \ false;\n            remaining -= w;\n            if (p[pivot] < p[end]) pivot\
    \ = end;\n            ++end;\n        }\n        if (end - first == 1) continue;\n\
    \        const bool left_first = pivot != first;\n        if (!left_first) {\n\
    \            // First maximum starts at the left boundary: choose the right\n\
    \            // endpoint of its plateau. All equal => no legal first operation.\n\
    \            while (pivot + 1 < end && p[pivot] == p[pivot + 1]) ++pivot;\n  \
    \          if (pivot + 1 == end) return false;\n        }\n        emit(StrictNeighborAbsorptionPlan::Block{first,\
    \ end, pivot, t, left_first});\n    }\n    return end == p.size();\n}\n} // namespace\
    \ strict_neighbor_absorption_detail\n\ntemplate<class P, class Q>\nstd::optional<std::size_t>\
    \ strict_neighbor_absorption_count(const P& p, const Q& q) {\n    if (!strict_neighbor_absorption_detail::scan(p,\
    \ q, [](const auto&){}))\n        return std::nullopt;\n    return p.size() -\
    \ q.size();\n}\ntemplate<class P, class Q>\nstd::optional<StrictNeighborAbsorptionPlan>\n\
    strict_neighbor_absorption_plan(const P& p, const Q& q) {\n    StrictNeighborAbsorptionPlan\
    \ h;\n    if (!strict_neighbor_absorption_detail::scan(p, q,\n            [&](const\
    \ auto& b){ h.blocks.push_back(b); }))\n        return std::nullopt;\n    h.count\
    \ = p.size() - q.size();\n    return h;\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/StrictNeighborAbsorption.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/StrictNeighborAbsorption.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <optional>\n\
    #include <stdexcept>\n#include <type_traits>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\n// One step: a strictly larger positive weight absorbs a smaller neighbor.\n\
    struct StrictNeighborAbsorptionPlan {\n    struct Block {\n        std::size_t\
    \ first, last, pivot; // original half-open [first,last)\n        std::size_t\
    \ target;            // index of this block in Q\n        bool left_first;\n \
    \   };\n    struct Step {\n        std::size_t eater_index; // index in the CURRENT\
    \ sequence, zero-based\n        std::size_t eater_id, eaten_id; // indices in\
    \ the ORIGINAL sequence\n        char direction; // 'L' or 'R' relative to the\
    \ eater\n    };\n    std::size_t count = 0; // N-M, forced for every witness\n\
    \    std::vector<Block> blocks; // only nonsingleton blocks, left to right\n\n\
    \    template<class Visit>\n    void for_each_step(Visit visit) const {\n    \
    \    for (const auto& b : blocks) {\n            auto index = b.target + (b.pivot\
    \ - b.first);\n            auto left = [&] {\n                for (auto victim\
    \ = b.pivot; victim > b.first;) {\n                    visit(Step{index, b.pivot,\
    \ --victim, 'L'});\n                    --index;\n                }\n        \
    \    };\n            auto right = [&] {\n                for (auto victim = b.pivot\
    \ + 1; victim < b.last; ++victim)\n                    visit(Step{index, b.pivot,\
    \ victim, 'R'});\n            };\n            if (b.left_first) { left(); right();\
    \ }\n            else { right(); left(); }\n        }\n    }\n};\n\nnamespace\
    \ strict_neighbor_absorption_detail {\ntemplate<class Seq>\nvoid validate(const\
    \ Seq& v) {\n    using T = std::remove_cvref_t<decltype(v[std::size_t{}])>;\n\
    \    static_assert(std::is_integral_v<T> && !std::is_same_v<T, bool>\n       \
    \           && std::numeric_limits<T>::digits <= 64,\n                  \"weights\
    \ must be integer values up to 64 bits (not bool)\");\n    for (std::size_t i\
    \ = 0; i < v.size(); ++i)\n        if (v[i] <= 0) throw std::invalid_argument(\"\
    weights must be positive\");\n}\ntemplate<class P, class Q, class Emit>\nbool\
    \ scan(const P& p, const Q& q, Emit emit) {\n    validate(p); validate(q);\n \
    \   if (q.size() > p.size()) return false;\n    std::size_t end = 0;\n    for\
    \ (std::size_t t = 0; t < q.size(); ++t) {\n        std::uint64_t remaining =\
    \ static_cast<std::uint64_t>(q[t]);\n        const auto first = end;\n       \
    \ auto pivot = first; // leftmost maximum in this block\n        while (remaining)\
    \ {\n            if (end == p.size()) return false;\n            const auto w\
    \ = static_cast<std::uint64_t>(p[end]);\n            if (w > remaining) return\
    \ false;\n            remaining -= w;\n            if (p[pivot] < p[end]) pivot\
    \ = end;\n            ++end;\n        }\n        if (end - first == 1) continue;\n\
    \        const bool left_first = pivot != first;\n        if (!left_first) {\n\
    \            // First maximum starts at the left boundary: choose the right\n\
    \            // endpoint of its plateau. All equal => no legal first operation.\n\
    \            while (pivot + 1 < end && p[pivot] == p[pivot + 1]) ++pivot;\n  \
    \          if (pivot + 1 == end) return false;\n        }\n        emit(StrictNeighborAbsorptionPlan::Block{first,\
    \ end, pivot, t, left_first});\n    }\n    return end == p.size();\n}\n} // namespace\
    \ strict_neighbor_absorption_detail\n\ntemplate<class P, class Q>\nstd::optional<std::size_t>\
    \ strict_neighbor_absorption_count(const P& p, const Q& q) {\n    if (!strict_neighbor_absorption_detail::scan(p,\
    \ q, [](const auto&){}))\n        return std::nullopt;\n    return p.size() -\
    \ q.size();\n}\ntemplate<class P, class Q>\nstd::optional<StrictNeighborAbsorptionPlan>\n\
    strict_neighbor_absorption_plan(const P& p, const Q& q) {\n    StrictNeighborAbsorptionPlan\
    \ h;\n    if (!strict_neighbor_absorption_detail::scan(p, q,\n            [&](const\
    \ auto& b){ h.blocks.push_back(b); }))\n        return std::nullopt;\n    h.count\
    \ = p.size() - q.size();\n    return h;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/StrictNeighborAbsorption.hpp
  requiredBy:
  - tests/daily_strict_neighbor_absorption.cpp
  - verification/cf733c_strict_absorption.cpp
  timestamp: '2026-12-24 01:17:13+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/StrictNeighborAbsorption.hpp
layout: document
title: "\u5927\u5C0F\u306E\u7570\u306A\u308B\u96A3\u63A5\u5BFE\u306E\u548C\u3078\u306E\
  \u7E2E\u7D04\u306B\u3088\u308B\u5217\u5909\u63DB"
---

## 問題

正整数列 $P,Q$ が与えられる。隣接する **異なる** 2要素を選び、大きい要素に小さい要素を加算してから小さい方を削除する。$P$ を $Q$ にできるか判定し、可能なら操作回数と手順を求める。

例：$[3,3,1]\to[7]$ では、真ん中の $3$ が右の $1$ を吸収し、得られた $4$ が左の $3$ を吸収する。$[3,3]\to[6]$ は合計が同じでも、等しい要素を吸収できないため不可能。

## 使用例

~~~cpp
#include "daily/algorithm/StrictNeighborAbsorption.hpp"
#include <cassert>
#include <cstdio>
#include <vector>

int main() {
    std::vector<int> p{3,3,1,4}, q{7,4};
    auto plan = eez::daily::strict_neighbor_absorption_plan(p,q);
    assert(plan && plan->count == 2);
    plan->for_each_step([](const auto& s) {
        std::printf("%zu %c\n", s.eater_index + 1, s.direction);
    }); // 1 始まりの出力: 2 R, 2 L
}
~~~

## API と計算量

| API (`eez::daily`) | 結果 |
|---|---|
| `strict_neighbor_absorption_count(p,q)` | 不可能なら `nullopt`。可能なら必ず $N-M$ 手 |
| `strict_neighbor_absorption_plan(p,q)` | 不可能なら `nullopt`。可能なら `count` と圧縮した手順 `blocks` を返す |
| `plan.for_each_step(visit)` | 時系列に 1 手ずつ渡す。`eater_index` は**各操作直前**の添字、`direction` は被吸収側が左なら `'L'`、右なら `'R'`。元の添字は `eater_id, eaten_id` |

添字はすべて 0 始まり。`blocks` は複数の要素からなる各目標区間について、元列での半開区間 `[first,last)`、生き残る元添字 `pivot`、目標添字 `target`、先に左側を吸収するかを示す `left_first` を持つ。単独要素に手は不要なので記録しない。

列 $P,Q$ の長さをそれぞれ $N,M$、圧縮区間数を $B$ とすると、判定・手順構築は $O(N+M)$ 時間。判定の補助領域は $O(1)$、手順の保存に $O(B)$。展開には $O(N-M)$ 時間、補助領域 $O(1)$ を使う。

添字アクセスできる列を受け取り、$P,Q$ の整数型は異なってもよい（64 bit まで、`bool` は不可）。0 や負数を含めば `std::invalid_argument`。空列同士は 0 手。各ブロックの目標値から引いて境界を求めるため、**列全体の総和は 64 bit に収まらなくてよい**。手順を自分で再生する際の加算型は各目標値を表現できるものを使う。

## なぜこれで判定できるか

1. どの時点でも、生き残った要素は元の連続区間を表し、その値は区間和と一致する。従って $Q$ の各要素を和に持つ連続区間へ $P$ を順に分割する必要がある。全要素が正なので、目標和に初めて達する位置が唯一の境界。超えたら不可能である。
2. 各区間が単独要素ならそのまま残せる。長さ 2 以上で中身が全部同じなら、一手目がない。これ以外なら、区間最大値の中に、隣により小さい値を持つものがある。そこを起点に小さい方を一度吸収すると、**正の値**を足したので、新しい値は元の区間最大値より大きい。残りを両側から順にすべて吸収できる。
3. 各区間で独立にこの操作を行えば $Q$ になる。1 手ごとに列長はちょうど 1 減るので、可能な手順の長さは最短・最長を問わず $N-M$ である。

[Codeforces 733C: Epidemic in Monstropolis](https://codeforces.com/problemset/problem/733/C) と同じ操作。小規模な列では可能な吸収を全列挙する BFS と照合し、手順は毎回その時点の添字を使って再生する。

公式形式で試すには `verification/cf733c_strict_absorption.cpp` をコンパイルする。`python3 verification/check_cf733c_strict_absorption.py <実行ファイルのパス>` は公式サンプル 3 件と独自の 500 要素のケースに対し、出力した添字・方向を実際に適用して確認する（オンライン提出ではない）。
