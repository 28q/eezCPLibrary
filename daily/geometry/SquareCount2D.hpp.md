---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/geometry/IntegerGeometry.hpp
    title: "\u6574\u6570\u70B9\u30FB\u7DDA\u5206\u306E\u4F4D\u7F6E\u95A2\u4FC2"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_sweep_and_contours.cpp
    title: tests/daily_sweep_and_contours.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/geometry/SquareCount2D.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/SquareCount2D.hpp
  bundledCode: "#line 2 \"daily/geometry/SquareCount2D.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/SquareCount2D.hpp.html\n\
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
    #line 5 \"daily/geometry/SquareCount2D.hpp\"\n#include <cstddef>\n#line 7 \"daily/geometry/SquareCount2D.hpp\"\
    \n#include <limits>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\n\ninline std::uint64_t count_point_set_squares(std::span<const\
    \ IntPoint> points){\n    std::vector<IntPoint> p(points.begin(),points.end());\n\
    \    std::sort(p.begin(),p.end());\n    p.erase(std::unique(p.begin(),p.end()),p.end());\n\
    \    std::uint64_t count=0;\n    for(std::size_t i=0;i<p.size();++i)for(std::size_t\
    \ j=i+1;j<p.size();++j){\n        const auto a=p[i],b=p[j];\n        for(auto\
    \ sign:{-1,1}){\n            const auto x=sign*(a.y-b.y),y=sign*(b.x-a.x);\n \
    \           const IntPoint c{b.x+x,b.y+y},d{a.x+x,a.y+y};\n            // Count\
    \ only from the smallest vertex along its smaller adjacent vertex.\n         \
    \   if(!(a<c&&b<d))continue;\n            if(!std::binary_search(p.begin(),p.end(),c)||!std::binary_search(p.begin(),p.end(),d))continue;\n\
    \            if(count==std::numeric_limits<std::uint64_t>::max())throw std::overflow_error(\"\
    grid square count\");\n            ++count;\n        }\n    }\n    return count;\n\
    }\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/SquareCount2D.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/geometry/SquareCount2D.hpp.html\n\
    #include \"IntegerGeometry.hpp\"\n#include <algorithm>\n#include <cstddef>\n#include\
    \ <cstdint>\n#include <limits>\n#include <span>\n#include <stdexcept>\n#include\
    \ <vector>\n\nnamespace eez::daily {\n\ninline std::uint64_t count_point_set_squares(std::span<const\
    \ IntPoint> points){\n    std::vector<IntPoint> p(points.begin(),points.end());\n\
    \    std::sort(p.begin(),p.end());\n    p.erase(std::unique(p.begin(),p.end()),p.end());\n\
    \    std::uint64_t count=0;\n    for(std::size_t i=0;i<p.size();++i)for(std::size_t\
    \ j=i+1;j<p.size();++j){\n        const auto a=p[i],b=p[j];\n        for(auto\
    \ sign:{-1,1}){\n            const auto x=sign*(a.y-b.y),y=sign*(b.x-a.x);\n \
    \           const IntPoint c{b.x+x,b.y+y},d{a.x+x,a.y+y};\n            // Count\
    \ only from the smallest vertex along its smaller adjacent vertex.\n         \
    \   if(!(a<c&&b<d))continue;\n            if(!std::binary_search(p.begin(),p.end(),c)||!std::binary_search(p.begin(),p.end(),d))continue;\n\
    \            if(count==std::numeric_limits<std::uint64_t>::max())throw std::overflow_error(\"\
    grid square count\");\n            ++count;\n        }\n    }\n    return count;\n\
    }\n\n} // namespace eez::daily\n"
  dependsOn:
  - daily/geometry/IntegerGeometry.hpp
  isVerificationFile: false
  path: daily/geometry/SquareCount2D.hpp
  requiredBy:
  - tests/daily_sweep_and_contours.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/geometry/SquareCount2D.hpp
layout: document
title: "\u70B9\u96C6\u5408\u304B\u3089\u4F5C\u308B\u5168\u65B9\u5411\u306E\u6B63\u65B9\
  \u5F62\u306E\u500B\u6570"
---

整数座標の点集合に対して、4点を頂点とする正方形の個数を求める。軸に平行でない正方形も数える。

## API

- `count_point_set_squares(points)`：`span<const IntPoint>` を渡す。順序・回転の表し方に関係なく4座標の集合を1回として、個数を符号なし64ビットで返す。
- 座標は $[-10^9,10^9]$。座標範囲は前提で、検査しない。重複点は一つにまとめ、異なる座標が4つ未満なら0。
  個数が型に収まらなければ `std::overflow_error`。

各辺を90度回して残りの頂点を求め、代表となる辺だけを数える。
入力長 $M$、異なる点数 $N$ に対し時間 $O(M\log M+N^2\log N)$、領域 $O(M)$。

入力長 $1$ 以下なら定数時間。異なる点が $1$ 個なら二重ループの費用は入力の整列に含まれる。

## 適用例

「点の間隔や正方形の向きに制限がないとき、4点を選んで作れる正方形を数える」。
