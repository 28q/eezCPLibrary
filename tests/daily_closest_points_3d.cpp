#include "../daily/geometry/ClosestPoints3D.hpp"
#include <cassert>
#include <random>
using namespace eez::daily::geo3d;
using F=long double;
F dseg(Vec p,Vec a,Vec b) {
    const auto d=b-a;
    const auto den=d.x*d.x+d.y*d.y+d.z*d.z;
    if (!den) return norm(p-a);
    const auto off=p-a;
    const auto q=std::clamp((off.x*d.x+off.y*d.y+off.z*d.z)/den,0.0L,1.0L);
    return norm(p-(a+d*q));
}
template<class Fn>
F minimize(const Fn& f) {
    F lo=0,hi=1;
    for (int i=0;i<160;++i) {
        auto x=(lo*2+hi)/3,y=(lo+hi*2)/3;
        if (f(x)<=f(y)) hi=y; else lo=x;
    }
    return std::min({f(0),f(1),f((lo+hi)/2)});
}
void same(F a,F b) { assert(std::abs(a-b)<=2e-11L*(1+std::abs(b))); }
void segcheck(Vec a,Vec b,Vec c,Vec d) {
    const auto r=closest_segment_pair(a,b,c,d);
    same(r.distance,minimize([&](F t){return dseg(a+(b-a)*t,c,d);}));
    assert(0<=r.t && r.t<=1 && 0<=r.u && r.u<=1);
    same(norm(r.first-(a+(b-a)*r.t)),0);
    same(norm(r.second-(c+(d-c)*r.u)),0);
    same(r.distance,norm(r.first-r.second));
}
void tricheck(Vec p,Vec a,Vec b,Vec c) {
    const auto r=closest_point_on_triangle(p,a,b,c);
    same(r.distance,minimize([&](F t){return dseg(p,a+(c-a)*t,b+(c-b)*t);}));
    auto [u,v,w]=r.barycentric;
    assert(u>=-1e-18L && v>=0 && w>=0);
    same(u+v+w,1);
    same(norm(r.point-(a*u+b*v+c*w)),0);
    same(norm(p-r.point),r.distance);
}
int main() {
    segcheck({0,0,0},{2,0,0},{1,-1,3},{1,1,3});
    segcheck({0,0,0},{2,0,0},{3,0,0},{1,0,0});
    segcheck({0,0,0},{2,0,0},{2,1,0},{2,1,0});
    segcheck({0,0,0},{1,0,0},{0,1e-10L,0},{1,-1e-10L,0});
    tricheck({1,1,2},{0,0,0},{4,0,0},{0,4,0});
    tricheck({1,2,0},{0,0,0},{4,0,0},{2,0,0});
    tricheck({1,2,0},{0,0,0},{0,0,0},{0,0,0});
    std::mt19937 rng(19882);
    auto coord=[&](){return F(int(rng()%41)-20);};
    auto p=[&](){return Vec{coord(),coord(),coord()};};
    for (int i=0;i<5900;++i) {
        auto a=p(),b=i%17?p():a,c=p(),d=i%13?p():c;
        if (i%11==0) c=a+(b-a)*0.5L;
        segcheck(a,b,c,d);
        tricheck(d,a,b,c);
    }
    try {
        closest_segment_pair({0,0,0},{0,0,0},{0,0,0},{0,0,0},-1);
        assert(false);
    } catch (const std::invalid_argument&) {}
}
