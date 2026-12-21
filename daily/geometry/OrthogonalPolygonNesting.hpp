#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/OrthogonalPolygonNesting.hpp
// https://28q.github.io/eezCPLibrary/daily/geometry/OrthogonalPolygonNesting.hpp.html
#include "IntegerGeometry.hpp"
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {

struct OrthogonalNestingRing {
    std::optional<std::size_t> parent;
    std::size_t depth = 0;
    std::uint64_t area_twice = 0, exclusive_area_twice = 0;
};
struct OrthogonalPolygonNesting {
    std::vector<OrthogonalNestingRing> rings;
    std::uint64_t odd_even_area_twice = 0;
};

// Rings are simple orthogonal polygons with pairwise disjoint boundaries.
inline OrthogonalPolygonNesting
orthogonal_polygon_nesting(std::span<const std::vector<IntPoint>> rings) {
    using S = std::int64_t;
    using U = std::uint64_t;
    using Id = std::size_t;
    struct Edge { S x, lo, hi; Id ring; bool east_inside; };
    struct Probe { S x, y_twice; Id ring; };
    std::vector<Edge> edges;
    std::vector<Probe> probes;
    std::vector<S> ys;
    OrthogonalPolygonNesting out;
    out.rings.resize(rings.size());
    for (Id id=0; id<rings.size(); ++id) {
        const auto& p = rings[id];
        if (p.size() < 4) throw std::invalid_argument("orthogonal polygon nesting: short ring");
        constexpr S b = 1000000000LL;
        for (const auto a : p)
            if (a.x < -b || a.x > b || a.y < -b || a.y > b)
                throw std::invalid_argument("orthogonal polygon nesting coordinate outside [-1e9,1e9]");
        U area = 0;
        for (Id i=0,j=p.size()-1; i<p.size(); j=i++) {
            const auto a = p[j], v = p[i];
            if ((a.x == v.x) == (a.y == v.y))
                throw std::invalid_argument("orthogonal polygon nesting: invalid axis-aligned edge");
            area += U(a.x*v.y-a.y*v.x);
        }
        if (!area) throw std::invalid_argument("orthogonal polygon nesting: zero area");
        // A simple ring in the coordinate box has doubled area at most 8e18.
        // Modular accumulation is exact even when intermediate shoelace prefixes overflow signed 64 bits.
        const bool ccw = area <= U(std::numeric_limits<S>::max());
        auto& entry = out.rings[id];
        entry.area_twice = entry.exclusive_area_twice = ccw ? area : U(0)-area;
        Probe probe{std::numeric_limits<S>::max(),0,id};
        for (Id i=0,j=p.size()-1; i<p.size(); j=i++) {
            const auto a=p[j], v=p[i];
            if (a.x != v.x) continue;
            const S lo=std::min(a.y,v.y), hi=std::max(a.y,v.y);
            edges.push_back({a.x,lo,hi,id,(v.y < a.y) == ccw});
            if (a.x < probe.x) probe={a.x,2*lo+1,id};
        }
        probes.push_back(probe);
        ys.push_back(probe.y_twice);
    }

    std::sort(edges.begin(),edges.end(),[](auto a, auto b) {return a.x < b.x;});
    std::sort(probes.begin(),probes.end(),[](auto a, auto b) {return a.x < b.x;});
    std::sort(ys.begin(),ys.end());
    ys.erase(std::unique(ys.begin(),ys.end()),ys.end());
    const auto lower = [&](S y) {return Id(std::lower_bound(ys.begin(),ys.end(),y)-ys.begin());};
    const Id base=ys.size();
    std::vector<Id> latest(2*base);
    Id at=0;
    for (const auto q : probes) {
        while (at<edges.size() && edges[at].x < q.x) {
            const auto e=edges[at++];
            Id l=base+lower(2*e.lo), r=base+lower(2*e.hi);
            for (;l<r;l/=2,r/=2) {
                if (l&1) latest[l++]=at;
                if (r&1) latest[--r]=at;
            }
        }
        Id hit=0;
        for (Id i=base+lower(q.y_twice); i; i/=2) hit=std::max(hit,latest[i]);
        if (!hit) continue;
        const auto e=edges[hit-1];
        auto& entry=out.rings[q.ring];
        const auto& left=out.rings[e.ring];
        entry.parent=e.east_inside ? std::optional<Id>(e.ring) : left.parent;
        if (entry.parent) entry.depth=out.rings[*entry.parent].depth+1;
    }

    for (const auto& ring : out.rings)
        if (ring.parent) out.rings[*ring.parent].exclusive_area_twice -= ring.area_twice;
    for (const auto& ring : out.rings)
        if (ring.depth % 2 == 0) out.odd_even_area_twice += ring.exclusive_area_twice;
    return out;
}

} // namespace eez::daily
