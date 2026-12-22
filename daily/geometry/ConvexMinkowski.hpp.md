---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/geometry/IntegerGeometry.hpp
    title: "\u6574\u6570\u70B9\u30FB\u7DDA\u5206\u306E\u4F4D\u7F6E\u95A2\u4FC2"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: daily/geometry/ConvexTranslationContact.hpp
    title: "\u51F8\u56F3\u5F62\u304C\u63A5\u89E6\u3059\u308B\u6700\u77ED\u306E\u5E73\
      \u884C\u79FB\u52D5"
  - icon: ':warning:'
    path: tests/daily_convex_and_boundary.cpp
    title: tests/daily_convex_and_boundary.cpp
  - icon: ':warning:'
    path: tests/daily_convex_translation_contact.cpp
    title: tests/daily_convex_translation_contact.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/geometry/ConvexMinkowski.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/ConvexMinkowski.hpp
  bundledCode: "#line 2 \"daily/geometry/ConvexMinkowski.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/ConvexMinkowski.hpp.html\n\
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
    #line 5 \"daily/geometry/ConvexMinkowski.hpp\"\n#include <cstddef>\n#include <span>\n\
    #include <stdexcept>\n#include <tuple>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\n// Each operand is a point, segment, or strictly convex CCW polygon. Coordinates\
    \ in \xB15e8.\ninline std::vector<IntPoint> convex_minkowski_sum(\n    std::span<const\
    \ IntPoint> a, std::span<const IntPoint> b) {\n    if (a.empty() || b.empty())\
    \ return {};\n    const auto xy_add = [](IntPoint p, IntPoint q) { return IntPoint{p.x+q.x,p.y+q.y};\
    \ };\n    const auto start = [](std::span<const IntPoint> p) -> std::size_t {\n\
    \        for (auto q : p)\n            if (q.x < -500'000'000 || q.x > 500'000'000\
    \ ||\n                q.y < -500'000'000 || q.y > 500'000'000)\n             \
    \   throw std::out_of_range(\"Minkowski coordinate\");\n        if (p.size() ==\
    \ 2 && p[0] == p[1]) throw std::invalid_argument(\"zero Minkowski segment\");\n\
    \        if (p.size() > 2) {\n            for (std::size_t i = 0; i < p.size();\
    \ ++i)\n                if (cross(p[i],p[(i+1)%p.size()],p[(i+2)%p.size()]) <=\
    \ 0)\n                    throw std::invalid_argument(\"Minkowski polygon must\
    \ be strict CCW\");\n        }\n        return std::min_element(p.begin(),p.end(),[](auto\
    \ x,auto y) {\n            return std::tie(x.y,x.x)<std::tie(y.y,y.x);\n     \
    \   }) - p.begin();\n    };\n    const auto ai=start(a), bi=start(b);\n    const\
    \ auto na=a.size()==1?0:a.size(), nb=b.size()==1?0:b.size();\n    const auto edge\
    \ = [](std::span<const IntPoint> p, std::size_t i) {\n        auto q=p[i%p.size()],\
    \ r=p[(i+1)%p.size()];\n        return IntPoint{r.x-q.x,r.y-q.y};\n    };\n  \
    \  const auto half = [](IntPoint v) { return v.y < 0 || (v.y == 0 && v.x < 0);\
    \ };\n    const auto turn = [&](IntPoint u,IntPoint v) {\n        if (half(u)!=half(v))\
    \ return half(u)?-1:1;\n        return orientation({},u,v);\n    };\n    std::vector<IntPoint>\
    \ r{xy_add(a[ai],b[bi])};\n    for (std::size_t i=0,j=0;i<na||j<nb;) {\n     \
    \   const auto u=i<na?edge(a,ai+i):IntPoint{};\n        const auto v=j<nb?edge(b,bi+j):IntPoint{};\n\
    \        const int t=i==na?-1:j==nb?1:turn(u,v);\n        IntPoint d{};\n    \
    \    if (t>=0) {d=xy_add(d,u);++i;}\n        if (t<=0) {d=xy_add(d,v);++j;}\n\
    \        if (i<na || j<nb) r.push_back(xy_add(r.back(),d));\n    }\n    return\
    \ r;\n}\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/ConvexMinkowski.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/geometry/ConvexMinkowski.hpp.html\n\
    #include \"IntegerGeometry.hpp\"\n#include <algorithm>\n#include <cstddef>\n#include\
    \ <span>\n#include <stdexcept>\n#include <tuple>\n#include <vector>\n\nnamespace\
    \ eez::daily {\n\n// Each operand is a point, segment, or strictly convex CCW\
    \ polygon. Coordinates in \xB15e8.\ninline std::vector<IntPoint> convex_minkowski_sum(\n\
    \    std::span<const IntPoint> a, std::span<const IntPoint> b) {\n    if (a.empty()\
    \ || b.empty()) return {};\n    const auto xy_add = [](IntPoint p, IntPoint q)\
    \ { return IntPoint{p.x+q.x,p.y+q.y}; };\n    const auto start = [](std::span<const\
    \ IntPoint> p) -> std::size_t {\n        for (auto q : p)\n            if (q.x\
    \ < -500'000'000 || q.x > 500'000'000 ||\n                q.y < -500'000'000 ||\
    \ q.y > 500'000'000)\n                throw std::out_of_range(\"Minkowski coordinate\"\
    );\n        if (p.size() == 2 && p[0] == p[1]) throw std::invalid_argument(\"\
    zero Minkowski segment\");\n        if (p.size() > 2) {\n            for (std::size_t\
    \ i = 0; i < p.size(); ++i)\n                if (cross(p[i],p[(i+1)%p.size()],p[(i+2)%p.size()])\
    \ <= 0)\n                    throw std::invalid_argument(\"Minkowski polygon must\
    \ be strict CCW\");\n        }\n        return std::min_element(p.begin(),p.end(),[](auto\
    \ x,auto y) {\n            return std::tie(x.y,x.x)<std::tie(y.y,y.x);\n     \
    \   }) - p.begin();\n    };\n    const auto ai=start(a), bi=start(b);\n    const\
    \ auto na=a.size()==1?0:a.size(), nb=b.size()==1?0:b.size();\n    const auto edge\
    \ = [](std::span<const IntPoint> p, std::size_t i) {\n        auto q=p[i%p.size()],\
    \ r=p[(i+1)%p.size()];\n        return IntPoint{r.x-q.x,r.y-q.y};\n    };\n  \
    \  const auto half = [](IntPoint v) { return v.y < 0 || (v.y == 0 && v.x < 0);\
    \ };\n    const auto turn = [&](IntPoint u,IntPoint v) {\n        if (half(u)!=half(v))\
    \ return half(u)?-1:1;\n        return orientation({},u,v);\n    };\n    std::vector<IntPoint>\
    \ r{xy_add(a[ai],b[bi])};\n    for (std::size_t i=0,j=0;i<na||j<nb;) {\n     \
    \   const auto u=i<na?edge(a,ai+i):IntPoint{};\n        const auto v=j<nb?edge(b,bi+j):IntPoint{};\n\
    \        const int t=i==na?-1:j==nb?1:turn(u,v);\n        IntPoint d{};\n    \
    \    if (t>=0) {d=xy_add(d,u);++i;}\n        if (t<=0) {d=xy_add(d,v);++j;}\n\
    \        if (i<na || j<nb) r.push_back(xy_add(r.back(),d));\n    }\n    return\
    \ r;\n}\n\n} // namespace eez::daily\n"
  dependsOn:
  - daily/geometry/IntegerGeometry.hpp
  isVerificationFile: false
  path: daily/geometry/ConvexMinkowski.hpp
  requiredBy:
  - daily/geometry/ConvexTranslationContact.hpp
  - tests/daily_convex_translation_contact.cpp
  - tests/daily_convex_and_boundary.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/geometry/ConvexMinkowski.hpp
layout: document
title: "\u51F8\u591A\u89D2\u5F62\u306E\u30DF\u30F3\u30B3\u30D5\u30B9\u30AD\u30FC\u548C"
---

2つの凸集合に対して、各集合から1点ずつ選んだときのベクトル和全体が作る凸集合の頂点を求める。

## API

- `eez::daily::convex_minkowski_sum(a,b)`：結果の頂点を最下点（同じ高さなら左端）から反時計回りに返す。途中の共線点や閉じるための始点の繰り返しは含めない。
- 入力は`IntPoint` 列。各集合は空・点・相異なる2点を端点とする線分・厳密凸多角形のいずれか。多角形は反時計回りの頂点列で、始点を繰り返さない。始点は任意。片方が空なら、入力検査をせず空を返す。

両方が非空なら、座標の絶対値が $5\cdot10^8$ を超えると `out_of_range`。線分の端点が同じか、多角形の連続する3頂点が厳密に左折しなければ `invalid_argument`。
自己交差は検査しないため、単純な厳密凸多角形であることは呼び出し側が保証する。出力座標の絶対値は $10^9$ 以下。

## 計算量

辺方向の順序を使ったマージで、頂点数 $N,M$ に対し時間 $O(N+M)$、出力以外の追加領域 $O(1)$。片方が空なら定数時間。

## 使用例

~~~cpp
#include "daily/geometry/ConvexMinkowski.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    const std::vector<IntPoint> a{ {2, 0}, {0, 0}}, b{ {0, 0}, {0, 1}};
    const std::vector<IntPoint> want{ {0, 0}, {2, 0}, {2, 1}, {0, 1}};
    assert(convex_minkowski_sum(a, b) == want);
}
~~~
