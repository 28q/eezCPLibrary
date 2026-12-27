---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/algorithm/Smawk.hpp
    title: "SMAWK \u306B\u3088\u308B\u5168\u5358\u8ABF\u884C\u5217\u306E\u884C\u6700\
      \u9069\u5316"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: benchmarks/bounded_monotone_marginal.cpp
    title: benchmarks/bounded_monotone_marginal.cpp
  - icon: ':warning:'
    path: benchmarks/bounded_monotone_min_plus.cpp
    title: benchmarks/bounded_monotone_min_plus.cpp
  - icon: ':warning:'
    path: benchmarks/bounded_monotone_one_width.cpp
    title: benchmarks/bounded_monotone_one_width.cpp
  - icon: ':warning:'
    path: benchmarks/bounded_monotone_paper.cpp
    title: benchmarks/bounded_monotone_paper.cpp
  - icon: ':warning:'
    path: benchmarks/bounded_monotone_periods.cpp
    title: benchmarks/bounded_monotone_periods.cpp
  - icon: ':warning:'
    path: benchmarks/bounded_monotone_sparse_curvature.cpp
    title: benchmarks/bounded_monotone_sparse_curvature.cpp
  - icon: ':warning:'
    path: benchmarks/bounded_monotone_structures.cpp
    title: benchmarks/bounded_monotone_structures.cpp
  - icon: ':warning:'
    path: benchmarks/bounded_monotone_value_dual.cpp
    title: benchmarks/bounded_monotone_value_dual.cpp
  - icon: ':warning:'
    path: fast/convolution/BoundedMonotoneMinPlus.hpp
    title: "\u6709\u754C\u5358\u8ABF min-plus \u7573\u307F\u8FBC\u307F"
  - icon: ':warning:'
    path: tests/bounded_monotone_affine_periods.cpp
    title: tests/bounded_monotone_affine_periods.cpp
  - icon: ':warning:'
    path: tests/bounded_monotone_affine_pieces.cpp
    title: tests/bounded_monotone_affine_pieces.cpp
  - icon: ':warning:'
    path: tests/bounded_monotone_low_runs.cpp
    title: tests/bounded_monotone_low_runs.cpp
  - icon: ':warning:'
    path: tests/bounded_monotone_marginal.cpp
    title: tests/bounded_monotone_marginal.cpp
  - icon: ':warning:'
    path: tests/bounded_monotone_min_plus.cpp
    title: tests/bounded_monotone_min_plus.cpp
  - icon: ':warning:'
    path: tests/bounded_monotone_packed_search.cpp
    title: tests/bounded_monotone_packed_search.cpp
  - icon: ':warning:'
    path: tests/bounded_monotone_paper.cpp
    title: tests/bounded_monotone_paper.cpp
  - icon: ':warning:'
    path: tests/bounded_monotone_parity.cpp
    title: tests/bounded_monotone_parity.cpp
  - icon: ':warning:'
    path: tests/bounded_monotone_sparse_curvature.cpp
    title: tests/bounded_monotone_sparse_curvature.cpp
  - icon: ':warning:'
    path: tests/bounded_monotone_value_dual.cpp
    title: tests/bounded_monotone_value_dual.cpp
  - icon: ':warning:'
    path: tests/convex_kernel_min.cpp
    title: tests/convex_kernel_min.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-convolution/yosupo-min-plus-convolution-convex-arbitrary.test.cpp
    title: verify/verify-yosupo-convolution/yosupo-min-plus-convolution-convex-arbitrary.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-convolution/yosupo-min-plus-convolution-convex-convex.test.cpp
    title: verify/verify-yosupo-convolution/yosupo-min-plus-convolution-convex-convex.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/convolution/ConvexKernelMin.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/convolution/ConvexKernelMin.hpp
  bundledCode: "#line 2 \"daily/convolution/ConvexKernelMin.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/convolution/ConvexKernelMin.hpp.html\n\
    #line 2 \"daily/algorithm/Smawk.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/Smawk.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <numeric>\n#include <stdexcept>\n\
    #include <vector>\n\nnamespace eez::daily {\n\n// better(row, candidate, incumbent)\
    \ is strict; equal columns favor the earliest.\n// For i<j and a<b, better(i,b,a)\
    \ must imply better(j,b,a).\ntemplate<class Better>\nstd::vector<std::size_t>\
    \ smawk(std::size_t rows, std::size_t cols, Better better) {\n    using Size =\
    \ std::size_t;\n    using List = std::vector<Size>;\n    if (!rows) return {};\n\
    \    if (!cols) throw std::invalid_argument(\"SMAWK needs a column for every row\"\
    );\n    List ans(rows), row_ids(rows), col_ids(cols);\n    std::iota(row_ids.begin(),\
    \ row_ids.end(), Size(0));\n    std::iota(col_ids.begin(), col_ids.end(), Size(0));\n\
    \    const auto solve = [&](const auto& self, const List& rr, const List& cc)\
    \ -> void {\n        if (rr.empty()) return;\n        List keep, odd;\n      \
    \  keep.reserve(std::min(rr.size(), cc.size()));\n        for (Size c : cc) {\n\
    \            while (!keep.empty() && better(rr[keep.size() - 1], c, keep.back()))\
    \ keep.pop_back();\n            if (keep.size() < rr.size()) keep.push_back(c);\n\
    \        }\n        odd.reserve(rr.size() / 2);\n        for (Size i = 1; i <\
    \ rr.size(); i += 2) odd.push_back(rr[i]);\n        self(self, odd, keep);\n \
    \       Size l = 0;\n        for (Size i = 0; i < rr.size(); i += 2) {\n     \
    \       Size r = keep.size() - 1;\n            if (i + 1 < rr.size()) {\n    \
    \            r = l;\n                while (r < keep.size() && keep[r] != ans[rr[i\
    \ + 1]]) ++r;\n                if (r == keep.size()) throw std::logic_error(\"\
    inconsistent SMAWK comparator\");\n            }\n            Size best = l;\n\
    \            for (Size j = l + 1; j <= r; ++j) if (better(rr[i], keep[j], keep[best]))\
    \ best = j;\n            ans[rr[i]] = keep[best];\n            l = r;\n      \
    \  }\n    };\n    solve(solve, row_ids, col_ids);\n    return ans;\n}\n\n} //\
    \ namespace eez::daily\n#line 6 \"daily/convolution/ConvexKernelMin.hpp\"\n#include\
    \ <cstdint>\n#include <limits>\n#include <optional>\n#include <span>\n#line 12\
    \ \"daily/convolution/ConvexKernelMin.hpp\"\n\nnamespace eez::daily {\n\nstruct\
    \ ConvexKernelMinimum {\n    __int128_t value;\n    std::size_t source;\n    friend\
    \ bool operator==(const ConvexKernelMinimum&, const ConvexKernelMinimum&) = default;\n\
    };\n\nnamespace convex_kernel_detail {\nusing I = __int128_t;\nusing Size = std::size_t;\n\
    using Span = std::span<const std::int64_t>;\n\ninline void convex(Span kernel)\
    \ {\n    for (Size i = 2; i < kernel.size(); ++i)\n        if (I(kernel[i]) -\
    \ kernel[i - 1] < I(kernel[i - 1]) - kernel[i - 2])\n            throw std::invalid_argument(\"\
    convex kernel differences must be nondecreasing\");\n}\n\ntemplate<class Source,\
    \ class Target, class Output>\nvoid search(Span costs, Span kernel, Size rows,\
    \ I first, Source source, Target target, Output output) {\n    if (!rows || kernel.empty()\
    \ || costs.empty()) return;\n    const auto offset = [&](Size i, Size j) { return\
    \ I(target(i)) - I(source(j)) - first; };\n    const auto category = [&](I v)\
    \ {\n        if (v < 0) return 1;                   // Right of the valid interval.\n\
    \        return v < I(kernel.size()) ? 2 : 0;    // Valid, or left of that interval.\n\
    \    };\n    const auto value = [&](Size j, I v) { return I(costs[j]) + kernel[static_cast<Size>(v)];\
    \ };\n    const auto minima = smawk(rows, costs.size(), [&](Size row, Size a,\
    \ Size b) {\n        const I x = offset(row, a), y = offset(row, b);\n       \
    \ const int xa = category(x), ya = category(y);\n        if (xa != ya) return\
    \ xa > ya;\n        if (xa == 2) return value(a, x) < value(b, y);\n        //\
    \ A rightward preference among left-padding columns survives later rows.\n   \
    \     return xa == 0 && a > b;\n    });\n    for (Size row = 0; row < rows; ++row)\
    \ {\n        const Size j = minima[row];\n        const I x = offset(row, j);\n\
    \        if (category(x) == 2) output(row, ConvexKernelMinimum{value(j, x), j});\n\
    \    }\n}\n} // namespace convex_kernel_detail\n\ninline std::vector<std::optional<ConvexKernelMinimum>>\
    \ convex_kernel_min(\n    std::span<const std::int64_t> sources, std::span<const\
    \ std::int64_t> costs,\n    std::span<const std::int64_t> targets, std::span<const\
    \ std::int64_t> kernel,\n    std::int64_t first_offset) {\n    using namespace\
    \ convex_kernel_detail;\n    if (sources.size() != costs.size()) throw std::invalid_argument(\"\
    source and cost counts differ\");\n    if (!std::is_sorted(sources.begin(), sources.end())\
    \ ||\n        !std::is_sorted(targets.begin(), targets.end()))\n        throw\
    \ std::invalid_argument(\"convex kernel coordinates must be sorted\");\n    convex(kernel);\n\
    \    std::vector<std::optional<ConvexKernelMinimum>> result(targets.size());\n\
    \    search(costs, kernel, targets.size(), first_offset,\n           [&](Size\
    \ j) { return sources[j]; }, [&](Size i) { return targets[i]; },\n           [&](Size\
    \ i, ConvexKernelMinimum x) { result[i] = x; });\n    return result;\n}\n\ninline\
    \ std::vector<__int128_t> minplus_convex_arbitrary(\n    std::span<const std::int64_t>\
    \ convex_kernel, std::span<const std::int64_t> arbitrary) {\n    using namespace\
    \ convex_kernel_detail;\n    if (convex_kernel.empty() || arbitrary.empty()) return\
    \ {};\n    convex(convex_kernel);\n    if (convex_kernel.size() > std::numeric_limits<Size>::max()\
    \ - (arbitrary.size() - 1))\n        throw std::length_error(\"min-plus result\
    \ is too large\");\n    std::vector<I> result(convex_kernel.size() + (arbitrary.size()\
    \ - 1));\n    const auto coordinate = [](Size i) { return i; };\n    search(arbitrary,\
    \ convex_kernel, result.size(), 0, coordinate, coordinate,\n           [&](Size\
    \ i, ConvexKernelMinimum x) { result[i] = x.value; });\n    return result;\n}\n\
    \n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/convolution/ConvexKernelMin.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/convolution/ConvexKernelMin.hpp.html\n\
    #include \"../algorithm/Smawk.hpp\"\n#include <algorithm>\n#include <cstddef>\n\
    #include <cstdint>\n#include <limits>\n#include <optional>\n#include <span>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\n\nstruct ConvexKernelMinimum\
    \ {\n    __int128_t value;\n    std::size_t source;\n    friend bool operator==(const\
    \ ConvexKernelMinimum&, const ConvexKernelMinimum&) = default;\n};\n\nnamespace\
    \ convex_kernel_detail {\nusing I = __int128_t;\nusing Size = std::size_t;\nusing\
    \ Span = std::span<const std::int64_t>;\n\ninline void convex(Span kernel) {\n\
    \    for (Size i = 2; i < kernel.size(); ++i)\n        if (I(kernel[i]) - kernel[i\
    \ - 1] < I(kernel[i - 1]) - kernel[i - 2])\n            throw std::invalid_argument(\"\
    convex kernel differences must be nondecreasing\");\n}\n\ntemplate<class Source,\
    \ class Target, class Output>\nvoid search(Span costs, Span kernel, Size rows,\
    \ I first, Source source, Target target, Output output) {\n    if (!rows || kernel.empty()\
    \ || costs.empty()) return;\n    const auto offset = [&](Size i, Size j) { return\
    \ I(target(i)) - I(source(j)) - first; };\n    const auto category = [&](I v)\
    \ {\n        if (v < 0) return 1;                   // Right of the valid interval.\n\
    \        return v < I(kernel.size()) ? 2 : 0;    // Valid, or left of that interval.\n\
    \    };\n    const auto value = [&](Size j, I v) { return I(costs[j]) + kernel[static_cast<Size>(v)];\
    \ };\n    const auto minima = smawk(rows, costs.size(), [&](Size row, Size a,\
    \ Size b) {\n        const I x = offset(row, a), y = offset(row, b);\n       \
    \ const int xa = category(x), ya = category(y);\n        if (xa != ya) return\
    \ xa > ya;\n        if (xa == 2) return value(a, x) < value(b, y);\n        //\
    \ A rightward preference among left-padding columns survives later rows.\n   \
    \     return xa == 0 && a > b;\n    });\n    for (Size row = 0; row < rows; ++row)\
    \ {\n        const Size j = minima[row];\n        const I x = offset(row, j);\n\
    \        if (category(x) == 2) output(row, ConvexKernelMinimum{value(j, x), j});\n\
    \    }\n}\n} // namespace convex_kernel_detail\n\ninline std::vector<std::optional<ConvexKernelMinimum>>\
    \ convex_kernel_min(\n    std::span<const std::int64_t> sources, std::span<const\
    \ std::int64_t> costs,\n    std::span<const std::int64_t> targets, std::span<const\
    \ std::int64_t> kernel,\n    std::int64_t first_offset) {\n    using namespace\
    \ convex_kernel_detail;\n    if (sources.size() != costs.size()) throw std::invalid_argument(\"\
    source and cost counts differ\");\n    if (!std::is_sorted(sources.begin(), sources.end())\
    \ ||\n        !std::is_sorted(targets.begin(), targets.end()))\n        throw\
    \ std::invalid_argument(\"convex kernel coordinates must be sorted\");\n    convex(kernel);\n\
    \    std::vector<std::optional<ConvexKernelMinimum>> result(targets.size());\n\
    \    search(costs, kernel, targets.size(), first_offset,\n           [&](Size\
    \ j) { return sources[j]; }, [&](Size i) { return targets[i]; },\n           [&](Size\
    \ i, ConvexKernelMinimum x) { result[i] = x; });\n    return result;\n}\n\ninline\
    \ std::vector<__int128_t> minplus_convex_arbitrary(\n    std::span<const std::int64_t>\
    \ convex_kernel, std::span<const std::int64_t> arbitrary) {\n    using namespace\
    \ convex_kernel_detail;\n    if (convex_kernel.empty() || arbitrary.empty()) return\
    \ {};\n    convex(convex_kernel);\n    if (convex_kernel.size() > std::numeric_limits<Size>::max()\
    \ - (arbitrary.size() - 1))\n        throw std::length_error(\"min-plus result\
    \ is too large\");\n    std::vector<I> result(convex_kernel.size() + (arbitrary.size()\
    \ - 1));\n    const auto coordinate = [](Size i) { return i; };\n    search(arbitrary,\
    \ convex_kernel, result.size(), 0, coordinate, coordinate,\n           [&](Size\
    \ i, ConvexKernelMinimum x) { result[i] = x.value; });\n    return result;\n}\n\
    \n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/Smawk.hpp
  isVerificationFile: false
  path: daily/convolution/ConvexKernelMin.hpp
  requiredBy:
  - tests/bounded_monotone_packed_search.cpp
  - tests/convex_kernel_min.cpp
  - tests/bounded_monotone_low_runs.cpp
  - tests/bounded_monotone_min_plus.cpp
  - tests/bounded_monotone_affine_pieces.cpp
  - tests/bounded_monotone_sparse_curvature.cpp
  - tests/bounded_monotone_value_dual.cpp
  - tests/bounded_monotone_paper.cpp
  - tests/bounded_monotone_parity.cpp
  - tests/bounded_monotone_marginal.cpp
  - tests/bounded_monotone_affine_periods.cpp
  - fast/convolution/BoundedMonotoneMinPlus.hpp
  - benchmarks/bounded_monotone_periods.cpp
  - benchmarks/bounded_monotone_min_plus.cpp
  - benchmarks/bounded_monotone_structures.cpp
  - benchmarks/bounded_monotone_sparse_curvature.cpp
  - benchmarks/bounded_monotone_value_dual.cpp
  - benchmarks/bounded_monotone_paper.cpp
  - benchmarks/bounded_monotone_one_width.cpp
  - benchmarks/bounded_monotone_marginal.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-convolution/yosupo-min-plus-convolution-convex-convex.test.cpp
  - verify/verify-yosupo-convolution/yosupo-min-plus-convolution-convex-arbitrary.test.cpp
