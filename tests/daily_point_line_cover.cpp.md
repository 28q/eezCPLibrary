---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/geometry/IntegerGeometry.hpp
    title: "\u6574\u6570\u70B9\u30FB\u7DDA\u5206\u306E\u4F4D\u7F6E\u95A2\u4FC2"
  - icon: ':warning:'
    path: daily/geometry/PointLineCover.hpp
    title: "\u5C11\u6570\u306E\u76F4\u7DDA\u306B\u3088\u308B\u70B9\u96C6\u5408\u306E\
      \u88AB\u8986"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/geometry/PointLineCover.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/PointLineCover.hpp.html\n\
    #line 2 \"daily/geometry/IntegerGeometry.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/IntegerGeometry.hpp.html\n\
    #include <algorithm>\n#include <compare>\n#include <cstdint>\n\nnamespace eez::daily\
    \ {\n\n// Each coordinate must lie in [-10^9, 10^9].\nstruct IntPoint {\n    std::int64_t\
    \ x, y;\n    friend auto operator<=>(const IntPoint&, const IntPoint&) = default;\n\
    };\n\nconstexpr std::int64_t cross(IntPoint a, IntPoint b, IntPoint c) {\n   \
    \ return (b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x);\n}\nconstexpr\
    \ int orientation(IntPoint a, IntPoint b, IntPoint c) {\n    auto v = cross(a,\
    \ b, c);\n    return (v > 0) - (v < 0);\n}\nconstexpr bool on_segment(IntPoint\
    \ a, IntPoint b, IntPoint p) {\n    return cross(a, b, p) == 0 && std::min(a,\
    \ b) <= p && p <= std::max(a, b);\n}\nconstexpr std::int64_t squared_distance(IntPoint\
    \ a, IntPoint b) {\n    auto x = a.x - b.x, y = a.y - b.y;\n    return x * x +\
    \ y * y;\n}\n\nenum class SegmentRelation { disjoint, touch, proper_cross, overlap\
    \ };\nconstexpr SegmentRelation segment_relation(IntPoint a, IntPoint b, IntPoint\
    \ c, IntPoint d) {\n    using R = SegmentRelation;\n    int x = orientation(a,\
    \ b, c), y = orientation(a, b, d);\n    int u = orientation(c, d, a), v = orientation(c,\
    \ d, b);\n    if (!(x || y || u || v)) {\n        auto lo = std::max(std::min(a,\
    \ b), std::min(c, d));\n        auto hi = std::min(std::max(a, b), std::max(c,\
    \ d));\n        return hi < lo ? R::disjoint : hi == lo ? R::touch : R::overlap;\n\
    \    }\n    if (x * y < 0 && u * v < 0) return R::proper_cross;\n    if (on_segment(a,\
    \ b, c) || on_segment(a, b, d) ||\n        on_segment(c, d, a) || on_segment(c,\
    \ d, b)) return R::touch;\n    return R::disjoint;\n}\n\n} // namespace eez::daily\n\
    #line 5 \"daily/geometry/PointLineCover.hpp\"\n#include <cstddef>\n#include <numeric>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\nstruct PointCoverLine {\n    std::size_t\
    \ first, second;\n    // Distinct IDs describe their supporting line. Identical\
    \ IDs describe y = points[first].y.\n};\n\n// Returns at most k lines covering\
    \ the input, or nullopt. Not a minimum-cardinality witness.\ninline std::optional<std::vector<PointCoverLine>>\n\
    point_line_cover(std::span<const IntPoint> points, std::size_t k) {\n    using\
    \ Id = std::size_t;\n    for (const auto p : points)\n        if (p.x < -1000000000LL\
    \ || p.x > 1000000000LL ||\n            p.y < -1000000000LL || p.y > 1000000000LL)\n\
    \            throw std::invalid_argument(\"point_line_cover coordinate outside\
    \ [-1e9,1e9]\");\n    if (points.empty()) return std::vector<PointCoverLine>{};\n\
    \    if (k == 0) return std::nullopt;\n    std::vector<Id> ids(points.size());\n\
    \    std::iota(ids.begin(), ids.end(), Id(0));\n    std::sort(ids.begin(), ids.end(),\
    \ [&](Id a, Id b) {\n        return points[a] != points[b] ? points[a] < points[b]\
    \ : a < b;\n    });\n    ids.erase(std::unique(ids.begin(), ids.end(), [&](Id\
    \ a, Id b) {\n        return points[a] == points[b];\n    }), ids.end());\n  \
    \  std::vector<PointCoverLine> out;\n    const auto dfs = [&](auto&& self, const\
    \ std::vector<Id>& rem, Id left) -> bool {\n        const Id m = rem.size();\n\
    \        if (m == 0) return true;\n        if (left == 0) return false;\n    \
    \    if (left >= m / 2 + m % 2) {\n            for (Id i = 0; i + 1 < m; i +=\
    \ 2)\n                out.push_back({rem[i], rem[i + 1]});\n            if (m\
    \ % 2) out.push_back({rem.back(), rem.back()});\n            return true;\n  \
    \      }\n        std::vector<Id> next;\n        next.reserve(m - 2);\n      \
    \  // At least two of these left+1 distinct positions share a line in any solution.\n\
    \        for (Id i = 0; i <= left; ++i) {\n            for (Id j = 0; j < i; ++j)\
    \ {\n                const Id a = rem[j], b = rem[i];\n                next.clear();\n\
    \                for (const Id c : rem)\n                    if (cross(points[a],\
    \ points[b], points[c]) != 0) next.push_back(c);\n                out.push_back({a,\
    \ b});\n                if (self(self, next, left - 1)) return true;\n       \
    \         out.pop_back();\n            }\n        }\n        return false;\n \
    \   };\n    if (!dfs(dfs, ids, k)) return std::nullopt;\n    return out;\n}\n\n\
    } // namespace eez::daily\n#line 2 \"tests/daily_point_line_cover.cpp\"\n#include\
    \ <cassert>\n#include <random>\n\nusing namespace eez::daily;\nusing Points =\
    \ std::vector<IntPoint>;\n\nstatic auto direction(IntPoint p, IntPoint q) {\n\
    \    auto dx = p.x - q.x, dy = p.y - q.y;\n    auto d = std::gcd(dx, dy);\n  \
    \  if (!d) return std::pair{dx, dy};\n    if (dx < 0 || (dx == 0 && dy < 0)) d\
    \ = -d;\n    return std::pair{dx / d, dy / d};\n}\n\nstatic bool lies(IntPoint\
    \ a, IntPoint b, IntPoint c) {\n    return a == b ? a.y == c.y : c == a || direction(a,\
    \ b) == direction(a, c);\n}\n\nstatic unsigned brute(const Points& p) {\n    const\
    \ unsigned n = p.size(), full = (1U << n) - 1;\n    std::vector<unsigned> masks;\n\
    \    for (unsigned i = 0; i < n; ++i)\n        for (unsigned j = 0; j <= i; ++j)\
    \ {\n            unsigned mask = 0;\n            for (unsigned c = 0; c < n; ++c)\n\
    \                if (lies(p[i], p[j], p[c])) mask |= 1U << c;\n            masks.push_back(mask);\n\
    \        }\n    std::vector<unsigned> dp(full + 1, n + 1);\n    dp[0] = 0;\n \
    \   for (unsigned have = 0; have < full; ++have)\n        for (unsigned add :\
    \ masks)\n            dp[have | add] = std::min(dp[have | add], dp[have] + 1);\n\
    \    return dp.back();\n}\n\nstatic void verify(const Points& p, std::size_t k,\
    \ bool feasible) {\n    const auto cover = point_line_cover(p, k);\n    assert(cover.has_value()\
    \ == feasible);\n    if (!cover) return;\n    assert(cover->size() <= k);\n  \
    \  for (const auto [a,b] : *cover) {\n        assert(a < p.size() && b < p.size());\n\
    \        if (a != b) assert(p[a] != p[b]);\n    }\n    for (const auto c : p)\n\
    \        assert(std::any_of(cover->begin(), cover->end(), [&](auto line) {\n \
    \           return lies(p[line.first], p[line.second], c);\n        }));\n}\n\n\
    int main() {\n    verify({ {0,0}, {0,1}, {1,1}, {1,-1}, {2,2} }, 2, true);\n \
    \   verify({ {0,0}, {1,0}, {2,1}, {1,1}, {2,3} }, 2, false);\n    for (unsigned\
    \ mask = 0; mask < (1U << 9); ++mask) {\n        Points p;\n        for (int i\
    \ = 0; i < 9; ++i)\n            if (mask & (1U << i)) p.push_back({i / 3, i %\
    \ 3});\n        const unsigned best = brute(p);\n        for (unsigned k = 0;\
    \ k <= 5; ++k) verify(p, k, k >= best);\n    }\n    std::mt19937 rng(430961);\n\
    \    for (int rep = 0; rep < 3300; ++rep) {\n        Points p;\n        const\
    \ int n = rng() % 11, num_lines = 1 + rng() % 4;\n        for (int i = 0; i <\
    \ n; ++i) {\n            const int x = int(rng() % 9) - 4, j = rng() % num_lines;\n\
    \            if (rep % 3 == 0) p.push_back({x, (j - 2) * x + j});\n          \
    \  else if (rep % 3 == 1) p.push_back({x, int(rng() % 9) - 4});\n            else\
    \ p.push_back({x * 250000000LL, (int(rng() % 9) - 4) * 250000000LL});\n      \
    \  }\n        const unsigned best = brute(p);\n        verify(p, best, true);\n\
    \        if (best) verify(p, best - 1, false);\n    }\n    const auto biggest\
    \ = std::size_t(-1);\n    verify({}, biggest, true);\n    verify({ {1,2}, {1,2},\
    \ {1,2} }, 0, false);\n    verify({ {1,2}, {1,2}, {1,2} }, biggest, true);\n \
    \   bool threw = false;\n    try { (void) point_line_cover(Points{ {0, -1000000001LL}\
    \ }, 0); }\n    catch (const std::invalid_argument&) { threw = true; }\n    assert(threw);\n\
    \n    Points stress;\n    for (int i = 0; i < 50000; ++i) {\n        stress.push_back({i,\
    \ 2 * i + 3});\n        stress.push_back({i, -5 * i - 1});\n    }\n    verify(stress,\
    \ 1, false);\n    verify(stress, 2, true);\n}\n"
  code: "#include \"../daily/geometry/PointLineCover.hpp\"\n#include <cassert>\n#include\
    \ <random>\n\nusing namespace eez::daily;\nusing Points = std::vector<IntPoint>;\n\
    \nstatic auto direction(IntPoint p, IntPoint q) {\n    auto dx = p.x - q.x, dy\
    \ = p.y - q.y;\n    auto d = std::gcd(dx, dy);\n    if (!d) return std::pair{dx,\
    \ dy};\n    if (dx < 0 || (dx == 0 && dy < 0)) d = -d;\n    return std::pair{dx\
    \ / d, dy / d};\n}\n\nstatic bool lies(IntPoint a, IntPoint b, IntPoint c) {\n\
    \    return a == b ? a.y == c.y : c == a || direction(a, b) == direction(a, c);\n\
    }\n\nstatic unsigned brute(const Points& p) {\n    const unsigned n = p.size(),\
    \ full = (1U << n) - 1;\n    std::vector<unsigned> masks;\n    for (unsigned i\
    \ = 0; i < n; ++i)\n        for (unsigned j = 0; j <= i; ++j) {\n            unsigned\
    \ mask = 0;\n            for (unsigned c = 0; c < n; ++c)\n                if\
    \ (lies(p[i], p[j], p[c])) mask |= 1U << c;\n            masks.push_back(mask);\n\
    \        }\n    std::vector<unsigned> dp(full + 1, n + 1);\n    dp[0] = 0;\n \
    \   for (unsigned have = 0; have < full; ++have)\n        for (unsigned add :\
    \ masks)\n            dp[have | add] = std::min(dp[have | add], dp[have] + 1);\n\
    \    return dp.back();\n}\n\nstatic void verify(const Points& p, std::size_t k,\
    \ bool feasible) {\n    const auto cover = point_line_cover(p, k);\n    assert(cover.has_value()\
    \ == feasible);\n    if (!cover) return;\n    assert(cover->size() <= k);\n  \
    \  for (const auto [a,b] : *cover) {\n        assert(a < p.size() && b < p.size());\n\
    \        if (a != b) assert(p[a] != p[b]);\n    }\n    for (const auto c : p)\n\
    \        assert(std::any_of(cover->begin(), cover->end(), [&](auto line) {\n \
    \           return lies(p[line.first], p[line.second], c);\n        }));\n}\n\n\
    int main() {\n    verify({ {0,0}, {0,1}, {1,1}, {1,-1}, {2,2} }, 2, true);\n \
    \   verify({ {0,0}, {1,0}, {2,1}, {1,1}, {2,3} }, 2, false);\n    for (unsigned\
    \ mask = 0; mask < (1U << 9); ++mask) {\n        Points p;\n        for (int i\
    \ = 0; i < 9; ++i)\n            if (mask & (1U << i)) p.push_back({i / 3, i %\
    \ 3});\n        const unsigned best = brute(p);\n        for (unsigned k = 0;\
    \ k <= 5; ++k) verify(p, k, k >= best);\n    }\n    std::mt19937 rng(430961);\n\
    \    for (int rep = 0; rep < 3300; ++rep) {\n        Points p;\n        const\
    \ int n = rng() % 11, num_lines = 1 + rng() % 4;\n        for (int i = 0; i <\
    \ n; ++i) {\n            const int x = int(rng() % 9) - 4, j = rng() % num_lines;\n\
    \            if (rep % 3 == 0) p.push_back({x, (j - 2) * x + j});\n          \
    \  else if (rep % 3 == 1) p.push_back({x, int(rng() % 9) - 4});\n            else\
    \ p.push_back({x * 250000000LL, (int(rng() % 9) - 4) * 250000000LL});\n      \
    \  }\n        const unsigned best = brute(p);\n        verify(p, best, true);\n\
    \        if (best) verify(p, best - 1, false);\n    }\n    const auto biggest\
    \ = std::size_t(-1);\n    verify({}, biggest, true);\n    verify({ {1,2}, {1,2},\
    \ {1,2} }, 0, false);\n    verify({ {1,2}, {1,2}, {1,2} }, biggest, true);\n \
    \   bool threw = false;\n    try { (void) point_line_cover(Points{ {0, -1000000001LL}\
    \ }, 0); }\n    catch (const std::invalid_argument&) { threw = true; }\n    assert(threw);\n\
    \n    Points stress;\n    for (int i = 0; i < 50000; ++i) {\n        stress.push_back({i,\
    \ 2 * i + 3});\n        stress.push_back({i, -5 * i - 1});\n    }\n    verify(stress,\
    \ 1, false);\n    verify(stress, 2, true);\n}\n"
  dependsOn:
  - daily/geometry/PointLineCover.hpp
  - daily/geometry/IntegerGeometry.hpp
  isVerificationFile: false
  path: tests/daily_point_line_cover.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_point_line_cover.cpp
layout: document
redirect_from:
- /library/tests/daily_point_line_cover.cpp
- /library/tests/daily_point_line_cover.cpp.html
title: tests/daily_point_line_cover.cpp
---
