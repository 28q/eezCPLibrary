#include "../daily/geometry/ConvexEnclosingStrip.hpp"
#include "../daily/geometry/ConvexHull.hpp"
#include "../daily/geometry/Geometry3D.hpp"
#include "../daily/geometry/GridMetricDiameter.hpp"
#include "../daily/geometry/GridNeighborhood.hpp"
#include "../daily/geometry/SegmentBoxClip.hpp"
#include <algorithm>
#include <cassert>
#include <cmath>
#include <limits>
#include <map>
#include <random>
#include <tuple>

using namespace eez::daily;

int main() {
    std::mt19937 rng(5493156);
    auto rnd = [&](int n){return static_cast<int>(rng()%n);};
    auto point = [&]() -> IntPoint {return {rnd(39)-19,rnd(39)-19};};
    for (int rep=0; rep<3500; ++rep) {
        std::vector<IntPoint> p(rnd(45));
        for(auto& a:p) a=point();
        if(rep%5==0) for(auto& a:p) a.y=5-3*a.x;
        for(auto metric:{GridMetric::manhattan,GridMetric::chebyshev}) {
            auto d=grid_metric_diameter(p,metric);
            assert(bool(d)==!p.empty());
            if(!d)continue;
            if(p.size()==1){assert(d->first==0&&d->second==0&&d->distance==0);continue;}
            std::tuple<long long,int,int> best{1,-1,-1};
            for(int i=0;i<int(p.size());++i) for(int j=i+1;j<int(p.size());++j) {
                auto x=std::abs(p[i].x-p[j].x),y=std::abs(p[i].y-p[j].y);
                auto z=metric==GridMetric::manhattan?x+y:std::max(x,y);
                best=std::min(best,std::tuple{-static_cast<long long>(z),i,j});
            }
            assert((best==std::tuple{-static_cast<long long>(d->distance),int(d->first),int(d->second)}));
        }
        auto hull=convex_hull(p);
        auto w=minimum_convex_strip(hull);
        assert(bool(w)==!hull.empty());
        if(!w)continue;
        if(hull.size()<3){assert(w->width==0);continue;}
        long double expected=std::numeric_limits<long double>::infinity();
        for(std::size_t i=0;i<hull.size();++i){
            auto a=hull[i], b=hull[(i+1)%hull.size()];
            long double len=std::hypot(static_cast<long double>(b.x-a.x),static_cast<long double>(b.y-a.y));
            long double hi=0;
            for(auto q:p) hi=std::max(hi,static_cast<long double>((q.y-a.y)*(b.x-a.x)-(q.x-a.x)*(b.y-a.y))/len);
            expected=std::min(hi,expected);
        }
        const auto i=w->edge_start;
        auto a=hull[i], b=hull[(i+1)%hull.size()], c=hull[w->opposite];
        assert(std::abs(w->width-expected)<1e-12L);
        assert(std::abs(w->width-cross(a,b,c)/std::hypot(static_cast<long double>(b.x-a.x),static_cast<long double>(b.y-a.y)))<1e-12L);
    }
    for(int rep=0;rep<4500;++rep) {
        auto a=point(), b=point(), l=point(), h=point();
        AxisBox box{{std::min(l.x,h.x),std::min(l.y,h.y)},{std::max(l.x,h.x),std::max(l.y,h.y)}};
        for(auto domain:{LinearDomain::line,LinearDomain::ray,LinearDomain::segment}) {
            auto got=clip_to_box(a,b,box,domain);
            auto inside=[&](ClipParameter f){
                auto x=a.x*f.denominator+(b.x-a.x)*f.numerator, y=a.y*f.denominator+(b.y-a.y)*f.numerator;
                return box.lo.x*f.denominator<=x && x<=box.hi.x*f.denominator &&
                       box.lo.y*f.denominator<=y && y<=box.hi.y*f.denominator;
            };
            if(a==b) {
                assert(bool(got)==inside({0,1}));
                if(got){assert(bool(got->lo)==(domain!=LinearDomain::line));assert(bool(got->hi)==(domain==LinearDomain::segment));}
                continue;
            }
            std::vector<ClipParameter> valid;
            auto take=[&](ClipParameter f){
                if(f.denominator==0)return;
                if(f.denominator<0){f.numerator=-f.numerator;f.denominator=-f.denominator;}
                if(domain!=LinearDomain::line&&f.numerator<0)return;
                if(domain==LinearDomain::segment&&f.numerator>f.denominator)return;
                if(inside(f))valid.push_back(f);
            };
            take({0,1}); take({1,1});
            for(auto x:{box.lo.x,box.hi.x})take({x-a.x,b.x-a.x});
            for(auto y:{box.lo.y,box.hi.y})take({y-a.y,b.y-a.y});
            assert(bool(got)==!valid.empty());
            if(got) {
                auto lo=*std::min_element(valid.begin(),valid.end()),hi=*std::max_element(valid.begin(),valid.end());
                auto equal=[](auto x,auto y){return x.numerator*y.denominator==y.numerator*x.denominator;};
                assert(got->lo&&got->hi&&equal(*got->lo,lo)&&equal(*got->hi,hi));
            }
        }
    }
    using namespace eez::daily::geo3d;
    assert(volume_six({0,0,0},{1,0,0},{0,1,0},{0,0,1})==1);
    assert(intersect_planes({{1,2,3},{0,0,2}},{{9,7,3},{0,0,-1}}).kind==Hit::contained);
    assert(intersect_planes({{1,2,3},{0,0,2}},{{9,7,4},{0,0,-1}}).kind==Hit::none);
    assert(intersect_segment_plane({1,2,3},{1,2,3},{{0,0,3},{0,0,1}}).kind==Hit::unique);
    assert(intersect_segment_plane({1,2,3},{2,2,3},{{0,0,3},{0,0,1}}).kind==Hit::contained);
    auto vec=[&]()->Vec{return {static_cast<long double>(rnd(17)-8),static_cast<long double>(rnd(17)-8),static_cast<long double>(rnd(17)-8)};};
    for(int rep=0;rep<5000;++rep) {
        auto a=vec(),b=vec(),n=vec(),m=vec();
        if(norm(n)==0||norm(m)==0) continue;
        auto l=intersect_planes({a,n},{b,m},1e-14L);
        if(norm(cross(n,m))==0) {
            assert(l.kind==(dot(m,b-a)==0?Hit::contained:Hit::none));
        } else {
            assert(l.kind==Hit::unique);
            assert(std::abs(dot(n,l.line.point-a))<1e-10L&&std::abs(dot(m,l.line.point-b))<1e-10L);
            assert(std::abs(dot(n,l.line.direction))<1e-12L&&std::abs(dot(m,l.line.direction))<1e-12L);
        }
        auto h=intersect_line_plane({a,m},{b,n},1e-14L);
        if(dot(n,m)==0) assert(h.kind==(dot(n,b-a)==0?Hit::contained:Hit::none));
        else {
            assert(h.kind==Hit::unique);
            assert(std::abs(dot(n,h.point-b))<1e-10L);
            assert(norm(a+m*h.parameter-h.point)<1e-10L);
        }
    }
    for(int width:{1,2,5,11,39,2000000000}) {
        GridNeighborhood g(width);
        std::map<std::uint64_t,IntPoint> p;
        for(int rep=0;rep<5000;++rep) {
            auto id=static_cast<std::uint64_t>(rnd(80));
            auto q=point();
            if(rep%13==0)q={-1000000000,1000000000};
            switch(rnd(3)) {
              case 0: assert(g.insert(id,q)==p.emplace(id,q).second); break;
              case 1: assert(g.erase(id)==bool(p.erase(id))); break;
              default:{
                auto r=width==2000000000 ? 2000000000LL : rnd(width+1);
                auto got=g.within_radius(q,r);
                std::sort(got.begin(),got.end());
                std::vector<std::uint64_t> expected;
                for(auto [i,a]:p){
                    auto dx=a.x-q.x,dy=a.y-q.y;
                    if(dx*dx+dy*dy<=r*r)expected.push_back(i);
                }
                assert(got==expected);
              }
            }
            assert(g.size()==p.size());
        }
    }
}
