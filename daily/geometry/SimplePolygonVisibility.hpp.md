---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/geometry/ArgumentSort.hpp
    title: "\u6574\u6570\u70B9\u306E\u504F\u89D2\u30BD\u30FC\u30C8"
  - icon: ':heavy_check_mark:'
    path: daily/geometry/IntegerGeometry.hpp
    title: "\u6574\u6570\u70B9\u30FB\u7DDA\u5206\u306E\u4F4D\u7F6E\u95A2\u4FC2"
  - icon: ':warning:'
    path: daily/geometry/SimplePolygon.hpp
    title: "\u5358\u7D14\u591A\u89D2\u5F62\u306E\u9762\u7A4D\u3068\u5185\u5916\u5224\
      \u5B9A"
  - icon: ':warning:'
    path: daily/math/RationalCompare.hpp
    title: "\u6709\u7406\u6570\u306E\u53B3\u5BC6\u6BD4\u8F03"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_simple_polygon_visibility.cpp
    title: tests/daily_simple_polygon_visibility.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/geometry/SimplePolygonVisibility.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/SimplePolygonVisibility.hpp
  bundledCode: "#line 2 \"daily/geometry/SimplePolygonVisibility.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/SimplePolygonVisibility.hpp.html\n\
    #line 2 \"daily/math/RationalCompare.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/RationalCompare.hpp.html\n\
    #include <cstdint>\n#include <stdexcept>\n\nnamespace eez::daily {\n\n// Compare\
    \ a/b and c/d without forming cross-products. Denominators must be nonzero.\n\
    constexpr int rational_compare(std::int64_t a, std::int64_t b,\n             \
    \                  std::int64_t c, std::int64_t d) {\n    using U = std::uint64_t;\n\
    \    if (!b || !d) throw std::invalid_argument(\"zero rational denominator\");\n\
    \    const auto magnitude = [](std::int64_t x) {\n        const auto y = static_cast<U>(x);\n\
    \        return x < 0 ? U{0} - y : y;\n    };\n    const bool na = a != 0 && ((a\
    \ < 0) != (b < 0));\n    const bool nc = c != 0 && ((c < 0) != (d < 0));\n   \
    \ if (na != nc) return na ? -1 : 1;\n    int sign = na ? -1 : 1;\n    U p = magnitude(a),\
    \ q = magnitude(b), r = magnitude(c), s = magnitude(d);\n    while (true) {\n\
    \        const U i = p / q, j = r / s;\n        if (i != j) return i < j ? -sign\
    \ : sign;\n        const U x = p % q, y = r % s;\n        if (!x || !y) return\
    \ x == y ? 0 : (!x ? -sign : sign);\n        p = q; q = x;\n        r = s; s =\
    \ y;\n        sign = -sign;\n    }\n}\n\n} // namespace eez::daily\n#line 2 \"\
    daily/geometry/ArgumentSort.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/ArgumentSort.hpp.html\n\
    #include <algorithm>\n#line 5 \"daily/geometry/ArgumentSort.hpp\"\n#include <vector>\n\
    \nnamespace eez::daily {\n\n// Integer x,y in [-2e9,2e9]. Angle in (-pi,pi], and\
    \ the origin has angle zero.\nstruct ArgumentLess {\n    template<class Point>\n\
    \    constexpr bool operator()(const Point& a, const Point& b) const {\n     \
    \   auto sector = [](const auto& p) {\n            if (p.y < 0) return 0;\n  \
    \          if (p.y > 0) return 2;\n            return p.x < 0 ? 3 : 1;\n     \
    \   };\n        const int x = sector(a), y = sector(b);\n        if (x != y) return\
    \ x < y;\n        return std::int64_t(a.x) * std::int64_t(b.y) > std::int64_t(a.y)\
    \ * std::int64_t(b.x);\n    }\n};\n\ntemplate<class Point>\nvoid sort_by_argument(std::vector<Point>&\
    \ p) {\n    std::stable_sort(p.begin(), p.end(), ArgumentLess{});\n}\n\n} // namespace\
    \ eez::daily\n#line 2 \"daily/geometry/SimplePolygon.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/SimplePolygon.hpp.html\n\
    #line 2 \"daily/geometry/IntegerGeometry.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/IntegerGeometry.hpp.html\n\
    #line 4 \"daily/geometry/IntegerGeometry.hpp\"\n#include <compare>\n#line 6 \"\
    daily/geometry/IntegerGeometry.hpp\"\n\nnamespace eez::daily {\n\n// Each coordinate\
    \ must lie in [-10^9, 10^9].\nstruct IntPoint {\n    std::int64_t x, y;\n    friend\
    \ auto operator<=>(const IntPoint&, const IntPoint&) = default;\n};\n\nconstexpr\
    \ std::int64_t cross(IntPoint a, IntPoint b, IntPoint c) {\n    return (b.x -\
    \ a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x);\n}\nconstexpr int orientation(IntPoint\
    \ a, IntPoint b, IntPoint c) {\n    auto v = cross(a, b, c);\n    return (v >\
    \ 0) - (v < 0);\n}\nconstexpr bool on_segment(IntPoint a, IntPoint b, IntPoint\
    \ p) {\n    return cross(a, b, p) == 0 && std::min(a, b) <= p && p <= std::max(a,\
    \ b);\n}\nconstexpr std::int64_t squared_distance(IntPoint a, IntPoint b) {\n\
    \    auto x = a.x - b.x, y = a.y - b.y;\n    return x * x + y * y;\n}\n\nenum\
    \ class SegmentRelation { disjoint, touch, proper_cross, overlap };\nconstexpr\
    \ SegmentRelation segment_relation(IntPoint a, IntPoint b, IntPoint c, IntPoint\
    \ d) {\n    using R = SegmentRelation;\n    int x = orientation(a, b, c), y =\
    \ orientation(a, b, d);\n    int u = orientation(c, d, a), v = orientation(c,\
    \ d, b);\n    if (!(x || y || u || v)) {\n        auto lo = std::max(std::min(a,\
    \ b), std::min(c, d));\n        auto hi = std::min(std::max(a, b), std::max(c,\
    \ d));\n        return hi < lo ? R::disjoint : hi == lo ? R::touch : R::overlap;\n\
    \    }\n    if (x * y < 0 && u * v < 0) return R::proper_cross;\n    if (on_segment(a,\
    \ b, c) || on_segment(a, b, d) ||\n        on_segment(c, d, a) || on_segment(c,\
    \ d, b)) return R::touch;\n    return R::disjoint;\n}\n\n} // namespace eez::daily\n\
    #line 4 \"daily/geometry/SimplePolygon.hpp\"\n#include <cstddef>\n#line 6 \"daily/geometry/SimplePolygon.hpp\"\
    \n#include <limits>\n#include <span>\n#line 9 \"daily/geometry/SimplePolygon.hpp\"\
    \n#include <utility>\n\nnamespace eez::daily {\n\ninline std::int64_t signed_area_twice(std::span<const\
    \ IntPoint> p) {\n    std::int64_t sum = 0;\n    for (std::size_t i = 0, j = p.empty()\
    \ ? 0 : p.size() - 1; i < p.size(); j = i++) {\n        const auto a = p[j], b\
    \ = p[i];\n        const auto v = a.x * b.y - a.y * b.x;\n        if ((v > 0 &&\
    \ sum > std::numeric_limits<std::int64_t>::max() - v) ||\n            (v < 0 &&\
    \ sum < std::numeric_limits<std::int64_t>::min() - v))\n            throw std::overflow_error(\"\
    polygon signed area prefix overflows\");\n        sum += v;\n    }\n    return\
    \ sum;\n}\n\nenum class PolygonLocation { outside, boundary, inside };\ninline\
    \ PolygonLocation polygon_location(std::span<const IntPoint> p, IntPoint q) {\n\
    \    bool inside = false;\n    for (std::size_t i = 0, j = p.empty() ? 0 : p.size()\
    \ - 1; i < p.size(); j = i++) {\n        auto a = p[j], b = p[i];\n        if\
    \ (on_segment(a, b, q)) return PolygonLocation::boundary;\n        if (a.y > b.y)\
    \ std::swap(a, b);\n        if (a.y <= q.y && q.y < b.y && cross(a, b, q) > 0)\
    \ inside = !inside;\n    }\n    return inside ? PolygonLocation::inside : PolygonLocation::outside;\n\
    }\n\n} // namespace eez::daily\n#line 9 \"daily/geometry/SimplePolygonVisibility.hpp\"\
    \n#include <numeric>\n#include <optional>\n#include <set>\n#line 16 \"daily/geometry/SimplePolygonVisibility.hpp\"\
    \n\nnamespace eez::daily {\n\nstruct VisibilityRayHit {\n    IntPoint direction;\n\
    \    std::int64_t numerator,denominator;\n    std::size_t edge;\n};\nstruct SimplePolygonVisibility\
    \ {\n    IntPoint origin;\n    std::vector<VisibilityRayHit> boundary;\n\n   \
    \ std::pair<long double,long double> approximate_point(std::size_t i) const {\n\
    \        const auto& r=boundary.at(i);\n        const auto scale=static_cast<long\
    \ double>(r.numerator)/r.denominator;\n        return {origin.x+scale*r.direction.x,origin.y+scale*r.direction.y};\n\
    \    }\n    long double approximate_area() const {\n        long double twice=0;\n\
    \        for (std::size_t i=0,j=boundary.empty() ? 0 : boundary.size()-1;i<boundary.size();j=i++)\
    \ {\n            const auto a=boundary[j],b=boundary[i];\n            const auto\
    \ x=a.direction,y=b.direction;\n            const auto scale=(static_cast<long\
    \ double>(a.numerator)/a.denominator)\n                            *(static_cast<long\
    \ double>(b.numerator)/b.denominator);\n            twice+=scale*(x.x*y.y-x.y*y.x);\n\
    \        }\n        return twice/2;\n    }\n};\n\n// Boundary of the regularized\
    \ visibility region in a hole-free simple polygon.\ninline std::optional<SimplePolygonVisibility>\n\
    simple_polygon_visibility(std::span<const IntPoint> p,IntPoint eye) {\n    using\
    \ Id=std::size_t;\n    using I=std::int64_t;\n    const auto validate=[](IntPoint\
    \ a) {\n        constexpr I b=500000000;\n        if (a.x < -b || a.x > b || a.y\
    \ < -b || a.y > b)\n            throw std::invalid_argument(\"simple polygon visibility:\
    \ coordinate outside [-5e8,5e8]\");\n    };\n    validate(eye);\n    for (const\
    \ auto a:p) validate(a);\n    if (p.size()<3 || polygon_location(p,eye)!=PolygonLocation::inside)\
    \ return std::nullopt;\n    const Id n=p.size();\n    const auto det=[](IntPoint\
    \ a,IntPoint b) {return a.x*b.y-a.y*b.x;};\n    const auto plus=[](IntPoint a,IntPoint\
    \ b)->IntPoint {return {a.x+b.x,a.y+b.y};};\n    const auto sub=[](IntPoint a,IntPoint\
    \ b)->IntPoint {return {a.x-b.x,a.y-b.y};};\n    std::vector<IntPoint> rel,directions;\n\
    \    rel.reserve(n);\n    directions.reserve(n);\n    for (const auto a:p) {\n\
    \        const auto z=sub(a,eye);\n        const auto g=std::gcd(z.x,z.y);\n \
    \       rel.push_back(z);\n        directions.push_back({z.x/g,z.y/g});\n    }\n\
    \    auto rays=directions;\n    std::sort(rays.begin(),rays.end(),ArgumentLess{});\n\
    \    rays.erase(std::unique(rays.begin(),rays.end()),rays.end());\n    const Id\
    \ m=rays.size();\n    const auto ray_id=[&](IntPoint a) {return Id(std::lower_bound(rays.begin(),rays.end(),a,ArgumentLess{})-rays.begin());};\n\
    \    const auto next_vertex=[&](Id i){return i+1==n ? 0 : i+1;};\n    std::vector<std::vector<Id>>\
    \ enter(m),leave(m);\n    std::vector<Id> wrap;\n    for (Id i=0;i<n;++i) {\n\
    \        const Id j=next_vertex(i);\n        const auto d=det(rel[i],rel[j]);\n\
    \        if (d==0) continue; // radial edge has no open angular interval\n   \
    \     Id a=ray_id(directions[i]),b=ray_id(directions[j]);\n        if (d<0) std::swap(a,b);\n\
    \        enter[a].push_back(i);\n        leave[b].push_back(i);\n        if (a>b)\
    \ wrap.push_back(i);\n    }\n\n    auto mid=plus(rays.back(),rays.front());\n\
    \    const auto parameter=[&](IntPoint ray,Id e) {\n        const auto a=rel[e],b=rel[next_vertex(e)];\n\
    \        return std::pair{det(a,b),det(ray,sub(b,a))};\n    };\n    auto less=[&](Id\
    \ a,Id b) {\n        if (a==b) return false;\n        const auto x=parameter(mid,a),y=parameter(mid,b);\n\
    \        const int c=rational_compare(x.first,x.second,y.first,y.second);\n  \
    \      return c ? c<0 : a<b;\n    };\n    std::set<Id,decltype(less)> active(less);\n\
    \    std::vector<decltype(active)::iterator> where(n,active.end());\n    for (const\
    \ auto e:wrap) where[e]=active.insert(e).first;\n\n    SimplePolygonVisibility\
    \ out{eye,{}};\n    const auto same=[](const VisibilityRayHit& a,const VisibilityRayHit&\
    \ b) {\n        return a.direction==b.direction && a.numerator==b.numerator &&\
    \ a.denominator==b.denominator;\n    };\n    const auto push=[&](IntPoint d,Id\
    \ e) {\n        const auto [num,den]=parameter(d,e);\n        auto g=std::gcd(num,den);\n\
    \        if (den<0) g=-g;\n        const VisibilityRayHit hit{d,num/g,den/g,e};\n\
    \        if (out.boundary.empty() || !same(out.boundary.back(),hit)) out.boundary.push_back(hit);\n\
    \    };\n    for (Id i=0;i<m;++i) {\n        for (const auto e:leave[i]) active.erase(where[e]);\n\
    \        const auto l=rays[i],r=rays[i+1==m ? 0 : i+1];\n        // Surviving\
    \ edges cannot exchange order without intersecting inside the polygon.\n     \
    \   mid=plus(l,r);\n        for (const auto e:enter[i]) where[e]=active.insert(e).first;\n\
    \        if (active.empty()) throw std::invalid_argument(\"invalid polygon visibility\
    \ boundary\");\n        const auto e=*active.begin();\n        push(l,e);\n  \
    \      push(r,e);\n    }\n    if (out.boundary.size()>1 && same(out.boundary.front(),out.boundary.back()))\
    \ out.boundary.pop_back();\n    return out;\n}\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/SimplePolygonVisibility.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/geometry/SimplePolygonVisibility.hpp.html\n\
    #include \"../math/RationalCompare.hpp\"\n#include \"ArgumentSort.hpp\"\n#include\
    \ \"SimplePolygon.hpp\"\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n\
    #include <numeric>\n#include <optional>\n#include <set>\n#include <span>\n#include\
    \ <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\
    \nstruct VisibilityRayHit {\n    IntPoint direction;\n    std::int64_t numerator,denominator;\n\
    \    std::size_t edge;\n};\nstruct SimplePolygonVisibility {\n    IntPoint origin;\n\
    \    std::vector<VisibilityRayHit> boundary;\n\n    std::pair<long double,long\
    \ double> approximate_point(std::size_t i) const {\n        const auto& r=boundary.at(i);\n\
    \        const auto scale=static_cast<long double>(r.numerator)/r.denominator;\n\
    \        return {origin.x+scale*r.direction.x,origin.y+scale*r.direction.y};\n\
    \    }\n    long double approximate_area() const {\n        long double twice=0;\n\
    \        for (std::size_t i=0,j=boundary.empty() ? 0 : boundary.size()-1;i<boundary.size();j=i++)\
    \ {\n            const auto a=boundary[j],b=boundary[i];\n            const auto\
    \ x=a.direction,y=b.direction;\n            const auto scale=(static_cast<long\
    \ double>(a.numerator)/a.denominator)\n                            *(static_cast<long\
    \ double>(b.numerator)/b.denominator);\n            twice+=scale*(x.x*y.y-x.y*y.x);\n\
    \        }\n        return twice/2;\n    }\n};\n\n// Boundary of the regularized\
    \ visibility region in a hole-free simple polygon.\ninline std::optional<SimplePolygonVisibility>\n\
    simple_polygon_visibility(std::span<const IntPoint> p,IntPoint eye) {\n    using\
    \ Id=std::size_t;\n    using I=std::int64_t;\n    const auto validate=[](IntPoint\
    \ a) {\n        constexpr I b=500000000;\n        if (a.x < -b || a.x > b || a.y\
    \ < -b || a.y > b)\n            throw std::invalid_argument(\"simple polygon visibility:\
    \ coordinate outside [-5e8,5e8]\");\n    };\n    validate(eye);\n    for (const\
    \ auto a:p) validate(a);\n    if (p.size()<3 || polygon_location(p,eye)!=PolygonLocation::inside)\
    \ return std::nullopt;\n    const Id n=p.size();\n    const auto det=[](IntPoint\
    \ a,IntPoint b) {return a.x*b.y-a.y*b.x;};\n    const auto plus=[](IntPoint a,IntPoint\
    \ b)->IntPoint {return {a.x+b.x,a.y+b.y};};\n    const auto sub=[](IntPoint a,IntPoint\
    \ b)->IntPoint {return {a.x-b.x,a.y-b.y};};\n    std::vector<IntPoint> rel,directions;\n\
    \    rel.reserve(n);\n    directions.reserve(n);\n    for (const auto a:p) {\n\
    \        const auto z=sub(a,eye);\n        const auto g=std::gcd(z.x,z.y);\n \
    \       rel.push_back(z);\n        directions.push_back({z.x/g,z.y/g});\n    }\n\
    \    auto rays=directions;\n    std::sort(rays.begin(),rays.end(),ArgumentLess{});\n\
    \    rays.erase(std::unique(rays.begin(),rays.end()),rays.end());\n    const Id\
    \ m=rays.size();\n    const auto ray_id=[&](IntPoint a) {return Id(std::lower_bound(rays.begin(),rays.end(),a,ArgumentLess{})-rays.begin());};\n\
    \    const auto next_vertex=[&](Id i){return i+1==n ? 0 : i+1;};\n    std::vector<std::vector<Id>>\
    \ enter(m),leave(m);\n    std::vector<Id> wrap;\n    for (Id i=0;i<n;++i) {\n\
    \        const Id j=next_vertex(i);\n        const auto d=det(rel[i],rel[j]);\n\
    \        if (d==0) continue; // radial edge has no open angular interval\n   \
    \     Id a=ray_id(directions[i]),b=ray_id(directions[j]);\n        if (d<0) std::swap(a,b);\n\
    \        enter[a].push_back(i);\n        leave[b].push_back(i);\n        if (a>b)\
    \ wrap.push_back(i);\n    }\n\n    auto mid=plus(rays.back(),rays.front());\n\
    \    const auto parameter=[&](IntPoint ray,Id e) {\n        const auto a=rel[e],b=rel[next_vertex(e)];\n\
    \        return std::pair{det(a,b),det(ray,sub(b,a))};\n    };\n    auto less=[&](Id\
    \ a,Id b) {\n        if (a==b) return false;\n        const auto x=parameter(mid,a),y=parameter(mid,b);\n\
    \        const int c=rational_compare(x.first,x.second,y.first,y.second);\n  \
    \      return c ? c<0 : a<b;\n    };\n    std::set<Id,decltype(less)> active(less);\n\
    \    std::vector<decltype(active)::iterator> where(n,active.end());\n    for (const\
    \ auto e:wrap) where[e]=active.insert(e).first;\n\n    SimplePolygonVisibility\
    \ out{eye,{}};\n    const auto same=[](const VisibilityRayHit& a,const VisibilityRayHit&\
    \ b) {\n        return a.direction==b.direction && a.numerator==b.numerator &&\
    \ a.denominator==b.denominator;\n    };\n    const auto push=[&](IntPoint d,Id\
    \ e) {\n        const auto [num,den]=parameter(d,e);\n        auto g=std::gcd(num,den);\n\
    \        if (den<0) g=-g;\n        const VisibilityRayHit hit{d,num/g,den/g,e};\n\
    \        if (out.boundary.empty() || !same(out.boundary.back(),hit)) out.boundary.push_back(hit);\n\
    \    };\n    for (Id i=0;i<m;++i) {\n        for (const auto e:leave[i]) active.erase(where[e]);\n\
    \        const auto l=rays[i],r=rays[i+1==m ? 0 : i+1];\n        // Surviving\
    \ edges cannot exchange order without intersecting inside the polygon.\n     \
    \   mid=plus(l,r);\n        for (const auto e:enter[i]) where[e]=active.insert(e).first;\n\
    \        if (active.empty()) throw std::invalid_argument(\"invalid polygon visibility\
    \ boundary\");\n        const auto e=*active.begin();\n        push(l,e);\n  \
    \      push(r,e);\n    }\n    if (out.boundary.size()>1 && same(out.boundary.front(),out.boundary.back()))\
    \ out.boundary.pop_back();\n    return out;\n}\n\n} // namespace eez::daily\n"
  dependsOn:
  - daily/math/RationalCompare.hpp
  - daily/geometry/ArgumentSort.hpp
  - daily/geometry/SimplePolygon.hpp
  - daily/geometry/IntegerGeometry.hpp
  isVerificationFile: false
  path: daily/geometry/SimplePolygonVisibility.hpp
  requiredBy:
  - tests/daily_simple_polygon_visibility.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/geometry/SimplePolygonVisibility.hpp
