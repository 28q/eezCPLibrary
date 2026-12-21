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
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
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
    \ namespace eez::daily\n#line 2 \"daily/geometry/ConvexFarthest.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/ConvexFarthest.hpp.html\n\
    #line 5 \"daily/geometry/ConvexFarthest.hpp\"\n#include <cstdint>\n#include <limits>\n\
    #include <span>\n#line 9 \"daily/geometry/ConvexFarthest.hpp\"\n#include <utility>\n\
    #line 11 \"daily/geometry/ConvexFarthest.hpp\"\n\nnamespace eez::daily {\n\nstruct\
    \ ConvexFarthestPoint { std::int64_t x, y; };\n\ninline std::vector<std::size_t>\
    \ convex_farthest_vertices(std::span<const ConvexFarthestPoint> points) {\n  \
    \  using Size = std::size_t;\n    using I = __int128_t;\n    using U = __uint128_t;\n\
    \    const Size n = points.size();\n    if (n == 0) return {};\n    if (n == 1)\
    \ return {0};\n    if (n == 2) return {1, 0};\n    if (n > std::numeric_limits<Size>::max()\
    \ / 2 + 1)\n        throw std::length_error(\"too many convex polygon vertices\"\
    );\n\n    // Two full 64-bit coordinate differences can require 129 bits after\
    \ squaring and adding.\n    const auto distance = [&](Size i, Size j) {\n    \
    \    const auto a = points[i], b = points[j < n ? j : j - n];\n        const I\
    \ dx = I(a.x) - b.x, dy = I(a.y) - b.y;\n        const U x = dx < 0 ? U(-dx) :\
    \ U(dx), y = dy < 0 ? U(-dy) : U(dy);\n        const U xx = x * x, total = xx\
    \ + y * y;\n        return std::pair<bool, U>{total < xx, total};\n    };\n  \
    \  auto ans = smawk(n, n + (n - 1), [&](Size i, Size a, Size b) {\n        const\
    \ bool va = a > i && a - i < n, vb = b > i && b - i < n;\n        if (va != vb)\
    \ return va;\n        if (va) return distance(i, a) > distance(i, b);\n      \
    \  // Left padding decreases in later rows; right padding stays at -1.\n     \
    \   const I x = a <= i ? I(a) - I(i) : -1, y = b <= i ? I(b) - I(i) : -1;\n  \
    \      return x > y;\n    });\n    for (Size& j : ans) if (j >= n) j -= n;\n \
    \   return ans;\n}\n\n} // namespace eez::daily\n#line 4 \"tests/smawk_convex_farthest.cpp\"\
    \n#include <array>\n#include <cassert>\n#line 8 \"tests/smawk_convex_farthest.cpp\"\
    \n#include <iostream>\n#line 10 \"tests/smawk_convex_farthest.cpp\"\n#include\
    \ <random>\n#line 13 \"tests/smawk_convex_farthest.cpp\"\n\nusing P = eez::daily::ConvexFarthestPoint;\n\
    using eez::daily::convex_farthest_vertices;\nusing eez::daily::smawk;\nusing I\
    \ = __int128_t;\nusing U = __uint128_t;\n\nstatic auto square_distance(P a, P\
    \ b) {\n    const auto absdiff = [](std::int64_t a, std::int64_t b) {\n      \
    \  const auto x = static_cast<std::uint64_t>(a) ^ (std::uint64_t(1) << 63);\n\
    \        const auto y = static_cast<std::uint64_t>(b) ^ (std::uint64_t(1) << 63);\n\
    \        return x < y ? y - x : x - y;\n    };\n    const U x = absdiff(a.x, b.x),\
    \ y = absdiff(a.y, b.y);\n    const U xx = x * x, yy = y * y;\n    std::array<std::uint64_t,\
    \ 5> limbs{};\n    std::uint64_t carry = 0;\n    for (unsigned k = 0; k < 4; ++k)\
    \ {\n        carry += std::uint32_t(xx >> (32*k));\n        carry += std::uint32_t(yy\
    \ >> (32*k));\n        limbs[4-k] = std::uint32_t(carry);\n        carry >>= 32;\n\
    \    }\n    limbs[0] = carry;\n    return limbs;\n}\n\nstatic I turn(P a, P b,\
    \ P c) {\n    return (I(b.x)-a.x)*(I(c.y)-a.y) - (I(b.y)-a.y)*(I(c.x)-a.x);\n\
    }\n\nstatic std::vector<P> hull(std::vector<P> p) {\n    std::sort(p.begin(),\
    \ p.end(), [](P a, P b) { return a.x != b.x ? a.x < b.x : a.y < b.y; });\n   \
    \ p.erase(std::unique(p.begin(), p.end(), [](P a, P b) { return a.x == b.x &&\
    \ a.y == b.y; }), p.end());\n    if (p.size() < 3) return p;\n    std::vector<P>\
    \ out;\n    const auto add = [&](P v, std::size_t from) {\n        while (out.size()\
    \ >= from + 2 && turn(out[out.size()-2], out.back(), v) <= 0) out.pop_back();\n\
    \        out.push_back(v);\n    };\n    for (P v : p) add(v, 0);\n    const auto\
    \ from = out.size() - 1;\n    for (std::size_t j = p.size() - 1; j-- > 0;) add(p[j],\
    \ from);\n    out.pop_back();\n    return out;\n}\n\nstatic std::size_t geometry_rows;\n\
    static void polygon(const std::vector<P>& p) {\n    const auto ans = convex_farthest_vertices(p);\n\
    \    assert(ans.size() == p.size());\n    for (std::size_t i = 0; i < p.size();\
    \ ++i) {\n        auto j = (i + 1) % p.size();\n        for (std::size_t off =\
    \ 2; off < p.size(); ++off) {\n            const auto k = (i + off) % p.size();\n\
    \            if (square_distance(p[i], p[k]) > square_distance(p[i], p[j])) j\
    \ = k;\n        }\n        assert(ans[i] == j);\n        ++geometry_rows;\n  \
    \  }\n}\n\nint main() {\n    std::mt19937 rng(853811);\n    std::size_t matrix_rows\
    \ = 0;\n    for (int t = 0; t < 1500; ++t) {\n        const std::size_t n = 1\
    \ + rng() % 80, m = 1 + rng() % 120;\n        std::vector<int> centers(n);\n \
    \       for (int& x : centers) x = rng() % (m * 2 + 2);\n        std::sort(centers.begin(),\
    \ centers.end());\n        const auto value = [&](std::size_t i, std::size_t j)\
    \ {\n            const int d = int(2*j) - centers[i];\n            return -d*d*int(1\
    \ + i % 11);\n        };\n        const auto better = [&](std::size_t i, std::size_t\
    \ j, std::size_t k) {\n            return value(i, j) > value(i, k);\n       \
    \ };\n        const auto got = smawk(n, m, better);\n        for (std::size_t\
    \ i = 0; i < n; ++i) {\n            std::size_t k = 0;\n            for (std::size_t\
    \ j = 1; j < m; ++j) if (better(i, j, k)) k = j;\n            assert(k == got[i]);\n\
    \            ++matrix_rows;\n        }\n    }\n    const int non_monge[2][2] =\
    \ {{0, 100}, {0, 1}};\n    assert((smawk(2, 2, [&](auto i, auto a, auto b) { return\
    \ non_monge[i][a] > non_monge[i][b]; }) ==\n            std::vector<std::size_t>{1,\
    \ 1}));\n    std::size_t comparisons = 0;\n    const auto ties = [&](auto, auto,\
    \ auto) { ++comparisons; return false; };\n    assert(smawk(0, 0, ties).empty());\n\
    \    assert(smawk(200000, 200001, ties) == std::vector<std::size_t>(200000));\n\
    \    assert(comparisons < 10 * 400001);\n    bool bad = false;\n    try { (void)smawk(1,\
    \ 0, ties); } catch (const std::invalid_argument&) { bad = true; }\n    assert(bad);\n\
    \n    constexpr auto L = std::numeric_limits<std::int64_t>::min();\n    constexpr\
    \ auto H = std::numeric_limits<std::int64_t>::max();\n    polygon({}); polygon({{L,\
    \ H}}); polygon({{L, L}, {H, H}});\n    polygon({{L, L}, {H, L}, {H, H}, {L, H}});\n\
    \    polygon({{L, H}, {H, H}, {H, L}, {L, L}});\n    for (int t = 0; t < 4700;\
    \ ++t) {\n        std::vector<P> points;\n        const unsigned n = 4 + rng()\
    \ % 60;\n        for (unsigned i = 0; i < n; ++i)\n            points.push_back({int(rng()\
    \ % 4097) - 2048, int(rng() % 4097) - 2048});\n        auto p = hull(points);\n\
    \        if (t % 2) std::reverse(p.begin(), p.end());\n        std::rotate(p.begin(),\
    \ p.begin() + rng() % p.size(), p.end());\n        if (t % 3 == 0)\n         \
    \   for (auto& e : p) {\n                e.x = static_cast<std::int64_t>(I(e.x)\
    \ * (I(1) << 52) - (e.x == 2048));\n                e.y = static_cast<std::int64_t>(I(e.y)\
    \ * (I(1) << 52) - (e.y == 2048));\n            }\n        polygon(p);\n    }\n\
    \    constexpr std::size_t n = 500000;\n    std::vector<P> p;\n    p.reserve(n);\n\
    \    for (std::int64_t i = 0; i < static_cast<std::int64_t>(n); ++i) p.push_back({i,\
    \ i*i});\n    const auto got = convex_farthest_vertices(p);\n    for (std::size_t\
    \ i = 0; i < n; ++i) {\n        // On this arc x and y both increase; distance\
    \ is monotone on each side of i.\n        const auto left = square_distance(p[i],\
    \ p.front()), right = square_distance(p[i], p.back());\n        if (left != right)\
    \ assert(got[i] == (left > right ? 0 : n-1));\n        else assert(got[i] == (i\
    \ + 1 == n ? 0 : n-1));\n    }\n    std::cout << matrix_rows << \" matrix rows\
    \ and \" << geometry_rows << \" polygon rows\\n\";\n}\n"
  code: "#include \"../daily/algorithm/Smawk.hpp\"\n#include \"../daily/geometry/ConvexFarthest.hpp\"\
    \n#include <algorithm>\n#include <array>\n#include <cassert>\n#include <cstddef>\n\
    #include <cstdint>\n#include <iostream>\n#include <limits>\n#include <random>\n\
    #include <stdexcept>\n#include <vector>\n\nusing P = eez::daily::ConvexFarthestPoint;\n\
    using eez::daily::convex_farthest_vertices;\nusing eez::daily::smawk;\nusing I\
    \ = __int128_t;\nusing U = __uint128_t;\n\nstatic auto square_distance(P a, P\
    \ b) {\n    const auto absdiff = [](std::int64_t a, std::int64_t b) {\n      \
    \  const auto x = static_cast<std::uint64_t>(a) ^ (std::uint64_t(1) << 63);\n\
    \        const auto y = static_cast<std::uint64_t>(b) ^ (std::uint64_t(1) << 63);\n\
    \        return x < y ? y - x : x - y;\n    };\n    const U x = absdiff(a.x, b.x),\
    \ y = absdiff(a.y, b.y);\n    const U xx = x * x, yy = y * y;\n    std::array<std::uint64_t,\
    \ 5> limbs{};\n    std::uint64_t carry = 0;\n    for (unsigned k = 0; k < 4; ++k)\
    \ {\n        carry += std::uint32_t(xx >> (32*k));\n        carry += std::uint32_t(yy\
    \ >> (32*k));\n        limbs[4-k] = std::uint32_t(carry);\n        carry >>= 32;\n\
    \    }\n    limbs[0] = carry;\n    return limbs;\n}\n\nstatic I turn(P a, P b,\
    \ P c) {\n    return (I(b.x)-a.x)*(I(c.y)-a.y) - (I(b.y)-a.y)*(I(c.x)-a.x);\n\
    }\n\nstatic std::vector<P> hull(std::vector<P> p) {\n    std::sort(p.begin(),\
    \ p.end(), [](P a, P b) { return a.x != b.x ? a.x < b.x : a.y < b.y; });\n   \
    \ p.erase(std::unique(p.begin(), p.end(), [](P a, P b) { return a.x == b.x &&\
    \ a.y == b.y; }), p.end());\n    if (p.size() < 3) return p;\n    std::vector<P>\
    \ out;\n    const auto add = [&](P v, std::size_t from) {\n        while (out.size()\
    \ >= from + 2 && turn(out[out.size()-2], out.back(), v) <= 0) out.pop_back();\n\
    \        out.push_back(v);\n    };\n    for (P v : p) add(v, 0);\n    const auto\
    \ from = out.size() - 1;\n    for (std::size_t j = p.size() - 1; j-- > 0;) add(p[j],\
    \ from);\n    out.pop_back();\n    return out;\n}\n\nstatic std::size_t geometry_rows;\n\
    static void polygon(const std::vector<P>& p) {\n    const auto ans = convex_farthest_vertices(p);\n\
    \    assert(ans.size() == p.size());\n    for (std::size_t i = 0; i < p.size();\
    \ ++i) {\n        auto j = (i + 1) % p.size();\n        for (std::size_t off =\
    \ 2; off < p.size(); ++off) {\n            const auto k = (i + off) % p.size();\n\
    \            if (square_distance(p[i], p[k]) > square_distance(p[i], p[j])) j\
    \ = k;\n        }\n        assert(ans[i] == j);\n        ++geometry_rows;\n  \
    \  }\n}\n\nint main() {\n    std::mt19937 rng(853811);\n    std::size_t matrix_rows\
    \ = 0;\n    for (int t = 0; t < 1500; ++t) {\n        const std::size_t n = 1\
    \ + rng() % 80, m = 1 + rng() % 120;\n        std::vector<int> centers(n);\n \
    \       for (int& x : centers) x = rng() % (m * 2 + 2);\n        std::sort(centers.begin(),\
    \ centers.end());\n        const auto value = [&](std::size_t i, std::size_t j)\
    \ {\n            const int d = int(2*j) - centers[i];\n            return -d*d*int(1\
    \ + i % 11);\n        };\n        const auto better = [&](std::size_t i, std::size_t\
    \ j, std::size_t k) {\n            return value(i, j) > value(i, k);\n       \
    \ };\n        const auto got = smawk(n, m, better);\n        for (std::size_t\
    \ i = 0; i < n; ++i) {\n            std::size_t k = 0;\n            for (std::size_t\
    \ j = 1; j < m; ++j) if (better(i, j, k)) k = j;\n            assert(k == got[i]);\n\
    \            ++matrix_rows;\n        }\n    }\n    const int non_monge[2][2] =\
    \ {{0, 100}, {0, 1}};\n    assert((smawk(2, 2, [&](auto i, auto a, auto b) { return\
    \ non_monge[i][a] > non_monge[i][b]; }) ==\n            std::vector<std::size_t>{1,\
    \ 1}));\n    std::size_t comparisons = 0;\n    const auto ties = [&](auto, auto,\
    \ auto) { ++comparisons; return false; };\n    assert(smawk(0, 0, ties).empty());\n\
    \    assert(smawk(200000, 200001, ties) == std::vector<std::size_t>(200000));\n\
    \    assert(comparisons < 10 * 400001);\n    bool bad = false;\n    try { (void)smawk(1,\
    \ 0, ties); } catch (const std::invalid_argument&) { bad = true; }\n    assert(bad);\n\
    \n    constexpr auto L = std::numeric_limits<std::int64_t>::min();\n    constexpr\
    \ auto H = std::numeric_limits<std::int64_t>::max();\n    polygon({}); polygon({{L,\
    \ H}}); polygon({{L, L}, {H, H}});\n    polygon({{L, L}, {H, L}, {H, H}, {L, H}});\n\
    \    polygon({{L, H}, {H, H}, {H, L}, {L, L}});\n    for (int t = 0; t < 4700;\
    \ ++t) {\n        std::vector<P> points;\n        const unsigned n = 4 + rng()\
    \ % 60;\n        for (unsigned i = 0; i < n; ++i)\n            points.push_back({int(rng()\
    \ % 4097) - 2048, int(rng() % 4097) - 2048});\n        auto p = hull(points);\n\
    \        if (t % 2) std::reverse(p.begin(), p.end());\n        std::rotate(p.begin(),\
    \ p.begin() + rng() % p.size(), p.end());\n        if (t % 3 == 0)\n         \
    \   for (auto& e : p) {\n                e.x = static_cast<std::int64_t>(I(e.x)\
    \ * (I(1) << 52) - (e.x == 2048));\n                e.y = static_cast<std::int64_t>(I(e.y)\
    \ * (I(1) << 52) - (e.y == 2048));\n            }\n        polygon(p);\n    }\n\
    \    constexpr std::size_t n = 500000;\n    std::vector<P> p;\n    p.reserve(n);\n\
    \    for (std::int64_t i = 0; i < static_cast<std::int64_t>(n); ++i) p.push_back({i,\
    \ i*i});\n    const auto got = convex_farthest_vertices(p);\n    for (std::size_t\
    \ i = 0; i < n; ++i) {\n        // On this arc x and y both increase; distance\
    \ is monotone on each side of i.\n        const auto left = square_distance(p[i],\
    \ p.front()), right = square_distance(p[i], p.back());\n        if (left != right)\
    \ assert(got[i] == (left > right ? 0 : n-1));\n        else assert(got[i] == (i\
    \ + 1 == n ? 0 : n-1));\n    }\n    std::cout << matrix_rows << \" matrix rows\
    \ and \" << geometry_rows << \" polygon rows\\n\";\n}\n"
  dependsOn:
  - daily/algorithm/Smawk.hpp
  - daily/geometry/ConvexFarthest.hpp
  isVerificationFile: false
  path: tests/smawk_convex_farthest.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/smawk_convex_farthest.cpp
layout: document
redirect_from:
- /library/tests/smawk_convex_farthest.cpp
- /library/tests/smawk_convex_farthest.cpp.html
title: tests/smawk_convex_farthest.cpp
---
