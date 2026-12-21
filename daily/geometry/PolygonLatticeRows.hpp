#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/PolygonLatticeRows.hpp
// https://28q.github.io/eezCPLibrary/daily/geometry/PolygonLatticeRows.hpp.html
#include "../math/RationalCompare.hpp"
#include "IntegerGeometry.hpp"
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <set>
#include <span>
#include <stdexcept>
#include <tuple>
#include <utility>
#include <vector>

namespace eez::daily {

struct PolygonLatticeRow {
    std::vector<std::pair<std::int64_t,std::int64_t>> intervals; // inclusive
    std::uint64_t count=0;
};

// Simple rings with pairwise disjoint boundaries; filled by the even-odd rule.
inline std::vector<PolygonLatticeRow>
polygon_lattice_rows(std::span<const std::vector<IntPoint>> rings,
                     std::span<const std::int64_t> heights) {
    using I=std::int64_t;
    using Id=std::size_t;
    struct Edge { IntPoint low,high; };
    struct Event { I y; Id edge; bool enter; };
    std::vector<Edge> edges;
    std::vector<Event> events;
    std::vector<std::tuple<I,I,I>> horizontal; // y, left, right; also singleton vertices
    for (const auto& ring:rings) {
        if (ring.size()<3) throw std::invalid_argument("polygon lattice rows need nondegenerate rings");
        for (const auto p:ring)
            if (p.x < -1000000000LL || p.x > 1000000000LL ||
                p.y < -1000000000LL || p.y > 1000000000LL)
                throw std::invalid_argument("polygon lattice rows coordinate outside [-1e9,1e9]");
        for (Id i=0,j=ring.size()-1;i<ring.size();j=i++) {
            auto a=ring[j],b=ring[i];
            if (a==b) throw std::invalid_argument("polygon lattice rows zero edge");
            horizontal.emplace_back(b.y,b.x,b.x);
            if (a.y==b.y) horizontal.emplace_back(a.y,std::min(a.x,b.x),std::max(a.x,b.x));
            else {
                if (a.y>b.y) std::swap(a,b);
                const Id e=edges.size();
                edges.push_back({a,b});
                events.push_back({a.y,e,true});
                events.push_back({b.y,e,false});
            }
        }
    }
    std::sort(horizontal.begin(),horizontal.end());
    std::sort(events.begin(),events.end(),[](Event a,Event b){return a.y<b.y;});
    std::vector<std::pair<I,Id>> queries;
    queries.reserve(heights.size());
    for (Id i=0;i<heights.size();++i) queries.emplace_back(heights[i],i);
    std::sort(queries.begin(),queries.end());

    I sweep=0;
    const auto at=[&](Id i) {
        const auto [a,b]=edges[i];
        return std::pair{a.x*(b.y-sweep)+b.x*(sweep-a.y),b.y-a.y};
    };
    auto less=[&](Id i,Id j) {
        if (i==j) return false;
        const auto a=at(i),b=at(j);
        const int c=rational_compare(a.first,a.second,b.first,b.second);
        if (c) return c<0;
        const auto x=edges[i],y=edges[j];
        const int slope=rational_compare(x.high.x-x.low.x,a.second,y.high.x-y.low.x,b.second);
        return slope ? slope<0 : i<j;
    };
    std::set<Id,decltype(less)> active(less);
    std::vector<decltype(active)::iterator> where(edges.size(),active.end());
    std::vector<PolygonLatticeRow> out(heights.size());
    std::vector<std::pair<I,I>> inside;
    Id event=0,wall=0,last=heights.size();
    for (const auto& [y,id]:queries) {
        if (last!=heights.size() && heights[last]==y) {
            out[id]=out[last];
            continue;
        }
        last=id;
        while (event<events.size() && events[event].y<=y) {
            const auto row=events[event].y;
            Id stop=event;
            while (stop<events.size() && events[stop].y==row) {
                const auto e=events[stop++];
                if (!e.enter) active.erase(where[e.edge]);
            }
            // Nonintersecting surviving edges keep their relative order.
            sweep=row;
            for (;event<stop;++event)
                if (events[event].enter) where[events[event].edge]=active.insert(events[event].edge).first;
        }
        sweep=y;
        if (active.size()%2) throw std::invalid_argument("invalid polygon lattice row crossings");
        inside.clear();
        for (auto it=active.begin();it!=active.end();) {
            const auto [ln,ld]=at(*it++);
            const auto [rn,rd]=at(*it++);
            const I l=ln/ld+(ln%ld>0),r=rn/rd-(rn%rd<0);
            if (l<=r) inside.emplace_back(l,r);
        }

        while (wall<horizontal.size() && std::get<0>(horizontal[wall])<y) ++wall;
        auto& result=out[id];
        const auto append=[&](I a,I b) {
            auto& v=result.intervals;
            if (v.empty() || a>v.back().second+1) v.emplace_back(a,b);
            else v.back().second=std::max(v.back().second,b);
        };
        for (Id i=0;i<inside.size() ||
                    (wall<horizontal.size() && std::get<0>(horizontal[wall])==y);) {
            const bool have_wall=wall<horizontal.size() && std::get<0>(horizontal[wall])==y;
            if (!have_wall || (i<inside.size() && inside[i].first<=std::get<1>(horizontal[wall]))) {
                append(inside[i].first,inside[i].second);
                ++i;
            } else {
                const auto [row,a,b]=horizontal[wall++];
                (void)row;
                append(a,b);
            }
        }
        for (const auto& [a,b]:result.intervals) result.count+=static_cast<std::uint64_t>(b-a+1);
    }
    return out;
}

} // namespace eez::daily
