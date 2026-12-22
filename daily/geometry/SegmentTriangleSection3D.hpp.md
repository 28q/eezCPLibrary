---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: daily/geometry/TriangleBoxSection3D.hpp
    title: "3\u6B21\u5143\u306E\u4E09\u89D2\u5F62\u3068\u8EF8\u5E73\u884C\u306A\u76F4\
      \u65B9\u4F53\u306E\u5171\u901A\u90E8\u5206"
  - icon: ':warning:'
    path: tests/daily_segment_triangle_section_3d.cpp
    title: tests/daily_segment_triangle_section_3d.cpp
  - icon: ':warning:'
    path: tests/daily_triangle_box_section_3d.cpp
    title: tests/daily_triangle_box_section_3d.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/geometry/SegmentTriangleSection3D.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/SegmentTriangleSection3D.hpp
  bundledCode: "#line 2 \"daily/geometry/SegmentTriangleSection3D.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/SegmentTriangleSection3D.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <numeric>\n#include <optional>\n#include <stdexcept>\n\nnamespace eez::daily::geo3d\
    \ {\n\nstruct IntegerPoint3D { std::int64_t x,y,z; };\nstruct SectionParameter3D\
    \ { std::uint64_t numerator,denominator; };\nstruct SegmentTriangleInterval3D\
    \ { SectionParameter3D first,last; };\n\nnamespace segment_triangle_detail {\n\
    using I=std::int64_t;\nusing U=std::uint64_t;\nusing V=std::array<I,3>;\ninline\
    \ V sub(V a,V b) { return {a[0]-b[0],a[1]-b[1],a[2]-b[2]}; }\ninline V cross(V\
    \ a,V b) {\n    return {a[1]*b[2]-a[2]*b[1],a[2]*b[0]-a[0]*b[2],a[0]*b[1]-a[1]*b[0]};\n\
    }\ninline I dot(V a,V b) { return a[0]*b[0]+a[1]*b[1]+a[2]*b[2]; }\ninline std::size_t\
    \ axis(V d) { return d[0]?0:d[1]?1:2; }\ninline SectionParameter3D fraction(I\
    \ n,I d) {\n    const auto g=std::gcd(n,d);\n    return {U(n/g),U(d/g)};\n}\n\
    inline bool less(SectionParameter3D a,SectionParameter3D b) {\n    bool flip=false;\n\
    \    for (;;) {\n        const auto x=a.numerator/a.denominator,y=b.numerator/b.denominator;\n\
    \        if (x!=y) return flip?x>y:x<y;\n        const auto r=a.numerator%a.denominator,s=b.numerator%b.denominator;\n\
    \        if (!r || !s) return flip?r>s:r<s;\n        a={a.denominator,r}; b={b.denominator,s};\n\
    \        flip=!flip;\n    }\n}\n} // namespace segment_triangle_detail\n\ninline\
    \ std::optional<SegmentTriangleInterval3D> segment_triangle_section_3d(\n    IntegerPoint3D\
    \ start,IntegerPoint3D finish,IntegerPoint3D a,IntegerPoint3D b,IntegerPoint3D\
    \ c) {\n    using namespace segment_triangle_detail;\n    auto checked=[](IntegerPoint3D\
    \ p) {\n        const V a{p.x,p.y,p.z};\n        for (auto x:a) if (x < -500000\
    \ || x > 500000)\n            throw std::out_of_range(\"integer 3D section coordinate\
    \ out of range\");\n        return a;\n    };\n    const V p=checked(start),q=checked(finish),x=checked(a),y=checked(b),z=checked(c);\n\
    \    const auto d=sub(q,p),n=cross(sub(y,x),sub(z,x));\n    SegmentTriangleInterval3D\
    \ result{{0,1},{1,1}};\n    auto clip=[&](I u,I v) {\n        if (u<0 && v<0)\
    \ return false;\n        if (u<0) {\n            const auto t=fraction(-u,v-u);\n\
    \            if (less(result.first,t)) result.first=t;\n        }\n        if\
    \ (v<0) {\n            const auto t=fraction(u,u-v);\n            if (less(t,result.last))\
    \ result.last=t;\n        }\n        return !less(result.last,result.first);\n\
    \    };\n    if (n!=V{}) {\n        const auto f=dot(n,sub(p,x)),g=dot(n,sub(q,x));\n\
    \        if (!clip(f,g) || !clip(-f,-g)) return std::nullopt;\n        const auto\
    \ k=axis(n);\n        const I sign=n[k]>0?1:-1;\n        const std::array<V,3>\
    \ tri{x,y,z};\n        for (std::size_t i=0;i<3;++i) {\n            const auto\
    \ u=tri[i],e=sub(tri[(i+1)%3],u);\n            if (!clip(sign*cross(e,sub(p,u))[k],sign*cross(e,sub(q,u))[k]))\
    \ return std::nullopt;\n        }\n        return result;\n    }\n\n    const\
    \ auto lo=std::min({x,y,z}),hi=std::max({x,y,z});\n    const auto e=sub(hi,lo),w=sub(lo,p);\n\
    \    if (d==V{}) return lo<=p && p<=hi && cross(e,w)==V{}?std::optional(result):std::nullopt;\n\
    \    const auto normal=cross(d,e);\n    if (normal==V{}) {\n        if (cross(d,w)!=V{})\
    \ return std::nullopt;\n        const auto k=axis(d);\n        const auto low=std::min(lo[k],hi[k]),high=std::max(lo[k],hi[k]);\n\
    \        if (!clip(p[k]-low,q[k]-low) || !clip(high-p[k],high-q[k])) return std::nullopt;\n\
    \        return result;\n    }\n    if (dot(normal,w)!=0) return std::nullopt;\n\
    \    const auto k=axis(normal);\n    const I sign=normal[k]>0?1:-1,den=sign*normal[k];\n\
    \    const I t=sign*cross(w,e)[k],s=sign*cross(w,d)[k];\n    if (t<0 || t>den\
    \ || s<0 || s>den) return std::nullopt;\n    const auto f=fraction(t,den);\n \
    \   return SegmentTriangleInterval3D{f,f};\n}\n\n} // namespace eez::daily::geo3d\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/SegmentTriangleSection3D.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/geometry/SegmentTriangleSection3D.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <numeric>\n#include <optional>\n#include <stdexcept>\n\nnamespace eez::daily::geo3d\
    \ {\n\nstruct IntegerPoint3D { std::int64_t x,y,z; };\nstruct SectionParameter3D\
    \ { std::uint64_t numerator,denominator; };\nstruct SegmentTriangleInterval3D\
    \ { SectionParameter3D first,last; };\n\nnamespace segment_triangle_detail {\n\
    using I=std::int64_t;\nusing U=std::uint64_t;\nusing V=std::array<I,3>;\ninline\
    \ V sub(V a,V b) { return {a[0]-b[0],a[1]-b[1],a[2]-b[2]}; }\ninline V cross(V\
    \ a,V b) {\n    return {a[1]*b[2]-a[2]*b[1],a[2]*b[0]-a[0]*b[2],a[0]*b[1]-a[1]*b[0]};\n\
    }\ninline I dot(V a,V b) { return a[0]*b[0]+a[1]*b[1]+a[2]*b[2]; }\ninline std::size_t\
    \ axis(V d) { return d[0]?0:d[1]?1:2; }\ninline SectionParameter3D fraction(I\
    \ n,I d) {\n    const auto g=std::gcd(n,d);\n    return {U(n/g),U(d/g)};\n}\n\
    inline bool less(SectionParameter3D a,SectionParameter3D b) {\n    bool flip=false;\n\
    \    for (;;) {\n        const auto x=a.numerator/a.denominator,y=b.numerator/b.denominator;\n\
    \        if (x!=y) return flip?x>y:x<y;\n        const auto r=a.numerator%a.denominator,s=b.numerator%b.denominator;\n\
    \        if (!r || !s) return flip?r>s:r<s;\n        a={a.denominator,r}; b={b.denominator,s};\n\
    \        flip=!flip;\n    }\n}\n} // namespace segment_triangle_detail\n\ninline\
    \ std::optional<SegmentTriangleInterval3D> segment_triangle_section_3d(\n    IntegerPoint3D\
    \ start,IntegerPoint3D finish,IntegerPoint3D a,IntegerPoint3D b,IntegerPoint3D\
    \ c) {\n    using namespace segment_triangle_detail;\n    auto checked=[](IntegerPoint3D\
    \ p) {\n        const V a{p.x,p.y,p.z};\n        for (auto x:a) if (x < -500000\
    \ || x > 500000)\n            throw std::out_of_range(\"integer 3D section coordinate\
    \ out of range\");\n        return a;\n    };\n    const V p=checked(start),q=checked(finish),x=checked(a),y=checked(b),z=checked(c);\n\
    \    const auto d=sub(q,p),n=cross(sub(y,x),sub(z,x));\n    SegmentTriangleInterval3D\
    \ result{{0,1},{1,1}};\n    auto clip=[&](I u,I v) {\n        if (u<0 && v<0)\
    \ return false;\n        if (u<0) {\n            const auto t=fraction(-u,v-u);\n\
    \            if (less(result.first,t)) result.first=t;\n        }\n        if\
    \ (v<0) {\n            const auto t=fraction(u,u-v);\n            if (less(t,result.last))\
    \ result.last=t;\n        }\n        return !less(result.last,result.first);\n\
    \    };\n    if (n!=V{}) {\n        const auto f=dot(n,sub(p,x)),g=dot(n,sub(q,x));\n\
    \        if (!clip(f,g) || !clip(-f,-g)) return std::nullopt;\n        const auto\
    \ k=axis(n);\n        const I sign=n[k]>0?1:-1;\n        const std::array<V,3>\
    \ tri{x,y,z};\n        for (std::size_t i=0;i<3;++i) {\n            const auto\
    \ u=tri[i],e=sub(tri[(i+1)%3],u);\n            if (!clip(sign*cross(e,sub(p,u))[k],sign*cross(e,sub(q,u))[k]))\
    \ return std::nullopt;\n        }\n        return result;\n    }\n\n    const\
    \ auto lo=std::min({x,y,z}),hi=std::max({x,y,z});\n    const auto e=sub(hi,lo),w=sub(lo,p);\n\
    \    if (d==V{}) return lo<=p && p<=hi && cross(e,w)==V{}?std::optional(result):std::nullopt;\n\
    \    const auto normal=cross(d,e);\n    if (normal==V{}) {\n        if (cross(d,w)!=V{})\
    \ return std::nullopt;\n        const auto k=axis(d);\n        const auto low=std::min(lo[k],hi[k]),high=std::max(lo[k],hi[k]);\n\
    \        if (!clip(p[k]-low,q[k]-low) || !clip(high-p[k],high-q[k])) return std::nullopt;\n\
    \        return result;\n    }\n    if (dot(normal,w)!=0) return std::nullopt;\n\
    \    const auto k=axis(normal);\n    const I sign=normal[k]>0?1:-1,den=sign*normal[k];\n\
    \    const I t=sign*cross(w,e)[k],s=sign*cross(w,d)[k];\n    if (t<0 || t>den\
    \ || s<0 || s>den) return std::nullopt;\n    const auto f=fraction(t,den);\n \
    \   return SegmentTriangleInterval3D{f,f};\n}\n\n} // namespace eez::daily::geo3d\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/geometry/SegmentTriangleSection3D.hpp
  requiredBy:
  - daily/geometry/TriangleBoxSection3D.hpp
  - tests/daily_segment_triangle_section_3d.cpp
  - tests/daily_triangle_box_section_3d.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/geometry/SegmentTriangleSection3D.hpp
