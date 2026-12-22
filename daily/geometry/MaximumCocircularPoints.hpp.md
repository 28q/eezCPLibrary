---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/geometry/IntegerGeometry.hpp
    title: "\u6574\u6570\u70B9\u30FB\u7DDA\u5206\u306E\u4F4D\u7F6E\u95A2\u4FC2"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_maximum_cocircular_points.cpp
    title: tests/daily_maximum_cocircular_points.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/geometry/MaximumCocircularPoints.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/MaximumCocircularPoints.hpp
  bundledCode: "#line 2 \"daily/geometry/MaximumCocircularPoints.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/MaximumCocircularPoints.hpp.html\n\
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
    #line 5 \"daily/geometry/MaximumCocircularPoints.hpp\"\n#include <cstddef>\n#line\
    \ 7 \"daily/geometry/MaximumCocircularPoints.hpp\"\n#include <numeric>\n#include\
    \ <optional>\n#include <span>\n#include <stdexcept>\n#include <tuple>\n#include\
    \ <utility>\n#include <vector>\n\nnamespace eez::daily {\n\nstruct CocircularWitness\
    \ {\n    std::size_t first,second;\n    std::int64_t offset_numerator,offset_denominator;\n\
    };\nstruct MaximumCocircularPoints {\n    std::vector<std::size_t> indices;\n\
    \    std::optional<CocircularWitness> circle;\n};\n\ninline MaximumCocircularPoints\
    \ maximum_cocircular_points(std::span<const IntPoint> points) {\n    using Id=std::size_t;\n\
    \    using I=std::int64_t;\n    using Fraction=std::pair<I,I>;\n    constexpr\
    \ I bound=1000000000;\n    for (const auto p:points)\n        if (p.x < -bound\
    \ || p.x > bound || p.y < -bound || p.y > bound)\n            throw std::invalid_argument(\"\
    maximum cocircular points coordinate outside [-1e9,1e9]\");\n    const Id n=points.size();\n\
    \    if (!n) return {};\n    std::vector<Id> order(n);\n    std::iota(order.begin(),order.end(),Id(0));\n\
    \    std::sort(order.begin(),order.end(),[&](Id a,Id b) {\n        return points[a]!=points[b]\
    \ ? points[a]<points[b] : a<b;\n    });\n    std::vector<Id> first{0};\n    for\
    \ (Id i=1;i<n;++i) if (points[order[i]]!=points[order[i-1]]) first.push_back(i);\n\
    \    first.push_back(n);\n    const auto u=first.size()-1;\n    if (u==1) return\
    \ {std::move(order),CocircularWitness{0,0,0,1}};\n    const auto point=[&](Id\
    \ i) {return points[order[first[i]]];};\n    const auto multiplicity=[&](Id i)\
    \ {return first[i+1]-first[i];};\n\n    // The center is a + (v + t * rot90(v))\
    \ / 2, with v=b-a.\n    const auto offset=[](IntPoint a,IntPoint b,IntPoint c)->std::optional<Fraction>\
    \ {\n        const auto den=cross(a,b,c);\n        if (!den) return std::nullopt;\n\
    \        const auto num=(c.x-a.x)*(c.x-b.x)+(c.y-a.y)*(c.y-b.y);\n        auto\
    \ g=std::gcd(num,den);\n        if (den<0) g=-g;\n        return Fraction{num/g,den/g};\n\
    \    };\n    Id ai=0,bi=1,best=0;\n    Fraction fraction{0,1};\n    std::vector<std::tuple<I,I,Id>>\
    \ shifts;\n    shifts.reserve(u-2);\n    for (Id i=0;i<u;++i) for (Id j=i+1;j<u;++j)\
    \ {\n        const Id seed=multiplicity(i)+multiplicity(j);\n        if (seed>best)\
    \ { best=seed; ai=i; bi=j; fraction={0,1}; }\n        shifts.clear();\n      \
    \  // Every circle is found from its first two distinct coordinate groups.\n \
    \       for (Id k=j+1;k<u;++k)\n            if (const auto t=offset(point(i),point(j),point(k)))\n\
    \                shifts.emplace_back(t->first,t->second,multiplicity(k));\n  \
    \      std::sort(shifts.begin(),shifts.end());\n        for (Id k=0;k<shifts.size();)\
    \ {\n            const auto [num,den,weight]=shifts[k++];\n            Id count=seed+weight;\n\
    \            while (k<shifts.size() && std::get<0>(shifts[k])==num && std::get<1>(shifts[k])==den)\n\
    \                count+=std::get<2>(shifts[k++]);\n            if (count>best)\
    \ {best=count;ai=i;bi=j;fraction={num,den};}\n        }\n    }\n\n    const auto\
    \ a=point(ai),b=point(bi);\n    MaximumCocircularPoints out;\n    out.circle=CocircularWitness{order[first[ai]],order[first[bi]],fraction.first,fraction.second};\n\
    \    out.indices.reserve(best);\n    for (Id i=0;i<n;++i)\n        if (points[i]==a\
    \ || points[i]==b || offset(a,b,points[i])==fraction)\n            out.indices.push_back(i);\n\
    \    return out;\n}\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/MaximumCocircularPoints.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/geometry/MaximumCocircularPoints.hpp.html\n\
    #include \"IntegerGeometry.hpp\"\n#include <algorithm>\n#include <cstddef>\n#include\
    \ <cstdint>\n#include <numeric>\n#include <optional>\n#include <span>\n#include\
    \ <stdexcept>\n#include <tuple>\n#include <utility>\n#include <vector>\n\nnamespace\
    \ eez::daily {\n\nstruct CocircularWitness {\n    std::size_t first,second;\n\
    \    std::int64_t offset_numerator,offset_denominator;\n};\nstruct MaximumCocircularPoints\
    \ {\n    std::vector<std::size_t> indices;\n    std::optional<CocircularWitness>\
    \ circle;\n};\n\ninline MaximumCocircularPoints maximum_cocircular_points(std::span<const\
    \ IntPoint> points) {\n    using Id=std::size_t;\n    using I=std::int64_t;\n\
    \    using Fraction=std::pair<I,I>;\n    constexpr I bound=1000000000;\n    for\
    \ (const auto p:points)\n        if (p.x < -bound || p.x > bound || p.y < -bound\
    \ || p.y > bound)\n            throw std::invalid_argument(\"maximum cocircular\
    \ points coordinate outside [-1e9,1e9]\");\n    const Id n=points.size();\n  \
    \  if (!n) return {};\n    std::vector<Id> order(n);\n    std::iota(order.begin(),order.end(),Id(0));\n\
    \    std::sort(order.begin(),order.end(),[&](Id a,Id b) {\n        return points[a]!=points[b]\
    \ ? points[a]<points[b] : a<b;\n    });\n    std::vector<Id> first{0};\n    for\
    \ (Id i=1;i<n;++i) if (points[order[i]]!=points[order[i-1]]) first.push_back(i);\n\
    \    first.push_back(n);\n    const auto u=first.size()-1;\n    if (u==1) return\
    \ {std::move(order),CocircularWitness{0,0,0,1}};\n    const auto point=[&](Id\
    \ i) {return points[order[first[i]]];};\n    const auto multiplicity=[&](Id i)\
    \ {return first[i+1]-first[i];};\n\n    // The center is a + (v + t * rot90(v))\
    \ / 2, with v=b-a.\n    const auto offset=[](IntPoint a,IntPoint b,IntPoint c)->std::optional<Fraction>\
    \ {\n        const auto den=cross(a,b,c);\n        if (!den) return std::nullopt;\n\
    \        const auto num=(c.x-a.x)*(c.x-b.x)+(c.y-a.y)*(c.y-b.y);\n        auto\
    \ g=std::gcd(num,den);\n        if (den<0) g=-g;\n        return Fraction{num/g,den/g};\n\
    \    };\n    Id ai=0,bi=1,best=0;\n    Fraction fraction{0,1};\n    std::vector<std::tuple<I,I,Id>>\
    \ shifts;\n    shifts.reserve(u-2);\n    for (Id i=0;i<u;++i) for (Id j=i+1;j<u;++j)\
    \ {\n        const Id seed=multiplicity(i)+multiplicity(j);\n        if (seed>best)\
    \ { best=seed; ai=i; bi=j; fraction={0,1}; }\n        shifts.clear();\n      \
    \  // Every circle is found from its first two distinct coordinate groups.\n \
    \       for (Id k=j+1;k<u;++k)\n            if (const auto t=offset(point(i),point(j),point(k)))\n\
    \                shifts.emplace_back(t->first,t->second,multiplicity(k));\n  \
    \      std::sort(shifts.begin(),shifts.end());\n        for (Id k=0;k<shifts.size();)\
    \ {\n            const auto [num,den,weight]=shifts[k++];\n            Id count=seed+weight;\n\
    \            while (k<shifts.size() && std::get<0>(shifts[k])==num && std::get<1>(shifts[k])==den)\n\
    \                count+=std::get<2>(shifts[k++]);\n            if (count>best)\
    \ {best=count;ai=i;bi=j;fraction={num,den};}\n        }\n    }\n\n    const auto\
    \ a=point(ai),b=point(bi);\n    MaximumCocircularPoints out;\n    out.circle=CocircularWitness{order[first[ai]],order[first[bi]],fraction.first,fraction.second};\n\
    \    out.indices.reserve(best);\n    for (Id i=0;i<n;++i)\n        if (points[i]==a\
    \ || points[i]==b || offset(a,b,points[i])==fraction)\n            out.indices.push_back(i);\n\
    \    return out;\n}\n\n} // namespace eez::daily\n"
  dependsOn:
  - daily/geometry/IntegerGeometry.hpp
  isVerificationFile: false
  path: daily/geometry/MaximumCocircularPoints.hpp
  requiredBy:
  - tests/daily_maximum_cocircular_points.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/geometry/MaximumCocircularPoints.hpp