documentation_of: daily/convolution/ConvexKernelMin.hpp
layout: document
title: "\u975E\u7B49\u9593\u9694\u5EA7\u6A19\u3067\u306E\u51F8\u30AB\u30FC\u30CD\u30EB\
  \u6700\u5C0F\u5316\u3068 min-plus \u7573\u307F\u8FBC\u307F"
---

## 問題

凸な離散カーネル、コスト付きの点列、照会座標に対して、カーネルの値をコストに足したときの最小値を求める。
入力・照会の座標は等間隔でなくても使えます。

## API

`eez::daily` 名前空間にあります。

- `convex_kernel_min(sources, costs, targets, kernel, first_offset)`：
  各照会座標 y に対し、`costs[j] + kernel[y-sources[j]-first_offset]` の最小値を求めます。
  カーネルの添字が `[0,kernel.size())` の範囲外になる候補は使いません。
  `sources` と `targets` は昇順（重複可）、`costs` は `sources` と同じ長さです。
  照会座標の入力順に `optional<ConvexKernelMinimum>` を返す。点またはカーネルが空の場合を含め、候補なしなら `nullopt`、
  それ以外は `value` と同点なら最小の0始まりの入力添字 `source` を持ちます。
- `minplus_convex_arbitrary(a,b)`：添字を座標とし、
  各 k に対する `min(a[i]+b[j]) (i+j=k)` を値の列として返します。
  a は凸、b は任意です。どちらかが空なら凸性を検査せず空を返す。それ以外は長さ $|a|+|b|-1$。座標の配列は作らない。

