---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/geometry/IntegerGeometry.hpp
    title: "\u6574\u6570\u70B9\u30FB\u7DDA\u5206\u306E\u4F4D\u7F6E\u95A2\u4FC2"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_rectangle_line_transversal.cpp
    title: tests/daily_rectangle_line_transversal.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/geometry/RectangleLineTransversal.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/RectangleLineTransversal.hpp
  bundledCode: "#line 2 \"daily/geometry/RectangleLineTransversal.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/RectangleLineTransversal.hpp.html\n\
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
    #line 5 \"daily/geometry/RectangleLineTransversal.hpp\"\n#include <cstddef>\n\
    #line 7 \"daily/geometry/RectangleLineTransversal.hpp\"\n#include <numeric>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <tuple>\n\
    #include <vector>\n\nnamespace eez::daily {\n\nstruct TransversalRectangle { IntPoint\
    \ low, high; };\nstruct RectangleTransversalLine { std::int64_t a,b,c; }; // a*x+b*y+c=0\n\
    \ninline std::optional<RectangleTransversalLine>\nrectangle_line_transversal(std::span<const\
    \ TransversalRectangle> boxes) {\n    using I=std::int64_t;\n    using Id=std::size_t;\n\
    \    constexpr I lim=1000000000;\n    I xl=-lim,xr=lim;\n    const auto valid=[](IntPoint\
    \ p) {\n        return p.x>=-lim && p.x<=lim && p.y>=-lim && p.y<=lim;\n    };\n\
    \    for (const auto r:boxes) {\n        if (!valid(r.low) || !valid(r.high) ||\
    \ r.low.x>r.high.x || r.low.y>r.high.y)\n            throw std::invalid_argument(\"\
    invalid rectangle line transversal bounds\");\n        xl=std::max(xl,r.low.x);\n\
    \        xr=std::min(xr,r.high.x);\n    }\n    if (boxes.empty()) return RectangleTransversalLine{0,1,0};\n\
    \    if (xl<=xr) return RectangleTransversalLine{1,0,-xl};\n\n    struct Frac\
    \ { I num,den; }; // positive denominator\n    struct Line { I slope,intercept;\
    \ };\n    struct Piece { Line line; Frac start; };\n    const auto less=[](Frac\
    \ a,Frac b) {return a.num*b.den<b.num*a.den;};\n    const auto envelope=[&](std::vector<Line>&\
    \ lines) {\n        std::sort(lines.begin(),lines.end(),[](Line a,Line b) {\n\
    \            return std::tie(a.slope,a.intercept)<std::tie(b.slope,b.intercept);\n\
    \        });\n        std::vector<Piece> h;\n        h.reserve(lines.size());\n\
    \        for (Id i=0;i<lines.size();++i) {\n            const auto f=lines[i];\n\
    \            if (i+1<lines.size() && lines[i+1].slope==f.slope) continue;\n  \
    \          const auto intersect=[&]() {\n                const auto g=h.back().line;\n\
    \                return Frac{g.intercept-f.intercept,f.slope-g.slope};\n     \
    \       };\n            while (h.size()>1 && !less(h.back().start,intersect()))\
    \ h.pop_back();\n            h.push_back({f,h.empty() ? Frac{0,1} : intersect()});\n\
    \        }\n        return h;\n    };\n\n    const auto search=[&](I sign)->std::optional<RectangleTransversalLine>\
    \ {\n        std::vector<Line> lower,negative_upper;\n        lower.reserve(boxes.size());\n\
    \        negative_upper.reserve(boxes.size());\n        for (const auto r:boxes)\
    \ {\n            const I left=sign>0 ? r.low.x : -r.high.x;\n            const\
    \ I right=sign>0 ? r.high.x : -r.low.x;\n            lower.push_back({-right,r.low.y});\n\
    \            negative_upper.push_back({left,-r.high.y});\n        }\n        const\
    \ auto x=envelope(lower), y=envelope(negative_upper);\n        const auto witness=[&](Frac\
    \ s,Line low) {\n            I a=-sign*s.num,b=s.den,c=-(low.slope*s.num+low.intercept*s.den);\n\
    \            const auto g=std::gcd(std::gcd(a,b),c);\n            return RectangleTransversalLine{a/g,b/g,c/g};\n\
    \        };\n        Id i=0,j=0;\n        Frac current{0,1};\n        while (i+1<x.size()\
    \ && !less(current,x[i+1].start)) ++i;\n        while (j+1<y.size() && !less(current,y[j+1].start))\
    \ ++j;\n        while (true) {\n            const auto f=x[i].line,g=y[j].line;\n\
    \            const I slope=f.slope+g.slope, constant=f.intercept+g.intercept;\n\
    \            if (slope*current.num<=-constant*current.den) return witness(current,f);\n\
    \            std::optional<Frac> end;\n            if (i+1<x.size()) end=x[i+1].start;\n\
    \            if (j+1<y.size() && (!end || less(y[j+1].start,*end))) end=y[j+1].start;\n\
    \            if (slope<0) {\n                const Frac zero{constant,-slope};\n\
    \                if (!end || !less(*end,zero)) return witness(zero,f);\n     \
    \       }\n            if (!end) return std::nullopt;\n            current=*end;\n\
    \            if (i+1<x.size() && !less(current,x[i+1].start)) ++i;\n         \
    \   if (j+1<y.size() && !less(current,y[j+1].start)) ++j;\n        }\n    };\n\
    \n    if (auto line=search(1)) return line;\n    return search(-1);\n}\n\n} //\
    \ namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/RectangleLineTransversal.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/geometry/RectangleLineTransversal.hpp.html\n\
    #include \"IntegerGeometry.hpp\"\n#include <algorithm>\n#include <cstddef>\n#include\
    \ <cstdint>\n#include <numeric>\n#include <optional>\n#include <span>\n#include\
    \ <stdexcept>\n#include <tuple>\n#include <vector>\n\nnamespace eez::daily {\n\
    \nstruct TransversalRectangle { IntPoint low, high; };\nstruct RectangleTransversalLine\
    \ { std::int64_t a,b,c; }; // a*x+b*y+c=0\n\ninline std::optional<RectangleTransversalLine>\n\
    rectangle_line_transversal(std::span<const TransversalRectangle> boxes) {\n  \
    \  using I=std::int64_t;\n    using Id=std::size_t;\n    constexpr I lim=1000000000;\n\
    \    I xl=-lim,xr=lim;\n    const auto valid=[](IntPoint p) {\n        return\
    \ p.x>=-lim && p.x<=lim && p.y>=-lim && p.y<=lim;\n    };\n    for (const auto\
    \ r:boxes) {\n        if (!valid(r.low) || !valid(r.high) || r.low.x>r.high.x\
    \ || r.low.y>r.high.y)\n            throw std::invalid_argument(\"invalid rectangle\
    \ line transversal bounds\");\n        xl=std::max(xl,r.low.x);\n        xr=std::min(xr,r.high.x);\n\
    \    }\n    if (boxes.empty()) return RectangleTransversalLine{0,1,0};\n    if\
    \ (xl<=xr) return RectangleTransversalLine{1,0,-xl};\n\n    struct Frac { I num,den;\
    \ }; // positive denominator\n    struct Line { I slope,intercept; };\n    struct\
    \ Piece { Line line; Frac start; };\n    const auto less=[](Frac a,Frac b) {return\
    \ a.num*b.den<b.num*a.den;};\n    const auto envelope=[&](std::vector<Line>& lines)\
    \ {\n        std::sort(lines.begin(),lines.end(),[](Line a,Line b) {\n       \
    \     return std::tie(a.slope,a.intercept)<std::tie(b.slope,b.intercept);\n  \
    \      });\n        std::vector<Piece> h;\n        h.reserve(lines.size());\n\
    \        for (Id i=0;i<lines.size();++i) {\n            const auto f=lines[i];\n\
    \            if (i+1<lines.size() && lines[i+1].slope==f.slope) continue;\n  \
    \          const auto intersect=[&]() {\n                const auto g=h.back().line;\n\
    \                return Frac{g.intercept-f.intercept,f.slope-g.slope};\n     \
    \       };\n            while (h.size()>1 && !less(h.back().start,intersect()))\
    \ h.pop_back();\n            h.push_back({f,h.empty() ? Frac{0,1} : intersect()});\n\
    \        }\n        return h;\n    };\n\n    const auto search=[&](I sign)->std::optional<RectangleTransversalLine>\
    \ {\n        std::vector<Line> lower,negative_upper;\n        lower.reserve(boxes.size());\n\
    \        negative_upper.reserve(boxes.size());\n        for (const auto r:boxes)\
    \ {\n            const I left=sign>0 ? r.low.x : -r.high.x;\n            const\
    \ I right=sign>0 ? r.high.x : -r.low.x;\n            lower.push_back({-right,r.low.y});\n\
    \            negative_upper.push_back({left,-r.high.y});\n        }\n        const\
    \ auto x=envelope(lower), y=envelope(negative_upper);\n        const auto witness=[&](Frac\
    \ s,Line low) {\n            I a=-sign*s.num,b=s.den,c=-(low.slope*s.num+low.intercept*s.den);\n\
    \            const auto g=std::gcd(std::gcd(a,b),c);\n            return RectangleTransversalLine{a/g,b/g,c/g};\n\
    \        };\n        Id i=0,j=0;\n        Frac current{0,1};\n        while (i+1<x.size()\
    \ && !less(current,x[i+1].start)) ++i;\n        while (j+1<y.size() && !less(current,y[j+1].start))\
    \ ++j;\n        while (true) {\n            const auto f=x[i].line,g=y[j].line;\n\
    \            const I slope=f.slope+g.slope, constant=f.intercept+g.intercept;\n\
    \            if (slope*current.num<=-constant*current.den) return witness(current,f);\n\
    \            std::optional<Frac> end;\n            if (i+1<x.size()) end=x[i+1].start;\n\
    \            if (j+1<y.size() && (!end || less(y[j+1].start,*end))) end=y[j+1].start;\n\
    \            if (slope<0) {\n                const Frac zero{constant,-slope};\n\
    \                if (!end || !less(*end,zero)) return witness(zero,f);\n     \
    \       }\n            if (!end) return std::nullopt;\n            current=*end;\n\
    \            if (i+1<x.size() && !less(current,x[i+1].start)) ++i;\n         \
    \   if (j+1<y.size() && !less(current,y[j+1].start)) ++j;\n        }\n    };\n\
    \n    if (auto line=search(1)) return line;\n    return search(-1);\n}\n\n} //\
    \ namespace eez::daily\n"
  dependsOn:
  - daily/geometry/IntegerGeometry.hpp
  isVerificationFile: false
  path: daily/geometry/RectangleLineTransversal.hpp
  requiredBy:
  - tests/daily_rectangle_line_transversal.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/geometry/RectangleLineTransversal.hpp
layout: document
title: "\u3059\u3079\u3066\u306E\u8EF8\u5E73\u884C\u77E9\u5F62\u3068\u4EA4\u308F\u308B\
  \u76F4\u7DDA"
---

## 問題

軸平行な閉矩形の集合に対して、すべての矩形と交わる1本の直線を求める。
境界の一点だけに触れる場合も交わるとみなす。

## API

- `eez::daily::rectangle_line_transversal(boxes)`：`TransversalRectangle{low,high}` の列を渡す。端を含み、幅0・高さ0も許す。
- 解があれば `RectangleTransversalLine{a,b,c}` を返す。直線の式は $ax+by+c=0$。係数は符号付き64ビット整数で、$$\gcd(\lvert a\rvert,\lvert b\rvert,\lvert c\rvert)=1$$。垂直線なら $$a=1,b=0$$、それ以外なら $$b>0$$。
- 直線が存在しなければ `std::nullopt`。空入力には $y=0$、空でなく全矩形の $x$ 区間が交わるなら、その共通区間の左端を通る垂直線を返す。解が複数あるときの選択順は未規定。
- 各座標は $[-10^9,10^9]$。範囲外または上下限が逆なら `std::invalid_argument`。浮動小数の許容誤差は使わない。

~~~cpp
#include "daily/geometry/RectangleLineTransversal.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    const TransversalRectangle points[]{ { {0,0}, {0,0} }, { {2,1}, {2,1} } };
    const auto line=rectangle_line_transversal(points);
    assert(line && line->a==-1 && line->b==2 && line->c==0);
}
~~~

## 計算量

垂直線は各矩形の $x$ 区間の共通部分で判定する。
それ以外を $y=mx+d$ とし、傾きの符号ごとに、矩形を横切る切片 $d$ の下限・上限を区分線形な包絡線で管理する。
下限が上限以下となる傾きを走査で求める。

矩形数 $N$ に対して時間 $O(N\log N)$、領域 $O(N)$。
