---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/geometry/SegmentTriangleSection3D.hpp
    title: "3\u6B21\u5143\u7DDA\u5206\u3068\u9589\u4E09\u89D2\u5F62\u306E\u53B3\u5BC6\
      \u306A\u5171\u901A\u90E8\u5206"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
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
    \   return SegmentTriangleInterval3D{f,f};\n}\n\n} // namespace eez::daily::geo3d\n\
    #line 2 \"tests/daily_segment_triangle_section_3d.cpp\"\n#include <cassert>\n\
    #include <cstdlib>\n#include <random>\n#include <vector>\nusing namespace eez::daily::geo3d;\n\
    using I=std::int64_t;\nusing V=std::array<I,3>;\nusing Pair=std::pair<I,I>;\n\n\
    V delta(V a,V b){return {a[0]-b[0],a[1]-b[1],a[2]-b[2]};}\nV cr(V a,V b){return\
    \ {a[1]*b[2]-a[2]*b[1],a[2]*b[0]-a[0]*b[2],a[0]*b[1]-a[1]*b[0]};}\nI dot_product(V\
    \ a,V b){return a[0]*b[0]+a[1]*b[1]+a[2]*b[2];}\nIntegerPoint3D as_point(V a){return\
    \ {a[0],a[1],a[2]};}\nstd::vector<Pair> oracle(V p,V q,V a,V b,V c) {\n    const\
    \ auto n=cr(delta(b,a),delta(c,a));\n    const auto lo=std::min({a,b,c}),hi=std::max({a,b,c});\n\
    \    const auto e=delta(hi,lo);\n    std::vector<Pair> trials{{0,1},{1,1}};\n\
    \    auto root=[&](I x,I y) {\n        if ((x<0 && y>0) || (x>0 && y<0))\n   \
    \         trials.emplace_back(std::abs(x),std::abs(x)+std::abs(y));\n    };\n\
    \    auto test=[&](Pair t) {\n        auto [num,den]=t;\n        V w;\n      \
    \  for (int i=0;i<3;++i) w[i]=p[i]*(den-num)+q[i]*num;\n        if (n!=V{}) {\n\
    \            V aa{a[0]*den,a[1]*den,a[2]*den};\n            V bb{b[0]*den,b[1]*den,b[2]*den};\n\
    \            V cc{c[0]*den,c[1]*den,c[2]*den};\n            return dot_product(n,delta(w,aa))==0\
    \ &&\n                dot_product(n,cr(delta(b,a),delta(w,aa)))>=0 &&\n      \
    \          dot_product(n,cr(delta(c,b),delta(w,bb)))>=0 &&\n                dot_product(n,cr(delta(a,c),delta(w,cc)))>=0;\n\
    \        }\n        for (int i=0;i<3;++i) {\n            if (w[i]<std::min(lo[i],hi[i])*den\
    \ || w[i]>std::max(lo[i],hi[i])*den) return false;\n            w[i]-=lo[i]*den;\n\
    \        }\n        return cr(e,w)==V{};\n    };\n    if (n!=V{}) {\n        root(dot_product(n,delta(p,a)),dot_product(n,delta(q,a)));\n\
    \        const std::array<V,3> tri{a,b,c};\n        for (unsigned i=0;i<3;++i)\
    \ {\n            const auto u=tri[i],d=delta(tri[(i+1)%3],u);\n            root(dot_product(n,cr(d,delta(p,u))),dot_product(n,cr(d,delta(q,u))));\n\
    \        }\n    } else {\n        const auto f=cr(e,delta(p,lo)),g=cr(e,delta(q,lo));\n\
    \        for (int i=0;i<3;++i) {\n            root(f[i],g[i]); root(p[i]-lo[i],q[i]-lo[i]);\
    \ root(p[i]-hi[i],q[i]-hi[i]);\n        }\n    }\n    std::vector<Pair> valid;\n\
    \    for (auto t:trials) if(test(t)) valid.push_back(t);\n    std::sort(valid.begin(),valid.end(),[](auto\
    \ x,auto y){return x.first*y.second<y.first*x.second;});\n    return valid;\n\
    }\nvoid check(V a,V b,V p,V q,V r) {\n    auto w=oracle(a,b,p,q,r);\n    auto\
    \ got=segment_triangle_section_3d(as_point(a),as_point(b),as_point(p),as_point(q),as_point(r));\n\
    \    assert(bool(got)==!w.empty());\n    if (!got) return;\n    auto same=[](auto\
    \ x,Pair y) {\n        return I(x.numerator)*y.second==I(x.denominator)*y.first\
    \ &&\n            std::gcd(x.numerator,x.denominator)==1;\n    };\n    assert(same(got->first,w.front())\
    \ && same(got->last,w.back()));\n}\nint main() {\n    std::mt19937 rng(97761);\n\
    \    auto p=[&](){return V{int(rng()%17)-8,int(rng()%17)-8,int(rng()%17)-8};};\n\
    \    for (int t=0;t<15000;++t) {\n        auto a=p(),b=p(),x=p(),y=p(),z=p();\n\
    \        if(t%4==0) a[2]=b[2]=x[2]=y[2]=z[2]=0;\n        if(t%7==0) z=y;\n   \
    \     if(t%11==0) b=a;\n        if(t%13==0) x=z=y;\n        if(t%17==0) {\n  \
    \          auto v=p();\n            x=v; y={2*v[0],2*v[1],2*v[2]}; z={3*v[0],3*v[1],3*v[2]};\n\
    \            a={0,0,0}; b={4*v[0],4*v[1],4*v[2]};\n        }\n        check(a,b,x,y,z);\n\
    \    }\n    constexpr I c=500000;\n    auto large=segment_triangle_section_3d({-c/2,-c/2,-c},{-c/2,-c/2,c},\n\
    \                                          {-c,-c,-c},{c,-c,c},{-c,c,c});\n  \
    \  assert(large && large->first.numerator==1 && large->first.denominator==2 &&\n\
    \           large->last.numerator==1 && large->last.denominator==2);\n    auto\
    \ coplanar=segment_triangle_section_3d({-c,0,0},{c,0,0},{0,0,0},{c,0,0},{0,c,0});\n\
    \    assert(coplanar && coplanar->first.numerator==1 && coplanar->first.denominator==2\
    \ &&\n           coplanar->last.numerator==1 && coplanar->last.denominator==1);\n\
    }\n"
  code: "#include \"../daily/geometry/SegmentTriangleSection3D.hpp\"\n#include <cassert>\n\
    #include <cstdlib>\n#include <random>\n#include <vector>\nusing namespace eez::daily::geo3d;\n\
    using I=std::int64_t;\nusing V=std::array<I,3>;\nusing Pair=std::pair<I,I>;\n\n\
    V delta(V a,V b){return {a[0]-b[0],a[1]-b[1],a[2]-b[2]};}\nV cr(V a,V b){return\
    \ {a[1]*b[2]-a[2]*b[1],a[2]*b[0]-a[0]*b[2],a[0]*b[1]-a[1]*b[0]};}\nI dot_product(V\
    \ a,V b){return a[0]*b[0]+a[1]*b[1]+a[2]*b[2];}\nIntegerPoint3D as_point(V a){return\
    \ {a[0],a[1],a[2]};}\nstd::vector<Pair> oracle(V p,V q,V a,V b,V c) {\n    const\
    \ auto n=cr(delta(b,a),delta(c,a));\n    const auto lo=std::min({a,b,c}),hi=std::max({a,b,c});\n\
    \    const auto e=delta(hi,lo);\n    std::vector<Pair> trials{{0,1},{1,1}};\n\
    \    auto root=[&](I x,I y) {\n        if ((x<0 && y>0) || (x>0 && y<0))\n   \
    \         trials.emplace_back(std::abs(x),std::abs(x)+std::abs(y));\n    };\n\
    \    auto test=[&](Pair t) {\n        auto [num,den]=t;\n        V w;\n      \
    \  for (int i=0;i<3;++i) w[i]=p[i]*(den-num)+q[i]*num;\n        if (n!=V{}) {\n\
    \            V aa{a[0]*den,a[1]*den,a[2]*den};\n            V bb{b[0]*den,b[1]*den,b[2]*den};\n\
    \            V cc{c[0]*den,c[1]*den,c[2]*den};\n            return dot_product(n,delta(w,aa))==0\
    \ &&\n                dot_product(n,cr(delta(b,a),delta(w,aa)))>=0 &&\n      \
    \          dot_product(n,cr(delta(c,b),delta(w,bb)))>=0 &&\n                dot_product(n,cr(delta(a,c),delta(w,cc)))>=0;\n\
    \        }\n        for (int i=0;i<3;++i) {\n            if (w[i]<std::min(lo[i],hi[i])*den\
    \ || w[i]>std::max(lo[i],hi[i])*den) return false;\n            w[i]-=lo[i]*den;\n\
    \        }\n        return cr(e,w)==V{};\n    };\n    if (n!=V{}) {\n        root(dot_product(n,delta(p,a)),dot_product(n,delta(q,a)));\n\
    \        const std::array<V,3> tri{a,b,c};\n        for (unsigned i=0;i<3;++i)\
    \ {\n            const auto u=tri[i],d=delta(tri[(i+1)%3],u);\n            root(dot_product(n,cr(d,delta(p,u))),dot_product(n,cr(d,delta(q,u))));\n\
    \        }\n    } else {\n        const auto f=cr(e,delta(p,lo)),g=cr(e,delta(q,lo));\n\
    \        for (int i=0;i<3;++i) {\n            root(f[i],g[i]); root(p[i]-lo[i],q[i]-lo[i]);\
    \ root(p[i]-hi[i],q[i]-hi[i]);\n        }\n    }\n    std::vector<Pair> valid;\n\
    \    for (auto t:trials) if(test(t)) valid.push_back(t);\n    std::sort(valid.begin(),valid.end(),[](auto\
    \ x,auto y){return x.first*y.second<y.first*x.second;});\n    return valid;\n\
    }\nvoid check(V a,V b,V p,V q,V r) {\n    auto w=oracle(a,b,p,q,r);\n    auto\
    \ got=segment_triangle_section_3d(as_point(a),as_point(b),as_point(p),as_point(q),as_point(r));\n\
    \    assert(bool(got)==!w.empty());\n    if (!got) return;\n    auto same=[](auto\
    \ x,Pair y) {\n        return I(x.numerator)*y.second==I(x.denominator)*y.first\
    \ &&\n            std::gcd(x.numerator,x.denominator)==1;\n    };\n    assert(same(got->first,w.front())\
    \ && same(got->last,w.back()));\n}\nint main() {\n    std::mt19937 rng(97761);\n\
    \    auto p=[&](){return V{int(rng()%17)-8,int(rng()%17)-8,int(rng()%17)-8};};\n\
    \    for (int t=0;t<15000;++t) {\n        auto a=p(),b=p(),x=p(),y=p(),z=p();\n\
    \        if(t%4==0) a[2]=b[2]=x[2]=y[2]=z[2]=0;\n        if(t%7==0) z=y;\n   \
    \     if(t%11==0) b=a;\n        if(t%13==0) x=z=y;\n        if(t%17==0) {\n  \
    \          auto v=p();\n            x=v; y={2*v[0],2*v[1],2*v[2]}; z={3*v[0],3*v[1],3*v[2]};\n\
    \            a={0,0,0}; b={4*v[0],4*v[1],4*v[2]};\n        }\n        check(a,b,x,y,z);\n\
    \    }\n    constexpr I c=500000;\n    auto large=segment_triangle_section_3d({-c/2,-c/2,-c},{-c/2,-c/2,c},\n\
    \                                          {-c,-c,-c},{c,-c,c},{-c,c,c});\n  \
    \  assert(large && large->first.numerator==1 && large->first.denominator==2 &&\n\
    \           large->last.numerator==1 && large->last.denominator==2);\n    auto\
    \ coplanar=segment_triangle_section_3d({-c,0,0},{c,0,0},{0,0,0},{c,0,0},{0,c,0});\n\
    \    assert(coplanar && coplanar->first.numerator==1 && coplanar->first.denominator==2\
    \ &&\n           coplanar->last.numerator==1 && coplanar->last.denominator==1);\n\
    }\n"
  dependsOn:
  - daily/geometry/SegmentTriangleSection3D.hpp
  isVerificationFile: false
  path: tests/daily_segment_triangle_section_3d.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_segment_triangle_section_3d.cpp
layout: document
redirect_from:
- /library/tests/daily_segment_triangle_section_3d.cpp
- /library/tests/daily_segment_triangle_section_3d.cpp.html
title: tests/daily_segment_triangle_section_3d.cpp
---
