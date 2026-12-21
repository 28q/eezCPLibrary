---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/geometry/IntegerGeometry.hpp
    title: "\u6574\u6570\u70B9\u30FB\u7DDA\u5206\u306E\u4F4D\u7F6E\u95A2\u4FC2"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_offline_ray_segment_hits.cpp
    title: tests/daily_offline_ray_segment_hits.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/geometry/OfflineRaySegmentHits.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/OfflineRaySegmentHits.hpp
  bundledCode: "#line 2 \"daily/geometry/OfflineRaySegmentHits.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/OfflineRaySegmentHits.hpp.html\n\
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
    #line 5 \"daily/geometry/OfflineRaySegmentHits.hpp\"\n#include <cstddef>\n#line\
    \ 7 \"daily/geometry/OfflineRaySegmentHits.hpp\"\n#include <limits>\n#include\
    \ <map>\n#include <numeric>\n#include <optional>\n#include <span>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\nstruct RayHitSegment\
    \ { IntPoint a,b; };\nstruct FirstRaySegmentHit { std::size_t segment; std::uint64_t\
    \ numerator,denominator; };\n\nnamespace ray_hits_detail {\nusing I=std::int64_t;\n\
    using U=std::uint64_t;\nusing Z=std::size_t;\ninline I turn(IntPoint a,IntPoint\
    \ b) { return a.x*b.y-a.y*b.x; }\ninline bool half(IntPoint p) { return p.y<0\
    \ || (!p.y && p.x<0); }\nstruct Angle {\n    bool operator()(IntPoint a,IntPoint\
    \ b) const {\n        if (half(a)!=half(b)) return half(a)<half(b);\n        return\
    \ turn(a,b)>0;\n    }\n};\ninline std::pair<U,U> product(U a,U b) {\n    constexpr\
    \ U mask=(U{1}<<32)-1;\n    const U x=a&mask,y=a>>32,u=b&mask,v=b>>32;\n    const\
    \ U low=x*u,middle=y*u+(low>>32),tail=x*v+(middle&mask);\n    return {y*v+(middle>>32)+(tail>>32),(tail<<32)|(low&mask)};\n\
    }\ninline bool closer(FirstRaySegmentHit a,FirstRaySegmentHit b) {\n    const\
    \ auto x=product(a.numerator,b.denominator),y=product(b.numerator,a.denominator);\n\
    \    return x!=y?x<y:a.segment<b.segment;\n}\n} // namespace ray_hits_detail\n\
    \ninline std::vector<std::optional<FirstRaySegmentHit>> offline_ray_segment_hits(\n\
    \    IntPoint origin,std::span<const RayHitSegment> segments,std::span<const IntPoint>\
    \ directions) {\n    using namespace ray_hits_detail;\n    const auto q=directions.size();\n\
    \    auto check=[](IntPoint p,I bound) {\n        if (p.x < -bound || p.x > bound\
    \ || p.y < -bound || p.y > bound)\n            throw std::out_of_range(\"ray shooting\
    \ coordinate out of range\");\n    };\n    auto delta=[](IntPoint a,IntPoint b){return\
    \ IntPoint{b.x-a.x,b.y-a.y};};\n    check(origin,1000000000);\n    for (auto d:directions)\
    \ {\n        check(d,2000000000);\n        if (d==IntPoint{}) throw std::invalid_argument(\"\
    zero ray direction\");\n    }\n    struct Arc { IntPoint first,last,edge; U num;\
    \ Z id; };\n    struct Collinear { IntPoint point; I squared; Z id; };\n    std::vector<Arc>\
    \ arcs;\n    std::map<IntPoint,Collinear,Angle> special;\n    constexpr auto none=std::numeric_limits<Z>::max();\n\
    \    Z zero=none;\n    for (Z i=0;i<segments.size();++i) {\n        const auto\
    \ s=segments[i];\n        check(s.a,1000000000); check(s.b,1000000000);\n    \
    \    auto a=delta(origin,s.a),b=delta(origin,s.b);\n        auto w=turn(a,b);\n\
    \        if (!w) {\n            if (on_segment(a,b,{})) {zero=std::min(zero,i);continue;}\n\
    \            auto norm=[](IntPoint p){return p.x*p.x+p.y*p.y;};\n            if\
    \ (norm(b)<norm(a)) a=b;\n            const auto d=norm(a);\n            auto\
    \ [it,inserted]=special.try_emplace(a,Collinear{a,d,i});\n            if (!inserted\
    \ && d<it->second.squared) it->second={a,d,i};\n        } else {\n           \
    \ if (w<0) {std::swap(a,b);w=-w;}\n            arcs.push_back({a,b,delta(a,b),U(w),i});\n\
    \        }\n    }\n    std::vector<std::optional<FirstRaySegmentHit>> result(q);\n\
    \    if (!q) return result;\n    if (zero!=none) {\n        std::fill(result.begin(),result.end(),FirstRaySegmentHit{zero,0,1});\n\
    \        return result;\n    }\n\n    Angle angle;\n    std::vector<Z> order(q),tree;\n\
    \    std::iota(order.begin(),order.end(),Z{0});\n    std::sort(order.begin(),order.end(),[&](Z\
    \ a,Z b){return angle(directions[a],directions[b]);});\n    const Z split=std::partition_point(order.begin(),order.end(),\n\
    \        [&](Z i){return !half(directions[i]);})-order.begin();\n    if (q>tree.max_size()/4)\
    \ throw std::length_error(\"too many ray queries\");\n    tree.assign(4*q,none);\n\
    \    auto hit=[&](Z arc,Z i) {\n        const auto& a=arcs[arc];\n        return\
    \ FirstRaySegmentHit{a.id,a.num,U(turn(directions[order[i]],a.edge))};\n    };\n\
    \    auto insert=[&](auto&& self,Z v,Z l,Z r,Z id)->void {\n        auto& old=tree[v];\n\
    \        if (old==none) {old=id;return;}\n        const auto m=l+(r-l)/2;\n  \
    \      const bool left=closer(hit(id,l),hit(old,l)),center=closer(hit(id,m),hit(old,m));\n\
    \        if (center) std::swap(old,id);\n        if (r-l<=1) return;\n       \
    \ if (left!=center) self(self,2*v,l,m,id);\n        else self(self,2*v+1,m,r,id);\n\
    \    };\n    auto cover=[&](auto&& self,Z v,Z l,Z r,Z a,Z b,Z id)->void {\n  \
    \      if (r<=a || b<=l) return;\n        if (a<=l && r<=b) {insert(insert,v,l,r,id);return;}\n\
    \        const auto m=l+(r-l)/2;\n        self(self,2*v,l,m,a,b,id); self(self,2*v+1,m,r,a,b,id);\n\
    \    };\n    auto add_interval=[&](Z l,Z r,Z id) {\n        const auto b=std::min(split,r),a=std::max(split,l);\n\
    \        if (l<b) cover(cover,1,0,q,l,b,id);\n        if (a<r) cover(cover,1,0,q,a,r,id);\n\
    \    };\n    for (Z j=0;j<arcs.size();++j) {\n        const auto [a,b,d,num,id]=arcs[j];\n\
    \        const Z l=std::lower_bound(order.begin(),order.end(),a,\n           \
    \ [&](Z i,IntPoint p){return angle(directions[i],p);})-order.begin();\n      \
    \  const Z r=std::upper_bound(order.begin(),order.end(),b,\n            [&](IntPoint\
    \ p,Z i){return angle(p,directions[i]);})-order.begin();\n        if (angle(b,a))\
    \ {add_interval(l,q,j);add_interval(0,r,j);}\n        else add_interval(l,r,j);\n\
    \    }\n    auto magnitude=[](I x){return U(x<0?-x:x);};\n    for (Z i=0;i<q;++i)\
    \ {\n        auto& out=result[order[i]];\n        for (Z l=0,r=q,v=1;;) {\n  \
    \          if (tree[v]!=none) {\n                const auto answer=hit(tree[v],i);\n\
    \                if (!out || closer(answer,*out)) out=answer;\n            }\n\
    \            if (r-l==1) break;\n            const auto m=l+(r-l)/2;\n       \
    \     if (i<m) {v*=2;r=m;}\n            else {v=v*2+1;l=m;}\n        }\n     \
    \   const auto d=directions[order[i]];\n        if (const auto it=special.find(d);it!=special.end())\
    \ {\n            const auto c=it->second;\n            const FirstRaySegmentHit\
    \ answer{c.id,\n                magnitude(d.x?c.point.x:c.point.y),magnitude(d.x?d.x:d.y)};\n\
    \            if (!out || closer(answer,*out)) out=answer;\n        }\n       \
    \ if (out) {\n            const auto g=std::gcd(out->numerator,out->denominator);\n\
    \            out->numerator/=g; out->denominator/=g;\n        }\n    }\n    return\
    \ result;\n}\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/OfflineRaySegmentHits.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/geometry/OfflineRaySegmentHits.hpp.html\n\
    #include \"IntegerGeometry.hpp\"\n#include <algorithm>\n#include <cstddef>\n#include\
    \ <cstdint>\n#include <limits>\n#include <map>\n#include <numeric>\n#include <optional>\n\
    #include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n\nstruct RayHitSegment { IntPoint a,b; };\nstruct FirstRaySegmentHit\
    \ { std::size_t segment; std::uint64_t numerator,denominator; };\n\nnamespace\
    \ ray_hits_detail {\nusing I=std::int64_t;\nusing U=std::uint64_t;\nusing Z=std::size_t;\n\
    inline I turn(IntPoint a,IntPoint b) { return a.x*b.y-a.y*b.x; }\ninline bool\
    \ half(IntPoint p) { return p.y<0 || (!p.y && p.x<0); }\nstruct Angle {\n    bool\
    \ operator()(IntPoint a,IntPoint b) const {\n        if (half(a)!=half(b)) return\
    \ half(a)<half(b);\n        return turn(a,b)>0;\n    }\n};\ninline std::pair<U,U>\
    \ product(U a,U b) {\n    constexpr U mask=(U{1}<<32)-1;\n    const U x=a&mask,y=a>>32,u=b&mask,v=b>>32;\n\
    \    const U low=x*u,middle=y*u+(low>>32),tail=x*v+(middle&mask);\n    return\
    \ {y*v+(middle>>32)+(tail>>32),(tail<<32)|(low&mask)};\n}\ninline bool closer(FirstRaySegmentHit\
    \ a,FirstRaySegmentHit b) {\n    const auto x=product(a.numerator,b.denominator),y=product(b.numerator,a.denominator);\n\
    \    return x!=y?x<y:a.segment<b.segment;\n}\n} // namespace ray_hits_detail\n\
    \ninline std::vector<std::optional<FirstRaySegmentHit>> offline_ray_segment_hits(\n\
    \    IntPoint origin,std::span<const RayHitSegment> segments,std::span<const IntPoint>\
    \ directions) {\n    using namespace ray_hits_detail;\n    const auto q=directions.size();\n\
    \    auto check=[](IntPoint p,I bound) {\n        if (p.x < -bound || p.x > bound\
    \ || p.y < -bound || p.y > bound)\n            throw std::out_of_range(\"ray shooting\
    \ coordinate out of range\");\n    };\n    auto delta=[](IntPoint a,IntPoint b){return\
    \ IntPoint{b.x-a.x,b.y-a.y};};\n    check(origin,1000000000);\n    for (auto d:directions)\
    \ {\n        check(d,2000000000);\n        if (d==IntPoint{}) throw std::invalid_argument(\"\
    zero ray direction\");\n    }\n    struct Arc { IntPoint first,last,edge; U num;\
    \ Z id; };\n    struct Collinear { IntPoint point; I squared; Z id; };\n    std::vector<Arc>\
    \ arcs;\n    std::map<IntPoint,Collinear,Angle> special;\n    constexpr auto none=std::numeric_limits<Z>::max();\n\
    \    Z zero=none;\n    for (Z i=0;i<segments.size();++i) {\n        const auto\
    \ s=segments[i];\n        check(s.a,1000000000); check(s.b,1000000000);\n    \
    \    auto a=delta(origin,s.a),b=delta(origin,s.b);\n        auto w=turn(a,b);\n\
    \        if (!w) {\n            if (on_segment(a,b,{})) {zero=std::min(zero,i);continue;}\n\
    \            auto norm=[](IntPoint p){return p.x*p.x+p.y*p.y;};\n            if\
    \ (norm(b)<norm(a)) a=b;\n            const auto d=norm(a);\n            auto\
    \ [it,inserted]=special.try_emplace(a,Collinear{a,d,i});\n            if (!inserted\
    \ && d<it->second.squared) it->second={a,d,i};\n        } else {\n           \
    \ if (w<0) {std::swap(a,b);w=-w;}\n            arcs.push_back({a,b,delta(a,b),U(w),i});\n\
    \        }\n    }\n    std::vector<std::optional<FirstRaySegmentHit>> result(q);\n\
    \    if (!q) return result;\n    if (zero!=none) {\n        std::fill(result.begin(),result.end(),FirstRaySegmentHit{zero,0,1});\n\
    \        return result;\n    }\n\n    Angle angle;\n    std::vector<Z> order(q),tree;\n\
    \    std::iota(order.begin(),order.end(),Z{0});\n    std::sort(order.begin(),order.end(),[&](Z\
    \ a,Z b){return angle(directions[a],directions[b]);});\n    const Z split=std::partition_point(order.begin(),order.end(),\n\
    \        [&](Z i){return !half(directions[i]);})-order.begin();\n    if (q>tree.max_size()/4)\
    \ throw std::length_error(\"too many ray queries\");\n    tree.assign(4*q,none);\n\
    \    auto hit=[&](Z arc,Z i) {\n        const auto& a=arcs[arc];\n        return\
    \ FirstRaySegmentHit{a.id,a.num,U(turn(directions[order[i]],a.edge))};\n    };\n\
    \    auto insert=[&](auto&& self,Z v,Z l,Z r,Z id)->void {\n        auto& old=tree[v];\n\
    \        if (old==none) {old=id;return;}\n        const auto m=l+(r-l)/2;\n  \
    \      const bool left=closer(hit(id,l),hit(old,l)),center=closer(hit(id,m),hit(old,m));\n\
    \        if (center) std::swap(old,id);\n        if (r-l<=1) return;\n       \
    \ if (left!=center) self(self,2*v,l,m,id);\n        else self(self,2*v+1,m,r,id);\n\
    \    };\n    auto cover=[&](auto&& self,Z v,Z l,Z r,Z a,Z b,Z id)->void {\n  \
    \      if (r<=a || b<=l) return;\n        if (a<=l && r<=b) {insert(insert,v,l,r,id);return;}\n\
    \        const auto m=l+(r-l)/2;\n        self(self,2*v,l,m,a,b,id); self(self,2*v+1,m,r,a,b,id);\n\
    \    };\n    auto add_interval=[&](Z l,Z r,Z id) {\n        const auto b=std::min(split,r),a=std::max(split,l);\n\
    \        if (l<b) cover(cover,1,0,q,l,b,id);\n        if (a<r) cover(cover,1,0,q,a,r,id);\n\
    \    };\n    for (Z j=0;j<arcs.size();++j) {\n        const auto [a,b,d,num,id]=arcs[j];\n\
    \        const Z l=std::lower_bound(order.begin(),order.end(),a,\n           \
    \ [&](Z i,IntPoint p){return angle(directions[i],p);})-order.begin();\n      \
    \  const Z r=std::upper_bound(order.begin(),order.end(),b,\n            [&](IntPoint\
    \ p,Z i){return angle(p,directions[i]);})-order.begin();\n        if (angle(b,a))\
    \ {add_interval(l,q,j);add_interval(0,r,j);}\n        else add_interval(l,r,j);\n\
    \    }\n    auto magnitude=[](I x){return U(x<0?-x:x);};\n    for (Z i=0;i<q;++i)\
    \ {\n        auto& out=result[order[i]];\n        for (Z l=0,r=q,v=1;;) {\n  \
    \          if (tree[v]!=none) {\n                const auto answer=hit(tree[v],i);\n\
    \                if (!out || closer(answer,*out)) out=answer;\n            }\n\
    \            if (r-l==1) break;\n            const auto m=l+(r-l)/2;\n       \
    \     if (i<m) {v*=2;r=m;}\n            else {v=v*2+1;l=m;}\n        }\n     \
    \   const auto d=directions[order[i]];\n        if (const auto it=special.find(d);it!=special.end())\
    \ {\n            const auto c=it->second;\n            const FirstRaySegmentHit\
    \ answer{c.id,\n                magnitude(d.x?c.point.x:c.point.y),magnitude(d.x?d.x:d.y)};\n\
    \            if (!out || closer(answer,*out)) out=answer;\n        }\n       \
    \ if (out) {\n            const auto g=std::gcd(out->numerator,out->denominator);\n\
    \            out->numerator/=g; out->denominator/=g;\n        }\n    }\n    return\
    \ result;\n}\n\n} // namespace eez::daily\n"
  dependsOn:
  - daily/geometry/IntegerGeometry.hpp
  isVerificationFile: false
  path: daily/geometry/OfflineRaySegmentHits.hpp
  requiredBy:
  - tests/daily_offline_ray_segment_hits.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/geometry/OfflineRaySegmentHits.hpp
