---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/InversionCount.hpp
    title: "\u8EE2\u5012\u6570\u3068\u5404\u4F4D\u7F6E\u306E\u5BC4\u4E0E"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: daily/algorithm/FixedStrideSwapPlan.hpp
    title: "\u8DDD\u96E2 k \u306E\u4EA4\u63DB\u306B\u3088\u308B\u5217\u306E\u5909\u5F62\
      \uFF08\u6700\u5C0F\u56DE\u6570\u30FB\u5727\u7E2E\u624B\u9806\uFF09"
  - icon: ':warning:'
    path: daily/algorithm/InversionOnlyAdjacentSwaps.hpp
    title: "\u9006\u8EE2\u3057\u305F\u96A3\u63A5\u5BFE\u3060\u3051\u3092\u4EA4\u63DB\
      \u3059\u308B\u5217\u5909\u63DB\uFF08\u6700\u77ED\u624B\u9806\u30FB\u53CD\u8A3C\
      \uFF09"
  - icon: ':warning:'
    path: daily/string/ConstrainedAdjacentSwaps.hpp
    title: "\u7981\u6B62\u7D44\u304C\u3042\u308B\u96A3\u63A5\u4EA4\u63DB\u306E\u6700\
      \u5C0F\u56DE\u6570"
  - icon: ':warning:'
    path: tests/daily_adjacent_swap_string_distance.cpp
    title: tests/daily_adjacent_swap_string_distance.cpp
  - icon: ':warning:'
    path: tests/daily_constrained_adjacent_swaps.cpp
    title: tests/daily_constrained_adjacent_swaps.cpp
  - icon: ':warning:'
    path: tests/daily_fixed_stride_swap_plan.cpp
    title: tests/daily_fixed_stride_swap_plan.cpp
  - icon: ':warning:'
    path: tests/daily_inversion_only_adjacent_swaps.cpp
    title: tests/daily_inversion_only_adjacent_swaps.cpp
  - icon: ':warning:'
    path: tests/daily_palindrome_swap_composition.cpp
    title: tests/daily_palindrome_swap_composition.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/string/AdjacentSwapStringDistance.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/string/AdjacentSwapStringDistance.hpp
  bundledCode: "#line 2 \"daily/string/AdjacentSwapStringDistance.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/AdjacentSwapStringDistance.hpp.html\n\
    #line 2 \"daily/algorithm/InversionCount.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/InversionCount.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <functional>\n#include <numeric>\n\
    #include <vector>\n\nnamespace eez::daily {\n\nstruct InversionProfile {\n   \
    \ std::uint64_t total = 0;\n    std::vector<std::size_t> greater_before, smaller_after;\n\
    };\nnamespace inversion_detail {\ntemplate<bool profile, class Seq, class Less>\n\
    InversionProfile solve(const Seq& a, Less less) {\n    const std::size_t n = a.size();\n\
    \    std::vector<std::size_t> id(n), tmp(n);\n    std::iota(id.begin(), id.end(),\
    \ std::size_t{0});\n    InversionProfile out;\n    if constexpr (profile) { out.greater_before.resize(n);\
    \ out.smaller_after.resize(n); }\n    auto sort = [&](auto&& self, std::size_t\
    \ l, std::size_t r) -> void {\n        if (r-l < 2) return;\n        auto m =\
    \ l+(r-l)/2;\n        self(self,l,m); self(self,m,r);\n        auto i=l, j=m;\n\
    \        for (auto k=l; k<r; ++k) {\n            if (j<r && (i==m || less(a[id[j]],a[id[i]])))\
    \ {\n                out.total += m-i;\n                if constexpr (profile)\
    \ out.greater_before[id[j]] += m-i;\n                tmp[k] = id[j++];\n     \
    \       } else {\n                if constexpr (profile) out.smaller_after[id[i]]\
    \ += j-m;\n                tmp[k] = id[i++];\n            }\n        }\n     \
    \   for (auto k=l; k<r; ++k) id[k]=tmp[k];\n    };\n    sort(sort,0,n);\n    return\
    \ out;\n}\n} // namespace inversion_detail\n\ntemplate<class Seq, class Less =\
    \ std::less<>>\nstd::uint64_t inversion_count(const Seq& a, Less less = {}) {\n\
    \    return inversion_detail::solve<false>(a,less).total;\n}\ntemplate<class Seq,\
    \ class Less = std::less<>>\nInversionProfile inversion_profile(const Seq& a,\
    \ Less less = {}) {\n    return inversion_detail::solve<true>(a,less);\n}\n\n\
    } // namespace eez::daily\n#line 4 \"daily/string/AdjacentSwapStringDistance.hpp\"\
    \n#include <array>\n#include <concepts>\n#line 8 \"daily/string/AdjacentSwapStringDistance.hpp\"\
    \n#include <limits>\n#include <map>\n#include <optional>\n#include <span>\n#include\
    \ <stdexcept>\n#include <string_view>\n#include <type_traits>\n#include <utility>\n\
    #line 17 \"daily/string/AdjacentSwapStringDistance.hpp\"\n\nnamespace eez::daily\
    \ {\n\nstruct AdjacentSwapStringDistance {\n    std::uint64_t swaps;\n    // For\
    \ each target position, the matched original source index.\n    std::vector<std::size_t>\
    \ source_indices;\n};\n\nnamespace adjacent_swap_string_detail {\nstruct Positions\
    \ { std::vector<std::size_t> indices; std::size_t used = 0; };\n\ntemplate<class\
    \ Lookup>\nstd::optional<AdjacentSwapStringDistance> solve(std::size_t n, Lookup\
    \ lookup) {\n    using U = std::uint64_t;\n    constexpr auto max = std::numeric_limits<U>::max();\n\
    \    static_assert(std::numeric_limits<std::size_t>::digits <= 64);\n    if (n\
    \ > 1) {\n        const U a = n % 2 ? n : n / 2, b = n % 2 ? (n - 1) / 2 : n -\
    \ 1;\n        if (a > max / b) throw std::length_error(\"possible adjacent swap\
    \ count exceeds uint64_t\");\n    }\n    std::vector<std::size_t> order;\n   \
    \ order.reserve(n);\n    for (std::size_t i = 0; i < n; ++i) {\n        auto*\
    \ p = lookup(i);\n        if (!p || p->used == p->indices.size()) return std::nullopt;\n\
    \        order.push_back(p->indices[p->used++]);\n    }\n    return AdjacentSwapStringDistance{inversion_count(order),\
    \ std::move(order)};\n}\n} // namespace adjacent_swap_string_detail\n\ninline\
    \ std::optional<AdjacentSwapStringDistance> adjacent_swap_distance(std::string_view\
    \ from,\n                                                                    \
    \     std::string_view to) {\n    if (from.size() != to.size()) return std::nullopt;\n\
    \    std::array<adjacent_swap_string_detail::Positions, 256> positions;\n    for\
    \ (std::size_t i = 0; i < from.size(); ++i)\n        positions[static_cast<unsigned\
    \ char>(from[i])].indices.push_back(i);\n    return adjacent_swap_string_detail::solve(from.size(),\
    \ [&](std::size_t i) {\n        return &positions[static_cast<unsigned char>(to[i])];\n\
    \    });\n}\n\ntemplate<std::integral A, std::integral B, std::size_t E, std::size_t\
    \ F>\n    requires std::same_as<std::remove_cv_t<A>, std::remove_cv_t<B>>\nstd::optional<AdjacentSwapStringDistance>\
    \ adjacent_swap_distance(std::span<A, E> from,\n                             \
    \                                     std::span<B, F> to) {\n    if (from.size()\
    \ != to.size()) return std::nullopt;\n    std::map<std::remove_cv_t<A>, adjacent_swap_string_detail::Positions>\
    \ positions;\n    for (std::size_t i = 0; i < from.size(); ++i) positions[from[i]].indices.push_back(i);\n\
    \    return adjacent_swap_string_detail::solve(from.size(), [&](std::size_t i)\
    \ {\n        const auto p = positions.find(to[i]);\n        return p == positions.end()\
    \ ? nullptr : &p->second;\n    });\n}\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/AdjacentSwapStringDistance.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/AdjacentSwapStringDistance.hpp.html\n\
    #include \"../algorithm/InversionCount.hpp\"\n#include <array>\n#include <concepts>\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <map>\n#include\
    \ <optional>\n#include <span>\n#include <stdexcept>\n#include <string_view>\n\
    #include <type_traits>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\nstruct AdjacentSwapStringDistance {\n    std::uint64_t swaps;\n    // For\
    \ each target position, the matched original source index.\n    std::vector<std::size_t>\
    \ source_indices;\n};\n\nnamespace adjacent_swap_string_detail {\nstruct Positions\
    \ { std::vector<std::size_t> indices; std::size_t used = 0; };\n\ntemplate<class\
    \ Lookup>\nstd::optional<AdjacentSwapStringDistance> solve(std::size_t n, Lookup\
    \ lookup) {\n    using U = std::uint64_t;\n    constexpr auto max = std::numeric_limits<U>::max();\n\
    \    static_assert(std::numeric_limits<std::size_t>::digits <= 64);\n    if (n\
    \ > 1) {\n        const U a = n % 2 ? n : n / 2, b = n % 2 ? (n - 1) / 2 : n -\
    \ 1;\n        if (a > max / b) throw std::length_error(\"possible adjacent swap\
    \ count exceeds uint64_t\");\n    }\n    std::vector<std::size_t> order;\n   \
    \ order.reserve(n);\n    for (std::size_t i = 0; i < n; ++i) {\n        auto*\
    \ p = lookup(i);\n        if (!p || p->used == p->indices.size()) return std::nullopt;\n\
    \        order.push_back(p->indices[p->used++]);\n    }\n    return AdjacentSwapStringDistance{inversion_count(order),\
    \ std::move(order)};\n}\n} // namespace adjacent_swap_string_detail\n\ninline\
    \ std::optional<AdjacentSwapStringDistance> adjacent_swap_distance(std::string_view\
    \ from,\n                                                                    \
    \     std::string_view to) {\n    if (from.size() != to.size()) return std::nullopt;\n\
    \    std::array<adjacent_swap_string_detail::Positions, 256> positions;\n    for\
    \ (std::size_t i = 0; i < from.size(); ++i)\n        positions[static_cast<unsigned\
    \ char>(from[i])].indices.push_back(i);\n    return adjacent_swap_string_detail::solve(from.size(),\
    \ [&](std::size_t i) {\n        return &positions[static_cast<unsigned char>(to[i])];\n\
    \    });\n}\n\ntemplate<std::integral A, std::integral B, std::size_t E, std::size_t\
    \ F>\n    requires std::same_as<std::remove_cv_t<A>, std::remove_cv_t<B>>\nstd::optional<AdjacentSwapStringDistance>\
    \ adjacent_swap_distance(std::span<A, E> from,\n                             \
    \                                     std::span<B, F> to) {\n    if (from.size()\
    \ != to.size()) return std::nullopt;\n    std::map<std::remove_cv_t<A>, adjacent_swap_string_detail::Positions>\
    \ positions;\n    for (std::size_t i = 0; i < from.size(); ++i) positions[from[i]].indices.push_back(i);\n\
    \    return adjacent_swap_string_detail::solve(from.size(), [&](std::size_t i)\
    \ {\n        const auto p = positions.find(to[i]);\n        return p == positions.end()\
    \ ? nullptr : &p->second;\n    });\n}\n\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/InversionCount.hpp
  isVerificationFile: false
  path: daily/string/AdjacentSwapStringDistance.hpp
  requiredBy:
  - daily/algorithm/InversionOnlyAdjacentSwaps.hpp
  - daily/algorithm/FixedStrideSwapPlan.hpp
  - daily/string/ConstrainedAdjacentSwaps.hpp
  - tests/daily_adjacent_swap_string_distance.cpp
  - tests/daily_inversion_only_adjacent_swaps.cpp
  - tests/daily_fixed_stride_swap_plan.cpp
  - tests/daily_constrained_adjacent_swaps.cpp
  - tests/daily_palindrome_swap_composition.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/string/AdjacentSwapStringDistance.hpp
