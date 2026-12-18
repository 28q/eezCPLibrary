#include "../daily/geometry/CircleIntersection.hpp"
#include "../daily/geometry/PointSetDiameter.hpp"
#include "../daily/geometry/SimplePolygon.hpp"
#include <cassert>
#include <cmath>
#include <random>
#include <set>
#include <tuple>

using namespace eez::daily;

long long det(IntPoint a, IntPoint b, IntPoint c) {
    return a.x * (b.y - c.y) + b.x * (c.y - a.y) + c.x * (a.y - b.y);
}

int main() {
    using S = SegmentRelation;
    assert(segment_relation({0,0},{3,2},{0,2},{3,0}) == S::proper_cross);
    assert(segment_relation({0,0},{2,2},{1,1},{4,4}) == S::overlap);
    assert(segment_relation({0,0},{2,2},{2,2},{2,2}) == S::touch);
    assert(segment_relation({0,0},{2,2},{1,2},{1,2}) == S::disjoint);
    assert(segment_relation({0,0},{0,0},{1,1},{1,1}) == S::disjoint);
    assert(squared_distance({-1000000000,-1000000000}, {1000000000,1000000000}) == 8000000000000000000LL);
    std::mt19937 rng(6934812);
    for (int k = 0; k < 2200; ++k) {
        std::vector<IntPoint> p(k % 37);
        for (auto& a : p) a = {int(rng()%21)-10, int(rng()%21)-10};
        if (k % 7 == 0) for (auto& a : p) a.y = a.x * 3;
        auto z = point_set_diameter(p);
        assert(z.has_value() == !p.empty());
        if (!z) continue;
        std::tuple<long long, int, int> best{1,0,0};
        if (p.size() == 1) best = {0,0,0};
        for (int i = 0; i < int(p.size()); ++i)
            for (int j = i+1; j < int(p.size()); ++j) {
                long long x = p[i].x-p[j].x, y = p[i].y-p[j].y;
                best = std::min(best, std::tuple{-x*x-y*y, i, j});
            }
        assert((best == std::tuple{-z->distance_squared, int(z->first), int(z->second)}));
        auto h = convex_hull(p);
        auto boundary = convex_hull(p, true);
        if (p.size() > 17) continue;
        const std::set<IntPoint> pts(p.begin(), p.end());
        std::set<IntPoint> expected;
        for (auto a : pts) for (auto b : pts) {
            if (a == b) continue;
            if (std::all_of(pts.begin(), pts.end(), [&](auto c){return det(a,b,c)>=0;})) {
                for (auto c : pts) if (!det(a,b,c)) expected.insert(c);
            }
        }
        if (pts.size() <= 1) expected = pts;
        assert((expected == std::set<IntPoint>{boundary.begin(),boundary.end()}));
        assert(boundary.size() == expected.size());
        if (h.size() >= 3) for (std::size_t i = 0; i < h.size(); ++i) {
            auto a = h[i], b = h[(i+1)%h.size()], c = h[(i+2)%h.size()];
            assert(det(a,b,c) > 0);
            for (auto d : p) assert(det(a,b,d) >= 0);
        }
    }
    using P = PolygonLocation;
    for (int k = 0; k < 500; ++k) {
        int w = 2+int(rng()%20), h=2+int(rng()%20), a=1+int(rng()%(w-1)), b=1+int(rng()%(h-1));
        std::vector<IntPoint> p{{0,0},{w,0},{w,b},{a,b},{a,h},{0,h}};
        const auto area = 2LL*(w*b + a*(h-b));
        assert(signed_area_twice(p) == area);
        if (k%2) std::reverse(p.begin(), p.end());
        assert(signed_area_twice(p) == (k%2 ? -area : area));
        for (int x=-1; x<=w+1; ++x) for(int y=-1;y<=h+1;++y) {
            bool nonoutside = (x>=0&&x<=w&&y>=0&&y<=b)||(x>=0&&x<=a&&y>=0&&y<=h);
            bool strictly = (x>0&&x<w&&y>0&&y<b)||(x>0&&x<a&&y>0&&y<h);
            assert(polygon_location(p,{x,y}) == (strictly ? P::inside : nonoutside ? P::boundary : P::outside));
        }
    }
    using C = IntersectionCount;
    assert(intersect_circles({{0,0},2},{{0,0},2}).count == C::coincident);
    assert(intersect_circles({{0,0},0},{{0,0},0}).count == C::one);
    assert(intersect_circles({{0,0},1},{{0,0},2}).count == C::none);
    auto near_concentric = intersect_circles({{0,0},1e12L}, {{1e-12L,0},1e12L});
    assert(near_concentric.count == C::two);
    assert(std::abs(near_concentric.points[0].x - 5e-13L) < 1e-20L);
    assert(std::abs(near_concentric.points[0].y + 1e12L) < 1e-3L);
    assert(std::abs(near_concentric.points[1].y - 1e12L) < 1e-3L);
    for (int k=0;k<7000;++k) {
        int x=1+int(rng()%30), r=1+int(rng()%30), s=1+int(rng()%30);
        C expect = (x>r+s || x<std::abs(r-s)) ? C::none : (x==r+s || x==std::abs(r-s)) ? C::one : C::two;
        auto z=intersect_circles({{20,-4},static_cast<long double>(r)},{{20.L+x,-4},static_cast<long double>(s)});
        assert(z.count==expect);
        if (expect!=C::none) for (auto q:z.points) {
            assert(std::abs(std::hypot(q.x-20,q.y+4)-r)<1e-10L);
            assert(std::abs(std::hypot(q.x-20-x,q.y+4)-s)<1e-10L);
        }
        auto l=intersect_circle_line({{0,0},static_cast<long double>(r)}, {2,static_cast<long double>(x)}, {4,static_cast<long double>(x)});
        assert(l.count==(x>r?C::none:x==r?C::one:C::two));
        if (l.count!=C::none) for (auto q:l.points) {
            assert(q.y==x && std::abs(std::hypot(q.x,q.y)-r)<1e-10L);
        }
    }
}
