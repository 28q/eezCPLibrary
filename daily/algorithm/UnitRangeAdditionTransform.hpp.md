---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_unit_range_addition_transform.cpp
    title: tests/daily_unit_range_addition_transform.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/UnitRangeAdditionTransform.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/UnitRangeAdditionTransform.hpp
  bundledCode: "#line 2 \"daily/algorithm/UnitRangeAdditionTransform.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/UnitRangeAdditionTransform.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <concepts>\n#include <cstddef>\n\
    #include <cstdint>\n#include <limits>\n#include <optional>\n#include <string>\n\
    #include <type_traits>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\nenum class UnitRangeAdditionMode { signed_unit, increment_only };\n\n//\
    \ Total = hi * 2^64 + lo. Individual batch multiplicities fit in uint64_t.\nstruct\
    \ UnitRangeAdditionCount {\n    std::uint64_t hi = 0, lo = 0;\n    bool operator==(const\
    \ UnitRangeAdditionCount&) const = default;\n\n    std::string decimal() const\
    \ {\n        if (!hi) return std::to_string(lo);\n        std::array<std::uint32_t,\
    \ 4> words{std::uint32_t(hi >> 32), std::uint32_t(hi),\n                     \
    \                      std::uint32_t(lo >> 32), std::uint32_t(lo)};\n        std::string\
    \ s;\n        bool more;\n        do {\n            more = false;\n          \
    \  std::uint64_t rem = 0;\n            for (auto& word : words) {\n          \
    \      const auto x = (rem << 32) | word;\n                word = std::uint32_t(x\
    \ / 10);\n                rem = x % 10;\n                more |= word != 0;\n\
    \            }\n            s.push_back(char('0' + rem));\n        } while (more);\n\
    \        std::reverse(s.begin(), s.end());\n        return s;\n    }\n};\n\nstruct\
    \ UnitRangeAdditionBatch {\n    std::size_t left, right;    // [left, right)\n\
    \    int delta;                 // +1 or -1\n    std::uint64_t repeat;      //\
    \ apply this unit operation repeat times\n};\n\nstruct UnitRangeAdditionPlan {\n\
    \    UnitRangeAdditionCount count;\n    std::vector<UnitRangeAdditionBatch> batches;\n\
    };\n\nnamespace unit_range_addition_detail {\ntemplate<bool Witness, class P,\
    \ class Q>\nstd::optional<UnitRangeAdditionPlan> solve(const P& p, const Q& q,\
    \ UnitRangeAdditionMode mode) {\n    using A = std::remove_cvref_t<decltype(p[0])>;\n\
    \    using B = std::remove_cvref_t<decltype(q[0])>;\n    static_assert(std::signed_integral<A>\
    \ && std::signed_integral<B>\n                  && std::numeric_limits<A>::digits\
    \ <= 63 && std::numeric_limits<B>::digits <= 63);\n    static_assert(std::numeric_limits<std::size_t>::digits\
    \ <= 64);\n    if (p.size() != q.size()) return std::nullopt;\n\n    UnitRangeAdditionPlan\
    \ result;\n    std::vector<std::pair<std::size_t, std::uint64_t>> open;\n    int\
    \ sign = 0;\n    std::uint64_t height = 0;\n    auto boundary = [&](std::size_t\
    \ i, int next_sign, std::uint64_t next) {\n        const auto keep = sign == next_sign\
    \ ? std::min(height, next) : std::uint64_t{0};\n        if constexpr (Witness)\
    \ {\n            auto close = height - keep;\n            while (close) {\n  \
    \              auto& [left, remaining] = open.back();\n                const auto\
    \ take = std::min(close, remaining);\n                result.batches.push_back({left,\
    \ i, sign, take});\n                close -= take;\n                remaining\
    \ -= take;\n                if (!remaining) open.pop_back();\n            }\n\
    \        }\n        if (next > keep) {\n            const auto start = next -\
    \ keep;\n            result.count.lo += start;\n            result.count.hi +=\
    \ result.count.lo < start;\n            if constexpr (Witness) open.emplace_back(i,\
    \ start);\n        }\n        height = next;\n        sign = next_sign;\n    };\n\
    \n    for (std::size_t i = 0; i < p.size(); ++i) {\n        const std::int64_t\
    \ a = p[i], b = q[i];\n        const int s = (b > a) - (b < a);\n        if (s\
    \ < 0 && mode == UnitRangeAdditionMode::increment_only) return std::nullopt;\n\
    \        // Subtract in unsigned arithmetic only after choosing the larger signed\
    \ value.\n        const auto x = std::uint64_t(a), y = std::uint64_t(b);\n   \
    \     boundary(i, s, s < 0 ? x - y : y - x);\n    }\n    boundary(p.size(), 0,\
    \ 0);\n    return result;\n}\n}  // namespace unit_range_addition_detail\n\n//\
    \ Minimum number of +/-1 (or +1 only) operations on nonempty subarrays.\n// A\
    \ length mismatch or an unreachable goal returns nullopt. No witness allocated.\n\
    template<class P, class Q>\nstd::optional<UnitRangeAdditionCount> unit_range_addition_count(\n\
    \        const P& p, const Q& q, UnitRangeAdditionMode mode = UnitRangeAdditionMode::signed_unit)\
    \ {\n    const auto plan = unit_range_addition_detail::solve<false>(p, q, mode);\n\
    \    if (!plan) return std::nullopt;\n    return plan->count;\n}\n\n// Compressed\
    \ optimum; no coordinate is ever changed away from its target.\ntemplate<class\
    \ P, class Q>\nstd::optional<UnitRangeAdditionPlan> unit_range_addition_plan(\n\
    \        const P& p, const Q& q, UnitRangeAdditionMode mode = UnitRangeAdditionMode::signed_unit)\
    \ {\n    return unit_range_addition_detail::solve<true>(p, q, mode);\n}\n\n} \
    \ // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/UnitRangeAdditionTransform.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/UnitRangeAdditionTransform.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <concepts>\n#include <cstddef>\n\
    #include <cstdint>\n#include <limits>\n#include <optional>\n#include <string>\n\
    #include <type_traits>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\nenum class UnitRangeAdditionMode { signed_unit, increment_only };\n\n//\
    \ Total = hi * 2^64 + lo. Individual batch multiplicities fit in uint64_t.\nstruct\
    \ UnitRangeAdditionCount {\n    std::uint64_t hi = 0, lo = 0;\n    bool operator==(const\
    \ UnitRangeAdditionCount&) const = default;\n\n    std::string decimal() const\
    \ {\n        if (!hi) return std::to_string(lo);\n        std::array<std::uint32_t,\
    \ 4> words{std::uint32_t(hi >> 32), std::uint32_t(hi),\n                     \
    \                      std::uint32_t(lo >> 32), std::uint32_t(lo)};\n        std::string\
    \ s;\n        bool more;\n        do {\n            more = false;\n          \
    \  std::uint64_t rem = 0;\n            for (auto& word : words) {\n          \
    \      const auto x = (rem << 32) | word;\n                word = std::uint32_t(x\
    \ / 10);\n                rem = x % 10;\n                more |= word != 0;\n\
    \            }\n            s.push_back(char('0' + rem));\n        } while (more);\n\
    \        std::reverse(s.begin(), s.end());\n        return s;\n    }\n};\n\nstruct\
    \ UnitRangeAdditionBatch {\n    std::size_t left, right;    // [left, right)\n\
    \    int delta;                 // +1 or -1\n    std::uint64_t repeat;      //\
    \ apply this unit operation repeat times\n};\n\nstruct UnitRangeAdditionPlan {\n\
    \    UnitRangeAdditionCount count;\n    std::vector<UnitRangeAdditionBatch> batches;\n\
    };\n\nnamespace unit_range_addition_detail {\ntemplate<bool Witness, class P,\
    \ class Q>\nstd::optional<UnitRangeAdditionPlan> solve(const P& p, const Q& q,\
    \ UnitRangeAdditionMode mode) {\n    using A = std::remove_cvref_t<decltype(p[0])>;\n\
    \    using B = std::remove_cvref_t<decltype(q[0])>;\n    static_assert(std::signed_integral<A>\
    \ && std::signed_integral<B>\n                  && std::numeric_limits<A>::digits\
    \ <= 63 && std::numeric_limits<B>::digits <= 63);\n    static_assert(std::numeric_limits<std::size_t>::digits\
    \ <= 64);\n    if (p.size() != q.size()) return std::nullopt;\n\n    UnitRangeAdditionPlan\
    \ result;\n    std::vector<std::pair<std::size_t, std::uint64_t>> open;\n    int\
    \ sign = 0;\n    std::uint64_t height = 0;\n    auto boundary = [&](std::size_t\
    \ i, int next_sign, std::uint64_t next) {\n        const auto keep = sign == next_sign\
    \ ? std::min(height, next) : std::uint64_t{0};\n        if constexpr (Witness)\
    \ {\n            auto close = height - keep;\n            while (close) {\n  \
    \              auto& [left, remaining] = open.back();\n                const auto\
    \ take = std::min(close, remaining);\n                result.batches.push_back({left,\
    \ i, sign, take});\n                close -= take;\n                remaining\
    \ -= take;\n                if (!remaining) open.pop_back();\n            }\n\
    \        }\n        if (next > keep) {\n            const auto start = next -\
    \ keep;\n            result.count.lo += start;\n            result.count.hi +=\
    \ result.count.lo < start;\n            if constexpr (Witness) open.emplace_back(i,\
    \ start);\n        }\n        height = next;\n        sign = next_sign;\n    };\n\
    \n    for (std::size_t i = 0; i < p.size(); ++i) {\n        const std::int64_t\
    \ a = p[i], b = q[i];\n        const int s = (b > a) - (b < a);\n        if (s\
    \ < 0 && mode == UnitRangeAdditionMode::increment_only) return std::nullopt;\n\
    \        // Subtract in unsigned arithmetic only after choosing the larger signed\
    \ value.\n        const auto x = std::uint64_t(a), y = std::uint64_t(b);\n   \
    \     boundary(i, s, s < 0 ? x - y : y - x);\n    }\n    boundary(p.size(), 0,\
    \ 0);\n    return result;\n}\n}  // namespace unit_range_addition_detail\n\n//\
    \ Minimum number of +/-1 (or +1 only) operations on nonempty subarrays.\n// A\
    \ length mismatch or an unreachable goal returns nullopt. No witness allocated.\n\
    template<class P, class Q>\nstd::optional<UnitRangeAdditionCount> unit_range_addition_count(\n\
    \        const P& p, const Q& q, UnitRangeAdditionMode mode = UnitRangeAdditionMode::signed_unit)\
    \ {\n    const auto plan = unit_range_addition_detail::solve<false>(p, q, mode);\n\
    \    if (!plan) return std::nullopt;\n    return plan->count;\n}\n\n// Compressed\
    \ optimum; no coordinate is ever changed away from its target.\ntemplate<class\
    \ P, class Q>\nstd::optional<UnitRangeAdditionPlan> unit_range_addition_plan(\n\
    \        const P& p, const Q& q, UnitRangeAdditionMode mode = UnitRangeAdditionMode::signed_unit)\
    \ {\n    return unit_range_addition_detail::solve<true>(p, q, mode);\n}\n\n} \
    \ // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/UnitRangeAdditionTransform.hpp
  requiredBy:
  - tests/daily_unit_range_addition_transform.cpp
  timestamp: '2026-12-24 00:29:34+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/UnitRangeAdditionTransform.hpp
