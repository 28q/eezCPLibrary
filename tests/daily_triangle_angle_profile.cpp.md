---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/geometry/IntegerGeometry.hpp
    title: "\u6574\u6570\u70B9\u30FB\u7DDA\u5206\u306E\u4F4D\u7F6E\u95A2\u4FC2"
  - icon: ':warning:'
    path: daily/geometry/TriangleAngleProfile.hpp
    title: "\u92ED\u89D2\u30FB\u76F4\u89D2\u30FB\u920D\u89D2\u4E09\u89D2\u5F62\u306E\
      \u500B\u6570"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/geometry/TriangleAngleProfile.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/TriangleAngleProfile.hpp.html\n\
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
    #line 5 \"daily/geometry/TriangleAngleProfile.hpp\"\n#include <cstddef>\n#line\
    \ 7 \"daily/geometry/TriangleAngleProfile.hpp\"\n#include <span>\n#include <stdexcept>\n\
    #include <vector>\n\nnamespace eez::daily {\n\nstruct TriangleAngleProfile {\n\
    \    std::uint64_t acute = 0, right = 0, obtuse = 0, degenerate = 0;\n};\n\ninline\
    \ TriangleAngleProfile triangle_angle_profile(std::span<const IntPoint> points)\
    \ {\n    using I = std::int64_t;\n    using U = std::uint64_t;\n    const auto\
    \ n = points.size();\n    if (n > 2000000) throw std::length_error(\"triangle\
    \ count input too large\");\n    auto order = std::vector<IntPoint>(points.begin(),\
    \ points.end());\n    for (auto p : order) {\n        constexpr I limit = 1000000000;\n\
    \        if (p.x < -limit || p.x > limit || p.y < -limit || p.y > limit)\n   \
    \         throw std::out_of_range(\"triangle count coordinate out of range\");\n\
    \    }\n    std::sort(order.begin(), order.end());\n    if (std::adjacent_find(order.begin(),\
    \ order.end()) != order.end())\n        throw std::invalid_argument(\"triangle\
    \ count requires distinct points\");\n    if (n < 3) return {};\n    auto det\
    \ = [](IntPoint a, IntPoint b) { return a.x*b.y - a.y*b.x; };\n    auto dot =\
    \ [](IntPoint a, IntPoint b) { return a.x*b.x + a.y*b.y; };\n    auto half = [](IntPoint\
    \ a) { return a.y < 0 || (a.y == 0 && a.x < 0); };\n    std::vector<IntPoint>\
    \ rays, dir;\n    std::vector<U> count, prefix;\n    rays.reserve(n-1); dir.reserve(n-1);\
    \ count.reserve(n-1); prefix.reserve(2*n-1);\n    TriangleAngleProfile ans;\n\
    \    for (auto pivot : points) {\n        rays.clear();\n        for (auto p :\
    \ points) if (p != pivot) rays.push_back({p.x-pivot.x,p.y-pivot.y});\n       \
    \ std::sort(rays.begin(), rays.end(), [&](IntPoint a, IntPoint b) {\n        \
    \    if (half(a) != half(b)) return half(a) < half(b);\n            return det(a,b)\
    \ > 0;\n        });\n        dir.clear(); count.clear();\n        for (auto p\
    \ : rays) {\n            if (dir.empty() || det(dir.back(),p) != 0 || dot(dir.back(),p)\
    \ < 0) {\n                dir.push_back(p);\n                count.push_back(0);\n\
    \            }\n            ++count.back();\n        }\n        const auto m =\
    \ dir.size();\n        prefix.resize(2*m+1);\n        for (std::size_t j = 0;\
    \ j < 2*m; ++j) prefix[j+1] = prefix[j] + count[j%m];\n\n        std::size_t k90\
    \ = 1, k180 = 1;\n        for (std::size_t i = 0; i < m; ++i) {\n            auto\
    \ within = [&](std::size_t k) { return k < i+m && det(dir[i],dir[k%m]) > 0; };\n\
    \            k90 = std::max(k90,i+1);\n            while (within(k90) && dot(dir[i],dir[k90%m])\
    \ > 0) ++k90;\n            auto right_end = k90;\n            if (within(k90)\
    \ && dot(dir[i],dir[k90%m]) == 0) {\n                ans.right += count[i] * count[k90%m];\n\
    \                ++right_end;\n            }\n            k180 = std::max(k180,right_end);\n\
    \            while (within(k180)) ++k180;\n            ans.obtuse += count[i]\
    \ * (prefix[k180] - prefix[right_end]);\n            if (k180 < i+m && i < k180%m\
    \ && det(dir[i],dir[k180%m]) == 0)\n                ans.degenerate += count[i]\
    \ * count[k180%m];\n        }\n    }\n    // n <= 2,000,000 bounds this product\
    \ by 8e18, within uint64_t.\n    ans.acute = U(n)*(n-1)*(n-2)/6 - ans.right -\
    \ ans.obtuse - ans.degenerate;\n    return ans;\n}\n\n} // namespace eez::daily\n\
    #line 2 \"tests/daily_triangle_angle_profile.cpp\"\n#include <array>\n#include\
    \ <cassert>\n#include <random>\n#include <set>\n#line 7 \"tests/daily_triangle_angle_profile.cpp\"\
    \nusing namespace eez::daily;\nusing U = std::uint64_t;\n\nTriangleAngleProfile\
    \ oracle(std::span<const IntPoint> p) {\n    TriangleAngleProfile a;\n    auto\
    \ dist = [](IntPoint x, IntPoint y) -> U {\n        auto dx = x.x-y.x, dy = x.y-y.y;\n\
    \        return U(dx*dx) + U(dy*dy);\n    };\n    for (std::size_t i = 0; i <\
    \ p.size(); ++i)\n        for (std::size_t j = i+1; j < p.size(); ++j)\n     \
    \       for (std::size_t k = j+1; k < p.size(); ++k) {\n                const\
    \ auto x = p[j].x-p[i].x, y = p[j].y-p[i].y;\n                const auto u = p[k].x-p[i].x,\
    \ v = p[k].y-p[i].y;\n                if (x*v == y*u) { ++a.degenerate; continue;\
    \ }\n                std::array<U,3> d{dist(p[i],p[j]), dist(p[i],p[k]), dist(p[j],p[k])};\n\
    \                std::sort(d.begin(),d.end());\n                if (d[0]+d[1]\
    \ == d[2]) ++a.right;\n                else if (d[0]+d[1] < d[2]) ++a.obtuse;\n\
    \                else ++a.acute;\n            }\n    return a;\n}\nvoid match(const\
    \ TriangleAngleProfile& a, const TriangleAngleProfile& b) {\n    assert(a.acute\
    \ == b.acute && a.right == b.right && a.obtuse == b.obtuse && a.degenerate ==\
    \ b.degenerate);\n}\nint main() {\n    const IntPoint sample1[] = {{1,3},{2,2},{3,2},{4,1},{4,3}};\n\
    \    const IntPoint sample2[] = {{2,0},{1,1},{3,1},{1,2},{5,2},{0,3},{4,3},{2,4},{4,4}};\n\
    \    match(triangle_angle_profile(sample1), {1,2,7,0});\n    match(triangle_angle_profile(sample2),\
    \ {27,14,43,0});\n    const IntPoint extremes[] = {{-1000000000,-1000000000},{1000000000,-1000000000},\n\
    \        {1000000000,1000000000},{-1000000000,1000000000},{0,0},{-1,0},{0,-1},{1,1}};\n\
    \    match(triangle_angle_profile(extremes), oracle(extremes));\n    for (unsigned\
    \ mask=0; mask < (1U << 9); ++mask) {\n        std::vector<IntPoint> p;\n    \
    \    for (int i=0;i<9;++i) if ((mask >> i)&1U) p.push_back({i%3-1,i/3-1});\n \
    \       match(triangle_angle_profile(p),oracle(p));\n    }\n    std::mt19937 rng(1894);\n\
    \    for (int t=0;t<6000;++t) {\n        std::set<IntPoint> grid;\n        const\
    \ auto n = rng()%25U;\n        while (grid.size() < n) grid.insert({int(rng()%11)-5,int(rng()%11)-5});\n\
    \        std::vector<IntPoint> p(grid.begin(),grid.end());\n        std::shuffle(p.begin(),p.end(),rng);\n\
    \        match(triangle_angle_profile(p),oracle(p));\n    }\n    std::vector<IntPoint>\
    \ line;\n    for (int i = 0; i < 2000; ++i) line.push_back({i,-i});\n    match(triangle_angle_profile(line),{0,0,0,U(2000)*1999*1998/6});\n\
    \    const IntPoint malformed[] = {{0,0},{0,0}};\n    try {\n        triangle_angle_profile(malformed);\n\
    \        assert(false);\n    } catch (const std::invalid_argument&) {}\n}\n"
  code: "#include \"../daily/geometry/TriangleAngleProfile.hpp\"\n#include <array>\n\
    #include <cassert>\n#include <random>\n#include <set>\n#include <vector>\nusing\
    \ namespace eez::daily;\nusing U = std::uint64_t;\n\nTriangleAngleProfile oracle(std::span<const\
    \ IntPoint> p) {\n    TriangleAngleProfile a;\n    auto dist = [](IntPoint x,\
    \ IntPoint y) -> U {\n        auto dx = x.x-y.x, dy = x.y-y.y;\n        return\
    \ U(dx*dx) + U(dy*dy);\n    };\n    for (std::size_t i = 0; i < p.size(); ++i)\n\
    \        for (std::size_t j = i+1; j < p.size(); ++j)\n            for (std::size_t\
    \ k = j+1; k < p.size(); ++k) {\n                const auto x = p[j].x-p[i].x,\
    \ y = p[j].y-p[i].y;\n                const auto u = p[k].x-p[i].x, v = p[k].y-p[i].y;\n\
    \                if (x*v == y*u) { ++a.degenerate; continue; }\n             \
    \   std::array<U,3> d{dist(p[i],p[j]), dist(p[i],p[k]), dist(p[j],p[k])};\n  \
    \              std::sort(d.begin(),d.end());\n                if (d[0]+d[1] ==\
    \ d[2]) ++a.right;\n                else if (d[0]+d[1] < d[2]) ++a.obtuse;\n \
    \               else ++a.acute;\n            }\n    return a;\n}\nvoid match(const\
    \ TriangleAngleProfile& a, const TriangleAngleProfile& b) {\n    assert(a.acute\
    \ == b.acute && a.right == b.right && a.obtuse == b.obtuse && a.degenerate ==\
    \ b.degenerate);\n}\nint main() {\n    const IntPoint sample1[] = {{1,3},{2,2},{3,2},{4,1},{4,3}};\n\
    \    const IntPoint sample2[] = {{2,0},{1,1},{3,1},{1,2},{5,2},{0,3},{4,3},{2,4},{4,4}};\n\
    \    match(triangle_angle_profile(sample1), {1,2,7,0});\n    match(triangle_angle_profile(sample2),\
    \ {27,14,43,0});\n    const IntPoint extremes[] = {{-1000000000,-1000000000},{1000000000,-1000000000},\n\
    \        {1000000000,1000000000},{-1000000000,1000000000},{0,0},{-1,0},{0,-1},{1,1}};\n\
    \    match(triangle_angle_profile(extremes), oracle(extremes));\n    for (unsigned\
    \ mask=0; mask < (1U << 9); ++mask) {\n        std::vector<IntPoint> p;\n    \
    \    for (int i=0;i<9;++i) if ((mask >> i)&1U) p.push_back({i%3-1,i/3-1});\n \
    \       match(triangle_angle_profile(p),oracle(p));\n    }\n    std::mt19937 rng(1894);\n\
    \    for (int t=0;t<6000;++t) {\n        std::set<IntPoint> grid;\n        const\
    \ auto n = rng()%25U;\n        while (grid.size() < n) grid.insert({int(rng()%11)-5,int(rng()%11)-5});\n\
    \        std::vector<IntPoint> p(grid.begin(),grid.end());\n        std::shuffle(p.begin(),p.end(),rng);\n\
    \        match(triangle_angle_profile(p),oracle(p));\n    }\n    std::vector<IntPoint>\
    \ line;\n    for (int i = 0; i < 2000; ++i) line.push_back({i,-i});\n    match(triangle_angle_profile(line),{0,0,0,U(2000)*1999*1998/6});\n\
    \    const IntPoint malformed[] = {{0,0},{0,0}};\n    try {\n        triangle_angle_profile(malformed);\n\
    \        assert(false);\n    } catch (const std::invalid_argument&) {}\n}\n"
  dependsOn:
  - daily/geometry/TriangleAngleProfile.hpp
  - daily/geometry/IntegerGeometry.hpp
  isVerificationFile: false
  path: tests/daily_triangle_angle_profile.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_triangle_angle_profile.cpp
layout: document
redirect_from:
- /library/tests/daily_triangle_angle_profile.cpp
- /library/tests/daily_triangle_angle_profile.cpp.html
title: tests/daily_triangle_angle_profile.cpp
---
