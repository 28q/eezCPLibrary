---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/geometry/IntegerGeometry.hpp
    title: "\u6574\u6570\u70B9\u30FB\u7DDA\u5206\u306E\u4F4D\u7F6E\u95A2\u4FC2"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_minimum_positive_triangle.cpp
    title: tests/daily_minimum_positive_triangle.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/geometry/MinimumPositiveTriangle.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/MinimumPositiveTriangle.hpp
  bundledCode: "#line 2 \"daily/geometry/MinimumPositiveTriangle.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/MinimumPositiveTriangle.hpp.html\n\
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
    #line 5 \"daily/geometry/MinimumPositiveTriangle.hpp\"\n#include <array>\n#include\
    \ <cstddef>\n#line 8 \"daily/geometry/MinimumPositiveTriangle.hpp\"\n#include\
    \ <numeric>\n#include <optional>\n#include <span>\n#include <stdexcept>\n#include\
    \ <utility>\n#include <vector>\n\nnamespace eez::daily {\n\nstruct MinimumPositiveTriangle\
    \ {\n    std::int64_t twice_area;\n    std::array<std::size_t,3> vertices;\n};\n\
    \ninline std::optional<MinimumPositiveTriangle> minimum_positive_triangle(\n \
    \   std::span<const IntPoint> points) {\n    using Z=std::size_t;\n    using I=std::int64_t;\n\
    \    std::vector<std::pair<IntPoint,Z>> p;\n    p.reserve(points.size());\n  \
    \  for (Z i=0;i<points.size();++i) {\n        const auto a=points[i];\n      \
    \  constexpr I bound=1000000000;\n        if (a.x < -bound || a.x > bound || a.y\
    \ < -bound || a.y > bound)\n            throw std::out_of_range(\"minimum triangle\
    \ coordinate out of range\");\n        p.emplace_back(a,i);\n    }\n    std::sort(p.begin(),p.end());\n\
    \    p.erase(std::unique(p.begin(),p.end(),[](const auto& a,const auto& b){return\
    \ a.first==b.first;}),p.end());\n    const auto n=p.size();\n    if (n<3) return\
    \ std::nullopt;\n\n    struct Event { IntPoint d; Z a,b; };\n    std::vector<Event>\
    \ events;\n    const auto a=n%2?n:n/2,b=n%2?(n-1)/2:n-1;\n    if (a>events.max_size()/b)\
    \ throw std::length_error(\"too many minimum triangle events\");\n    events.reserve(a*b);\n\
    \    for (Z i=0;i<n;++i) for (auto j=i+1;j<n;++j) {\n        const auto x=p[i].first,y=p[j].first;\n\
    \        events.push_back({{y.x-x.x,y.y-x.y},i,j});\n    }\n    auto turn=[](IntPoint\
    \ a,IntPoint b){return a.x*b.y-a.y*b.x;};\n    // All event angles lie in (-pi/2,\
    \ pi/2]. Initially the projections\n    // just after -pi/2 are ordered by (x,y);\
    \ equal blocks reverse at each event.\n    std::sort(events.begin(),events.end(),[&](const\
    \ Event& a,const Event& b){return turn(a.d,b.d)>0;});\n    std::vector<Z> order(n),position(n);\n\
    \    std::iota(order.begin(),order.end(),Z{0});\n    std::iota(position.begin(),position.end(),Z{0});\n\
    \    std::vector<std::pair<Z,Z>> blocks;\n    std::optional<MinimumPositiveTriangle>\
    \ best;\n    auto evaluate=[&](Z l,Z r) {\n        auto d=squared_distance(p[order[l]].first,p[order[l+1]].first);\n\
    \        auto x=l;\n        for (Z i=l+1;i<r;++i) {\n            const auto alt=squared_distance(p[order[i]].first,p[order[i+1]].first);\n\
    \            if (alt<d) {d=alt;x=i;}\n        }\n        auto consider=[&](Z i)\
    \ {\n            const auto a=order[x],b=order[x+1],c=order[i];\n            const\
    \ auto value=cross(p[a].first,p[b].first,p[c].first);\n            const auto\
    \ area=value<0?-value:value;\n            if (area && (!best || area<best->twice_area))\n\
    \                best=MinimumPositiveTriangle{area,{p[a].second,p[b].second,p[c].second}};\n\
    \        };\n        if (l) consider(l-1);\n        if (r+1<n) consider(r+1);\n\
    \        std::reverse(order.begin()+l,order.begin()+r+1);\n        for (Z i=l;i<=r;++i)\
    \ position[order[i]]=i;\n    };\n    for (Z i=0;i<events.size();) {\n        const\
    \ auto d=events[i].d;\n        blocks.clear();\n        do {\n            const\
    \ auto& q=events[i++];\n            const auto a=position[q.a],b=position[q.b];\n\
    \            blocks.emplace_back(std::min(a,b),std::max(a,b));\n        } while\
    \ (i<events.size() && turn(d,events[i].d)==0);\n        std::sort(blocks.begin(),blocks.end());\n\
    \        auto [l,r]=blocks[0];\n        for (Z j=1;j<blocks.size();++j) {\n  \
    \          const auto [a,b]=blocks[j];\n            if (a<=r) r=std::max(r,b);\n\
    \            else {evaluate(l,r);l=a;r=b;}\n        }\n        evaluate(l,r);\n\
    \    }\n    return best;\n}\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/MinimumPositiveTriangle.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/geometry/MinimumPositiveTriangle.hpp.html\n\
    #include \"IntegerGeometry.hpp\"\n#include <algorithm>\n#include <array>\n#include\
    \ <cstddef>\n#include <cstdint>\n#include <numeric>\n#include <optional>\n#include\
    \ <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace\
    \ eez::daily {\n\nstruct MinimumPositiveTriangle {\n    std::int64_t twice_area;\n\
    \    std::array<std::size_t,3> vertices;\n};\n\ninline std::optional<MinimumPositiveTriangle>\
    \ minimum_positive_triangle(\n    std::span<const IntPoint> points) {\n    using\
    \ Z=std::size_t;\n    using I=std::int64_t;\n    std::vector<std::pair<IntPoint,Z>>\
    \ p;\n    p.reserve(points.size());\n    for (Z i=0;i<points.size();++i) {\n \
    \       const auto a=points[i];\n        constexpr I bound=1000000000;\n     \
    \   if (a.x < -bound || a.x > bound || a.y < -bound || a.y > bound)\n        \
    \    throw std::out_of_range(\"minimum triangle coordinate out of range\");\n\
    \        p.emplace_back(a,i);\n    }\n    std::sort(p.begin(),p.end());\n    p.erase(std::unique(p.begin(),p.end(),[](const\
    \ auto& a,const auto& b){return a.first==b.first;}),p.end());\n    const auto\
    \ n=p.size();\n    if (n<3) return std::nullopt;\n\n    struct Event { IntPoint\
    \ d; Z a,b; };\n    std::vector<Event> events;\n    const auto a=n%2?n:n/2,b=n%2?(n-1)/2:n-1;\n\
    \    if (a>events.max_size()/b) throw std::length_error(\"too many minimum triangle\
    \ events\");\n    events.reserve(a*b);\n    for (Z i=0;i<n;++i) for (auto j=i+1;j<n;++j)\
    \ {\n        const auto x=p[i].first,y=p[j].first;\n        events.push_back({{y.x-x.x,y.y-x.y},i,j});\n\
    \    }\n    auto turn=[](IntPoint a,IntPoint b){return a.x*b.y-a.y*b.x;};\n  \
    \  // All event angles lie in (-pi/2, pi/2]. Initially the projections\n    //\
    \ just after -pi/2 are ordered by (x,y); equal blocks reverse at each event.\n\
    \    std::sort(events.begin(),events.end(),[&](const Event& a,const Event& b){return\
    \ turn(a.d,b.d)>0;});\n    std::vector<Z> order(n),position(n);\n    std::iota(order.begin(),order.end(),Z{0});\n\
    \    std::iota(position.begin(),position.end(),Z{0});\n    std::vector<std::pair<Z,Z>>\
    \ blocks;\n    std::optional<MinimumPositiveTriangle> best;\n    auto evaluate=[&](Z\
    \ l,Z r) {\n        auto d=squared_distance(p[order[l]].first,p[order[l+1]].first);\n\
    \        auto x=l;\n        for (Z i=l+1;i<r;++i) {\n            const auto alt=squared_distance(p[order[i]].first,p[order[i+1]].first);\n\
    \            if (alt<d) {d=alt;x=i;}\n        }\n        auto consider=[&](Z i)\
    \ {\n            const auto a=order[x],b=order[x+1],c=order[i];\n            const\
    \ auto value=cross(p[a].first,p[b].first,p[c].first);\n            const auto\
    \ area=value<0?-value:value;\n            if (area && (!best || area<best->twice_area))\n\
    \                best=MinimumPositiveTriangle{area,{p[a].second,p[b].second,p[c].second}};\n\
    \        };\n        if (l) consider(l-1);\n        if (r+1<n) consider(r+1);\n\
    \        std::reverse(order.begin()+l,order.begin()+r+1);\n        for (Z i=l;i<=r;++i)\
    \ position[order[i]]=i;\n    };\n    for (Z i=0;i<events.size();) {\n        const\
    \ auto d=events[i].d;\n        blocks.clear();\n        do {\n            const\
    \ auto& q=events[i++];\n            const auto a=position[q.a],b=position[q.b];\n\
    \            blocks.emplace_back(std::min(a,b),std::max(a,b));\n        } while\
    \ (i<events.size() && turn(d,events[i].d)==0);\n        std::sort(blocks.begin(),blocks.end());\n\
    \        auto [l,r]=blocks[0];\n        for (Z j=1;j<blocks.size();++j) {\n  \
    \          const auto [a,b]=blocks[j];\n            if (a<=r) r=std::max(r,b);\n\
    \            else {evaluate(l,r);l=a;r=b;}\n        }\n        evaluate(l,r);\n\
    \    }\n    return best;\n}\n\n} // namespace eez::daily\n"
  dependsOn:
  - daily/geometry/IntegerGeometry.hpp
  isVerificationFile: false
  path: daily/geometry/MinimumPositiveTriangle.hpp
  requiredBy:
  - tests/daily_minimum_positive_triangle.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/geometry/MinimumPositiveTriangle.hpp
layout: document
title: "\u6B63\u306E\u9762\u7A4D\u304C\u6700\u5C0F\u3068\u306A\u308B\u4E09\u89D2\u5F62"
---

## 問題

整数座標の点列に対して、入力から3点を選んで作れる正の面積の三角形のうち、最小面積のものを求める。

## API

- `minimum_positive_triangle(points)`：`std::span<const IntPoint>` を渡す。各座標成分の絶対値は $10^9$ 以下（超過は `std::out_of_range`）。同一座標では入力番号が最小のものを代表にする。凸包の頂点に限らず、内部の点も候補になる。
- 結果は `std::optional<MinimumPositiveTriangle>`。`twice_area` は最小面積の2倍を符号付き64ビットで返し、`vertices` は3点の元の0始まり番号（昇順・向きは保証しない）。正の面積を持つ候補がなければ `std::nullopt`。

~~~cpp
#include "daily/geometry/MinimumPositiveTriangle.hpp"
#include <cassert>
int main() {
    const eez::daily::IntPoint points[] = { {0,0}, {2,0}, {0,2}, {1,0} };
    const auto a=eez::daily::minimum_positive_triangle(points);
    assert(a && a->twice_area==2);
}
~~~

## 計算量

入力点数を $N$、異なる点数を $U$ とする。$U<3$ なら点の検査・整列だけを行う。$U\ge3$ の時間は $O(N\log N+U^2\log U)$、追加領域は $O(N+U^2)$。異なる点の対ごとにイベント1件を保持する。イベント数がベクトルの上限を超えると `std::length_error`。

射影軸を半回転させ、同じ射影値になる点のブロックを直線の向きごとに見つける。底辺はブロック内の最短の隣接点対、高さは射影順で直前または直後の別ブロックの点で最小になる。浮動小数点は使わない。

参考：[平面配置による最小面積三角形の考え方](https://geometry.inf.ethz.ch/gca16-9.pdf)