layout: document
title: "\u533A\u9593\u3092 1 \u305A\u3064\u5897\u6E1B\u3057\u3066\u76EE\u6A19\u5217\
  \u306B\u5408\u308F\u305B\u308B"
---

整数列 $P,Q$ が与えられる。一回の操作で、空でない半開区間 $[l,r)$ のすべての要素に $+1$ または $-1$ を加える。$P$ を $Q$ にする最小操作回数と、その回数を達成する区間列を求める。$+1$ だけ許す場合も扱う。

例えば $(0,0,0)$ を $(2,1,-1)$ にするには、$[0,2)$ に $+1$、$[0,1)$ に $+1$、$[2,3)$ に $-1$ の計 $3$ 回が必要。同じ変換を $+1$ だけで行うことはできない。

## API

名前空間は `eez::daily`。入力は `size()` と添字で参照できる、64 ビット以下の符号付き整数列（`vector<int>` など）。添字の型は 64 ビット以下の `size_t`。

| 関数 | 返り値 | 時間 | 補助空間 |
|---|---|---|---|
| `unit_range_addition_count(p, q, mode)` | 最小回数。操作列は作らない | $O(N)$ | $O(1)$ |
| `unit_range_addition_plan(p, q, mode)` | 最小回数と圧縮した操作列 | $O(N)$ | $O(N)$ |