入力値は符号付き64ビット整数です。差と和は符号付き128ビットで計算し、値もその型で返します。
カーネル a の隣接差分は非減少である必要があります。座標順・長さ・凸性の違反は
`std::invalid_argument` を送出します。GCC / Clang の128ビット整数拡張を使います。

```cpp
#include "daily/convolution/ConvexKernelMin.hpp"
#include <cassert>
#include <cstdint>
#include <vector>

int main() {
    using namespace eez::daily;
    const std::vector<std::int64_t> x{0, 3}, b{4, 1}, y{0, 4, 6}, a{2, 0, 2};
    const auto sparse = convex_kernel_min(x, b, y, a, 0);
    assert(sparse[0]->value == 6 && sparse[0]->source == 0);
    assert(sparse[1]->value == 1 && sparse[1]->source == 1 && !sparse[2]);
    const auto dense = minplus_convex_arbitrary(a, b);
    assert((dense == std::vector<__int128_t>{6, 3, 1, 3}));
}
```

## アルゴリズムと計算量

有効な4セルについて、凸性から「右の候補が上の行で真に良ければ、下の行でも真に良い」が成立します。
照会座標が増えると有効な列区間が右へ移ります。
その区間より左の無効列には「右ほど良い」、右の無効列には「すべて同率で左側の無効列より良い」
という順序を与えると、無効セルを含めてもこの含意が保たれます。
この暗黙行列に SMAWK を適用します。無効列が選ばれた行には候補がありません。

入力点数 s、照会点数 t、カーネル長 k に対し、時間 O(s+t+k)、追加メモリ O(s+t) です。
畳み込みの計算も2列の長さの和に対して線形です。

検証：[Convex and Arbitrary](https://judge.yosupo.jp/problem/min_plus_convolution_convex_arbitrary)、
[Convex and Convex](https://judge.yosupo.jp/problem/min_plus_convolution_convex_convex)。
非等間隔座標は別の全探索で検証します。
