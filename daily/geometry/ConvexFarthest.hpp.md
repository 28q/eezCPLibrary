---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/algorithm/Smawk.hpp
    title: "SMAWK \u306B\u3088\u308B\u5168\u5358\u8ABF\u884C\u5217\u306E\u884C\u6700\
      \u9069\u5316"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/smawk_convex_farthest.cpp
    title: tests/smawk_convex_farthest.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-geometry/yosupo-all-furthest-neighbors.test.cpp
    title: verify/verify-yosupo-geometry/yosupo-all-furthest-neighbors.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/geometry/ConvexFarthest.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/ConvexFarthest.hpp
  bundledCode: "#line 2 \"daily/geometry/ConvexFarthest.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/ConvexFarthest.hpp.html\n\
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
    \ namespace eez::daily\n#line 5 \"daily/geometry/ConvexFarthest.hpp\"\n#include\
    \ <cstdint>\n#include <limits>\n#include <span>\n#line 9 \"daily/geometry/ConvexFarthest.hpp\"\
    \n#include <utility>\n#line 11 \"daily/geometry/ConvexFarthest.hpp\"\n\nnamespace\
    \ eez::daily {\n\nstruct ConvexFarthestPoint { std::int64_t x, y; };\n\ninline\
    \ std::vector<std::size_t> convex_farthest_vertices(std::span<const ConvexFarthestPoint>\
    \ points) {\n    using Size = std::size_t;\n    using I = __int128_t;\n    using\
    \ U = __uint128_t;\n    const Size n = points.size();\n    if (n == 0) return\
    \ {};\n    if (n == 1) return {0};\n    if (n == 2) return {1, 0};\n    if (n\
    \ > std::numeric_limits<Size>::max() / 2 + 1)\n        throw std::length_error(\"\
    too many convex polygon vertices\");\n\n    // Two full 64-bit coordinate differences\
    \ can require 129 bits after squaring and adding.\n    const auto distance = [&](Size\
    \ i, Size j) {\n        const auto a = points[i], b = points[j < n ? j : j - n];\n\
    \        const I dx = I(a.x) - b.x, dy = I(a.y) - b.y;\n        const U x = dx\
    \ < 0 ? U(-dx) : U(dx), y = dy < 0 ? U(-dy) : U(dy);\n        const U xx = x *\
    \ x, total = xx + y * y;\n        return std::pair<bool, U>{total < xx, total};\n\
    \    };\n    auto ans = smawk(n, n + (n - 1), [&](Size i, Size a, Size b) {\n\
    \        const bool va = a > i && a - i < n, vb = b > i && b - i < n;\n      \
    \  if (va != vb) return va;\n        if (va) return distance(i, a) > distance(i,\
    \ b);\n        // Left padding decreases in later rows; right padding stays at\
    \ -1.\n        const I x = a <= i ? I(a) - I(i) : -1, y = b <= i ? I(b) - I(i)\
    \ : -1;\n        return x > y;\n    });\n    for (Size& j : ans) if (j >= n) j\
    \ -= n;\n    return ans;\n}\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/ConvexFarthest.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/geometry/ConvexFarthest.hpp.html\n\
    #include \"../algorithm/Smawk.hpp\"\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\nstruct ConvexFarthestPoint { std::int64_t\
    \ x, y; };\n\ninline std::vector<std::size_t> convex_farthest_vertices(std::span<const\
    \ ConvexFarthestPoint> points) {\n    using Size = std::size_t;\n    using I =\
    \ __int128_t;\n    using U = __uint128_t;\n    const Size n = points.size();\n\
    \    if (n == 0) return {};\n    if (n == 1) return {0};\n    if (n == 2) return\
    \ {1, 0};\n    if (n > std::numeric_limits<Size>::max() / 2 + 1)\n        throw\
    \ std::length_error(\"too many convex polygon vertices\");\n\n    // Two full\
    \ 64-bit coordinate differences can require 129 bits after squaring and adding.\n\
    \    const auto distance = [&](Size i, Size j) {\n        const auto a = points[i],\
    \ b = points[j < n ? j : j - n];\n        const I dx = I(a.x) - b.x, dy = I(a.y)\
    \ - b.y;\n        const U x = dx < 0 ? U(-dx) : U(dx), y = dy < 0 ? U(-dy) : U(dy);\n\
    \        const U xx = x * x, total = xx + y * y;\n        return std::pair<bool,\
    \ U>{total < xx, total};\n    };\n    auto ans = smawk(n, n + (n - 1), [&](Size\
    \ i, Size a, Size b) {\n        const bool va = a > i && a - i < n, vb = b > i\
    \ && b - i < n;\n        if (va != vb) return va;\n        if (va) return distance(i,\
    \ a) > distance(i, b);\n        // Left padding decreases in later rows; right\
    \ padding stays at -1.\n        const I x = a <= i ? I(a) - I(i) : -1, y = b <=\
    \ i ? I(b) - I(i) : -1;\n        return x > y;\n    });\n    for (Size& j : ans)\
    \ if (j >= n) j -= n;\n    return ans;\n}\n\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/Smawk.hpp
  isVerificationFile: false
  path: daily/geometry/ConvexFarthest.hpp
  requiredBy:
  - tests/smawk_convex_farthest.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-geometry/yosupo-all-furthest-neighbors.test.cpp
documentation_of: daily/geometry/ConvexFarthest.hpp
layout: document
title: "\u72ED\u7FA9\u51F8\u591A\u89D2\u5F62\u306E\u5168\u9802\u70B9\u306E\u6700\u9060\
  \u70B9"
---

巡回順の狭義凸多角形に対して、各頂点からユークリッド距離が最大の頂点の添字を求める。

## API

`eez::daily::convex_farthest_vertices(points)` は、各頂点の最遠頂点の0始まり添字を入力順の `std::vector<std::size_t>` で返す。距離は返さない。
`points` は `std::span<const ConvexFarthestPoint>` で、座標は符号付き64ビット整数です。
3点以上なら異なる頂点からなる狭義凸多角形を、時計回りまたは反時計回りに渡してください。
先頭を末尾に繰り返さず、辺上の途中の共線点を除く。凸性の検査・頂点の並べ替え・凸包の構築はしない。

同距離なら、照会頂点の直後から入力の巡回方向に進んで最初に出会う最遠点を返す。単純な「入力添字最小」ではない。
0点では空、1点では自分自身、2点では互いの添字を返します。
距離比較は浮動小数点を使わず、2座標の差の二乗和を129ビット相当で比較します。
GCC / Clang の128ビット整数拡張を使います。

```cpp
#include "daily/geometry/ConvexFarthest.hpp"
#include <cassert>
#include <cstddef>
#include <vector>

int main() {
    const std::vector<eez::daily::ConvexFarthestPoint> square{ {0, 0}, {2, 0}, {2, 2}, {0, 2} };
    assert((eez::daily::convex_farthest_vertices(square) == std::vector<std::size_t>{2, 3, 0, 1}));
}
```

## 計算量

時間・出力込み空間は $O(N)$。頂点列を添字上で2周分に広げ、行 i では `i < j < i+n` の列を
距離で比較します。有効範囲の左側に `j-i`、右側に −1 の補助値を置くと、全単調性を保ちます。
凸四角形で交差する対角線と辺を三角不等式で比較することが、距離の大小関係の根拠です。
実際の行列を作らず、`daily/algorithm/Smawk.hpp` で最大列を求めます。

検証：[All Furthest Neighbors of a Convex Polygon](https://judge.yosupo.jp/problem/all_furthest_neighbors)。
