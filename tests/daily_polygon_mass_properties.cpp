#include "../daily/geometry/PolygonMassProperties.hpp"
#include <algorithm>
#include <cassert>
#include <limits>
#include <random>
#include <vector>
using namespace eez::daily::planar;
using F=long double;
struct Rect { F x0,y0,x1,y1; };
std::array<Point,4> vertices(Rect a,Point shift,bool reverse) {
    std::array<Point,4> r={Point{a.x0,a.y0}+shift,Point{a.x1,a.y0}+shift,
                           Point{a.x1,a.y1}+shift,Point{a.x0,a.y1}+shift};
    if (reverse) std::reverse(r.begin(),r.end());
    return r;
}
std::array<F,6> integrate(Rect p) {
    F x=p.x1-p.x0,y=p.y1-p.y0,u=(p.x0+p.x1)*0.5L,v=(p.y0+p.y1)*0.5L;
    const F area=x*y;
    return {area,area*u,area*v,area*(u*u+x*x/12),area*u*v,area*(v*v+y*y/12)};
}
void near(F a,F b,F lim=1e-11L) {
    assert(std::abs(a-b)<=lim*(1+std::abs(b)));
}
void check(PolygonMassProperties r,std::array<F,6> expected,Point shift={}) {
    auto [a,mx,my,xx,xy,yy]=expected;
    near(r.area,a);
    const auto u=mx/a,v=my/a;
    const auto delta=std::numeric_limits<F>::epsilon()*(1+std::abs(shift))*8;
    assert(std::abs((r.centroid-shift)-Point(u,v))<=delta+1e-11L);
    near(r.xx,xx-u*mx); near(r.xy,xy-u*my); near(r.yy,yy-v*my);
}
int main() {
    std::mt19937 rng(682);
    for (int t=0;t<2900;++t) {
        const Rect a{-20,-20,20,20};
        std::vector<Rect> b;
        for (int i=0;i<3;++i) if (rng()%2) {
            const F x=-16+11*i+int(rng()%4),y=int(rng()%15)-10;
            b.push_back({x,y,x+1+rng()%5,y+1+rng()%7});
        }
        const Point shift(t%3==0?1e12L-100:0,t%2==0?-1e12L+100:0);
        const auto outer=vertices(a,shift,rng()&1U);
        std::vector<std::array<Point,4>> rings;
        for (auto p:b) rings.push_back(vertices(p,shift,rng()&1U));
        std::vector<std::span<const Point>> holes;
        auto expected=integrate(a);
        for (std::size_t i=0;i<b.size();++i) {
            holes.push_back(rings[i]);
            const auto m=integrate(b[i]);
            for (std::size_t k=0;k<m.size();++k) expected[k]-=m[k];
        }
        check(polygon_mass_properties(outer,holes),expected,shift);
    }
    const Point triangle[]={{0,0},{3,0},{0,6}};
    const auto m=polygon_mass_properties(triangle);
    near(m.area,9); near(m.centroid.real(),1); near(m.centroid.imag(),2);
    near(m.xx,4.5L); near(m.xy,-4.5L); near(m.yy,18);
    const Point concave[]={{0,0},{4,0},{4,1},{1,1},{1,4},{0,4}};
    auto expected=integrate({0,0,4,1});
    const auto e=integrate({0,1,1,4});
    for (std::size_t i=0;i<e.size();++i) expected[i]+=e[i];
    check(polygon_mass_properties(concave),expected);
    const Point straight[]={{0,0},{3,0},{9,0}};
    try { polygon_mass_properties(straight); assert(false); }
    catch (const std::invalid_argument&) {}
    std::vector<Point> big;
    for (int i=0;i<40000;++i) big.emplace_back(i,0);
    big.push_back({40000,0}); big.push_back({40000,2});
    for (int i=39999;i>=0;--i) big.emplace_back(i,2);
    check(polygon_mass_properties(big),integrate({0,0,40000,2}));
}
