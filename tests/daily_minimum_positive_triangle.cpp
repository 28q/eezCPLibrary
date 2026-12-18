#include "../daily/geometry/MinimumPositiveTriangle.hpp"
#include <cassert>
#include <random>
using namespace eez::daily;
using I=std::int64_t;
using Z=std::size_t;
I area(IntPoint a,IntPoint b,IntPoint c) {
    const auto d=(b.x-a.x)*(c.y-a.y)-(c.x-a.x)*(b.y-a.y);
    return d<0?-d:d;
}
void check(const std::vector<IntPoint>& p) {
    I result=0;
    for (Z i=0;i<p.size();++i) for (auto j=i+1;j<p.size();++j) for (auto k=j+1;k<p.size();++k) {
        const auto a=area(p[i],p[j],p[k]);
        if (a && (!result || a<result)) result=a;
    }
    const auto got=minimum_positive_triangle(p);
    assert(bool(got)==bool(result));
    if (got) {
        const auto [a,b,c]=got->vertices;
        assert(a<p.size() && b<p.size() && c<p.size());
        assert(got->twice_area==result && area(p[a],p[b],p[c])==result);
    }
}
int main() {
    std::mt19937 rng(61493);
    for (int i=0;i<8300;++i) {
        std::vector<IntPoint> p(rng()%22);
        for (auto& pt:p) pt={int(rng()%15)-7,int(rng()%15)-7};
        check(p);
    }
    for (unsigned mask=0;mask<(1U<<12);++mask) {
        std::vector<IntPoint> p;
        for (int i=0;i<12;++i) if ((mask>>i)&1U) p.push_back({i%3,i/3});
        check(p);
    }
    constexpr I c=1000000000;
    check({{-c,c},{-c,-c},{c,c},{c,-c},{0,0},{-c,0},{c,0},{0,-c},{0,c}});
    check({{0,0},{3,0},{1,0},{0,0},{5,0}});
    check({{0,0},{0,3},{0,1},{0,0},{0,5}});
    const std::vector<IntPoint> invalid={{c+1,0}};
    try { minimum_positive_triangle(invalid); assert(false); } catch (const std::out_of_range&) {}
    std::vector<IntPoint> parabola;
    for (I i=0;i<1000;++i) parabola.push_back({i,i*i});
    const auto r=minimum_positive_triangle(parabola);
    assert(r && r->twice_area==2);
}
