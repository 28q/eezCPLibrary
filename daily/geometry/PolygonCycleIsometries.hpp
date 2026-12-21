#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/PolygonCycleIsometries.hpp
// https://28q.github.io/eezCPLibrary/daily/geometry/PolygonCycleIsometries.hpp.html
#include "../string/PrefixFunction.hpp"
#include "IntegerGeometry.hpp"
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {

struct PolygonCycleReflection {
    std::size_t vertex0_image;
    std::size_t axis_source,axis_image; // perpendicular bisector of these two vertices
};
struct PolygonCycleIsometries {
    std::vector<std::size_t> rotations;
    std::vector<PolygonCycleReflection> reflections;
};

// All plane isometries preserving the marked vertices of a simple polygon.
inline PolygonCycleIsometries polygon_cycle_isometries(std::span<const IntPoint> polygon) {
    using Id=std::size_t;
    using I=std::int64_t;
    using Signature=std::array<I,3>;
    const Id n=polygon.size();
    if (n<3) throw std::invalid_argument("polygon cycle isometries need at least three vertices");
    if (n>std::numeric_limits<Id>::max()/2) throw std::length_error("polygon cycle too large");
    for (const auto p:polygon)
        if (p.x < -1000000000LL || p.x > 1000000000LL ||
            p.y < -1000000000LL || p.y > 1000000000LL)
            throw std::invalid_argument("polygon cycle coordinate outside [-1e9,1e9]");
    std::vector<IntPoint> edges;
    edges.reserve(n);
    for (Id i=0;i<n;++i) {
        const auto a=polygon[i],b=polygon[(i+1)%n];
        if (a==b) throw std::invalid_argument("polygon cycle has a zero edge");
        edges.push_back({b.x-a.x,b.y-a.y});
    }
    std::vector<Signature> forward;
    forward.reserve(n);
    for (Id i=0;i<n;++i) {
        const auto a=edges[i],b=edges[(i+1)%n];
        forward.push_back({a.x*a.x+a.y*a.y,a.x*b.x+a.y*b.y,a.x*b.y-a.y*b.x});
    }

    struct CycleView {
        const std::vector<Signature>& sig;
        std::size_t size() const {return 2*sig.size()-1;}
        const Signature& operator[](Id i) const {return sig[i%sig.size()];}
    };
    PolygonCycleIsometries out;
    out.rotations=kmp_occurrences(CycleView{forward},forward);
    // Reverse the vertex cycle and mirror it. The two reversals of the
    // determinant sign cancel; the length still belongs to the first edge.
    std::vector<Signature> mirrored;
    mirrored.reserve(n);
    for (Id i=0;i<n;++i) {
        const Id j=n-1-i,k=j ? j-1 : n-1;
        mirrored.push_back({forward[j][0],forward[k][1],forward[k][2]});
    }
    for (const auto k:kmp_occurrences(CycleView{mirrored},forward)) {
        const Id image=k ? n-k : 0;
        out.reflections.push_back(image ? PolygonCycleReflection{image,0,image}
                                        : PolygonCycleReflection{0,1,n-1});
    }
    const auto first=out.reflections.begin()+
        (!out.reflections.empty() && out.reflections.front().vertex0_image==0);
    std::reverse(first,out.reflections.end());
    return out;
}

} // namespace eez::daily
