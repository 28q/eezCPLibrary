#include "../daily/geometry/SegmentTriangleSection3D.hpp"
#include <cassert>
#include <cstdlib>
#include <random>
#include <vector>
using namespace eez::daily::geo3d;
using I=std::int64_t;
using V=std::array<I,3>;
using Pair=std::pair<I,I>;

V delta(V a,V b){return {a[0]-b[0],a[1]-b[1],a[2]-b[2]};}
V cr(V a,V b){return {a[1]*b[2]-a[2]*b[1],a[2]*b[0]-a[0]*b[2],a[0]*b[1]-a[1]*b[0]};}
I dot_product(V a,V b){return a[0]*b[0]+a[1]*b[1]+a[2]*b[2];}
IntegerPoint3D as_point(V a){return {a[0],a[1],a[2]};}
std::vector<Pair> oracle(V p,V q,V a,V b,V c) {
    const auto n=cr(delta(b,a),delta(c,a));
    const auto lo=std::min({a,b,c}),hi=std::max({a,b,c});
    const auto e=delta(hi,lo);
    std::vector<Pair> trials{{0,1},{1,1}};
    auto root=[&](I x,I y) {
        if ((x<0 && y>0) || (x>0 && y<0))
            trials.emplace_back(std::abs(x),std::abs(x)+std::abs(y));
    };
    auto test=[&](Pair t) {
        auto [num,den]=t;
        V w;
        for (int i=0;i<3;++i) w[i]=p[i]*(den-num)+q[i]*num;
        if (n!=V{}) {
            V aa{a[0]*den,a[1]*den,a[2]*den};
            V bb{b[0]*den,b[1]*den,b[2]*den};
            V cc{c[0]*den,c[1]*den,c[2]*den};
            return dot_product(n,delta(w,aa))==0 &&
                dot_product(n,cr(delta(b,a),delta(w,aa)))>=0 &&
                dot_product(n,cr(delta(c,b),delta(w,bb)))>=0 &&
                dot_product(n,cr(delta(a,c),delta(w,cc)))>=0;
        }
        for (int i=0;i<3;++i) {
            if (w[i]<std::min(lo[i],hi[i])*den || w[i]>std::max(lo[i],hi[i])*den) return false;
            w[i]-=lo[i]*den;
        }
        return cr(e,w)==V{};
    };
    if (n!=V{}) {
        root(dot_product(n,delta(p,a)),dot_product(n,delta(q,a)));
        const std::array<V,3> tri{a,b,c};
        for (unsigned i=0;i<3;++i) {
            const auto u=tri[i],d=delta(tri[(i+1)%3],u);
            root(dot_product(n,cr(d,delta(p,u))),dot_product(n,cr(d,delta(q,u))));
        }
    } else {
        const auto f=cr(e,delta(p,lo)),g=cr(e,delta(q,lo));
        for (int i=0;i<3;++i) {
            root(f[i],g[i]); root(p[i]-lo[i],q[i]-lo[i]); root(p[i]-hi[i],q[i]-hi[i]);
        }
    }
    std::vector<Pair> valid;
    for (auto t:trials) if(test(t)) valid.push_back(t);
    std::sort(valid.begin(),valid.end(),[](auto x,auto y){return x.first*y.second<y.first*x.second;});
    return valid;
}
void check(V a,V b,V p,V q,V r) {
    auto w=oracle(a,b,p,q,r);
    auto got=segment_triangle_section_3d(as_point(a),as_point(b),as_point(p),as_point(q),as_point(r));
    assert(bool(got)==!w.empty());
    if (!got) return;
    auto same=[](auto x,Pair y) {
        return I(x.numerator)*y.second==I(x.denominator)*y.first &&
            std::gcd(x.numerator,x.denominator)==1;
    };
    assert(same(got->first,w.front()) && same(got->last,w.back()));
}
int main() {
    std::mt19937 rng(97761);
    auto p=[&](){return V{int(rng()%17)-8,int(rng()%17)-8,int(rng()%17)-8};};
    for (int t=0;t<15000;++t) {
        auto a=p(),b=p(),x=p(),y=p(),z=p();
        if(t%4==0) a[2]=b[2]=x[2]=y[2]=z[2]=0;
        if(t%7==0) z=y;
        if(t%11==0) b=a;
        if(t%13==0) x=z=y;
        if(t%17==0) {
            auto v=p();
            x=v; y={2*v[0],2*v[1],2*v[2]}; z={3*v[0],3*v[1],3*v[2]};
            a={0,0,0}; b={4*v[0],4*v[1],4*v[2]};
        }
        check(a,b,x,y,z);
    }
    constexpr I c=500000;
    auto large=segment_triangle_section_3d({-c/2,-c/2,-c},{-c/2,-c/2,c},
                                          {-c,-c,-c},{c,-c,c},{-c,c,c});
    assert(large && large->first.numerator==1 && large->first.denominator==2 &&
           large->last.numerator==1 && large->last.denominator==2);
    auto coplanar=segment_triangle_section_3d({-c,0,0},{c,0,0},{0,0,0},{c,0,0},{0,c,0});
    assert(coplanar && coplanar->first.numerator==1 && coplanar->first.denominator==2 &&
           coplanar->last.numerator==1 && coplanar->last.denominator==1);
}
