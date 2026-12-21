#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/OfflineRaySegmentHits.hpp
// https://28q.github.io/eezCPLibrary/daily/geometry/OfflineRaySegmentHits.hpp.html
#include "IntegerGeometry.hpp"
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <map>
#include <numeric>
#include <optional>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

struct RayHitSegment { IntPoint a,b; };
struct FirstRaySegmentHit { std::size_t segment; std::uint64_t numerator,denominator; };

namespace ray_hits_detail {
using I=std::int64_t;
using U=std::uint64_t;
using Z=std::size_t;
inline I turn(IntPoint a,IntPoint b) { return a.x*b.y-a.y*b.x; }
inline bool half(IntPoint p) { return p.y<0 || (!p.y && p.x<0); }
struct Angle {
    bool operator()(IntPoint a,IntPoint b) const {
        if (half(a)!=half(b)) return half(a)<half(b);
        return turn(a,b)>0;
    }
};
inline std::pair<U,U> product(U a,U b) {
    constexpr U mask=(U{1}<<32)-1;
    const U x=a&mask,y=a>>32,u=b&mask,v=b>>32;
    const U low=x*u,middle=y*u+(low>>32),tail=x*v+(middle&mask);
    return {y*v+(middle>>32)+(tail>>32),(tail<<32)|(low&mask)};
}
inline bool closer(FirstRaySegmentHit a,FirstRaySegmentHit b) {
    const auto x=product(a.numerator,b.denominator),y=product(b.numerator,a.denominator);
    return x!=y?x<y:a.segment<b.segment;
}
} // namespace ray_hits_detail

inline std::vector<std::optional<FirstRaySegmentHit>> offline_ray_segment_hits(
    IntPoint origin,std::span<const RayHitSegment> segments,std::span<const IntPoint> directions) {
    using namespace ray_hits_detail;
    const auto q=directions.size();
    auto check=[](IntPoint p,I bound) {
        if (p.x < -bound || p.x > bound || p.y < -bound || p.y > bound)
            throw std::out_of_range("ray shooting coordinate out of range");
    };
    auto delta=[](IntPoint a,IntPoint b){return IntPoint{b.x-a.x,b.y-a.y};};
    check(origin,1000000000);
    for (auto d:directions) {
        check(d,2000000000);
        if (d==IntPoint{}) throw std::invalid_argument("zero ray direction");
    }
    struct Arc { IntPoint first,last,edge; U num; Z id; };
    struct Collinear { IntPoint point; I squared; Z id; };
    std::vector<Arc> arcs;
    std::map<IntPoint,Collinear,Angle> special;
    constexpr auto none=std::numeric_limits<Z>::max();
    Z zero=none;
    for (Z i=0;i<segments.size();++i) {
        const auto s=segments[i];
        check(s.a,1000000000); check(s.b,1000000000);
        auto a=delta(origin,s.a),b=delta(origin,s.b);
        auto w=turn(a,b);
        if (!w) {
            if (on_segment(a,b,{})) {zero=std::min(zero,i);continue;}
            auto norm=[](IntPoint p){return p.x*p.x+p.y*p.y;};
            if (norm(b)<norm(a)) a=b;
            const auto d=norm(a);
            auto [it,inserted]=special.try_emplace(a,Collinear{a,d,i});
            if (!inserted && d<it->second.squared) it->second={a,d,i};
        } else {
            if (w<0) {std::swap(a,b);w=-w;}
            arcs.push_back({a,b,delta(a,b),U(w),i});
        }
    }
    std::vector<std::optional<FirstRaySegmentHit>> result(q);
    if (!q) return result;
    if (zero!=none) {
        std::fill(result.begin(),result.end(),FirstRaySegmentHit{zero,0,1});
        return result;
    }

    Angle angle;
    std::vector<Z> order(q),tree;
    std::iota(order.begin(),order.end(),Z{0});
    std::sort(order.begin(),order.end(),[&](Z a,Z b){return angle(directions[a],directions[b]);});
    const Z split=std::partition_point(order.begin(),order.end(),
        [&](Z i){return !half(directions[i]);})-order.begin();
    if (q>tree.max_size()/4) throw std::length_error("too many ray queries");
    tree.assign(4*q,none);
    auto hit=[&](Z arc,Z i) {
        const auto& a=arcs[arc];
        return FirstRaySegmentHit{a.id,a.num,U(turn(directions[order[i]],a.edge))};
    };
    auto insert=[&](auto&& self,Z v,Z l,Z r,Z id)->void {
        auto& old=tree[v];
        if (old==none) {old=id;return;}
        const auto m=l+(r-l)/2;
        const bool left=closer(hit(id,l),hit(old,l)),center=closer(hit(id,m),hit(old,m));
        if (center) std::swap(old,id);
        if (r-l<=1) return;
        if (left!=center) self(self,2*v,l,m,id);
        else self(self,2*v+1,m,r,id);
    };
    auto cover=[&](auto&& self,Z v,Z l,Z r,Z a,Z b,Z id)->void {
        if (r<=a || b<=l) return;
        if (a<=l && r<=b) {insert(insert,v,l,r,id);return;}
        const auto m=l+(r-l)/2;
        self(self,2*v,l,m,a,b,id); self(self,2*v+1,m,r,a,b,id);
    };
    auto add_interval=[&](Z l,Z r,Z id) {
        const auto b=std::min(split,r),a=std::max(split,l);
        if (l<b) cover(cover,1,0,q,l,b,id);
        if (a<r) cover(cover,1,0,q,a,r,id);
    };
    for (Z j=0;j<arcs.size();++j) {
        const auto [a,b,d,num,id]=arcs[j];
        const Z l=std::lower_bound(order.begin(),order.end(),a,
            [&](Z i,IntPoint p){return angle(directions[i],p);})-order.begin();
        const Z r=std::upper_bound(order.begin(),order.end(),b,
            [&](IntPoint p,Z i){return angle(p,directions[i]);})-order.begin();
        if (angle(b,a)) {add_interval(l,q,j);add_interval(0,r,j);}
        else add_interval(l,r,j);
    }
    auto magnitude=[](I x){return U(x<0?-x:x);};
    for (Z i=0;i<q;++i) {
        auto& out=result[order[i]];
        for (Z l=0,r=q,v=1;;) {
            if (tree[v]!=none) {
                const auto answer=hit(tree[v],i);
                if (!out || closer(answer,*out)) out=answer;
            }
            if (r-l==1) break;
            const auto m=l+(r-l)/2;
            if (i<m) {v*=2;r=m;}
            else {v=v*2+1;l=m;}
        }
        const auto d=directions[order[i]];
        if (const auto it=special.find(d);it!=special.end()) {
            const auto c=it->second;
            const FirstRaySegmentHit answer{c.id,
                magnitude(d.x?c.point.x:c.point.y),magnitude(d.x?d.x:d.y)};
            if (!out || closer(answer,*out)) out=answer;
        }
        if (out) {
            const auto g=std::gcd(out->numerator,out->denominator);
            out->numerator/=g; out->denominator/=g;
        }
    }
    return result;
}

} // namespace eez::daily
