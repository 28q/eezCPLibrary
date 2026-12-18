#include "../daily/geometry/TriangleAngleProfile.hpp"
#include <array>
#include <cassert>
#include <random>
#include <set>
#include <vector>
using namespace eez::daily;
using U = std::uint64_t;

TriangleAngleProfile oracle(std::span<const IntPoint> p) {
    TriangleAngleProfile a;
    auto dist = [](IntPoint x, IntPoint y) -> U {
        auto dx = x.x-y.x, dy = x.y-y.y;
        return U(dx*dx) + U(dy*dy);
    };
    for (std::size_t i = 0; i < p.size(); ++i)
        for (std::size_t j = i+1; j < p.size(); ++j)
            for (std::size_t k = j+1; k < p.size(); ++k) {
                const auto x = p[j].x-p[i].x, y = p[j].y-p[i].y;
                const auto u = p[k].x-p[i].x, v = p[k].y-p[i].y;
                if (x*v == y*u) { ++a.degenerate; continue; }
                std::array<U,3> d{dist(p[i],p[j]), dist(p[i],p[k]), dist(p[j],p[k])};
                std::sort(d.begin(),d.end());
                if (d[0]+d[1] == d[2]) ++a.right;
                else if (d[0]+d[1] < d[2]) ++a.obtuse;
                else ++a.acute;
            }
    return a;
}
void match(const TriangleAngleProfile& a, const TriangleAngleProfile& b) {
    assert(a.acute == b.acute && a.right == b.right && a.obtuse == b.obtuse && a.degenerate == b.degenerate);
}
int main() {
    const IntPoint sample1[] = {{1,3},{2,2},{3,2},{4,1},{4,3}};
    const IntPoint sample2[] = {{2,0},{1,1},{3,1},{1,2},{5,2},{0,3},{4,3},{2,4},{4,4}};
    match(triangle_angle_profile(sample1), {1,2,7,0});
    match(triangle_angle_profile(sample2), {27,14,43,0});
    const IntPoint extremes[] = {{-1000000000,-1000000000},{1000000000,-1000000000},
        {1000000000,1000000000},{-1000000000,1000000000},{0,0},{-1,0},{0,-1},{1,1}};
    match(triangle_angle_profile(extremes), oracle(extremes));
    for (unsigned mask=0; mask < (1U << 9); ++mask) {
        std::vector<IntPoint> p;
        for (int i=0;i<9;++i) if ((mask >> i)&1U) p.push_back({i%3-1,i/3-1});
        match(triangle_angle_profile(p),oracle(p));
    }
    std::mt19937 rng(1894);
    for (int t=0;t<6000;++t) {
        std::set<IntPoint> grid;
        const auto n = rng()%25U;
        while (grid.size() < n) grid.insert({int(rng()%11)-5,int(rng()%11)-5});
        std::vector<IntPoint> p(grid.begin(),grid.end());
        std::shuffle(p.begin(),p.end(),rng);
        match(triangle_angle_profile(p),oracle(p));
    }
    std::vector<IntPoint> line;
    for (int i = 0; i < 2000; ++i) line.push_back({i,-i});
    match(triangle_angle_profile(line),{0,0,0,U(2000)*1999*1998/6});
    const IntPoint malformed[] = {{0,0},{0,0}};
    try {
        triangle_angle_profile(malformed);
        assert(false);
    } catch (const std::invalid_argument&) {}
}
