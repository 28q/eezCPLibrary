#include "../daily/geometry/TrianglePointContainmentCounts.hpp"
#include <cassert>
#include <random>

using namespace eez::daily;
using Points = std::vector<IntPoint>;

static int turn(IntPoint a, IntPoint b, IntPoint c) {
    const auto x = a.x*b.y+b.x*c.y+c.x*a.y;
    const auto y = b.x*a.y+c.x*b.y+a.x*c.y;
    return (x>y)-(x<y);
}

static int classify(IntPoint a, IntPoint b, IntPoint c, IntPoint q) {
    const int s = turn(a,b,c), x = turn(a,b,q), y = turn(b,c,q), z = turn(c,a,q);
    if (!s) {
        const bool fits = !x && !y && !z
            && std::min({a.x,b.x,c.x}) <= q.x && q.x <= std::max({a.x,b.x,c.x})
            && std::min({a.y,b.y,c.y}) <= q.y && q.y <= std::max({a.y,b.y,c.y});
        return fits ? 1 : 2;
    }
    if (s*x < 0 || s*y < 0 || s*z < 0) return 2;
    return x && y && z ? 0 : 1;
}

static void verify(const Points& p, IntPoint q) {
    std::uint64_t count[]{0,0,0};
    for (std::size_t i=0; i<p.size(); ++i)
        for (std::size_t j=i+1; j<p.size(); ++j)
            for (std::size_t k=j+1; k<p.size(); ++k)
                ++count[classify(p[i],p[j],p[k],q)];
    const auto got = triangle_point_containment_counts(p,q);
    assert(got.interior == count[0] && got.boundary == count[1] && got.outside == count[2]);
}

int main() {
    verify({}, {0,0});
    verify({ {1,2}, {1,2}, {1,2} }, {1,2});
    verify({ {1,2}, {1,2}, {1,2} }, {10,20});
    verify({ {1,0}, {2,0}, {-1,0}, {-2,0}, {0,0} }, {0,0});
    verify({ {1000000000,1000000000}, {-1000000000,-1000000000}, {0,0},
             {-1000000000,1000000000}, {1000000000,-1000000000}, {0,0} }, {1000000000,-1000000000});
    for (unsigned mask = 0; mask < (1U<<9); ++mask) {
        Points p;
        for (int i = 0; i < 9; ++i)
            if (mask & (1U<<i)) p.push_back({i/3-1,i%3-1});
        for (int x=-2; x<=2; ++x)
            for (int y=-2; y<=2; ++y) verify(p,{x,y});
    }
    std::mt19937 rng(500947);
    for (int t = 0; t < 7000; ++t) {
        Points p(rng()%31);
        const auto xy = [&]() { return int(rng()%9)-4; };
        const auto warp = [&](int x,int y) -> IntPoint {
            if (t%5==0) return {x * 250000000LL, y * 250000000LL};
            if (t%5==1) return {x, x*y};
            if (t%5==2) return {x, 3*x};
            return {x, y};
        };
        for (auto& z : p) z = warp(xy(),xy());
        verify(p, t%2 ? IntPoint{0,0} : warp(xy(),xy()));
    }
    bool caught = false;
    try { (void) triangle_point_containment_counts({}, {-1000000001,0}); }
    catch (const std::invalid_argument&) { caught = true; }
    assert(caught);

    Points wide(4200000, {1000000000,1000000000});
    std::fill(wide.begin(), wide.begin() + wide.size()/2, IntPoint{-1000000000,-1000000000});
    const auto got = triangle_point_containment_counts(wide,{0,0});
    assert(got.interior == 0 && got.boundary == 9260995590000000000ULL);
    assert(got.outside == 3086995590001400000ULL);
}
