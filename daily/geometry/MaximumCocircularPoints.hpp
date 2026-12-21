#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/MaximumCocircularPoints.hpp
// https://28q.github.io/eezCPLibrary/daily/geometry/MaximumCocircularPoints.hpp.html
#include "IntegerGeometry.hpp"
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <numeric>
#include <optional>
#include <span>
#include <stdexcept>
#include <tuple>
#include <utility>
#include <vector>

namespace eez::daily {

struct CocircularWitness {
    std::size_t first,second;
    std::int64_t offset_numerator,offset_denominator;
};
struct MaximumCocircularPoints {
    std::vector<std::size_t> indices;
    std::optional<CocircularWitness> circle;
};

inline MaximumCocircularPoints maximum_cocircular_points(std::span<const IntPoint> points) {
    using Id=std::size_t;
    using I=std::int64_t;
    using Fraction=std::pair<I,I>;
    constexpr I bound=1000000000;
    for (const auto p:points)
        if (p.x < -bound || p.x > bound || p.y < -bound || p.y > bound)
            throw std::invalid_argument("maximum cocircular points coordinate outside [-1e9,1e9]");
    const Id n=points.size();
    if (!n) return {};
    std::vector<Id> order(n);
    std::iota(order.begin(),order.end(),Id(0));
    std::sort(order.begin(),order.end(),[&](Id a,Id b) {
        return points[a]!=points[b] ? points[a]<points[b] : a<b;
    });
    std::vector<Id> first{0};
    for (Id i=1;i<n;++i) if (points[order[i]]!=points[order[i-1]]) first.push_back(i);
    first.push_back(n);
    const auto u=first.size()-1;
    if (u==1) return {std::move(order),CocircularWitness{0,0,0,1}};
    const auto point=[&](Id i) {return points[order[first[i]]];};
    const auto multiplicity=[&](Id i) {return first[i+1]-first[i];};

    // The center is a + (v + t * rot90(v)) / 2, with v=b-a.
    const auto offset=[](IntPoint a,IntPoint b,IntPoint c)->std::optional<Fraction> {
        const auto den=cross(a,b,c);
        if (!den) return std::nullopt;
        const auto num=(c.x-a.x)*(c.x-b.x)+(c.y-a.y)*(c.y-b.y);
        auto g=std::gcd(num,den);
        if (den<0) g=-g;
        return Fraction{num/g,den/g};
    };
    Id ai=0,bi=1,best=0;
    Fraction fraction{0,1};
    std::vector<std::tuple<I,I,Id>> shifts;
    shifts.reserve(u-2);
    for (Id i=0;i<u;++i) for (Id j=i+1;j<u;++j) {
        const Id seed=multiplicity(i)+multiplicity(j);
        if (seed>best) { best=seed; ai=i; bi=j; fraction={0,1}; }
        shifts.clear();
        // Every circle is found from its first two distinct coordinate groups.
        for (Id k=j+1;k<u;++k)
            if (const auto t=offset(point(i),point(j),point(k)))
                shifts.emplace_back(t->first,t->second,multiplicity(k));
        std::sort(shifts.begin(),shifts.end());
        for (Id k=0;k<shifts.size();) {
            const auto [num,den,weight]=shifts[k++];
            Id count=seed+weight;
            while (k<shifts.size() && std::get<0>(shifts[k])==num && std::get<1>(shifts[k])==den)
                count+=std::get<2>(shifts[k++]);
            if (count>best) {best=count;ai=i;bi=j;fraction={num,den};}
        }
    }

    const auto a=point(ai),b=point(bi);
    MaximumCocircularPoints out;
    out.circle=CocircularWitness{order[first[ai]],order[first[bi]],fraction.first,fraction.second};
    out.indices.reserve(best);
    for (Id i=0;i<n;++i)
        if (points[i]==a || points[i]==b || offset(a,b,points[i])==fraction)
            out.indices.push_back(i);
    return out;
}

} // namespace eez::daily