layout: document
title: "\u540C\u3058\u59CB\u70B9\u304B\u3089\u306E\u534A\u76F4\u7DDA\u304C\u6700\u521D\
  \u306B\u5F53\u305F\u308B\u7DDA\u5206"
---

## 問題

整数座標の閉線分の列と、共通の始点を持つ複数の半直線に対して、各半直線が最初に当たる線分とその位置を求める。

## API

- `offline_ray_segment_hits(origin,segments,directions)`：線分は `RayHitSegment{a,b}`、各半直線は非零の方向ベクトル $d$ で表す。始点と線分端点の座標は絶対値 $10^9$ 以下、方向成分は絶対値 $2\cdot10^9$ 以下。座標・成分の上限違反は `std::out_of_range`、零ベクトルは `std::invalid_argument`。入力が空の部分も含め、与えられた座標は検査する。
- 結果は問い合わせ順。交差なしは `nullopt`。あれば入力の0始まり線分番号 `segment` と、交点 $\mathrm{origin}+td$ の $t\ge0$ を既約分数 `numerator/denominator` で返す。分母は正。方向を正の定数倍すると交点は同じだが $t$ は逆比で変わる。距離や交点の座標自体は返さない。
- 線分上に始点がある場合は $t=0$。点への退化、共線の重なり、端点接触も扱う。同じ位置に複数の線分がある場合は入力番号最小。始点を含む線分が1本でもあれば全ての照会はその規則で $t=0$。

~~~cpp
#include "daily/geometry/OfflineRaySegmentHits.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    const RayHitSegment s[] = { { {2,-1},{2,1}}, { {3,-2},{3,2}} };
    const IntPoint rays[] = { {4,0}, {-1,0} };
    const auto r=offline_ray_segment_hits({0,0},s,rays);
    assert(r[0] && r[0]->segment==0 && r[0]->numerator==1 && r[0]->denominator==2);
    assert(!r[1]);
}
~~~

## 計算量

線分数 $N$、照会数 $Q$ に対して時間 $O((N+Q)\log(N+Q)+N\log^2 Q)$、追加領域 $O(N+Q)$。

$Q\le1$ なら第2項は不要。$N+Q\le1$ では定数時間。

各線分に当たる方向は連続した角度区間になる。半回転以内では2本の線分への近さの順序は高々1回入れ替わるので、区間追加の Li Chao 木で最初の交点を求める。分数の比較は整数演算のみ。照会数0では線分・始点を検査してから空の結果を返す。
