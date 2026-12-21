---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/algorithm/Smawk.hpp
    title: "SMAWK \u306B\u3088\u308B\u5168\u5358\u8ABF\u884C\u5217\u306E\u884C\u6700\
      \u9069\u5316"
  - icon: ':heavy_check_mark:'
    path: daily/geometry/ConvexFarthest.hpp
    title: "\u72ED\u7FA9\u51F8\u591A\u89D2\u5F62\u306E\u5168\u9802\u70B9\u306E\u6700\
      \u9060\u70B9"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://judge.yosupo.jp/problem/all_furthest_neighbors
    links:
    - https://judge.yosupo.jp/problem/all_furthest_neighbors
  bundledCode: "#line 1 \"verify/verify-yosupo-geometry/yosupo-all-furthest-neighbors.test.cpp\"\
    \n#define PROBLEM \"https://judge.yosupo.jp/problem/all_furthest_neighbors\"\n\
    #line 2 \"daily/geometry/ConvexFarthest.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/ConvexFarthest.hpp.html\n\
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
    \ -= n;\n    return ans;\n}\n\n} // namespace eez::daily\n#line 3 \"verify/verify-yosupo-geometry/yosupo-all-furthest-neighbors.test.cpp\"\
    \n#include <iostream>\n#line 5 \"verify/verify-yosupo-geometry/yosupo-all-furthest-neighbors.test.cpp\"\
    \n\nint main() {\n    std::ios::sync_with_stdio(false);\n    std::cin.tie(nullptr);\n\
    \    int t;\n    if (!(std::cin >> t)) return 0;\n    while (t--) {\n        int\
    \ n;\n        std::cin >> n;\n        std::vector<eez::daily::ConvexFarthestPoint>\
    \ p(n);\n        for (auto& e : p) std::cin >> e.x >> e.y;\n        const auto\
    \ result = eez::daily::convex_farthest_vertices(p);\n        for (int i = 0; i\
    \ < n; ++i)\n            std::cout << result[i] << (i + 1 == n ? '\\n' : ' ');\n\
    \    }\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/all_furthest_neighbors\"\
    \n#include \"../../daily/geometry/ConvexFarthest.hpp\"\n#include <iostream>\n\
    #include <vector>\n\nint main() {\n    std::ios::sync_with_stdio(false);\n   \
    \ std::cin.tie(nullptr);\n    int t;\n    if (!(std::cin >> t)) return 0;\n  \
    \  while (t--) {\n        int n;\n        std::cin >> n;\n        std::vector<eez::daily::ConvexFarthestPoint>\
    \ p(n);\n        for (auto& e : p) std::cin >> e.x >> e.y;\n        const auto\
    \ result = eez::daily::convex_farthest_vertices(p);\n        for (int i = 0; i\
    \ < n; ++i)\n            std::cout << result[i] << (i + 1 == n ? '\\n' : ' ');\n\
    \    }\n}\n"
  dependsOn:
  - daily/geometry/ConvexFarthest.hpp
  - daily/algorithm/Smawk.hpp
  isVerificationFile: true
  path: verify/verify-yosupo-geometry/yosupo-all-furthest-neighbors.test.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/verify-yosupo-geometry/yosupo-all-furthest-neighbors.test.cpp
layout: document
redirect_from:
- /verify/verify/verify-yosupo-geometry/yosupo-all-furthest-neighbors.test.cpp
- /verify/verify/verify-yosupo-geometry/yosupo-all-furthest-neighbors.test.cpp.html
title: verify/verify-yosupo-geometry/yosupo-all-furthest-neighbors.test.cpp
---
