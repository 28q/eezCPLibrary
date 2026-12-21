#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/PolygonSimplicity.hpp
// https://28q.github.io/eezCPLibrary/daily/geometry/PolygonSimplicity.hpp.html
#include "IntegerGeometry.hpp"
#include <cstddef>
#include <span>

namespace eez::daily {

enum class PolygonSimplicityKind { simple, too_few_vertices, zero_edge, edge_conflict };
struct PolygonSimplicityResult {
    PolygonSimplicityKind kind;
    std::size_t first=0, second=0;
};

// No repeated closing vertex. Edge i runs from i to (i+1) mod N.
inline PolygonSimplicityResult polygon_simplicity(std::span<const IntPoint> p) {
    using K=PolygonSimplicityKind;
    const auto n=p.size();
    if(n<3)return {K::too_few_vertices};
    for(std::size_t i=0;i<n;++i)
        if(p[i]==p[(i+1)%n])return {K::zero_edge,i,i};
    for(std::size_t i=0;i<n;++i)for(std::size_t j=i+1;j<n;++j){
        const bool adjacent=j==i+1 || (i==0 && j==n-1);
        const auto hit=segment_relation(p[i],p[(i+1)%n],p[j],p[(j+1)%n]);
        if (adjacent ? hit!=SegmentRelation::touch : hit!=SegmentRelation::disjoint)
            return {K::edge_conflict,i,j};
    }
    return {K::simple};
}

} // namespace eez::daily
