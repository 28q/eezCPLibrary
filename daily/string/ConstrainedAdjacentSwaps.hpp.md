---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/InversionCount.hpp
    title: "\u8EE2\u5012\u6570\u3068\u5404\u4F4D\u7F6E\u306E\u5BC4\u4E0E"
  - icon: ':warning:'
    path: daily/string/AdjacentSwapStringDistance.hpp
    title: "\u91CD\u8907\u8981\u7D20\u304C\u3042\u308B\u5217\u306E\u96A3\u63A5\u4EA4\
      \u63DB\u8DDD\u96E2"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_constrained_adjacent_swaps.cpp
    title: tests/daily_constrained_adjacent_swaps.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/string/ConstrainedAdjacentSwaps.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/string/ConstrainedAdjacentSwaps.hpp
  bundledCode: "#line 2 \"daily/string/ConstrainedAdjacentSwaps.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/ConstrainedAdjacentSwaps.hpp.html\n\
    #line 2 \"daily/string/AdjacentSwapStringDistance.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/AdjacentSwapStringDistance.hpp.html\n\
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
    \ ? nullptr : &p->second;\n    });\n}\n\n} // namespace eez::daily\n#line 4 \"\
    daily/string/ConstrainedAdjacentSwaps.hpp\"\n#include <algorithm>\n#line 11 \"\
    daily/string/ConstrainedAdjacentSwaps.hpp\"\n\nnamespace eez::daily {\n\n// Each\
    \ listed pair is forbidden in both directions. Other distinct values may cross.\n\
    inline std::optional<AdjacentSwapStringDistance> constrained_adjacent_swaps(\n\
    \    std::span<const std::int64_t> source,std::span<const std::int64_t> target,\n\
    \    std::span<const std::pair<std::int64_t,std::int64_t>> forbidden) {\n    const\
    \ auto n=source.size();\n    auto plan=adjacent_swap_distance(source,target);\n\
    \    if (!plan || !n || forbidden.empty()) return plan;\n    std::vector<std::int64_t>\
    \ keys(source.begin(),source.end());\n    std::sort(keys.begin(),keys.end());\n\
    \    keys.erase(std::unique(keys.begin(),keys.end()),keys.end());\n    auto id=[&](std::int64_t\
    \ value) {\n        const auto it=std::lower_bound(keys.begin(),keys.end(),value);\n\
    \        return it==keys.end() || *it!=value?keys.size():std::size_t(it-keys.begin());\n\
    \    };\n    std::vector<std::vector<std::size_t>> blocked(keys.size());\n   \
    \ for (auto [x,y]:forbidden) {\n        const auto a=id(x),b=id(y);\n        if\
    \ (a==b || a==keys.size() || b==keys.size()) continue;\n        blocked[a].push_back(b);\
    \ blocked[b].push_back(a);\n    }\n    for (auto& a:blocked) {\n        std::sort(a.begin(),a.end());\n\
    \        a.erase(std::unique(a.begin(),a.end()),a.end());\n    }\n    std::vector<std::size_t>\
    \ target_position(n),largest(keys.size());\n    for (std::size_t i=0;i<n;++i)\
    \ target_position[plan->source_indices[i]]=i+1;\n    for (std::size_t i=0;i<n;++i)\
    \ {\n        const auto a=id(source[i]),p=target_position[i];\n        for (auto\
    \ b:blocked[a]) if (largest[b]>p) return std::nullopt;\n        largest[a]=std::max(largest[a],p);\n\
    \    }\n    return plan;\n}\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/ConstrainedAdjacentSwaps.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/ConstrainedAdjacentSwaps.hpp.html\n\
    #include \"AdjacentSwapStringDistance.hpp\"\n#include <algorithm>\n#include <cstddef>\n\
    #include <cstdint>\n#include <optional>\n#include <span>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\n// Each listed pair is forbidden\
    \ in both directions. Other distinct values may cross.\ninline std::optional<AdjacentSwapStringDistance>\
    \ constrained_adjacent_swaps(\n    std::span<const std::int64_t> source,std::span<const\
    \ std::int64_t> target,\n    std::span<const std::pair<std::int64_t,std::int64_t>>\
    \ forbidden) {\n    const auto n=source.size();\n    auto plan=adjacent_swap_distance(source,target);\n\
    \    if (!plan || !n || forbidden.empty()) return plan;\n    std::vector<std::int64_t>\
    \ keys(source.begin(),source.end());\n    std::sort(keys.begin(),keys.end());\n\
    \    keys.erase(std::unique(keys.begin(),keys.end()),keys.end());\n    auto id=[&](std::int64_t\
    \ value) {\n        const auto it=std::lower_bound(keys.begin(),keys.end(),value);\n\
    \        return it==keys.end() || *it!=value?keys.size():std::size_t(it-keys.begin());\n\
    \    };\n    std::vector<std::vector<std::size_t>> blocked(keys.size());\n   \
    \ for (auto [x,y]:forbidden) {\n        const auto a=id(x),b=id(y);\n        if\
    \ (a==b || a==keys.size() || b==keys.size()) continue;\n        blocked[a].push_back(b);\
    \ blocked[b].push_back(a);\n    }\n    for (auto& a:blocked) {\n        std::sort(a.begin(),a.end());\n\
    \        a.erase(std::unique(a.begin(),a.end()),a.end());\n    }\n    std::vector<std::size_t>\
    \ target_position(n),largest(keys.size());\n    for (std::size_t i=0;i<n;++i)\
    \ target_position[plan->source_indices[i]]=i+1;\n    for (std::size_t i=0;i<n;++i)\
    \ {\n        const auto a=id(source[i]),p=target_position[i];\n        for (auto\
    \ b:blocked[a]) if (largest[b]>p) return std::nullopt;\n        largest[a]=std::max(largest[a],p);\n\
    \    }\n    return plan;\n}\n\n} // namespace eez::daily\n"
  dependsOn:
  - daily/string/AdjacentSwapStringDistance.hpp
  - daily/algorithm/InversionCount.hpp
  isVerificationFile: false
  path: daily/string/ConstrainedAdjacentSwaps.hpp
  requiredBy:
  - tests/daily_constrained_adjacent_swaps.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/string/ConstrainedAdjacentSwaps.hpp
