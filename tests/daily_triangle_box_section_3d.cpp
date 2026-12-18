#include "../daily/geometry/TriangleBoxSection3D.hpp"
#include <cassert>
#include <cmath>
#include <random>

using namespace eez::daily::geo3d;
using I=std::int64_t;
using Id=std::size_t;
using V=std::array<I,3>;
using F=std::array<long double,3>;
using P=IntegerPoint3D;

static V arr(P p) {return {p.x,p.y,p.z};}
template<class T>
static std::array<T,3> sub(std::array<T,3> a,std::array<T,3> b) {
    return {a[0]-b[0],a[1]-b[1],a[2]-b[2]};
}
template<class T>
static std::array<T,3> cross(std::array<T,3> a,std::array<T,3> b) {
    return {a[1]*b[2]-a[2]*b[1],a[2]*b[0]-a[0]*b[2],a[0]*b[1]-a[1]*b[0]};
}
template<class T>
static T dot(std::array<T,3> a,std::array<T,3> b) {
    return a[0]*b[0]+a[1]*b[1]+a[2]*b[2];
}
static int sat(P a,P b,P c,P l,P h) {
    const auto p=arr(a),q=arr(b),r=arr(c),lo=arr(l),hi=arr(h);
    const std::array<V,3> axes{V{1,0,0},V{0,1,0},V{0,0,1}};
    std::vector<V> normals(axes.begin(),axes.end());
    const auto u=sub(q,p),v=sub(r,p),w=sub(r,q);
    normals.push_back(cross(u,v));
    for (auto e : {u,v,w}) for (auto d:axes) normals.push_back(cross(e,d));
    bool strict=lo[0]<hi[0] && lo[1]<hi[1] && lo[2]<hi[2];
    for (auto d:normals) {
        if (d==V{}) continue;
        const I x=dot(p,d),y=dot(q,d),z=dot(r,d);
        const auto tmin=std::min({x,y,z}),tmax=std::max({x,y,z});
        I bmin=0,bmax=0;
        for (Id i=0;i<3;++i) {
            const auto a=lo[i]*d[i],b=hi[i]*d[i];
            bmin+=std::min(a,b);bmax+=std::max(a,b);
        }
        if (tmax<bmin || bmax<tmin) return 0;
        if (tmax==bmin || bmax==tmin) strict=false;
    }
    return strict ? 2 : 1;
}

static F float_point(P p) {return {static_cast<long double>(p.x),static_cast<long double>(p.y),static_cast<long double>(p.z)};}
static long double norm(F a) {return std::sqrt(dot(a,a));}
static std::vector<F> clip(P a,P b,P c,P low,P high) {
    std::vector<F> u{float_point(a),float_point(b),float_point(c)};
    const auto l=float_point(low),h=float_point(high);
    for (Id k=0;k<3;++k) for(const int sign:{-1,1}) {
        const auto limit=sign<0 ? l[k] : h[k];
        if (u.empty()) break;
        std::vector<F> out;
        auto p=u.back();
        for (const auto q:u) {
            const bool x=(p[k]-limit)*sign<=1e-10L,y=(q[k]-limit)*sign<=1e-10L;
            if (x!=y) {
                const auto t=(limit-p[k])/(q[k]-p[k]);
                F z{};
                for (Id j=0;j<3;++j) z[j]=p[j]+(q[j]-p[j])*t;
                z[k]=limit;
                out.push_back(z);
            }
            if (y) out.push_back(q);
            p=q;
        }
        u=std::move(out);
    }
    return u;
}

static long double area2(const std::vector<F>& p) {
    if (p.empty()) return 0;
    F a{};
    for (Id i=1;i+1<p.size();++i) {
        const auto v=cross(sub(p[i],p[0]),sub(p[i+1],p[0]));
        for (Id k=0;k<3;++k) a[k]+=v[k];
    }
    return norm(a);
}

static void verify(P a,P b,P c,P l,P h) {
    const auto got=triangle_box_section_3d(a,b,c,l,h);
    const int classification=sat(a,b,c,l,h);
    assert(!got.vertices.empty()==(classification!=0));
    assert(got.meets_box_interior==(classification==2));
    const auto ref=clip(a,b,c,l,h);
    assert(ref.empty()==got.vertices.empty());
    std::vector<F> out;
    for (const auto r:got.vertices) {
        const auto q=float_point(r.numerator);
        assert(r.denominator>0);
        assert(std::gcd(std::gcd(std::gcd(r.numerator.x,r.numerator.y),r.numerator.z),r.denominator)==1);
        const F x{q[0]/r.denominator,q[1]/r.denominator,q[2]/r.denominator};
        assert(std::any_of(ref.begin(),ref.end(),[&](const auto& y){return norm(sub(x,y))<1e-7L;}));
        for (const auto y:out) assert(norm(sub(x,y))>1e-10L);
        out.push_back(x);
    }
    if (out.empty()) return;
    const auto want=area2(ref),actual=area2(out);
    assert(std::abs(want-actual)<1e-7L+1e-12L*want);
    if (out.size()==1) {
        for (const auto p:ref) assert(norm(sub(p,out[0]))<1e-7L);
    }
    if (out.size()==2) {
        const auto d=sub(out[1],out[0]);
        for (const auto p:ref) {
            const auto x=sub(p,out[0]);
            const auto t=dot(x,d)/dot(d,d);
            assert(t>=-1e-8L && t<=1+1e-8L && norm(cross(x,d))<1e-7L*norm(d));
        }
    }
}

int main() {
    const auto a=triangle_box_section_3d({0,0,0},{4,0,0},{0,4,0},{1,1,-1},{2,2,1});
    assert(a.vertices.size()==4 && a.meets_box_interior);
    verify({0,0,0},{4,0,0},{0,4,0},{1,1,0},{2,2,1});
    verify({0,0,2},{4,0,2},{0,4,0},{1,1,0},{1,2,2});
    verify({0,0,0},{4,4,4},{2,2,2},{1,0,0},{3,3,3});
    verify({1,1,1},{1,1,1},{1,1,1},{-1,-1,-1},{1,1,1});
    verify({-500000,-500000,500000},{500000,-500000,-500000},{-500000,500000,500000},
           {-400000,-500000,-500000},{500000,500000,500000});
    bool threw=false;
    try { (void)triangle_box_section_3d({0,0,0},{0,0,0},{0,0,0},{2,0,0},{1,0,0}); }
    catch(const std::invalid_argument&) { threw=true; }
    assert(threw);

    std::mt19937 rng(68274);
    for (int t=0;t<18400;++t) {
        const auto f=[&](){return (I(rng()%9)-4)*(t%3==0 ? 125000 : 1);};
        const auto point=[&]()->P{return {f(),f(),f()};};
        const auto x=point(),y=point();
        P lo{std::min(x.x,y.x),std::min(x.y,y.y),std::min(x.z,y.z)};
        P hi{std::max(x.x,y.x),std::max(x.y,y.y),std::max(x.z,y.z)};
        auto a=point(),b=point(),c=point();
        if (t%6==0) hi.x=lo.x;
        if (t%11==0) c=b;
        if (t%15==0) a=b=c;
        if (t%7==0) a.z=b.z=c.z=lo.z;
        verify(a,b,c,lo,hi);
    }
}
