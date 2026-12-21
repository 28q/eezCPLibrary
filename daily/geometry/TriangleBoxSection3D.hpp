#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/TriangleBoxSection3D.hpp
// https://28q.github.io/eezCPLibrary/daily/geometry/TriangleBoxSection3D.hpp.html
#include "../math/RationalCompare.hpp"
#include "SegmentTriangleSection3D.hpp"
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <numeric>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily::geo3d {

struct RationalSectionPoint3D {
    IntegerPoint3D numerator;
    std::int64_t denominator;
};
struct TriangleBoxSection3D {
    std::vector<RationalSectionPoint3D> vertices;
    bool meets_box_interior=false;
};

inline TriangleBoxSection3D triangle_box_section_3d(IntegerPoint3D a,IntegerPoint3D b,
    IntegerPoint3D c,IntegerPoint3D low,IntegerPoint3D high) {
    using I=std::int64_t;
    using Id=std::size_t;
    using Vec=std::array<I,3>;
    const auto checked=[](IntegerPoint3D x)->Vec {
        const Vec p{x.x,x.y,x.z};
        for (auto v:p) if (v < -500000 || v > 500000)
            throw std::invalid_argument("triangle-box section coordinate outside [-500000,500000]");
        return p;
    };
    const auto p=checked(a),q=checked(b),r=checked(c),l=checked(low),h=checked(high);
    struct Limit { I a,b,c; }; // a*s+b*t <= c in barycentric coordinates
    std::array<Limit,9> bounds{ Limit{-1,0,0}, Limit{0,-1,0}, Limit{1,1,1} };
    Vec u{},v{};
    for (Id d=0;d<3;++d) {
        if (l[d]>h[d]) throw std::invalid_argument("triangle-box section reversed bounds");
        u[d]=q[d]-p[d]; v[d]=r[d]-p[d];
        bounds[3+2*d]={u[d],v[d],h[d]-p[d]};
        bounds[4+2*d]={-u[d],-v[d],p[d]-l[d]};
    }
    struct Vertex { I s,t,den; unsigned edge_mask; };
    std::vector<Vertex> param;
    constexpr unsigned box_mask=((1U<<9)-1) & ~7U;
    unsigned always_tight=box_mask;
    for (Id i=0;i<bounds.size();++i) for (Id j=i+1;j<bounds.size();++j) {
        const auto f=bounds[i],g=bounds[j];
        I den=f.a*g.b-f.b*g.a;
        if (!den) continue;
        I s=f.c*g.b-f.b*g.c,t=f.a*g.c-f.c*g.a;
        if (den<0) {den=-den;s=-s;t=-t;}
        unsigned active=0,tight=0;
        bool feasible=true;
        for (Id k=0;k<bounds.size();++k) {
            const auto bnd=bounds[k];
            const I x=bnd.a*s+bnd.b*t,y=bnd.c*den;
            if (x>y) {feasible=false;break;}
            if (x==y) {
                tight|=1U<<k;
                if (bnd.a || bnd.b) active|=1U<<k;
            }
        }
        if (!feasible) continue;
        always_tight&=tight;
        const I d=std::gcd(std::gcd(s,t),den);
        s/=d;t/=d;den/=d;
        if (std::none_of(param.begin(),param.end(),[&](const Vertex& x) {
            return x.s==s && x.t==t && x.den==den;
        })) param.push_back({s,t,den,active});
    }
    TriangleBoxSection3D out;
    if (param.empty()) return out;
    out.meets_box_interior=always_tight==0;
    const auto project=[&](Vertex x) {
        Vec y{};
        for (Id d=0;d<3;++d) y[d]=p[d]*x.den+u[d]*x.s+v[d]*x.t;
        const I g=std::gcd(std::gcd(std::gcd(y[0],y[1]),y[2]),x.den);
        return RationalSectionPoint3D{ {y[0]/g,y[1]/g,y[2]/g},x.den/g };
    };
    const bool triangle_rank_two=u[0]*v[1]!=u[1]*v[0] ||
        u[0]*v[2]!=u[2]*v[0] || u[1]*v[2]!=u[2]*v[1];
    if (!triangle_rank_two) {
        const auto less=[](const RationalSectionPoint3D& a,const RationalSectionPoint3D& b) {
            const auto p=a.numerator,q=b.numerator;
            for (const auto& [x,y]:std::array{std::pair{p.x,q.x},std::pair{p.y,q.y},std::pair{p.z,q.z}}) {
                const int k=rational_compare(x,a.denominator,y,b.denominator);
                if (k) return k<0;
            }
            return false;
        };
        auto min=project(param.front()),max=min;
        for (const auto vtx:param) {
            const auto x=project(vtx);
            if (less(x,min)) min=x;
            if (less(max,x)) max=x;
        }
        out.vertices.push_back(min);
        if (less(min,max)) out.vertices.push_back(max);
    } else if (param.size()<3) {
        for (const auto vtx:param) out.vertices.push_back(project(vtx));
    } else {
        // Two distinct vertices on the same active boundary are neighbors.
        Id prev=param.size(),cur=0;
        for (Id k=0;k<param.size();++k) {
            out.vertices.push_back(project(param[cur]));
            Id next=0;
            while (next<param.size() &&
                   (next==prev || next==cur || !(param[next].edge_mask&param[cur].edge_mask))) ++next;
            if (next==param.size()) throw std::logic_error("triangle-box section adjacency");
            prev=cur;cur=next;
        }
    }
    return out;
}

} // namespace eez::daily::geo3d
