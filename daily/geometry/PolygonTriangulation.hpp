#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/PolygonTriangulation.hpp
// https://28q.github.io/eezCPLibrary/daily/geometry/PolygonTriangulation.hpp.html
#include "SimplePolygon.hpp"
#include <algorithm>
#include <array>
#include <cstddef>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {

// Simple polygon, cyclic vertices without repeated closing vertex.
inline std::vector<std::array<std::size_t,3>> triangulate_simple_polygon(
    std::span<const IntPoint> p) {
    using Index=std::size_t;
    const auto n=p.size();
    if (n<3) return {};
    const auto area=signed_area_twice(p);
    if (area==0) throw std::invalid_argument("zero triangulation area");

    std::vector<Index> next(n), prev(n), blockers(n);
    std::vector<bool> live(n,true), strict(n);
    for (Index i=0;i<n;++i) {
        auto j=(i+1)%n, k=i?i-1:n-1;
        if (p[i]==p[j]) throw std::invalid_argument("zero triangulation edge");
        if (area<0) std::swap(j,k);
        next[i]=j;prev[i]=k;
    }
    const auto inside=[&](Index ear, Index j) {
        const auto a=prev[ear], c=next[ear];
        return j!=a && j!=ear && j!=c &&
            cross(p[a],p[ear],p[j])>=0 && cross(p[ear],p[c],p[j])>=0 &&
            cross(p[c],p[a],p[j])>=0;
    };
    const auto update=[&](Index i) {
        strict[i]=cross(p[prev[i]],p[i],p[next[i]])>0;
        blockers[i]=0;
        if (strict[i])
            for (Index j=0;j<n;++j) if (live[j] && inside(i,j)) ++blockers[i];
    };
    for (Index i=0;i<n;++i) update(i);
    std::vector<std::array<Index,3>> out;
    out.reserve(n-2);
    while (out.size()<n-2) {
        Index ear=0;
        while (ear<n && (!live[ear] || !strict[ear] || blockers[ear])) ++ear;
        if (ear==n) throw std::invalid_argument("no triangulation ear");
        auto a=prev[ear], c=next[ear];
        out.push_back({a,ear,c});
        live[ear]=false;
        if (out.size()==n-2) break;
        next[a]=c;prev[c]=a;
        for (Index i=0;i<n;++i)
            if (live[i] && i!=a && i!=c && strict[i] && inside(i,ear)) --blockers[i];
        update(a);update(c);
    }
    return out;
}

} // namespace eez::daily