- `mode` は省略すると `UnitRangeAdditionMode::signed_unit`（両符号）。`increment_only` は加算だけを許す。$-1$ だけの最小回数は、$P,Q$ を入れ替えて `increment_only` で求められる。
- 長さが異なる場合、または `increment_only` で $P_i>Q_i$ となる位置がある場合は `std::nullopt`。等しい空列同士なら $0$ 回。
- 回数 `UnitRangeAdditionCount` は `hi` と `lo` の 64 ビット 2 語。値は $2^{64}\,\mathrm{hi}+\mathrm{lo}$。表示は `decimal()`、64 ビットに収まることが既知なら `lo` を使う。
- `plan->batches` の各要素は `{left, right, delta, repeat}`。半開区間に単位操作 `delta` を `repeat` 回行う。区間数は高々 $N$、同一操作の繰り返しを展開しない。返された操作の途中でも、各座標は初期値と目標値の間から出ない。

~~~cpp
#include "daily/algorithm/UnitRangeAdditionTransform.hpp"
#include <cassert>
#include <iostream>
#include <vector>

int main() {
    using namespace eez::daily;
    std::vector<int> p{0, 0, 0}, q{2, 1, -1};
    auto plan = unit_range_addition_plan(p, q);
    assert(plan && plan->count.decimal() == "3");
    for (auto [l, r, delta, times] : plan->batches)
        std::cout << l << " " << r << " " << delta << " " << times << "\n";
    std::vector<int> zero(3);
    assert(!unit_range_addition_count(zero, q, UnitRangeAdditionMode::increment_only));
}
~~~

## なぜ最小か

差 $D_i=Q_i-P_i$ の両端に $D_{-1}=D_N=0$ を置く。一回の区間操作は、隣接差 $D_i-D_{i-1}$ のうち二つだけを $1$ ずつ逆向きに変える。したがって必要回数は少なくとも

$$
\frac12\sum_{i=0}^N |D_i-D_{i-1}|
$$

である。逆に、差の正・負を分け、それぞれの高さを単位区間の重なりとして左から構成する。同符号の隣り合う高さでは小さい方の層を引き継ぎ、不足分だけ新しい区間を開く。符号が反転すれば開いていた区間をすべて閉じてから次を開く。開始と終了の総数は上式の和に一致し、各区間に両端が一つずつあるので、ちょうど下界の回数で足りる。

高さの同じ層はまとめてスタックに積む。閉じるたびに開始グループを使い切るか、その境界で最後の一部だけを閉じる。後者は新たに開く位置と重ならないので、出力するグループは高々 $N$ 個。

## 検証

小さい整数列では、値域を制限しない幅優先探索で最短距離を独立に求め、回数と圧縮操作の再生結果を照合する。64 ビット符号付き整数の両端、総回数が 64 ビットを超える入力、長さ 20 万の入れ子区間でも確認する。
