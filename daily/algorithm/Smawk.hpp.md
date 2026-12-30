---
data:
  _extendedDependsOn: []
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
  - icon: ':heavy_check_mark:'
    path: daily/convolution/ConvexKernelMin.hpp
    title: "\u975E\u7B49\u9593\u9694\u5EA7\u6A19\u3067\u306E\u51F8\u30AB\u30FC\u30CD\
      \u30EB\u6700\u5C0F\u5316\u3068 min-plus \u7573\u307F\u8FBC\u307F"
  - icon: ':warning:'
    path: daily/dp/CausalMongeDP.hpp
    title: "\u56E0\u679C\u9806\u5E8F\u4ED8\u304D Monge DP\uFF08\u78BA\u5B9A\u6E08\u307F\
      \ DP \u5024\u3067\u9077\u79FB\uFF09"
  - icon: ':heavy_check_mark:'
    path: daily/geometry/ConvexFarthest.hpp
    title: "\u72ED\u7FA9\u51F8\u591A\u89D2\u5F62\u306E\u5168\u9802\u70B9\u306E\u6700\
      \u9060\u70B9"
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
    path: tests/causal_monge_dp.cpp
    title: tests/causal_monge_dp.cpp
  - icon: ':warning:'
    path: tests/convex_kernel_min.cpp
    title: tests/convex_kernel_min.cpp
  - icon: ':warning:'
    path: tests/smawk_convex_farthest.cpp
    title: tests/smawk_convex_farthest.cpp
  - icon: ':warning:'
    path: verify/custom/causal_monge_dp.cpp
    title: verify/custom/causal_monge_dp.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-convolution/yosupo-min-plus-convolution-convex-arbitrary.test.cpp
    title: verify/verify-yosupo-convolution/yosupo-min-plus-convolution-convex-arbitrary.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-convolution/yosupo-min-plus-convolution-convex-convex.test.cpp
    title: verify/verify-yosupo-convolution/yosupo-min-plus-convolution-convex-convex.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-geometry/yosupo-all-furthest-neighbors.test.cpp
    title: verify/verify-yosupo-geometry/yosupo-all-furthest-neighbors.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/Smawk.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/Smawk.hpp
  bundledCode: "#line 2 \"daily/algorithm/Smawk.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/Smawk.hpp.html\n\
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
    \ namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/Smawk.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/Smawk.hpp.html\n#include\
    \ <algorithm>\n#include <cstddef>\n#include <numeric>\n#include <stdexcept>\n\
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
    \ namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/Smawk.hpp
  requiredBy:
  - fast/convolution/BoundedMonotoneMinPlus.hpp
  - benchmarks/bounded_monotone_value_dual.cpp
  - benchmarks/bounded_monotone_one_width.cpp
  - benchmarks/bounded_monotone_sparse_curvature.cpp
  - benchmarks/bounded_monotone_structures.cpp
  - benchmarks/bounded_monotone_min_plus.cpp
  - benchmarks/bounded_monotone_paper.cpp
  - benchmarks/bounded_monotone_marginal.cpp
  - benchmarks/bounded_monotone_periods.cpp
  - daily/dp/CausalMongeDP.hpp
  - daily/geometry/ConvexFarthest.hpp
  - daily/convolution/ConvexKernelMin.hpp
  - verify/custom/causal_monge_dp.cpp
  - tests/bounded_monotone_affine_periods.cpp
  - tests/bounded_monotone_low_runs.cpp
  - tests/convex_kernel_min.cpp
  - tests/bounded_monotone_value_dual.cpp
  - tests/bounded_monotone_affine_pieces.cpp
  - tests/bounded_monotone_sparse_curvature.cpp
  - tests/smawk_convex_farthest.cpp
  - tests/bounded_monotone_min_plus.cpp
  - tests/bounded_monotone_paper.cpp
  - tests/bounded_monotone_parity.cpp
  - tests/bounded_monotone_marginal.cpp
  - tests/bounded_monotone_packed_search.cpp
  - tests/causal_monge_dp.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-convolution/yosupo-min-plus-convolution-convex-convex.test.cpp
  - verify/verify-yosupo-convolution/yosupo-min-plus-convolution-convex-arbitrary.test.cpp
  - verify/verify-yosupo-geometry/yosupo-all-furthest-neighbors.test.cpp
documentation_of: daily/algorithm/Smawk.hpp
layout: document
title: "SMAWK \u306B\u3088\u308B\u5168\u5358\u8ABF\u884C\u5217\u306E\u884C\u6700\u9069\
  \u5316"
---

全単調な暗黙行列に対して、各行で最適値を取る最左の列を求める。行列の値は比較関数を通して参照し、実体化しない。

## API

`eez::daily::smawk(rows, cols, better)` は、各行に対する最適列を 0-index で順に返します。
`better(row, candidate, incumbent)` は candidate が incumbent より真に良いときだけ true を返します。
同率なら左の列を返すため、比較関数には同率の方向付けを追加しないでください。

行ごとの比較が狭義弱順序を与え、同じ入力には同じ結果を返すことに加え、任意の行 $i<j$ と列 $a<b$ に対し、
上の行 $i$ で右列 $b$ が左列 $a$ より真に良ければ、下の行 $j$ でも真に良いことが必要です。
行全体で最適列が単調なだけでは足りません。最小化では `a[row][candidate] < a[row][incumbent]` を渡します。
全単調性を検証する機能はない。ある種の矛盾は `std::logic_error` になるが、違反時に常に検出・正解する保証はない。

行が $0$ なら列数によらず空の結果を返し、比較関数は呼ばない。行があって列が $0$ なら `std::invalid_argument`。
行数 $R$、列数 $C$ に対し、比較回数・作業メモリは $O(R+C)$。再帰の深さは $O(\log R)$（$R=1$ は定数）。

```cpp
#include "daily/algorithm/Smawk.hpp"
#include <cassert>
#include <cstddef>
#include <vector>

int main() {
    const int a[3][4] = { {6, 5, 5, 1}, {0, 3, 3, 2}, {0, 1, 3, 4} };
    const auto best = eez::daily::smawk(3, 4, [&](std::size_t i, std::size_t p, std::size_t q) {
        return a[i][p] > a[i][q];
    });
    assert((best == std::vector<std::size_t>{0, 1, 3}));
}
```

## アルゴリズム

候補列を左から走査し、上の行で新しい列が真に優れたときは捨てられる列を取り除きます。
残った列で奇数行を再帰的に処理した後、左右の奇数行の最適列の間だけを偶数行で探索します。

参考：[Aggarwal et al., Geometric Applications of a Matrix-Searching Algorithm](https://hcsoso.github.io/teaching/topology-f21/papers/SMAWK.pdf)。
