---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/geometry/ArgumentSort.hpp
    title: "\u6574\u6570\u70B9\u306E\u504F\u89D2\u30BD\u30FC\u30C8"
  - icon: ':heavy_check_mark:'
    path: daily/geometry/IntegerGeometry.hpp
    title: "\u6574\u6570\u70B9\u30FB\u7DDA\u5206\u306E\u4F4D\u7F6E\u95A2\u4FC2"
  - icon: ':warning:'
    path: daily/geometry/TrianglePointContainmentCounts.hpp
    title: "\u6307\u5B9A\u70B9\u3092\u542B\u3080\u4E09\u89D2\u5F62\u306E\u5185\u5916\
      \u30FB\u5883\u754C\u5225\u6570\u3048\u4E0A\u3052"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/geometry/TrianglePointContainmentCounts.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/daily/geometry/TrianglePointContainmentCounts.hpp.html\n\
    #line 2 \"daily/geometry/ArgumentSort.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/ArgumentSort.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\n// Integer x,y in [-2e9,2e9]. Angle in (-pi,pi], and the origin has angle\
    \ zero.\nstruct ArgumentLess {\n    template<class Point>\n    constexpr bool\
    \ operator()(const Point& a, const Point& b) const {\n        auto sector = [](const\
    \ auto& p) {\n            if (p.y < 0) return 0;\n            if (p.y > 0) return\
    \ 2;\n            return p.x < 0 ? 3 : 1;\n        };\n        const int x = sector(a),\
    \ y = sector(b);\n        if (x != y) return x < y;\n        return std::int64_t(a.x)\
    \ * std::int64_t(b.y) > std::int64_t(a.y) * std::int64_t(b.x);\n    }\n};\n\n\
    template<class Point>\nvoid sort_by_argument(std::vector<Point>& p) {\n    std::stable_sort(p.begin(),\
    \ p.end(), ArgumentLess{});\n}\n\n} // namespace eez::daily\n#line 2 \"daily/geometry/IntegerGeometry.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/geometry/IntegerGeometry.hpp.html\n\
    #line 4 \"daily/geometry/IntegerGeometry.hpp\"\n#include <compare>\n#line 6 \"\
    daily/geometry/IntegerGeometry.hpp\"\n\nnamespace eez::daily {\n\n// Each coordinate\
    \ must lie in [-10^9, 10^9].\nstruct IntPoint {\n    std::int64_t x, y;\n    friend\
    \ auto operator<=>(const IntPoint&, const IntPoint&) = default;\n};\n\nconstexpr\
    \ std::int64_t cross(IntPoint a, IntPoint b, IntPoint c) {\n    return (b.x -\
    \ a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x);\n}\nconstexpr int orientation(IntPoint\
    \ a, IntPoint b, IntPoint c) {\n    auto v = cross(a, b, c);\n    return (v >\
    \ 0) - (v < 0);\n}\nconstexpr bool on_segment(IntPoint a, IntPoint b, IntPoint\
    \ p) {\n    return cross(a, b, p) == 0 && std::min(a, b) <= p && p <= std::max(a,\
    \ b);\n}\nconstexpr std::int64_t squared_distance(IntPoint a, IntPoint b) {\n\
    \    auto x = a.x - b.x, y = a.y - b.y;\n    return x * x + y * y;\n}\n\nenum\
    \ class SegmentRelation { disjoint, touch, proper_cross, overlap };\nconstexpr\
    \ SegmentRelation segment_relation(IntPoint a, IntPoint b, IntPoint c, IntPoint\
    \ d) {\n    using R = SegmentRelation;\n    int x = orientation(a, b, c), y =\
    \ orientation(a, b, d);\n    int u = orientation(c, d, a), v = orientation(c,\
    \ d, b);\n    if (!(x || y || u || v)) {\n        auto lo = std::max(std::min(a,\
    \ b), std::min(c, d));\n        auto hi = std::min(std::max(a, b), std::max(c,\
    \ d));\n        return hi < lo ? R::disjoint : hi == lo ? R::touch : R::overlap;\n\
    \    }\n    if (x * y < 0 && u * v < 0) return R::proper_cross;\n    if (on_segment(a,\
    \ b, c) || on_segment(a, b, d) ||\n        on_segment(c, d, a) || on_segment(c,\
    \ d, b)) return R::touch;\n    return R::disjoint;\n}\n\n} // namespace eez::daily\n\
    #line 6 \"daily/geometry/TrianglePointContainmentCounts.hpp\"\n#include <cstddef>\n\
    #line 8 \"daily/geometry/TrianglePointContainmentCounts.hpp\"\n#include <numeric>\n\
    #include <span>\n#include <stdexcept>\n#line 12 \"daily/geometry/TrianglePointContainmentCounts.hpp\"\
    \n\nnamespace eez::daily {\n\nstruct TrianglePointContainmentCounts {\n    std::uint64_t\
    \ interior, boundary, outside;\n};\n\ninline TrianglePointContainmentCounts\n\
    triangle_point_containment_counts(std::span<const IntPoint> points, IntPoint q)\
    \ {\n    using U = std::uint64_t;\n    using I = std::size_t;\n    if (points.size()\
    \ > 4800000)\n        throw std::length_error(\"triangle point containment count\
    \ needs at most 4800000 points\");\n    const auto validate = [](IntPoint p) {\n\
    \        constexpr auto b = 1000000000LL;\n        if (p.x < -b || p.x > b ||\
    \ p.y < -b || p.y > b)\n            throw std::invalid_argument(\"triangle point\
    \ containment coordinate outside [-1e9,1e9]\");\n    };\n    validate(q);\n  \
    \  std::vector<IntPoint> dirs;\n    dirs.reserve(points.size());\n    for (auto\
    \ p : points) {\n        validate(p);\n        p.x -= q.x;\n        p.y -= q.y;\n\
    \        const auto g = std::gcd(p.x,p.y);\n        if (g) dirs.push_back({p.x/g,p.y/g});\n\
    \    }\n    const auto choose3 = [](U n) -> U {\n        if (n < 3) return 0;\n\
    \        U a = n, b = n - 1, c = n - 2;\n        if (a % 2 == 0) a /= 2; else\
    \ b /= 2;\n        if (a % 3 == 0) a /= 3; else if (b % 3 == 0) b /= 3; else c\
    \ /= 3;\n        return a * b * c;\n    };\n    std::sort(dirs.begin(), dirs.end(),\
    \ ArgumentLess{});\n    struct Group { IntPoint direction; U count; };\n    std::vector<Group>\
    \ groups;\n    for (const auto v : dirs) {\n        if (groups.empty() || groups.back().direction\
    \ != v) groups.push_back({v, 1});\n        else ++groups.back().count;\n    }\n\
    \    const I m = groups.size();\n    const auto opposite = [&](I i, I j) {\n \
    \       const auto a = groups[i].direction, b = groups[j].direction;\n       \
    \ return a.x == -b.x && a.y == -b.y;\n    };\n\n    const auto semicircle_triples\
    \ = [&](bool closed) {\n        U sum = 0, answer = 0;\n        I r = 0;\n   \
    \     for (I i = 0; i < m; ++i) {\n            while (r < i + m) {\n         \
    \       const auto a = groups[i].direction, b = groups[r % m].direction;\n   \
    \             const bool forward = a.x * b.y > a.y * b.x;\n                if\
    \ (r != i && !forward && !(closed && opposite(i,r % m))) break;\n            \
    \    sum += groups[r++ % m].count;\n            }\n            const U start =\
    \ groups[i].count;\n            U ways = choose3(sum) - choose3(sum - start);\n\
    \            const I last = (r - 1) % m;\n            if (closed && i > last &&\
    \ opposite(i,last)) {\n                // A triple using only these two antipodal\
    \ rays has two valid starts.\n                // Remove it from one window before\
    \ adding, keeping the total in uint64_t.\n                const U end = groups[last].count;\n\
    \                ways -= choose3(start + end) - choose3(start) - choose3(end);\n\
    \            }\n            answer += ways;\n            sum -= start;\n     \
    \   }\n        return answer;\n    };\n\n    const U interior = choose3(dirs.size())\
    \ - semicircle_triples(true);\n    const U outside = semicircle_triples(false);\n\
    \    return {interior, choose3(points.size()) - interior - outside, outside};\n\
    }\n\n} // namespace eez::daily\n#line 2 \"tests/daily_triangle_point_containment_counts.cpp\"\
    \n#include <cassert>\n#include <random>\n\nusing namespace eez::daily;\nusing\
    \ Points = std::vector<IntPoint>;\n\nstatic int turn(IntPoint a, IntPoint b, IntPoint\
    \ c) {\n    const auto x = a.x*b.y+b.x*c.y+c.x*a.y;\n    const auto y = b.x*a.y+c.x*b.y+a.x*c.y;\n\
    \    return (x>y)-(x<y);\n}\n\nstatic int classify(IntPoint a, IntPoint b, IntPoint\
    \ c, IntPoint q) {\n    const int s = turn(a,b,c), x = turn(a,b,q), y = turn(b,c,q),\
    \ z = turn(c,a,q);\n    if (!s) {\n        const bool fits = !x && !y && !z\n\
    \            && std::min({a.x,b.x,c.x}) <= q.x && q.x <= std::max({a.x,b.x,c.x})\n\
    \            && std::min({a.y,b.y,c.y}) <= q.y && q.y <= std::max({a.y,b.y,c.y});\n\
    \        return fits ? 1 : 2;\n    }\n    if (s*x < 0 || s*y < 0 || s*z < 0) return\
    \ 2;\n    return x && y && z ? 0 : 1;\n}\n\nstatic void verify(const Points& p,\
    \ IntPoint q) {\n    std::uint64_t count[]{0,0,0};\n    for (std::size_t i=0;\
    \ i<p.size(); ++i)\n        for (std::size_t j=i+1; j<p.size(); ++j)\n       \
    \     for (std::size_t k=j+1; k<p.size(); ++k)\n                ++count[classify(p[i],p[j],p[k],q)];\n\
    \    const auto got = triangle_point_containment_counts(p,q);\n    assert(got.interior\
    \ == count[0] && got.boundary == count[1] && got.outside == count[2]);\n}\n\n\
    int main() {\n    verify({}, {0,0});\n    verify({ {1,2}, {1,2}, {1,2} }, {1,2});\n\
    \    verify({ {1,2}, {1,2}, {1,2} }, {10,20});\n    verify({ {1,0}, {2,0}, {-1,0},\
    \ {-2,0}, {0,0} }, {0,0});\n    verify({ {1000000000,1000000000}, {-1000000000,-1000000000},\
    \ {0,0},\n             {-1000000000,1000000000}, {1000000000,-1000000000}, {0,0}\
    \ }, {1000000000,-1000000000});\n    for (unsigned mask = 0; mask < (1U<<9); ++mask)\
    \ {\n        Points p;\n        for (int i = 0; i < 9; ++i)\n            if (mask\
    \ & (1U<<i)) p.push_back({i/3-1,i%3-1});\n        for (int x=-2; x<=2; ++x)\n\
    \            for (int y=-2; y<=2; ++y) verify(p,{x,y});\n    }\n    std::mt19937\
    \ rng(500947);\n    for (int t = 0; t < 7000; ++t) {\n        Points p(rng()%31);\n\
    \        const auto xy = [&]() { return int(rng()%9)-4; };\n        const auto\
    \ warp = [&](int x,int y) -> IntPoint {\n            if (t%5==0) return {x * 250000000LL,\
    \ y * 250000000LL};\n            if (t%5==1) return {x, x*y};\n            if\
    \ (t%5==2) return {x, 3*x};\n            return {x, y};\n        };\n        for\
    \ (auto& z : p) z = warp(xy(),xy());\n        verify(p, t%2 ? IntPoint{0,0} :\
    \ warp(xy(),xy()));\n    }\n    bool caught = false;\n    try { (void) triangle_point_containment_counts({},\
    \ {-1000000001,0}); }\n    catch (const std::invalid_argument&) { caught = true;\
    \ }\n    assert(caught);\n\n    Points wide(4200000, {1000000000,1000000000});\n\
    \    std::fill(wide.begin(), wide.begin() + wide.size()/2, IntPoint{-1000000000,-1000000000});\n\
    \    const auto got = triangle_point_containment_counts(wide,{0,0});\n    assert(got.interior\
    \ == 0 && got.boundary == 9260995590000000000ULL);\n    assert(got.outside ==\
    \ 3086995590001400000ULL);\n}\n"
  code: "#include \"../daily/geometry/TrianglePointContainmentCounts.hpp\"\n#include\
    \ <cassert>\n#include <random>\n\nusing namespace eez::daily;\nusing Points =\
    \ std::vector<IntPoint>;\n\nstatic int turn(IntPoint a, IntPoint b, IntPoint c)\
    \ {\n    const auto x = a.x*b.y+b.x*c.y+c.x*a.y;\n    const auto y = b.x*a.y+c.x*b.y+a.x*c.y;\n\
    \    return (x>y)-(x<y);\n}\n\nstatic int classify(IntPoint a, IntPoint b, IntPoint\
    \ c, IntPoint q) {\n    const int s = turn(a,b,c), x = turn(a,b,q), y = turn(b,c,q),\
    \ z = turn(c,a,q);\n    if (!s) {\n        const bool fits = !x && !y && !z\n\
    \            && std::min({a.x,b.x,c.x}) <= q.x && q.x <= std::max({a.x,b.x,c.x})\n\
    \            && std::min({a.y,b.y,c.y}) <= q.y && q.y <= std::max({a.y,b.y,c.y});\n\
    \        return fits ? 1 : 2;\n    }\n    if (s*x < 0 || s*y < 0 || s*z < 0) return\
    \ 2;\n    return x && y && z ? 0 : 1;\n}\n\nstatic void verify(const Points& p,\
    \ IntPoint q) {\n    std::uint64_t count[]{0,0,0};\n    for (std::size_t i=0;\
    \ i<p.size(); ++i)\n        for (std::size_t j=i+1; j<p.size(); ++j)\n       \
    \     for (std::size_t k=j+1; k<p.size(); ++k)\n                ++count[classify(p[i],p[j],p[k],q)];\n\
    \    const auto got = triangle_point_containment_counts(p,q);\n    assert(got.interior\
    \ == count[0] && got.boundary == count[1] && got.outside == count[2]);\n}\n\n\
    int main() {\n    verify({}, {0,0});\n    verify({ {1,2}, {1,2}, {1,2} }, {1,2});\n\
    \    verify({ {1,2}, {1,2}, {1,2} }, {10,20});\n    verify({ {1,0}, {2,0}, {-1,0},\
    \ {-2,0}, {0,0} }, {0,0});\n    verify({ {1000000000,1000000000}, {-1000000000,-1000000000},\
    \ {0,0},\n             {-1000000000,1000000000}, {1000000000,-1000000000}, {0,0}\
    \ }, {1000000000,-1000000000});\n    for (unsigned mask = 0; mask < (1U<<9); ++mask)\
    \ {\n        Points p;\n        for (int i = 0; i < 9; ++i)\n            if (mask\
    \ & (1U<<i)) p.push_back({i/3-1,i%3-1});\n        for (int x=-2; x<=2; ++x)\n\
    \            for (int y=-2; y<=2; ++y) verify(p,{x,y});\n    }\n    std::mt19937\
    \ rng(500947);\n    for (int t = 0; t < 7000; ++t) {\n        Points p(rng()%31);\n\
    \        const auto xy = [&]() { return int(rng()%9)-4; };\n        const auto\
    \ warp = [&](int x,int y) -> IntPoint {\n            if (t%5==0) return {x * 250000000LL,\
    \ y * 250000000LL};\n            if (t%5==1) return {x, x*y};\n            if\
    \ (t%5==2) return {x, 3*x};\n            return {x, y};\n        };\n        for\
    \ (auto& z : p) z = warp(xy(),xy());\n        verify(p, t%2 ? IntPoint{0,0} :\
    \ warp(xy(),xy()));\n    }\n    bool caught = false;\n    try { (void) triangle_point_containment_counts({},\
    \ {-1000000001,0}); }\n    catch (const std::invalid_argument&) { caught = true;\
    \ }\n    assert(caught);\n\n    Points wide(4200000, {1000000000,1000000000});\n\
    \    std::fill(wide.begin(), wide.begin() + wide.size()/2, IntPoint{-1000000000,-1000000000});\n\
    \    const auto got = triangle_point_containment_counts(wide,{0,0});\n    assert(got.interior\
    \ == 0 && got.boundary == 9260995590000000000ULL);\n    assert(got.outside ==\
    \ 3086995590001400000ULL);\n}\n"
  dependsOn:
  - daily/geometry/TrianglePointContainmentCounts.hpp
  - daily/geometry/ArgumentSort.hpp
  - daily/geometry/IntegerGeometry.hpp
  isVerificationFile: false
  path: tests/daily_triangle_point_containment_counts.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_triangle_point_containment_counts.cpp
layout: document
redirect_from:
- /library/tests/daily_triangle_point_containment_counts.cpp
- /library/tests/daily_triangle_point_containment_counts.cpp.html
title: tests/daily_triangle_point_containment_counts.cpp
---
