---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: daily/geometry/PolarSectorIndex.hpp
    title: "\u6247\u5F62\u5185\u306E\u70B9\u6570\u3068\u8DDD\u96E2\u306E\u9806\u4F4D\
      \u9078\u629E"
  - icon: ':warning:'
    path: tests/daily_polar_sector_index.cpp
    title: tests/daily_polar_sector_index.cpp
  - icon: ':warning:'
    path: tests/daily_spatial_tools.cpp
    title: tests/daily_spatial_tools.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-geometry/yosupo-sort-points-by-argument-daily.test.cpp
    title: verify/verify-yosupo-geometry/yosupo-sort-points-by-argument-daily.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/geometry/ArgumentSort.hpp\"\n#include <algorithm>\n\
    #include <cstdint>\n#include <vector>\n\nnamespace eez::daily {\n\n// Integer\
    \ x,y in [-2e9,2e9]. Angle in (-pi,pi], and the origin has angle zero.\nstruct\
    \ ArgumentLess {\n    template<class Point>\n    constexpr bool operator()(const\
    \ Point& a, const Point& b) const {\n        auto sector = [](const auto& p) {\n\
    \            if (p.y < 0) return 0;\n            if (p.y > 0) return 2;\n    \
    \        return p.x < 0 ? 3 : 1;\n        };\n        const int x = sector(a),\
    \ y = sector(b);\n        if (x != y) return x < y;\n        return std::int64_t(a.x)\
    \ * std::int64_t(b.y) > std::int64_t(a.y) * std::int64_t(b.x);\n    }\n};\n\n\
    template<class Point>\nvoid sort_by_argument(std::vector<Point>& p) {\n    std::stable_sort(p.begin(),\
    \ p.end(), ArgumentLess{});\n}\n\n} // namespace eez::daily\n"
  code: "#pragma once\n#include <algorithm>\n#include <cstdint>\n#include <vector>\n\
    \nnamespace eez::daily {\n\n// Integer x,y in [-2e9,2e9]. Angle in (-pi,pi], and\
    \ the origin has angle zero.\nstruct ArgumentLess {\n    template<class Point>\n\
    \    constexpr bool operator()(const Point& a, const Point& b) const {\n     \
    \   auto sector = [](const auto& p) {\n            if (p.y < 0) return 0;\n  \
    \          if (p.y > 0) return 2;\n            return p.x < 0 ? 3 : 1;\n     \
    \   };\n        const int x = sector(a), y = sector(b);\n        if (x != y) return\
    \ x < y;\n        return std::int64_t(a.x) * std::int64_t(b.y) > std::int64_t(a.y)\
    \ * std::int64_t(b.x);\n    }\n};\n\ntemplate<class Point>\nvoid sort_by_argument(std::vector<Point>&\
    \ p) {\n    std::stable_sort(p.begin(), p.end(), ArgumentLess{});\n}\n\n} // namespace\
    \ eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/geometry/ArgumentSort.hpp
  requiredBy:
  - tests/daily_polar_sector_index.cpp
  - tests/daily_spatial_tools.cpp
  - daily/geometry/PolarSectorIndex.hpp
  timestamp: '2026-12-19 00:34:00+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-geometry/yosupo-sort-points-by-argument-daily.test.cpp
documentation_of: daily/geometry/ArgumentSort.hpp
layout: document
title: "\u6574\u6570\u70B9\u306E\u504F\u89D2\u30BD\u30FC\u30C8"
---

整数座標の点列に対して、負の x 軸の直後から反時計回りの順序を求める。

## API

- `ArgumentLess{}`：メンバー `x,y` のある点型に対する比較関数。 `std::sort` などに渡せる。
- `sort_by_argument(points)`：同じ偏角の点の入力順を保って並べ替える。原点の偏角は $0$ とする。
- 偏角の範囲は $(-\pi,\pi]$。各座標は整数で絶対値 $2\times10^9$ 以下。浮動小数点を使わない。

比較は $O(1)$。並べ替えは十分な作業領域があれば $O(N\log N)$（`std::stable_sort`）。
