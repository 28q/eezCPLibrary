#include "../daily/geometry/ArgumentSort.hpp"
#include "../daily/geometry/CircleTangents.hpp"
#include "../daily/geometry/ConvexPolygonClip.hpp"
#include "../daily/geometry/OrthogonalCrossings.hpp"
#include <cassert>
#include <cmath>
#include <limits>
#include <random>

using namespace eez::daily;
using namespace eez::daily::planar;

struct IP { std::int64_t x, y; int id; };
long double area(const std::vector<Point>& p) {
    long double s = 0;
    for (std::size_t i = 0; i < p.size(); ++i) s += cross(p[i], p[(i+1)%p.size()]);
    return std::abs(s) / 2;
}

int main() {
    std::mt19937 rng(801254);
    auto rnd = [&](int n) { return static_cast<int>(rng() % n); };
    std::vector<IP> angles{{-2000000000, -1999999999, 7},{-1999999999,-1999999998,8},
                           {0,0,0},{1,0,1},{0,-2,2},{-2,0,3},{0,2,4}};
    sort_by_argument(angles);
    assert(angles.front().id == 8 && angles[1].id == 7);
    assert(angles[3].id == 0 && angles[4].id == 1 && angles.back().id == 3);
    for (int k = 0; k < 300; ++k) {
        std::vector<IP> points(100);
        for (int i=0; i<100; ++i) points[i]={rnd(31)-15,rnd(31)-15,i};
        auto expected = points;
        auto angle = [](auto p) { return std::atan2(static_cast<long double>(p.y),static_cast<long double>(p.x)); };
        std::stable_sort(expected.begin(), expected.end(), [&](auto a,auto b) { return angle(a)<angle(b); });
        sort_by_argument(points);
        for (std::size_t i=0;i<points.size();++i) assert(std::abs(angle(points[i])-angle(expected[i]))<1e-15L);
        for (std::size_t i=1;i<points.size();++i)
            if (!ArgumentLess{}(points[i-1],points[i])) assert(points[i-1].id < points[i].id);
    }
    auto coord = [&]() { return static_cast<long double>(rnd(49)-24); };
    for (int k=0;k<2200;++k) {
        Point p{coord(),coord()},a{coord(),coord()},b{coord(),coord()};
        if (a == b) {
            assert(project_segment(p,a,b)==a);
            continue;
        }
        const auto ab=b-a, ap=p-a, foot=project_line(p,a,b), near=project_segment(p,a,b);
        auto t=((ap.real()*ab.real())+(ap.imag()*ab.imag())) /(std::norm(ab));
        assert(std::abs(near-(a+ab*std::clamp(t,0.L,1.L)))<1e-12L);
        assert(std::abs(foot-(a+ab*t))<1e-12L);
        assert(std::abs(reflect_line(reflect_line(p,a,b),a,b)-p)<1e-12L);
        assert(std::abs(distance_line(p,a,b)-std::abs(foot-p))<1e-12L);
    }
    auto rect = [](int x, int y, int w, int h) -> std::vector<Point> {
        long double l=x,b=y,r=x+w,t=y+h;
        return {{l,b},{r,b},{r,t},{l,t}};
    };
    for (int k=0;k<2300;++k) {
        int x=rnd(14),y=rnd(14),w=1+rnd(7),h=1+rnd(7);
        int a=rnd(14),b=rnd(14),u=1+rnd(7),v=1+rnd(7);
        auto p=intersect_convex_polygons(rect(x,y,w,h),rect(a,b,u,v));
        int dx=std::min(x+w,a+u)-std::max(x,a),dy=std::min(y+h,b+v)-std::max(y,b);
        assert(std::abs(area(p)-std::max(0,dx)*std::max(0,dy))<1e-12L);
        assert(p.empty()==(dx<0 || dy<0));
        for (auto q:p) {
            assert(q.real()>=std::max(x,a)-1e-12L&&q.real()<=std::min(x+w,a+u)+1e-12L);
            assert(q.imag()>=std::max(y,b)-1e-12L&&q.imag()<=std::min(y+h,b+v)+1e-12L);
        }
    }
    for (int k=0;k<500;++k) {
        const Point a{-0.1L-rnd(9),coord()}, b{0.3L+rnd(9),coord()};
        const std::vector<Point> edge{a,b};
        auto q=clip_left(edge,{0,0},{0,-1});
        assert(q.size()==2 && (q[0]==b || q[1]==b));
        assert(std::abs((q[0]+q[1]-b).real())<1e-15L);
    }
    auto p = clip_left(rect(0,0,4,4),{4,0},{0,4});
    assert(area(p)==8);
    assert(area(clip_left(rect(0,0,4,4),{4,0},{0,0},2))==8);
    for (int k=0;k<7000;++k) {
        const int x=rnd(31), r=1+rnd(19), s=1+rnd(19);
        Point a{20,-30}, b=a+Point{static_cast<long double>(x),0};
        auto c=common_tangents(a,r,b,s);
        assert(c.infinite==(x==0&&r==s));
        auto count=[&](int v){return x>v ? 2 : x==v ? 1 : 0;};
        assert(c.lines.size()==static_cast<unsigned>(x==0?0:count(r+s)+count(std::abs(r-s))));
        for(auto [p0,p1,n,ext]:c.lines) {
            assert(std::abs(dot(p1-p0,n))<1e-12L);
            assert(std::abs(std::abs(n)-1)<1e-12L);
            assert(std::abs(std::abs(p0-a)-r)<1e-12L && std::abs(std::abs(p1-b)-s)<1e-12L);
            assert((dot(p0-a,p1-b)>0)==ext);
        }
        auto t=tangent_points(a,r,b);
        assert(t.size()==static_cast<unsigned>(count(r)));
        for(auto q:t) assert(std::abs(std::abs(q-a)-r)<1e-12L && std::abs(dot(q-a,q-b))<1e-12L);
    }
    auto tiny=common_tangents({0,0},1e12L,{1e-12L,0},1e12L);
    assert(tiny.lines.size()==2&&!tiny.infinite);
    assert(tiny.lines[0].normal.imag()==-1 && tiny.lines[1].normal.imag()==1);
    for (int k=0;k<3500;++k) {
        std::vector<HorizontalSegment> h(rnd(35));
        std::vector<VerticalSegment> v(rnd(35));
        auto n=[&]() -> std::int64_t { return rnd(4)==0 ? (rnd(2) ? std::numeric_limits<std::int64_t>::max() :
                        std::numeric_limits<std::int64_t>::min()) : rnd(13)-6; };
        for (auto& a:h) a={n(),n(),n()};
        for (auto& b:v) b={n(),n(),n()};
        auto g=orthogonal_crossings(h,v);
        std::vector<std::size_t> H(h.size()), V(v.size());
        for (std::size_t i=0;i<h.size();++i) for(std::size_t j=0;j<v.size();++j) {
            auto [y,l,r]=h[i];
            auto [x,a,b]=v[j];
            if (std::min(l,r)<=x&&x<=std::max(l,r)&&std::min(a,b)<=y&&y<=std::max(a,b)) ++H[i],++V[j];
        }
        assert(g.by_horizontal==H&&g.by_vertical==V);
        std::size_t sum=0;
        for(auto x:H) sum+=x;
        assert(sum==g.pairs);
    }
}
