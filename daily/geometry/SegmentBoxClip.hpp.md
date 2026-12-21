---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/geometry/IntegerGeometry.hpp
    title: "\u6574\u6570\u70B9\u30FB\u7DDA\u5206\u306E\u4F4D\u7F6E\u95A2\u4FC2"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_geometry_metrics.cpp
    title: tests/daily_geometry_metrics.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/geometry/SegmentBoxClip.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/SegmentBoxClip.hpp
  bundledCode: "#line 2 \"daily/geometry/SegmentBoxClip.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/SegmentBoxClip.hpp.html\n\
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
    #line 5 \"daily/geometry/SegmentBoxClip.hpp\"\n#include <optional>\n#include <stdexcept>\n\
    \nnamespace eez::daily {\n\nstruct AxisBox { IntPoint lo, hi; };\nenum class LinearDomain\
    \ { line, ray, segment };\nstruct ClipParameter {\n    std::int64_t numerator,\
    \ denominator; // denominator > 0\n    friend constexpr bool operator<(ClipParameter\
    \ a, ClipParameter b) {\n        return a.numerator * b.denominator < b.numerator\
    \ * a.denominator;\n    }\n};\nstruct BoxClipInterval {\n    std::optional<ClipParameter>\
    \ lo, hi; // Missing bound means infinity.\n};\n\ninline std::optional<BoxClipInterval>\
    \ clip_to_box(IntPoint a, IntPoint b, AxisBox box,\n                         \
    \                        LinearDomain domain = LinearDomain::segment) {\n    if\
    \ (box.lo.x > box.hi.x || box.lo.y > box.hi.y) throw std::invalid_argument(\"\
    inverted axis box\");\n    BoxClipInterval out;\n    if (domain != LinearDomain::line)\
    \ out.lo = ClipParameter{0,1};\n    if (domain == LinearDomain::segment) out.hi\
    \ = ClipParameter{1,1};\n    auto axis = [&](std::int64_t p, std::int64_t q, std::int64_t\
    \ l, std::int64_t r) {\n        const auto d = q - p;\n        if (d == 0) return\
    \ l <= p && p <= r;\n        auto lo = d > 0 ? ClipParameter{l-p,d} : ClipParameter{p-r,-d};\n\
    \        auto hi = d > 0 ? ClipParameter{r-p,d} : ClipParameter{p-l,-d};\n   \
    \     if (!out.lo || *out.lo < lo) out.lo = lo;\n        if (!out.hi || hi < *out.hi)\
    \ out.hi = hi;\n        return !(*out.hi < *out.lo);\n    };\n    if (!axis(a.x,b.x,box.lo.x,box.hi.x)\
    \ || !axis(a.y,b.y,box.lo.y,box.hi.y)) return std::nullopt;\n    return out;\n\
    }\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/SegmentBoxClip.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/geometry/SegmentBoxClip.hpp.html\n\
    #include \"IntegerGeometry.hpp\"\n#include <cstdint>\n#include <optional>\n#include\
    \ <stdexcept>\n\nnamespace eez::daily {\n\nstruct AxisBox { IntPoint lo, hi; };\n\
    enum class LinearDomain { line, ray, segment };\nstruct ClipParameter {\n    std::int64_t\
    \ numerator, denominator; // denominator > 0\n    friend constexpr bool operator<(ClipParameter\
    \ a, ClipParameter b) {\n        return a.numerator * b.denominator < b.numerator\
    \ * a.denominator;\n    }\n};\nstruct BoxClipInterval {\n    std::optional<ClipParameter>\
    \ lo, hi; // Missing bound means infinity.\n};\n\ninline std::optional<BoxClipInterval>\
    \ clip_to_box(IntPoint a, IntPoint b, AxisBox box,\n                         \
    \                        LinearDomain domain = LinearDomain::segment) {\n    if\
    \ (box.lo.x > box.hi.x || box.lo.y > box.hi.y) throw std::invalid_argument(\"\
    inverted axis box\");\n    BoxClipInterval out;\n    if (domain != LinearDomain::line)\
    \ out.lo = ClipParameter{0,1};\n    if (domain == LinearDomain::segment) out.hi\
    \ = ClipParameter{1,1};\n    auto axis = [&](std::int64_t p, std::int64_t q, std::int64_t\
    \ l, std::int64_t r) {\n        const auto d = q - p;\n        if (d == 0) return\
    \ l <= p && p <= r;\n        auto lo = d > 0 ? ClipParameter{l-p,d} : ClipParameter{p-r,-d};\n\
    \        auto hi = d > 0 ? ClipParameter{r-p,d} : ClipParameter{p-l,-d};\n   \
    \     if (!out.lo || *out.lo < lo) out.lo = lo;\n        if (!out.hi || hi < *out.hi)\
    \ out.hi = hi;\n        return !(*out.hi < *out.lo);\n    };\n    if (!axis(a.x,b.x,box.lo.x,box.hi.x)\
    \ || !axis(a.y,b.y,box.lo.y,box.hi.y)) return std::nullopt;\n    return out;\n\
    }\n\n} // namespace eez::daily\n"
  dependsOn:
  - daily/geometry/IntegerGeometry.hpp
  isVerificationFile: false
  path: daily/geometry/SegmentBoxClip.hpp
  requiredBy:
  - tests/daily_geometry_metrics.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/geometry/SegmentBoxClip.hpp
layout: document
title: "\u76F4\u7DDA\u30FB\u534A\u76F4\u7DDA\u30FB\u7DDA\u5206\u306E\u9577\u65B9\u5F62\
  \u5185\u533A\u9593"
---

整数座標で与えられた直線・半直線・線分と閉長方形に対して、長方形内に入るパラメータ区間を厳密に求める。

## API

- `clip_to_box(a,b,box,domain)`：$a+t(b-a)$ を考える。返すのは座標や距離でなく、この式の $t$ の範囲。`LinearDomain::line` は全実数、`ray` は $t\ge0$、`segment`（既定）は $0\le t\le1$。
- `AxisBox{lo,hi}` は座標ごとの閉区間。幅・高さ $0$ も許す。いずれかの軸が逆転していれば `std::invalid_argument`。
- 交わらなければ外側の `std::optional` が空。交わる場合、`lo,hi` は閉区間を表す。各端は整数分子と正の分母の組で、約分はしない。下端 `lo` が空なら $-\infty$、上端 `hi` が空なら $+\infty$。端点が同じなら1点だけ含む。
- $a=b$ なら、$a$ が箱に含まれる場合は指定 `domain` の全パラメータ範囲、含まれない場合は `std::nullopt`。

点と箱の各座標は $[-10^9,10^9]$（検査はしない）。時間・追加空間は $O(1)$。返却された有限端は `operator<` で分数のまま比較できる。手で分数を作る場合は、分母を正とし、比較の交差積を符号付き64ビットに収める。
