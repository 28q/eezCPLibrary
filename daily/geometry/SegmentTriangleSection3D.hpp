#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/SegmentTriangleSection3D.hpp
// https://28q.github.io/eezCPLibrary/daily/geometry/SegmentTriangleSection3D.hpp.html
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <numeric>
#include <optional>
#include <stdexcept>

namespace eez::daily::geo3d {

struct IntegerPoint3D { std::int64_t x,y,z; };
struct SectionParameter3D { std::uint64_t numerator,denominator; };
struct SegmentTriangleInterval3D { SectionParameter3D first,last; };

namespace segment_triangle_detail {
using I=std::int64_t;
using U=std::uint64_t;
using V=std::array<I,3>;
inline V sub(V a,V b) { return {a[0]-b[0],a[1]-b[1],a[2]-b[2]}; }
inline V cross(V a,V b) {
    return {a[1]*b[2]-a[2]*b[1],a[2]*b[0]-a[0]*b[2],a[0]*b[1]-a[1]*b[0]};
}
inline I dot(V a,V b) { return a[0]*b[0]+a[1]*b[1]+a[2]*b[2]; }
inline std::size_t axis(V d) { return d[0]?0:d[1]?1:2; }
inline SectionParameter3D fraction(I n,I d) {
    const auto g=std::gcd(n,d);
    return {U(n/g),U(d/g)};
}
inline bool less(SectionParameter3D a,SectionParameter3D b) {
    bool flip=false;
    for (;;) {
        const auto x=a.numerator/a.denominator,y=b.numerator/b.denominator;
        if (x!=y) return flip?x>y:x<y;
        const auto r=a.numerator%a.denominator,s=b.numerator%b.denominator;
        if (!r || !s) return flip?r>s:r<s;
        a={a.denominator,r}; b={b.denominator,s};
        flip=!flip;
    }
}
} // namespace segment_triangle_detail

inline std::optional<SegmentTriangleInterval3D> segment_triangle_section_3d(
    IntegerPoint3D start,IntegerPoint3D finish,IntegerPoint3D a,IntegerPoint3D b,IntegerPoint3D c) {
    using namespace segment_triangle_detail;
    auto checked=[](IntegerPoint3D p) {
        const V a{p.x,p.y,p.z};
        for (auto x:a) if (x < -500000 || x > 500000)
            throw std::out_of_range("integer 3D section coordinate out of range");
        return a;
    };
    const V p=checked(start),q=checked(finish),x=checked(a),y=checked(b),z=checked(c);
    const auto d=sub(q,p),n=cross(sub(y,x),sub(z,x));
    SegmentTriangleInterval3D result{{0,1},{1,1}};
    auto clip=[&](I u,I v) {
        if (u<0 && v<0) return false;
        if (u<0) {
            const auto t=fraction(-u,v-u);
            if (less(result.first,t)) result.first=t;
        }
        if (v<0) {
            const auto t=fraction(u,u-v);
            if (less(t,result.last)) result.last=t;
        }
        return !less(result.last,result.first);
    };
    if (n!=V{}) {
        const auto f=dot(n,sub(p,x)),g=dot(n,sub(q,x));
        if (!clip(f,g) || !clip(-f,-g)) return std::nullopt;
        const auto k=axis(n);
        const I sign=n[k]>0?1:-1;
        const std::array<V,3> tri{x,y,z};
        for (std::size_t i=0;i<3;++i) {
            const auto u=tri[i],e=sub(tri[(i+1)%3],u);
            if (!clip(sign*cross(e,sub(p,u))[k],sign*cross(e,sub(q,u))[k])) return std::nullopt;
        }
        return result;
    }

    const auto lo=std::min({x,y,z}),hi=std::max({x,y,z});
    const auto e=sub(hi,lo),w=sub(lo,p);
    if (d==V{}) return lo<=p && p<=hi && cross(e,w)==V{}?std::optional(result):std::nullopt;
    const auto normal=cross(d,e);
    if (normal==V{}) {
        if (cross(d,w)!=V{}) return std::nullopt;
        const auto k=axis(d);
        const auto low=std::min(lo[k],hi[k]),high=std::max(lo[k],hi[k]);
        if (!clip(p[k]-low,q[k]-low) || !clip(high-p[k],high-q[k])) return std::nullopt;
        return result;
    }
    if (dot(normal,w)!=0) return std::nullopt;
    const auto k=axis(normal);
    const I sign=normal[k]>0?1:-1,den=sign*normal[k];
    const I t=sign*cross(w,e)[k],s=sign*cross(w,d)[k];
    if (t<0 || t>den || s<0 || s>den) return std::nullopt;
    const auto f=fraction(t,den);
    return SegmentTriangleInterval3D{f,f};
}

} // namespace eez::daily::geo3d
