#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/MinimumCostPolygonTriangulation.hpp
// https://28q.github.io/eezCPLibrary/daily/geometry/MinimumCostPolygonTriangulation.hpp.html
#include "PolygonSimplicity.hpp"
#include "SimplePolygon.hpp"
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

struct MinimumCostPolygonTriangulation {
    std::int64_t cost;
    std::vector<std::array<std::size_t,3>> triangles;
    std::vector<std::pair<std::size_t,std::size_t>> diagonals;
};

// cost(i,j) gives the cost of a valid interior diagonal, or nullopt to forbid it.
template<class Cost>
std::optional<MinimumCostPolygonTriangulation>
minimum_cost_polygon_triangulation(std::span<const IntPoint> p,Cost cost) {
    using Id=std::size_t;
    using I=std::int64_t;
    constexpr I inf=std::numeric_limits<I>::max(),limit=1000000000000LL;
    const Id n=p.size();
    if (n>9000000) throw std::length_error("weighted polygon triangulation length limit");
    for (const auto a:p) {
        constexpr I bound=500000000;
        if (a.x < -bound || a.x > bound || a.y < -bound || a.y > bound)
            throw std::invalid_argument("weighted polygon triangulation coordinate outside [-5e8,5e8]");
    }
    if (polygon_simplicity(p).kind!=PolygonSimplicityKind::simple)
        throw std::invalid_argument("weighted polygon triangulation needs a simple polygon");
    const Id corner=static_cast<Id>(std::min_element(p.begin(),p.end())-p.begin());
    const bool ccw=cross(p[corner ? corner-1 : n-1],p[corner],p[(corner+1)%n])>0;

    std::vector<IntPoint> scaled;
    scaled.reserve(n);
    for (const auto a:p) scaled.push_back({2*a.x,2*a.y});
    const auto valid=[&](Id i,Id j) {
        for (Id k=0;k<n;++k) {
            const Id l=(k+1)%n;
            const auto x=segment_relation(p[i],p[j],p[k],p[l]);
            if (x==SegmentRelation::disjoint) continue;
            if (x==SegmentRelation::touch && (i==k || i==l || j==k || j==l)) continue;
            return false;
        }
        return polygon_location(scaled,{p[i].x+p[j].x,p[i].y+p[j].y})==PolygonLocation::inside;
    };

    std::vector<I> weights,dp;
    std::vector<std::uint32_t> split;
    if (n>dp.max_size()/n || n>split.max_size()/n)
        throw std::length_error("weighted polygon triangulation table too large");
    const auto id=[&](Id i,Id j) {return i*n+j;};
    weights.resize(n*n,inf);
    dp.resize(n*n,inf);
    split.resize(n*n);
    for (Id i=0;i<n;++i) for (Id j=i+1;j<n;++j) {
        if (j==i+1 || (i==0 && j==n-1)) weights[id(i,j)]=0;
        else if (valid(i,j)) {
            const std::optional<I> w=cost(i,j);
            if (!w) continue;
            if (*w < -limit || *w > limit)
                throw std::invalid_argument("weighted polygon triangulation cost outside [-1e12,1e12]");
            weights[id(i,j)]=*w;
        }
    }
    for (Id i=0;i+1<n;++i) dp[id(i,i+1)]=0;
    for (Id len=2;len<n;++len) for (Id l=0;l+len<n;++l) {
        const Id r=l+len,at=id(l,r);
        if (weights[at]==inf) continue;
        for (Id k=l+1;k<r;++k) {
            const I a=dp[id(l,k)],b=dp[id(k,r)];
            if (a==inf || b==inf) continue;
            const auto z=cross(p[l],p[k],p[r]);
            if (ccw ? z<=0 : z>=0) continue;
            const I v=a+b+weights[at];
            if (v<dp[at]) {
                dp[at]=v;
                split[at]=static_cast<std::uint32_t>(k);
            }
        }
    }
    if (dp[id(0,n-1)]==inf) return std::nullopt;
    MinimumCostPolygonTriangulation out{dp[id(0,n-1)],{},{}};
    std::vector<std::pair<Id,Id>> stack{ {0,n-1} };
    while (!stack.empty()) {
        const auto [l,r]=stack.back();
        stack.pop_back();
        if (r==l+1) continue;
        const Id k=split[id(l,r)];
        if (!(l==0 && r==n-1)) out.diagonals.emplace_back(l,r);
        out.triangles.push_back(ccw ? std::array{l,k,r} : std::array{l,r,k});
        stack.emplace_back(l,k);
        stack.emplace_back(k,r);
    }
    return out;
}

} // namespace eez::daily