layout: document
title: "\u540C\u3058\u5186\u5468\u4E0A\u306B\u4E57\u308B\u70B9\u306E\u6700\u5927\u6570\
  \u3068\u5186\u306E\u5FA9\u5143"
---

## 問題

整数座標の点列に対して、円周上に乗る点の個数が最大になる円と、その上の入力番号を求める。
同じ座標に複数の入力番号がある場合も、すべて別々に数える。

## API

- `eez::daily::maximum_cocircular_points(points)`：`IntPoint` の列を渡す。`indices` は円周上にある0-indexed 入力番号の昇順。空入力なら `indices` も空。
- `circle` は円を表す `CocircularWitness{first,second,offset_numerator,offset_denominator}`。空入力のときだけ `nullopt`。
- 点番号 `first,second` の座標を $a,b$、$v=b-a$、有理数 $$t=\texttt{offset\_numerator}/\texttt{offset\_denominator}$$ とすると（分母は正、既約）、円の中心は $a+(v+t\operatorname{rot90}(v))/2$。半径は中心から $a$ までの距離。$\operatorname{rot90}$ は反時計回り90度回転。
- 座標が1種類だけなら番号はともに0で、中心 $a+(1,0)$、半径 $1$。異なる座標がちょうど2種類なら、その2点を直径の両端にした円を返す。解が複数ある場合の選択は未規定。各座標は $[-10^9,10^9]$、範囲外なら `invalid_argument`。

~~~cpp
#include "daily/geometry/MaximumCocircularPoints.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    const IntPoint p[]{ {1,0},{0,1},{-1,0},{0,-1},{0,0},{1,0} };
    const auto r=maximum_cocircular_points(p);
    assert(r.circle && r.indices.size()==5);
}
~~~

## 計算量

異なる2点を固定し、それらと他の各点を通る円の中心を垂直二等分線上の有理数で表す。
中心が同じ候補をまとめ、座標の多重度を足す。

入力点数 $N$、異なる座標数 $U$ に対して時間 $O(N\log N+U^3\log U)$、領域 $O(N)$。$U$ が小さい場合向け。
