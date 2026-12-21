---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: daily/geometry/PolarSectorIndex.hpp
    title: "\u6247\u5F62\u5185\u306E\u70B9\u6570\u3068\u8DDD\u96E2\u306E\u9806\u4F4D\
      \u9078\u629E"
  - icon: ':warning:'
    path: daily/geometry/SimplePolygonVisibility.hpp
    title: "\u5358\u7D14\u591A\u89D2\u5F62\u306E\u5185\u90E8\u304B\u3089\u898B\u3048\
      \u308B\u9818\u57DF\u306E\u5883\u754C"
  - icon: ':warning:'
    path: daily/geometry/TrianglePointContainmentCounts.hpp
    title: "\u6307\u5B9A\u70B9\u3092\u542B\u3080\u4E09\u89D2\u5F62\u306E\u5185\u5916\
      \u30FB\u5883\u754C\u5225\u6570\u3048\u4E0A\u3052"
  - icon: ':warning:'
    path: tests/daily_polar_sector_index.cpp
    title: tests/daily_polar_sector_index.cpp
  - icon: ':warning:'
    path: tests/daily_simple_polygon_visibility.cpp
    title: tests/daily_simple_polygon_visibility.cpp
  - icon: ':warning:'
    path: tests/daily_spatial_tools.cpp
    title: tests/daily_spatial_tools.cpp
  - icon: ':warning:'
    path: tests/daily_triangle_point_containment_counts.cpp
    title: tests/daily_triangle_point_containment_counts.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-geometry/yosupo-sort-points-by-argument-daily.test.cpp
    title: verify/verify-yosupo-geometry/yosupo-sort-points-by-argument-daily.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/geometry/ArgumentSort.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/ArgumentSort.hpp
  bundledCode: "#line 2 \"daily/geometry/ArgumentSort.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/ArgumentSort.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\n// Integer x,y in [-2e9,2e9]. Angle in (-pi,pi], and the origin has angle\
    \ zero.\nstruct ArgumentLess {\n    template<class Point>\n    constexpr bool\
    \ operator()(const Point& a, const Point& b) const {\n        auto sector = [](const\
    \ auto& p) {\n            if (p.y < 0) return 0;\n            if (p.y > 0) return\
    \ 2;\n            return p.x < 0 ? 3 : 1;\n        };\n        const int x = sector(a),\
    \ y = sector(b);\n        if (x != y) return x < y;\n        return std::int64_t(a.x)\
    \ * std::int64_t(b.y) > std::int64_t(a.y) * std::int64_t(b.x);\n    }\n};\n\n\
    template<class Point>\nvoid sort_by_argument(std::vector<Point>& p) {\n    std::stable_sort(p.begin(),\
    \ p.end(), ArgumentLess{});\n}\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/ArgumentSort.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/geometry/ArgumentSort.hpp.html\n#include\
    \ <algorithm>\n#include <cstdint>\n#include <vector>\n\nnamespace eez::daily {\n\
    \n// Integer x,y in [-2e9,2e9]. Angle in (-pi,pi], and the origin has angle zero.\n\
    struct ArgumentLess {\n    template<class Point>\n    constexpr bool operator()(const\
    \ Point& a, const Point& b) const {\n        auto sector = [](const auto& p) {\n\
    \            if (p.y < 0) return 0;\n            if (p.y > 0) return 2;\n    \
    \        return p.x < 0 ? 3 : 1;\n        };\n        const int x = sector(a),\
    \ y = sector(b);\n        if (x != y) return x < y;\n        return std::int64_t(a.x)\
    \ * std::int64_t(b.y) > std::int64_t(a.y) * std::int64_t(b.x);\n    }\n};\n\n\
    template<class Point>\nvoid sort_by_argument(std::vector<Point>& p) {\n    std::stable_sort(p.begin(),\
    \ p.end(), ArgumentLess{});\n}\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/geometry/ArgumentSort.hpp
  requiredBy:
  - tests/daily_polar_sector_index.cpp
  - tests/daily_spatial_tools.cpp
  - tests/daily_simple_polygon_visibility.cpp
  - tests/daily_triangle_point_containment_counts.cpp
  - daily/geometry/TrianglePointContainmentCounts.hpp
  - daily/geometry/SimplePolygonVisibility.hpp
  - daily/geometry/PolarSectorIndex.hpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-geometry/yosupo-sort-points-by-argument-daily.test.cpp
documentation_of: daily/geometry/ArgumentSort.hpp
layout: document
title: "\u6574\u6570\u70B9\u306E\u504F\u89D2\u30BD\u30FC\u30C8"
---

整数座標の点列に対して、偏角 $(-\pi,\pi]$ の昇順で並べる。下半平面から始まり、負の $x$ 軸が最後になる。

## API

- `ArgumentLess{}`：メンバー `x,y` のある点型に対する比較関数。 `std::sort` などに渡せる。同じ方向では距離・入力添字による比較を行わず、同値とする。
- `sort_by_argument(points)`：同じ偏角の点の入力順を保って並べ替える。原点は正の $x$ 軸上の点と同値。戻り値はなく、`std::vector<Point>&` をその場で整列する。
- 偏角の範囲は $(-\pi,\pi]$。各座標は整数で、絶対値 $2\times10^9$ 以下。範囲を検査せず、浮動小数点も使わない。

比較は $O(1)$。点数 $N\ge2$ の整列は、`std::stable_sort` が十分な作業領域を確保できれば $O(N\log N)$ 回、できない場合は上界 $O(N(\log N)^2)$ 回の比較。