layout: document
title: "\u5358\u7D14\u591A\u89D2\u5F62\u306E\u5185\u90E8\u304B\u3089\u898B\u3048\u308B\
  \u9818\u57DF\u306E\u5883\u754C"
---

## 問題

穴のない単純多角形と内部の視点 $q$ に対して、$q$ から多角形の外に出ずに線分を引ける領域の境界を求める。
面積を持たない針状の部分は除く（可視領域の内部の閉包を返す）。

## API

- `eez::daily::simple_polygon_visibility(polygon,eye)`：整数頂点を周回順に渡す。時計回り・反時計回りとも可。終端に始点を繰り返さない。単純性は前提で検査しない。
- 視点が境界上・外部にある場合、または頂点3個未満なら `std::nullopt`。ただし、その場合も座標範囲を先に検査する。
- `boundary` は反時計回りの循環頂点列。`origin` は視点。各 `VisibilityRayHit` の正確な座標は $q+\mathrm{direction}\cdot\mathrm{numerator}/\mathrm{denominator}$。 比 `numerator/denominator` は正の分母を持つ既約分数。`edge` はその点の乗る入力辺の始点の 0-indexed 番号（最後の辺は末尾から先頭）。共線な中間頂点を含み得る。
- `approximate_point(i)` と `approximate_area()` は `long double` の近似値。`approximate_point(i)` は境界列での 0-indexed 添字を取り、範囲外は `std::out_of_range`。入力の各座標は $[-5\times10^8,5\times10^8]$。範囲外は `invalid_argument`。

~~~cpp
#include "daily/geometry/SimplePolygonVisibility.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    const IntPoint square[]{ {0,0},{4,0},{4,4},{0,4} };
    const auto v=simple_polygon_visibility(square,{2,1});
    assert(v && v->boundary.size()==4 && v->approximate_area()==16);
}
~~~

## 計算量

視点から各頂点への方向を偏角順に走査する。
隣り合う方向の間では、レイと交わる辺の距離順序は変わらない。
最前面の辺と区間両端のレイとの交点を頂点にする。

頂点数 $N$ に対して時間 $O(N\log N)$、領域 $O(N)$。近似面積の計算は出力頂点数に線形。

参考：[CGAL 2D Visibility の可視領域と正則化の定義](https://doc.cgal.org/latest/Visibility_2/)。