layout: document
title: "\u7981\u6B62\u7D44\u304C\u3042\u308B\u96A3\u63A5\u4EA4\u63DB\u306E\u6700\u5C0F\
  \u56DE\u6570"
---

## 問題

元の整数列と目標の整数列、隣接交換できない値の組に対して、変換が可能かを判定し、可能なら必要な最小交換回数と要素の対応を求める。

## API

- `constrained_adjacent_swaps(source,target,forbidden)`：符号付き64ビット整数の2列と禁止組を渡す。禁止組 $(a,b)$ は左右いずれの順序でも交換禁止。
- 変換不能なら `nullopt`。可能なら `swaps` と `source_indices` を返す。後者の第 $j$ 要素は目標の位置 $j$ に対応する入力位置。
- 同値同士の禁止、入力列にない値、同じ禁止組の重複は結果に影響しない。交換数の上界 $N(N-1)/2$ が符号なし64ビットに収まること。

~~~cpp
#include "daily/string/ConstrainedAdjacentSwaps.hpp"
#include <cassert>
int main() {
    const std::int64_t a[] = {1,2,3}, b[] = {2,1,3};
    const std::pair<std::int64_t,std::int64_t> bad[] = { {2,3} };
    const auto p=eez::daily::constrained_adjacent_swaps(a,b,bad);
    assert(p && p->swaps==1);
}
~~~

## 計算量

列長 $N$、指定禁止組数 $F$、値 $v$ に対する有効な相手数 $d(v)$ とする。
$N+F\ge2$ で時間 $O((N+F)\log(N+F)+\sum_i d(\mathrm{source}_i))$、追加領域 $O(N+F)$。$N+F\le1$ なら定数時間・領域。

同じ値の要素を元の順序のまま対応させる。この対応で順序が逆転した要素同士だけを隣接交換すれば最小回数で変換できる。逆転した組に交換禁止の値の組が含まれていれば、どの変換も不可能である。
