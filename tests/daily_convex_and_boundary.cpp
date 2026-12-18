#include "../daily/geometry/CirclePolygonArea.hpp"
#include "../daily/geometry/ConvexHull.hpp"
#include "../daily/geometry/ConvexMinkowski.hpp"
#include "../daily/geometry/PolygonBoundaryIndex.hpp"
#include "../daily/geometry/SphericalArcs.hpp"

#include <algorithm>
#include <array>
#include <cassert>
#include <cmath>
#include <numbers>
#include <random>
#include <tuple>
#include <vector>

using eez::daily::IntPoint;
using eez::daily::planar::Point;
using eez::daily::geo3d::Vec;

static bool close(long double x,long double y,long double eps=2e-10L) {
    return std::abs(x-y)<=eps*std::max({1.L,std::abs(x),std::abs(y)});
}

static void minkowski(std::mt19937& rng) {
    using namespace eez::daily;
    for(int rep=0;rep<5200;++rep) {
        auto sample=[&] {
            std::vector<IntPoint> p(rng()%16);
            for(auto& q:p) q={int(rng()%41)-20,int(rng()%41)-20};
            auto h=convex_hull(p);
            if (!h.empty()) std::rotate(h.begin(),h.begin()+rng()%h.size(),h.end());
            return h;
        };
        auto a=sample(), b=sample();
        std::vector<IntPoint> q;
        for(auto u:a) for(auto v:b) q.push_back({u.x+v.x,u.y+v.y});
        auto h=convex_hull(q);
        if (!h.empty()) std::rotate(h.begin(),std::min_element(h.begin(),h.end(),[](auto x,auto y) {
            return std::tie(x.y,x.x)<std::tie(y.y,y.x);
        }),h.end());
        assert(convex_minkowski_sum(a,b)==h);
    }
    const long long l=500'000'000;
    const std::vector<IntPoint> a={{-l,-l},{l,-l},{l,l},{-l,l}};
    auto r=convex_minkowski_sum(a,a);
    assert(r.size()==4 && r[0].x==-2*l && r[0].y==-2*l && r[2].x==2*l && r[2].y==2*l);
}

static long double rectangle_disk(long double l,long double r,long double b,long double t,
                                  long double radius) {
    l=std::max(l,-radius);r=std::min(r,radius);
    if(l>=r || radius==0) return 0;
    std::vector<long double> cut{l,r};
    for(auto y:{b,t}) if(std::abs(y)<radius) {
        auto x=std::sqrt(radius*radius-y*y);
        for(auto s:{-x,x}) if(l<s&&s<r) cut.push_back(s);
    }
    std::sort(cut.begin(),cut.end());
    const auto ray_area=[&](long double x) {
        return (x*std::sqrt(std::max(0.L,radius*radius-x*x))+
                radius*radius*std::asin(std::clamp(x/radius,-1.L,1.L)))/2;
    };
    long double area=0;
    for(std::size_t i=1;i<cut.size();++i) {
        auto a=cut[i-1], z=cut[i], m=(a+z)/2;
        auto h=std::sqrt(std::max(0.L,radius*radius-m*m));
        if (std::min(t,h)<=std::max(b,-h)) continue;
        const auto integral=ray_area(z)-ray_area(a);
        area+=(t<h?t*(z-a):integral)-(b>-h?b*(z-a):-integral);
    }
    return area;
}

static void disk(std::mt19937& rng) {
    using eez::daily::planar::circle_polygon_area;
    for (int z=0;z<6300;++z) {
        int x=int(rng()%101)-50, y=int(rng()%101)-50;
        int w=2+rng()%45,h=2+rng()%45, cx=x+1+rng()%(w-1), cy=y+1+rng()%(h-1);
        long double r=(rng()%90)/2.L;
        std::vector<Point> p{Point(x,y),Point(x+w,y),Point(x+w,cy),Point(cx,cy),Point(cx,y+h),Point(x,y+h)};
        if (rng()%2) std::reverse(p.begin(),p.end());
        auto ref=rectangle_disk(x,x+w,y,y+h,r)-rectangle_disk(cx,x+w,cy,y+h,r);
        Point shift{1e9L,-1e9L};
        for(auto& v:p) v+=shift;
        assert(close(circle_polygon_area(p,shift,r),ref));
    }
    using std::numbers::pi_v;
    const std::vector<Point> big{{-100,-100},{100,-100},{100,100},{-100,100}};
    assert(close(circle_polygon_area(big,{},3),9*pi_v<long double>));
    const std::vector<Point> right{{0,-100},{100,-100},{100,100},{0,100}};
    assert(close(circle_polygon_area(right,{},3),4.5L*pi_v<long double>));
    assert(close(circle_polygon_area(right,{200,0},3),0));
    const std::vector<Point> tangent{{-33,-8},{-3,-8},{-3,-3},{-14,-3},{-14,8},{-33,8}};
    assert(close(circle_polygon_area(tangent,{},33),
        rectangle_disk(-33,-3,-8,8,33)-rectangle_disk(-14,-3,-3,8,33)));
}

