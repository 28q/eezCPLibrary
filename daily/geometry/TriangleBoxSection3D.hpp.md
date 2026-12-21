---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/geometry/SegmentTriangleSection3D.hpp
    title: "3\u6B21\u5143\u7DDA\u5206\u3068\u9589\u4E09\u89D2\u5F62\u306E\u53B3\u5BC6\
      \u306A\u5171\u901A\u90E8\u5206"
  - icon: ':warning:'
    path: daily/math/RationalCompare.hpp
    title: "\u6709\u7406\u6570\u306E\u53B3\u5BC6\u6BD4\u8F03"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_triangle_box_section_3d.cpp
    title: tests/daily_triangle_box_section_3d.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/geometry/TriangleBoxSection3D.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/TriangleBoxSection3D.hpp
  bundledCode: "#line 2 \"daily/geometry/TriangleBoxSection3D.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/TriangleBoxSection3D.hpp.html\n\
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
    daily/geometry/SegmentTriangleSection3D.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/SegmentTriangleSection3D.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#line 7 \"daily/geometry/SegmentTriangleSection3D.hpp\"\
    \n#include <numeric>\n#include <optional>\n#line 10 \"daily/geometry/SegmentTriangleSection3D.hpp\"\
    \n\nnamespace eez::daily::geo3d {\n\nstruct IntegerPoint3D { std::int64_t x,y,z;\
    \ };\nstruct SectionParameter3D { std::uint64_t numerator,denominator; };\nstruct\
    \ SegmentTriangleInterval3D { SectionParameter3D first,last; };\n\nnamespace segment_triangle_detail\
    \ {\nusing I=std::int64_t;\nusing U=std::uint64_t;\nusing V=std::array<I,3>;\n\
    inline V sub(V a,V b) { return {a[0]-b[0],a[1]-b[1],a[2]-b[2]}; }\ninline V cross(V\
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
    \   return SegmentTriangleInterval3D{f,f};\n}\n\n} // namespace eez::daily::geo3d\n\
    #line 11 \"daily/geometry/TriangleBoxSection3D.hpp\"\n#include <utility>\n#include\
    \ <vector>\n\nnamespace eez::daily::geo3d {\n\nstruct RationalSectionPoint3D {\n\
    \    IntegerPoint3D numerator;\n    std::int64_t denominator;\n};\nstruct TriangleBoxSection3D\
    \ {\n    std::vector<RationalSectionPoint3D> vertices;\n    bool meets_box_interior=false;\n\
    };\n\ninline TriangleBoxSection3D triangle_box_section_3d(IntegerPoint3D a,IntegerPoint3D\
    \ b,\n    IntegerPoint3D c,IntegerPoint3D low,IntegerPoint3D high) {\n    using\
    \ I=std::int64_t;\n    using Id=std::size_t;\n    using Vec=std::array<I,3>;\n\
    \    const auto checked=[](IntegerPoint3D x)->Vec {\n        const Vec p{x.x,x.y,x.z};\n\
    \        for (auto v:p) if (v < -500000 || v > 500000)\n            throw std::invalid_argument(\"\
    triangle-box section coordinate outside [-500000,500000]\");\n        return p;\n\
    \    };\n    const auto p=checked(a),q=checked(b),r=checked(c),l=checked(low),h=checked(high);\n\
    \    struct Limit { I a,b,c; }; // a*s+b*t <= c in barycentric coordinates\n \
    \   std::array<Limit,9> bounds{ Limit{-1,0,0}, Limit{0,-1,0}, Limit{1,1,1} };\n\
    \    Vec u{},v{};\n    for (Id d=0;d<3;++d) {\n        if (l[d]>h[d]) throw std::invalid_argument(\"\
    triangle-box section reversed bounds\");\n        u[d]=q[d]-p[d]; v[d]=r[d]-p[d];\n\
    \        bounds[3+2*d]={u[d],v[d],h[d]-p[d]};\n        bounds[4+2*d]={-u[d],-v[d],p[d]-l[d]};\n\
    \    }\n    struct Vertex { I s,t,den; unsigned edge_mask; };\n    std::vector<Vertex>\
    \ param;\n    constexpr unsigned box_mask=((1U<<9)-1) & ~7U;\n    unsigned always_tight=box_mask;\n\
    \    for (Id i=0;i<bounds.size();++i) for (Id j=i+1;j<bounds.size();++j) {\n \
    \       const auto f=bounds[i],g=bounds[j];\n        I den=f.a*g.b-f.b*g.a;\n\
    \        if (!den) continue;\n        I s=f.c*g.b-f.b*g.c,t=f.a*g.c-f.c*g.a;\n\
    \        if (den<0) {den=-den;s=-s;t=-t;}\n        unsigned active=0,tight=0;\n\
    \        bool feasible=true;\n        for (Id k=0;k<bounds.size();++k) {\n   \
    \         const auto bnd=bounds[k];\n            const I x=bnd.a*s+bnd.b*t,y=bnd.c*den;\n\
    \            if (x>y) {feasible=false;break;}\n            if (x==y) {\n     \
    \           tight|=1U<<k;\n                if (bnd.a || bnd.b) active|=1U<<k;\n\
    \            }\n        }\n        if (!feasible) continue;\n        always_tight&=tight;\n\
    \        const I d=std::gcd(std::gcd(s,t),den);\n        s/=d;t/=d;den/=d;\n \
    \       if (std::none_of(param.begin(),param.end(),[&](const Vertex& x) {\n  \
    \          return x.s==s && x.t==t && x.den==den;\n        })) param.push_back({s,t,den,active});\n\
    \    }\n    TriangleBoxSection3D out;\n    if (param.empty()) return out;\n  \
    \  out.meets_box_interior=always_tight==0;\n    const auto project=[&](Vertex\
    \ x) {\n        Vec y{};\n        for (Id d=0;d<3;++d) y[d]=p[d]*x.den+u[d]*x.s+v[d]*x.t;\n\
    \        const I g=std::gcd(std::gcd(std::gcd(y[0],y[1]),y[2]),x.den);\n     \
    \   return RationalSectionPoint3D{ {y[0]/g,y[1]/g,y[2]/g},x.den/g };\n    };\n\
    \    const bool triangle_rank_two=u[0]*v[1]!=u[1]*v[0] ||\n        u[0]*v[2]!=u[2]*v[0]\
    \ || u[1]*v[2]!=u[2]*v[1];\n    if (!triangle_rank_two) {\n        const auto\
    \ less=[](const RationalSectionPoint3D& a,const RationalSectionPoint3D& b) {\n\
    \            const auto p=a.numerator,q=b.numerator;\n            for (const auto&\
    \ [x,y]:std::array{std::pair{p.x,q.x},std::pair{p.y,q.y},std::pair{p.z,q.z}})\
    \ {\n                const int k=rational_compare(x,a.denominator,y,b.denominator);\n\
    \                if (k) return k<0;\n            }\n            return false;\n\
    \        };\n        auto min=project(param.front()),max=min;\n        for (const\
    \ auto vtx:param) {\n            const auto x=project(vtx);\n            if (less(x,min))\
    \ min=x;\n            if (less(max,x)) max=x;\n        }\n        out.vertices.push_back(min);\n\
    \        if (less(min,max)) out.vertices.push_back(max);\n    } else if (param.size()<3)\
    \ {\n        for (const auto vtx:param) out.vertices.push_back(project(vtx));\n\
    \    } else {\n        // Two distinct vertices on the same active boundary are\
    \ neighbors.\n        Id prev=param.size(),cur=0;\n        for (Id k=0;k<param.size();++k)\
    \ {\n            out.vertices.push_back(project(param[cur]));\n            Id\
    \ next=0;\n            while (next<param.size() &&\n                   (next==prev\
    \ || next==cur || !(param[next].edge_mask&param[cur].edge_mask))) ++next;\n  \
    \          if (next==param.size()) throw std::logic_error(\"triangle-box section\
    \ adjacency\");\n            prev=cur;cur=next;\n        }\n    }\n    return\
    \ out;\n}\n\n} // namespace eez::daily::geo3d\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/TriangleBoxSection3D.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/geometry/TriangleBoxSection3D.hpp.html\n\
    #include \"../math/RationalCompare.hpp\"\n#include \"SegmentTriangleSection3D.hpp\"\
    \n#include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <numeric>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily::geo3d {\n\nstruct RationalSectionPoint3D {\n    IntegerPoint3D\
    \ numerator;\n    std::int64_t denominator;\n};\nstruct TriangleBoxSection3D {\n\
    \    std::vector<RationalSectionPoint3D> vertices;\n    bool meets_box_interior=false;\n\
    };\n\ninline TriangleBoxSection3D triangle_box_section_3d(IntegerPoint3D a,IntegerPoint3D\
    \ b,\n    IntegerPoint3D c,IntegerPoint3D low,IntegerPoint3D high) {\n    using\
    \ I=std::int64_t;\n    using Id=std::size_t;\n    using Vec=std::array<I,3>;\n\
    \    const auto checked=[](IntegerPoint3D x)->Vec {\n        const Vec p{x.x,x.y,x.z};\n\
    \        for (auto v:p) if (v < -500000 || v > 500000)\n            throw std::invalid_argument(\"\
    triangle-box section coordinate outside [-500000,500000]\");\n        return p;\n\
    \    };\n    const auto p=checked(a),q=checked(b),r=checked(c),l=checked(low),h=checked(high);\n\
    \    struct Limit { I a,b,c; }; // a*s+b*t <= c in barycentric coordinates\n \
    \   std::array<Limit,9> bounds{ Limit{-1,0,0}, Limit{0,-1,0}, Limit{1,1,1} };\n\
    \    Vec u{},v{};\n    for (Id d=0;d<3;++d) {\n        if (l[d]>h[d]) throw std::invalid_argument(\"\
    triangle-box section reversed bounds\");\n        u[d]=q[d]-p[d]; v[d]=r[d]-p[d];\n\
    \        bounds[3+2*d]={u[d],v[d],h[d]-p[d]};\n        bounds[4+2*d]={-u[d],-v[d],p[d]-l[d]};\n\
    \    }\n    struct Vertex { I s,t,den; unsigned edge_mask; };\n    std::vector<Vertex>\
    \ param;\n    constexpr unsigned box_mask=((1U<<9)-1) & ~7U;\n    unsigned always_tight=box_mask;\n\
    \    for (Id i=0;i<bounds.size();++i) for (Id j=i+1;j<bounds.size();++j) {\n \
    \       const auto f=bounds[i],g=bounds[j];\n        I den=f.a*g.b-f.b*g.a;\n\
    \        if (!den) continue;\n        I s=f.c*g.b-f.b*g.c,t=f.a*g.c-f.c*g.a;\n\
    \        if (den<0) {den=-den;s=-s;t=-t;}\n        unsigned active=0,tight=0;\n\
    \        bool feasible=true;\n        for (Id k=0;k<bounds.size();++k) {\n   \
    \         const auto bnd=bounds[k];\n            const I x=bnd.a*s+bnd.b*t,y=bnd.c*den;\n\
    \            if (x>y) {feasible=false;break;}\n            if (x==y) {\n     \
    \           tight|=1U<<k;\n                if (bnd.a || bnd.b) active|=1U<<k;\n\
    \            }\n        }\n        if (!feasible) continue;\n        always_tight&=tight;\n\
    \        const I d=std::gcd(std::gcd(s,t),den);\n        s/=d;t/=d;den/=d;\n \
    \       if (std::none_of(param.begin(),param.end(),[&](const Vertex& x) {\n  \
    \          return x.s==s && x.t==t && x.den==den;\n        })) param.push_back({s,t,den,active});\n\
    \    }\n    TriangleBoxSection3D out;\n    if (param.empty()) return out;\n  \
    \  out.meets_box_interior=always_tight==0;\n    const auto project=[&](Vertex\
    \ x) {\n        Vec y{};\n        for (Id d=0;d<3;++d) y[d]=p[d]*x.den+u[d]*x.s+v[d]*x.t;\n\
    \        const I g=std::gcd(std::gcd(std::gcd(y[0],y[1]),y[2]),x.den);\n     \
    \   return RationalSectionPoint3D{ {y[0]/g,y[1]/g,y[2]/g},x.den/g };\n    };\n\
    \    const bool triangle_rank_two=u[0]*v[1]!=u[1]*v[0] ||\n        u[0]*v[2]!=u[2]*v[0]\
    \ || u[1]*v[2]!=u[2]*v[1];\n    if (!triangle_rank_two) {\n        const auto\
    \ less=[](const RationalSectionPoint3D& a,const RationalSectionPoint3D& b) {\n\
    \            const auto p=a.numerator,q=b.numerator;\n            for (const auto&\
    \ [x,y]:std::array{std::pair{p.x,q.x},std::pair{p.y,q.y},std::pair{p.z,q.z}})\
    \ {\n                const int k=rational_compare(x,a.denominator,y,b.denominator);\n\
    \                if (k) return k<0;\n            }\n            return false;\n\
    \        };\n        auto min=project(param.front()),max=min;\n        for (const\
    \ auto vtx:param) {\n            const auto x=project(vtx);\n            if (less(x,min))\
    \ min=x;\n            if (less(max,x)) max=x;\n        }\n        out.vertices.push_back(min);\n\
    \        if (less(min,max)) out.vertices.push_back(max);\n    } else if (param.size()<3)\
    \ {\n        for (const auto vtx:param) out.vertices.push_back(project(vtx));\n\
    \    } else {\n        // Two distinct vertices on the same active boundary are\
    \ neighbors.\n        Id prev=param.size(),cur=0;\n        for (Id k=0;k<param.size();++k)\
    \ {\n            out.vertices.push_back(project(param[cur]));\n            Id\
    \ next=0;\n            while (next<param.size() &&\n                   (next==prev\
    \ || next==cur || !(param[next].edge_mask&param[cur].edge_mask))) ++next;\n  \
    \          if (next==param.size()) throw std::logic_error(\"triangle-box section\
    \ adjacency\");\n            prev=cur;cur=next;\n        }\n    }\n    return\
    \ out;\n}\n\n} // namespace eez::daily::geo3d\n"
  dependsOn:
  - daily/math/RationalCompare.hpp
  - daily/geometry/SegmentTriangleSection3D.hpp
  isVerificationFile: false
  path: daily/geometry/TriangleBoxSection3D.hpp
  requiredBy:
  - tests/daily_triangle_box_section_3d.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/geometry/TriangleBoxSection3D.hpp
layout: document
title: "3\u6B21\u5143\u306E\u4E09\u89D2\u5F62\u3068\u8EF8\u5E73\u884C\u306A\u76F4\u65B9\
  \u4F53\u306E\u5171\u901A\u90E8\u5206"
---

## 問題

整数座標の閉三角形と軸平行な閉直方体に対して、共通部分の極点を求める。
三角形・直方体の退化を許し、接触だけの場合も含む。

## API

- `eez::daily::geo3d::triangle_box_section_3d(a,b,c,low,high)`：三角形の3頂点と直方体の座標下限・上限を `IntegerPoint3D` で渡す。
- `vertices` は共通部分の極点。空・点・線分なら0・1・2点、面積のある多角形なら周回順（向き・先頭位置は未規定）。各頂点の `numerator` は3成分の符号付き64ビット整数、`denominator` は正の共通分母。3分子と分母の最大公約数は1。
- `meets_box_interior` は直方体の厳密な3次元内部と交わる場合に真。共通部分が空の場合や、直方体が退化している場合は偽。三角形が点や線分でも、その点や線分が箱の内部に入れば真。
- 各座標は $[-500000,500000]$。範囲外または上下限が逆なら `std::invalid_argument`。座標・接触判定は整数演算なので、浮動小数の許容誤差を指定する必要はない。

~~~cpp
#include "daily/geometry/TriangleBoxSection3D.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::geo3d;
    const auto section=triangle_box_section_3d(
        {0,0,0},{4,0,0},{0,4,0},{1,1,-1},{2,2,1});
    assert(section.vertices.size()==4 && section.meets_box_interior);
}
~~~

## 計算量

三角形上の点を重心座標の2変数で表し、直方体の6面と三角形の3辺を表す不等式を立てる。
2本の境界の交点から全制約を満たす点を列挙し、同じ境界に乗る極点どうしをつなぐ。

制約数は定数なので、時間・領域ともに $O(1)$。
