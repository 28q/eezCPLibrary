#include "../daily/geometry/MaximumAreaQuadrilateral.hpp"
#include "../daily/geometry/ConvexHull.hpp"
#include <cassert>
#include <random>

using namespace eez::daily;
using Points = std::vector<IntPoint>;
using Quad = std::array<std::size_t,4>;

static std::int64_t area(const Points& p,const Quad& q) {
    std::int64_t pos=0, neg=0;
    for (unsigned i=0; i<4; ++i) {
        const auto a = p[q[i]], b = p[q[(i+1)%4]];
        pos += a.x*b.y;
        neg += b.x*a.y;
    }
    return pos-neg;
}

static bool simple(const Points& p,const Quad& q) {
    for (unsigned i=0; i<4; ++i)
        for (unsigned j=i+1; j<4; ++j)
            if (p[q[i]] == p[q[j]]) return false;
    return segment_relation(p[q[0]],p[q[1]],p[q[2]],p[q[3]]) == SegmentRelation::disjoint
        && segment_relation(p[q[1]],p[q[2]],p[q[3]],p[q[0]]) == SegmentRelation::disjoint;
}

static std::int64_t brute(const Points& p) {
    const auto n=p.size();
    std::int64_t best=0;
    for (std::size_t i=0; i<n; ++i)
        for (std::size_t j=i+1; j<n; ++j)
            for (std::size_t k=j+1; k<n; ++k)
                for (std::size_t l=k+1; l<n; ++l) {
                    Quad q{i,j,k,l};
                    do {
                        if (simple(p,q)) best=std::max(best,area(p,q));
                    } while (std::next_permutation(q.begin()+1,q.end()));
                }
    return best;
}

static void verify(const Points& p, bool convex=false) {
    const auto best=brute(p);
    const auto got=convex ? maximum_area_convex_quadrilateral(p) : maximum_area_quadrilateral(p);
    assert(got.has_value() == (best != 0));
    if (!got) return;
    for (const auto i : got->indices) assert(i < p.size());
    assert(simple(p,got->indices));
    assert(got->area_twice == best && area(p,got->indices) == best);
}

int main() {
    const Points sample{ {0,0}, {0,4}, {4,0}, {4,4}, {2,3} };
    assert(maximum_area_quadrilateral(sample)->area_twice == 32);
    verify({ {0,0}, {6,0}, {0,6}, {1,1} }); // only concave quadrilaterals
    verify({ {0,0}, {1,0}, {2,0}, {0,1} }); // straight turn permitted
    verify({ {0,0}, {1,0}, {2,0}, {3,0}, {3,0} });
    const Points wide{ {-1000000000,-1000000000}, {1000000000,-1000000000},
                       {1000000000,1000000000}, {-1000000000,1000000000} };
    verify(wide);
    verify(wide,true);
    assert(maximum_area_convex_quadrilateral(wide)->area_twice == 8000000000000000000LL);
    bool threw=false;
    try { (void)maximum_area_quadrilateral(Points{ {1000000001,0} }); }
    catch (const std::invalid_argument&) { threw=true; }
    assert(threw);
    for (unsigned mask=0; mask<(1U<<9); ++mask) {
        Points p;
        for (int i=0; i<9; ++i) if ((mask>>i)&1) p.push_back({i/3,i%3});
        verify(p);
        verify(convex_hull(p),true);
    }

    std::mt19937 rng(52340);
    for (int t=0; t<8200; ++t) {
        Points p(rng()%14);
        const int s=t%4==0 ? 250000000 : 1;
        for (auto& z : p) z={std::int64_t(int(rng()%9)-4)*s,std::int64_t(int(rng()%9)-4)*s};
        verify(p);
        auto hull=convex_hull(p);
        if (!hull.empty()) std::rotate(hull.begin(),hull.begin()+rng()%hull.size(),hull.end());
        if (t%2) std::reverse(hull.begin(),hull.end());
        verify(hull,true);
    }
    for (int t=4; t<70; ++t) {
        Points parabola;
        for (int i=0; i<t; ++i) parabola.push_back({i,i*i});
        const auto a=maximum_area_quadrilateral(parabola), b=maximum_area_convex_quadrilateral(parabola);
        assert(a && b && a->area_twice == b->area_twice);
    }
    Points stress;
    for (int i=0; i<1800; ++i) stress.push_back({i,i*i});
    const auto a=maximum_area_convex_quadrilateral(stress);
    assert(a && simple(stress,a->indices) && area(stress,a->indices) == a->area_twice);
}
