---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/geometry/CollinearTripleCount.hpp
    title: "\u540C\u4E00\u76F4\u7DDA\u4E0A\u306B\u3042\u308B\u4E09\u70B9\u7D44\u306E\
      \u6570"
  - icon: ':heavy_check_mark:'
    path: daily/geometry/IntegerGeometry.hpp
    title: "\u6574\u6570\u70B9\u30FB\u7DDA\u5206\u306E\u4F4D\u7F6E\u95A2\u4FC2"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/geometry/CollinearTripleCount.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/CollinearTripleCount.hpp.html\n\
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
    #line 5 \"daily/geometry/CollinearTripleCount.hpp\"\n#include <cstddef>\n#line\
    \ 7 \"daily/geometry/CollinearTripleCount.hpp\"\n#include <numeric>\n#include\
    \ <span>\n#include <stdexcept>\n#include <tuple>\n#include <vector>\n\nnamespace\
    \ eez::daily {\n\nstruct CollinearTripleCounts {\n    std::uint64_t collinear\
    \ = 0, noncollinear = 0;\n    std::vector<std::uint64_t> collinear_through;\n\n\
    \    std::uint64_t noncollinear_through(std::size_t i) const {\n        const\
    \ auto equal = collinear_through.at(i);\n        const auto n = std::uint64_t(collinear_through.size());\n\
    \        return n < 3 ? 0 : (n - 1) * (n - 2) / 2 - equal;\n    }\n};\n\ninline\
    \ CollinearTripleCounts collinear_triple_counts(std::span<const IntPoint> points)\
    \ {\n    using U = std::uint64_t;\n    using I = std::size_t;\n    const I n =\
    \ points.size();\n    if (n > 4800000) throw std::length_error(\"collinear triple\
    \ count needs at most 4800000 points\");\n    for (const auto p : points)\n  \
    \      if (p.x < -1000000000LL || p.x > 1000000000LL ||\n            p.y < -1000000000LL\
    \ || p.y > 1000000000LL)\n            throw std::invalid_argument(\"collinear\
    \ triple count coordinate outside [-1e9,1e9]\");\n    CollinearTripleCounts out;\n\
    \    out.collinear_through.resize(n);\n    if (n < 3) return out;\n\n    std::vector<I>\
    \ order(n);\n    std::iota(order.begin(), order.end(), I(0));\n    std::sort(order.begin(),\
    \ order.end(), [&](I a, I b) { return points[a] < points[b]; });\n    std::vector<I>\
    \ first{0};\n    for (I i = 1; i < n; ++i)\n        if (points[order[i-1]] !=\
    \ points[order[i]]) first.push_back(i);\n    first.push_back(n);\n\n    const\
    \ auto choose2 = [](U x) -> U { return x < 2 ? 0 : x * (x - 1) / 2; };\n    using\
    \ Entry = std::tuple<std::int64_t, std::int64_t, U>;\n    const I unique = first.size()\
    \ - 1;\n    std::vector<Entry> dirs;\n    dirs.reserve(unique - 1);\n    U quotient\
    \ = 0, remainder = 0;\n    for (I i = 0; i < unique; ++i) {\n        const U same\
    \ = first[i+1] - first[i];\n        const auto p = points[order[first[i]]];\n\
    \        dirs.clear();\n        for (I j = 0; j < unique; ++j) {\n           \
    \ if (i == j) continue;\n            const auto q = points[order[first[j]]];\n\
    \            const auto dx = q.x - p.x, dy = q.y - p.y;\n            auto g =\
    \ std::gcd(dx, dy);\n            if (dx < 0 || (dx == 0 && dy < 0)) g = -g;\n\
    \            dirs.emplace_back(dx/g, dy/g, first[j+1] - first[j]);\n        }\n\
    \        U through = choose2(same - 1) + (same - 1) * (n - same);\n        std::sort(dirs.begin(),\
    \ dirs.end());\n        for (I j = 0; j < dirs.size();) {\n            auto [x,y,weight]\
    \ = dirs[j++];\n            while (j < dirs.size() && std::get<0>(dirs[j]) ==\
    \ x && std::get<1>(dirs[j]) == y)\n                weight += std::get<2>(dirs[j++]);\n\
    \            through += choose2(weight);\n        }\n        for (I j = first[i];\
    \ j < first[i+1]; ++j) out.collinear_through[order[j]] = through;\n        //\
    \ Each triple has three pivot IDs; divide before aggregation to avoid overflow.\n\
    \        quotient += (through / 3) * same;\n        remainder += (through % 3)\
    \ * same;\n    }\n    out.collinear = quotient + remainder / 3;\n    U a = n,\
    \ b = n - 1, c = n - 2;\n    if (a % 2 == 0) a /= 2; else b /= 2;\n    if (a %\
    \ 3 == 0) a /= 3; else if (b % 3 == 0) b /= 3; else c /= 3;\n    out.noncollinear\
    \ = a * b * c - out.collinear;\n    return out;\n}\n\n} // namespace eez::daily\n\
    #line 2 \"tests/daily_collinear_triple_count.cpp\"\n#include <cassert>\n#include\
    \ <random>\n\nusing namespace eez::daily;\nusing Points = std::vector<IntPoint>;\n\
    \nstatic void verify(const Points& p) {\n    const auto r = collinear_triple_counts(p);\n\
    \    std::vector<std::uint64_t> flat(p.size()), proper(p.size());\n    std::uint64_t\
    \ c = 0, n = 0;\n    for (std::size_t i = 0; i < p.size(); ++i)\n        for (std::size_t\
    \ j = i+1; j < p.size(); ++j)\n            for (std::size_t k = j+1; k < p.size();\
    \ ++k) {\n                const auto a = p[i], b = p[j], d = p[k];\n         \
    \       const auto x = a.x*b.y + b.x*d.y + d.x*a.y;\n                const auto\
    \ y = b.x*a.y + d.x*b.y + a.x*d.y;\n                auto& rows = x == y ? flat\
    \ : proper;\n                ++rows[i];\n                ++rows[j];\n        \
    \        ++rows[k];\n                ++(x == y ? c : n);\n            }\n    assert(r.collinear\
    \ == c && r.noncollinear == n && r.collinear_through == flat);\n    for (std::size_t\
    \ i = 0; i < p.size(); ++i) assert(r.noncollinear_through(i) == proper[i]);\n\
    }\n\nint main() {\n    verify({});\n    verify({ {0,0} });\n    verify({ {1,0},\
    \ {2,0} });\n    verify({ {1000000000,1000000000}, {-1000000000,-1000000000},\
    \ {0,0},\n             {-1000000000,1000000000}, {1000000000,-1000000000}, {0,0}\
    \ });\n    bool caught = false;\n    try { (void) collinear_triple_counts(Points{\
    \ {1000000001,0} }); }\n    catch (const std::invalid_argument&) { caught = true;\
    \ }\n    assert(caught);\n\n    const Points sample1{ {0,1}, {1,3}, {1,1}, {-1,-1}\
    \ };\n    const Points sample2{ {224,433}, {987654321,987654321}, {2,0}, {6,4},\
    \ {314159265,358979323},\n        {0,0}, {-123456789,123456789}, {-1000000000,1000000000},\
    \ {124,233}, {9,-6},\n        {-4,0}, {9,5}, {-7,3}, {333333333,-333333333}, {-9,-1},\
    \ {7,-10}, {-1,5},\n        {324,633}, {1000000000,-1000000000}, {20,0} };\n \
    \   assert(collinear_triple_counts(sample1).noncollinear == 3);\n    assert(collinear_triple_counts(sample2).noncollinear\
    \ == 1124);\n    for (unsigned mask = 0; mask < (1U << 9); ++mask) {\n       \
    \ Points p;\n        for (int i = 0; i < 9; ++i)\n            if (mask & (1U <<\
    \ i)) p.push_back({i % 3, i / 3});\n        verify(p);\n    }\n    std::mt19937\
    \ rng(48224);\n    for (int t = 0; t < 4800; ++t) {\n        Points p(rng() %\
    \ 36);\n        for (auto& z : p) {\n            const auto x = int(rng() % 9)\
    \ - 4, y = int(rng() % 9) - 4;\n            if (t % 3 == 0) z = {x, x * y};\n\
    \            else if (t % 3 == 1) z = {x, y};\n            else z = {x * 250000000LL,\
    \ y * 250000000LL};\n        }\n        verify(p);\n    }\n    Points parabola;\n\
    \    for (int i = 0; i < 1000; ++i) parabola.push_back({i, i*i});\n    const auto\
    \ many = collinear_triple_counts(parabola);\n    assert(many.collinear == 0 &&\
    \ many.noncollinear == 1000ULL*999*998/6);\n    const Points duplicate(4800000,\
    \ {1,2});\n    const auto full = collinear_triple_counts(duplicate);\n    assert(full.collinear\
    \ == 18431988480001600000ULL && full.noncollinear == 0);\n    assert(full.collinear_through.front()\
    \ == 11519992800001ULL);\n    assert(full.collinear_through.back() == full.collinear_through.front());\n\
    }\n"
  code: "#include \"../daily/geometry/CollinearTripleCount.hpp\"\n#include <cassert>\n\
    #include <random>\n\nusing namespace eez::daily;\nusing Points = std::vector<IntPoint>;\n\
    \nstatic void verify(const Points& p) {\n    const auto r = collinear_triple_counts(p);\n\
    \    std::vector<std::uint64_t> flat(p.size()), proper(p.size());\n    std::uint64_t\
    \ c = 0, n = 0;\n    for (std::size_t i = 0; i < p.size(); ++i)\n        for (std::size_t\
    \ j = i+1; j < p.size(); ++j)\n            for (std::size_t k = j+1; k < p.size();\
    \ ++k) {\n                const auto a = p[i], b = p[j], d = p[k];\n         \
    \       const auto x = a.x*b.y + b.x*d.y + d.x*a.y;\n                const auto\
    \ y = b.x*a.y + d.x*b.y + a.x*d.y;\n                auto& rows = x == y ? flat\
    \ : proper;\n                ++rows[i];\n                ++rows[j];\n        \
    \        ++rows[k];\n                ++(x == y ? c : n);\n            }\n    assert(r.collinear\
    \ == c && r.noncollinear == n && r.collinear_through == flat);\n    for (std::size_t\
    \ i = 0; i < p.size(); ++i) assert(r.noncollinear_through(i) == proper[i]);\n\
    }\n\nint main() {\n    verify({});\n    verify({ {0,0} });\n    verify({ {1,0},\
    \ {2,0} });\n    verify({ {1000000000,1000000000}, {-1000000000,-1000000000},\
    \ {0,0},\n             {-1000000000,1000000000}, {1000000000,-1000000000}, {0,0}\
    \ });\n    bool caught = false;\n    try { (void) collinear_triple_counts(Points{\
    \ {1000000001,0} }); }\n    catch (const std::invalid_argument&) { caught = true;\
    \ }\n    assert(caught);\n\n    const Points sample1{ {0,1}, {1,3}, {1,1}, {-1,-1}\
    \ };\n    const Points sample2{ {224,433}, {987654321,987654321}, {2,0}, {6,4},\
    \ {314159265,358979323},\n        {0,0}, {-123456789,123456789}, {-1000000000,1000000000},\
    \ {124,233}, {9,-6},\n        {-4,0}, {9,5}, {-7,3}, {333333333,-333333333}, {-9,-1},\
    \ {7,-10}, {-1,5},\n        {324,633}, {1000000000,-1000000000}, {20,0} };\n \
    \   assert(collinear_triple_counts(sample1).noncollinear == 3);\n    assert(collinear_triple_counts(sample2).noncollinear\
    \ == 1124);\n    for (unsigned mask = 0; mask < (1U << 9); ++mask) {\n       \
    \ Points p;\n        for (int i = 0; i < 9; ++i)\n            if (mask & (1U <<\
    \ i)) p.push_back({i % 3, i / 3});\n        verify(p);\n    }\n    std::mt19937\
    \ rng(48224);\n    for (int t = 0; t < 4800; ++t) {\n        Points p(rng() %\
    \ 36);\n        for (auto& z : p) {\n            const auto x = int(rng() % 9)\
    \ - 4, y = int(rng() % 9) - 4;\n            if (t % 3 == 0) z = {x, x * y};\n\
    \            else if (t % 3 == 1) z = {x, y};\n            else z = {x * 250000000LL,\
    \ y * 250000000LL};\n        }\n        verify(p);\n    }\n    Points parabola;\n\
    \    for (int i = 0; i < 1000; ++i) parabola.push_back({i, i*i});\n    const auto\
    \ many = collinear_triple_counts(parabola);\n    assert(many.collinear == 0 &&\
    \ many.noncollinear == 1000ULL*999*998/6);\n    const Points duplicate(4800000,\
    \ {1,2});\n    const auto full = collinear_triple_counts(duplicate);\n    assert(full.collinear\
    \ == 18431988480001600000ULL && full.noncollinear == 0);\n    assert(full.collinear_through.front()\
    \ == 11519992800001ULL);\n    assert(full.collinear_through.back() == full.collinear_through.front());\n\
    }\n"
  dependsOn:
  - daily/geometry/CollinearTripleCount.hpp
  - daily/geometry/IntegerGeometry.hpp
  isVerificationFile: false
  path: tests/daily_collinear_triple_count.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_collinear_triple_count.cpp
layout: document
redirect_from:
- /library/tests/daily_collinear_triple_count.cpp
- /library/tests/daily_collinear_triple_count.cpp.html
title: tests/daily_collinear_triple_count.cpp
---