layout: document
title: "\u91CD\u8907\u8981\u7D20\u304C\u3042\u308B\u5217\u306E\u96A3\u63A5\u4EA4\u63DB\
  \u8DDD\u96E2"
---

## 問題

元の列と目標の列に対して、元の列を目標の列に変えるための隣接交換の最小回数と、目標の各要素に対応する元の添字を求める。

## API

- `eez::daily::adjacent_swap_distance(from,to)`：2つのバイト列または同じ整数型の `span` を渡す。文字の区別はバイト単位。長さまたは値ごとの出現回数が異なれば `nullopt`。
- `swaps` は最小回数。 `source_indices[j]` は、結果の第 $j$ 要素に対応する入力の0始まり添字。
- 同じ値の中では元の順序を保って割り当てる。2列とも空なら交換回数は0で、対応は空。同じ長さ $N$ に対して、最大交換回数の上界 $N(N-1)/2$ が `uint64_t` に収まらない場合は `length_error`。

~~~cpp
#include "daily/string/AdjacentSwapStringDistance.hpp"
#include <cassert>
int main() {
    const auto d = eez::daily::adjacent_swap_distance("baab", "abba");
    assert(d && d->swaps == 2);
    assert(d->source_indices[0] == 1);
}
~~~

## 計算量

長さ $N$ に対して時間 $O(N\log N)$、空間 $O(N)$。$N\le1$ は定数時間・空間。対応する元添字を並べ、その転倒数を求める。