static void boundary(std::mt19937& rng) {
    using eez::daily::planar::PolygonBoundaryIndex;
    for (int z=0;z<3200;++z) {
        int w=1+rng()%55,h=1+rng()%51;
        std::vector<Point> p{Point(0,0),Point(w,0),Point(w,h),Point(0,h)};
        PolygonBoundaryIndex index(p);
        int s=int(rng()%10001)-5000;
        int per=2*(w+h), t=(s%per+per)%per;
        Point ref=t<=w?Point(t,0):t<=w+h?Point(w,t-w):
                  t<=2*w+h?Point(2*w+h-t,h):Point(0,per-t);
        assert(close(index.perimeter(),per) && close(std::abs(index.at(s)-ref),0));
        int x=int(rng()%161)-80, y=int(rng()%161)-80;
        auto c=index.closest(Point(x,y));
        std::array<Point,4> feet{Point(std::clamp(x,0,w),0),Point(w,std::clamp(y,0,h)),
                                 Point(std::clamp(x,0,w),h),Point(0,std::clamp(y,0,h))};
        std::size_t k=0;
        for(std::size_t i=1;i<4;++i) if(std::abs(feet[i]-Point(x,y))<std::abs(feet[k]-Point(x,y))) k=i;
        assert(c&&c->edge==k&&close(std::abs(c->point-feet[k]),0));
        assert(close(std::abs(index.at(c->offset)-c->point),0));
    }
    PolygonBoundaryIndex empty({});
    assert(!empty.closest({}));
    PolygonBoundaryIndex s(std::vector<Point>{{1,1},{4,5}});
    assert(close(s.perimeter(),10));
    assert(close(std::abs(s.at(2.5L)-s.at(7.5L)),0));
}

static void arcs(std::mt19937& rng) {
    using namespace eez::daily::spherical;
    constexpr auto pi=std::numbers::pi_v<long double>;
    const auto equator=[](long double a) {return from_latitude_longitude(0,a);};
    const auto eps=1e-12L;
    for(int z=0;z<5000;++z) {
        long double a=(int(rng()%601)-300)/100.L,b=a+(1+rng()%250)/100.L;
        long double c=(int(rng()%601)-300)/100.L,d=c+(1+rng()%250)/100.L;
        std::vector<long double> expected;
        for(auto shift:{-2*pi,0.L,2*pi}) {
            auto l=std::max(a,c+shift), r=std::min(b,d+shift);
            if(l>r+eps) continue;
            expected.push_back(l);
            if(l+eps<r) expected.push_back(r);
        }
        if(rng()%2) std::swap(a,b);
        if(rng()%2) std::swap(c,d);
        auto got=intersect_minor_arcs(equator(a),equator(b),equator(c),equator(d),eps);
        assert(got.size()==expected.size());
        for(auto x:expected) {
            bool ok=false;
            for(auto q:got) ok|=angular_distance(q,equator(x))<eps*2;
            assert(ok);
        }
        auto t=(rng()%1001)/1000.L;
        auto p=interpolate_minor_arc(equator(a),equator(b),t,eps);
        assert(angular_distance(p,equator(a+(b-a)*t))<eps);
    }
    for(int i=0;i<2300;++i) {
        long double lon=(int(rng()%601)-300)/100.L;
        long double a=(1+rng()%120)/100.L,b=(1+rng()%120)/100.L;
        auto one=intersect_minor_arcs(equator(lon-a),equator(lon+b),
            from_latitude_longitude(-a,lon),from_latitude_longitude(b,lon),eps);
        assert(one.size()==1 && angular_distance(one[0],equator(lon))<eps);
        auto same=intersect_minor_arcs(equator(lon),equator(lon),
            from_latitude_longitude(-a,lon),from_latitude_longitude(b,lon),eps);
        assert(same.size()==1 && angular_distance(same[0],equator(lon))<eps);
    }
    try {(void)interpolate_minor_arc(Vec{1,0,0},Vec{-1,0,0},0.5L);assert(false);}
    catch(const std::invalid_argument&) {}
}

int main() {
    std::mt19937 rng(63853);
    minkowski(rng);disk(rng);boundary(rng);arcs(rng);
}
