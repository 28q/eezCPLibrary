#include "../daily/geometry/ConvexTranslationContact.hpp"
#include <cassert>
#include <random>
using namespace eez::daily;
using C=ConvexTranslationContact;
using S=C::Status;
S oracle_status(const std::vector<IntPoint>& o,IntPoint t) {
    if (o.empty()) return S::separated;
    if (o.size()==1) return o[0]==t?S::contact:S::separated;
    if (o.size()==2) return on_segment(o[0],o[1],t)?S::contact:S::separated;
    bool boundary=false;
    for (std::size_t i=0;i<o.size();++i) {
        const auto a=orientation(o[i],o[(i+1)%o.size()],t);
        if (a<0) return S::separated;
        boundary|=!a;
    }
    return boundary?S::contact:S::overlap;
}
long double dseg(IntPoint p,IntPoint a,IntPoint b) {
    const long double dx=b.x-a.x,dy=b.y-a.y,x=p.x-a.x,y=p.y-a.y;
    const auto den=dx*dx+dy*dy;
    const auto z=den?std::clamp((x*dx+y*dy)/den,0.0L,1.0L):0.L;
    return std::hypot(x-z*dx,y-z*dy);
}
void check(const C& c,const std::vector<IntPoint>& o,IntPoint t) {
    auto status=oracle_status(o,t);
    assert(c.locate(t)==status);
    const auto r=c.nearest_boundary(t);
    if (o.empty()) { assert(!r); return; }
    assert(r && r->status==status);
    auto best=dseg(t,o[0],o.back());
    for (std::size_t i=1;i<o.size();++i) best=std::min(best,dseg(t,o[i-1],o[i]));
    assert(std::abs(r->distance-best)<=1e-12L*(1+best));
    assert(std::abs(std::hypot(r->displacement.real(),r->displacement.imag())-best)<=1e-12L*(1+best));
    assert(std::abs(r->translation.real()-r->displacement.real()-t.x)<1e-12L);
    assert(std::abs(r->translation.imag()-r->displacement.imag()-t.y)<1e-12L);
}
int main() {
    std::mt19937 rng(53118);
    for (int t=0;t<3100;++t) {
        std::vector<IntPoint> a(rng()%13),b(rng()%13),p;
        for (auto& x:a) x={int(rng()%33)-16,int(rng()%33)-16};
        for (auto& x:b) x={int(rng()%33)-16,int(rng()%33)-16};
        for (auto x:a) for (auto y:b) p.push_back({x.x-y.x,x.y-y.y});
        const C index(a,b);
        const auto oracle=convex_hull(p);
        for (int i=0;i<36;++i) {
            IntPoint q{int(rng()%83)-41,int(rng()%83)-41};
            if (i%3==0 && !p.empty()) q=p[rng()%p.size()];
            check(index,oracle,q);
        }
    }
    const std::vector<IntPoint> a={{-500000000,-500000000},{500000000,-500000000},
        {500000000,500000000},{-500000000,500000000}};
    const C c(a,a);
    assert(c.locate({1000000000,-1000000000})==S::contact);
    assert(c.locate({1000000000,0})==S::contact);
    assert(c.locate({999999999,0})==S::overlap);
    assert(c.nearest_boundary({999999999,0})->distance==1);
    const IntPoint x[]={{0,0},{1,0}},y[]={{0,0},{0,1}};
    const C degenerate(x,y);
    assert(degenerate.locate({0,0})==S::contact);
    assert(degenerate.locate({1,0})==S::contact);
    assert(degenerate.locate({2,0})==S::separated);
}
