---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/geometry/ConvexHull.hpp
    title: "\u70B9\u96C6\u5408\u306E\u51F8\u5305"
  - icon: ':heavy_check_mark:'
    path: daily/geometry/IntegerGeometry.hpp
    title: "\u6574\u6570\u70B9\u30FB\u7DDA\u5206\u306E\u4F4D\u7F6E\u95A2\u4FC2"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://judge.yosupo.jp/problem/static_convex_hull
    links:
    - https://judge.yosupo.jp/problem/static_convex_hull
  bundledCode: "#line 1 \"verify/verify-yosupo-geometry/yosupo-static-convex-hull-daily.test.cpp\"\
    \n#define PROBLEM \"https://judge.yosupo.jp/problem/static_convex_hull\"\n#line\
    \ 2 \"daily/geometry/ConvexHull.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/ConvexHull.hpp.html\n\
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
    #line 5 \"daily/geometry/ConvexHull.hpp\"\n#include <cstddef>\n#include <vector>\n\
    \nnamespace eez::daily {\n\n// Counterclockwise from the lexicographic minimum,\
    \ without a repeated endpoint.\ninline std::vector<IntPoint> convex_hull(std::vector<IntPoint>\
    \ p, bool keep_collinear = false) {\n    std::sort(p.begin(), p.end());\n    p.erase(std::unique(p.begin(),\
    \ p.end()), p.end());\n    if (p.size() < 3) return p;\n    if (keep_collinear\
    \ &&\n        std::all_of(p.begin(), p.end(), [&](IntPoint x) { return cross(p.front(),\
    \ p.back(), x) == 0; }))\n        return p;\n    std::vector<IntPoint> h;\n  \
    \  auto add = [&](IntPoint x, std::size_t start) {\n        while (h.size() >=\
    \ start + 2) {\n            auto z = cross(h[h.size() - 2], h.back(), x);\n  \
    \          if (z > 0 || (keep_collinear && z == 0)) break;\n            h.pop_back();\n\
    \        }\n        h.push_back(x);\n    };\n    for (auto x : p) add(x, 0);\n\
    \    const auto start = h.size() - 1;\n    for (std::size_t i = p.size() - 1;\
    \ i > 0; --i) add(p[i - 1], start);\n    h.pop_back();\n    return h;\n}\n\n}\
    \ // namespace eez::daily\n#line 3 \"verify/verify-yosupo-geometry/yosupo-static-convex-hull-daily.test.cpp\"\
    \n#include <iostream>\n#include <utility>\n\nint main() {\n    std::ios::sync_with_stdio(false);\n\
    \    std::cin.tie(nullptr);\n    int t;\n    if (!(std::cin >> t)) return 0;\n\
    \    while (t--) {\n        int n; std::cin >> n;\n        std::vector<eez::daily::IntPoint>\
    \ p(n);\n        for (auto& [x,y] : p) std::cin >> x >> y;\n        auto h = eez::daily::convex_hull(std::move(p));\n\
    \        std::cout << h.size() << '\\n';\n        for (auto [x,y] : h) std::cout\
    \ << x << ' ' << y << '\\n';\n    }\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/static_convex_hull\"\n\
    #include \"../../daily/geometry/ConvexHull.hpp\"\n#include <iostream>\n#include\
    \ <utility>\n\nint main() {\n    std::ios::sync_with_stdio(false);\n    std::cin.tie(nullptr);\n\
    \    int t;\n    if (!(std::cin >> t)) return 0;\n    while (t--) {\n        int\
    \ n; std::cin >> n;\n        std::vector<eez::daily::IntPoint> p(n);\n       \
    \ for (auto& [x,y] : p) std::cin >> x >> y;\n        auto h = eez::daily::convex_hull(std::move(p));\n\
    \        std::cout << h.size() << '\\n';\n        for (auto [x,y] : h) std::cout\
    \ << x << ' ' << y << '\\n';\n    }\n}\n"
  dependsOn:
  - daily/geometry/ConvexHull.hpp
  - daily/geometry/IntegerGeometry.hpp
  isVerificationFile: true
  path: verify/verify-yosupo-geometry/yosupo-static-convex-hull-daily.test.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/verify-yosupo-geometry/yosupo-static-convex-hull-daily.test.cpp
layout: document
redirect_from:
- /verify/verify/verify-yosupo-geometry/yosupo-static-convex-hull-daily.test.cpp
- /verify/verify/verify-yosupo-geometry/yosupo-static-convex-hull-daily.test.cpp.html
title: verify/verify-yosupo-geometry/yosupo-static-convex-hull-daily.test.cpp
---
