---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/geometry/ArgumentSort.hpp
    title: "\u6574\u6570\u70B9\u306E\u504F\u89D2\u30BD\u30FC\u30C8"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://judge.yosupo.jp/problem/sort_points_by_argument
    links:
    - https://judge.yosupo.jp/problem/sort_points_by_argument
  bundledCode: "#line 1 \"verify/verify-yosupo-geometry/yosupo-sort-points-by-argument-daily.test.cpp\"\
    \n#define PROBLEM \"https://judge.yosupo.jp/problem/sort_points_by_argument\"\n\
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
    \ p.end(), ArgumentLess{});\n}\n\n} // namespace eez::daily\n#line 3 \"verify/verify-yosupo-geometry/yosupo-sort-points-by-argument-daily.test.cpp\"\
    \n#include <iostream>\n\nstruct Point { long long x, y; };\n\nint main() {\n \
    \   std::ios::sync_with_stdio(false);\n    std::cin.tie(nullptr);\n    int n;\n\
    \    if (!(std::cin>>n)) return 0;\n    std::vector<Point> p(n);\n    for (auto&\
    \ [x,y]:p) std::cin>>x>>y;\n    eez::daily::sort_by_argument(p);\n    for (auto\
    \ [x,y]:p) std::cout<<x<<' '<<y<<'\\n';\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/sort_points_by_argument\"\
    \n#include \"../../daily/geometry/ArgumentSort.hpp\"\n#include <iostream>\n\n\
    struct Point { long long x, y; };\n\nint main() {\n    std::ios::sync_with_stdio(false);\n\
    \    std::cin.tie(nullptr);\n    int n;\n    if (!(std::cin>>n)) return 0;\n \
    \   std::vector<Point> p(n);\n    for (auto& [x,y]:p) std::cin>>x>>y;\n    eez::daily::sort_by_argument(p);\n\
    \    for (auto [x,y]:p) std::cout<<x<<' '<<y<<'\\n';\n}\n"
  dependsOn:
  - daily/geometry/ArgumentSort.hpp
  isVerificationFile: true
  path: verify/verify-yosupo-geometry/yosupo-sort-points-by-argument-daily.test.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/verify-yosupo-geometry/yosupo-sort-points-by-argument-daily.test.cpp
layout: document
redirect_from:
- /verify/verify/verify-yosupo-geometry/yosupo-sort-points-by-argument-daily.test.cpp
- /verify/verify/verify-yosupo-geometry/yosupo-sort-points-by-argument-daily.test.cpp.html
title: verify/verify-yosupo-geometry/yosupo-sort-points-by-argument-daily.test.cpp
---
