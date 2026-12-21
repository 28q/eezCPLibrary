#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/ConvexMinkowski.hpp
// https://28q.github.io/eezCPLibrary/daily/geometry/ConvexMinkowski.hpp.html
#include "IntegerGeometry.hpp"
#include <algorithm>
#include <cstddef>
#include <span>
#include <stdexcept>
#include <tuple>
#include <vector>

namespace eez::daily {

// Each operand is a point, segment, or strictly convex CCW polygon. Coordinates in ±5e8.
inline std::vector<IntPoint> convex_minkowski_sum(
    std::span<const IntPoint> a, std::span<const IntPoint> b) {
    if (a.empty() || b.empty()) return {};
    const auto xy_add = [](IntPoint p, IntPoint q) { return IntPoint{p.x+q.x,p.y+q.y}; };
    const auto start = [](std::span<const IntPoint> p) -> std::size_t {
        for (auto q : p)
            if (q.x < -500'000'000 || q.x > 500'000'000 ||
                q.y < -500'000'000 || q.y > 500'000'000)
                throw std::out_of_range("Minkowski coordinate");
        if (p.size() == 2 && p[0] == p[1]) throw std::invalid_argument("zero Minkowski segment");
        if (p.size() > 2) {
            for (std::size_t i = 0; i < p.size(); ++i)
                if (cross(p[i],p[(i+1)%p.size()],p[(i+2)%p.size()]) <= 0)
                    throw std::invalid_argument("Minkowski polygon must be strict CCW");
        }
        return std::min_element(p.begin(),p.end(),[](auto x,auto y) {
            return std::tie(x.y,x.x)<std::tie(y.y,y.x);
        }) - p.begin();
    };
    const auto ai=start(a), bi=start(b);
    const auto na=a.size()==1?0:a.size(), nb=b.size()==1?0:b.size();
    const auto edge = [](std::span<const IntPoint> p, std::size_t i) {
        auto q=p[i%p.size()], r=p[(i+1)%p.size()];
        return IntPoint{r.x-q.x,r.y-q.y};
    };
    const auto half = [](IntPoint v) { return v.y < 0 || (v.y == 0 && v.x < 0); };
    const auto turn = [&](IntPoint u,IntPoint v) {
        if (half(u)!=half(v)) return half(u)?-1:1;
        return orientation({},u,v);
    };
    std::vector<IntPoint> r{xy_add(a[ai],b[bi])};
    for (std::size_t i=0,j=0;i<na||j<nb;) {
        const auto u=i<na?edge(a,ai+i):IntPoint{};
        const auto v=j<nb?edge(b,bi+j):IntPoint{};
        const int t=i==na?-1:j==nb?1:turn(u,v);
        IntPoint d{};
        if (t>=0) {d=xy_add(d,u);++i;}
        if (t<=0) {d=xy_add(d,v);++j;}
        if (i<na || j<nb) r.push_back(xy_add(r.back(),d));
    }
    return r;
}

} // namespace eez::daily