layout: document
title: "3\u6B21\u5143\u7DDA\u5206\u3068\u9589\u4E09\u89D2\u5F62\u306E\u53B3\u5BC6\u306A\
  \u5171\u901A\u90E8\u5206"
---

## 問題

3次元の閉線分 $[p,q]$ と閉三角形 $abc$ に対して、点 $p+t(q-p)$ が三角形に含まれる $t$ の範囲を求める。

## API

- `eez::daily::geo3d::segment_triangle_section_3d(p,q,a,b,c)`：座標は `IntegerPoint3D{x,y,z}`、5点の各成分の絶対値は $500000$ 以下。いずれかが超過すれば `std::out_of_range`。
- 共通部分がなければ `std::nullopt`。あれば `std::optional<SegmentTriangleInterval3D>` の `first,last` が $[0,1]$ 内の閉区間を表す。有限端点は非負の分子・正の分母の既約分数。`first=last` なら接点のみで、空の結果とは違う。
- 同一平面上で重なる場合、辺や頂点での接触、三角形が線分・点に退化する場合にも対応。
- 入力線分が点なら、その点が含まれる場合のパラメータ区間は $[0,1]$。入力の線分を逆向きにするとパラメータ区間が $[1-\mathrm{last},1-\mathrm{first}]$ になる。交点座標は返さない。判定は整数のみ。

~~~cpp
#include "daily/geometry/SegmentTriangleSection3D.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::geo3d;
    const auto h=segment_triangle_section_3d({1,1,-2},{1,1,2},{0,0,0},{4,0,0},{0,4,0});
    assert(h && h->first.numerator==1 && h->first.denominator==2);
}
~~~

## 計算量

制約が一定個数なので領域は $O(1)$。座標上限を $B$ として、分数の最大公約数・比較を含む時間は $O(\log B)$（$B\le1$ では定数）。

線分のパラメータを三角形の面方程式と3辺の内側条件で絞る。分数の比較に積を使わず、商と余りを使う。
