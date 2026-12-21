#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/ColoredNearestNeighbors.hpp
// https://28q.github.io/eezCPLibrary/daily/geometry/ColoredNearestNeighbors.hpp.html
#include "IntegerGeometry.hpp"
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <numeric>
#include <optional>
#include <span>
#include <stdexcept>
#include <tuple>
#include <utility>
#include <vector>

namespace eez::daily {

class ColoredNearestNeighbors {
public:
    using Color=std::int64_t;
    struct Site { IntPoint point; Color color; };
    struct Neighbor { std::size_t id; std::int64_t squared_distance; };
    struct Pair { std::size_t first,second; std::int64_t squared_distance; };

private:
    using Z=std::size_t;
    using I=std::int64_t;
    using Score=std::pair<I,Z>;
    struct Node {
        IntPoint lo,hi;
        Z min_id;
        bool uniform;
    };
    std::vector<Site> sites_;
    std::vector<Z> order_;
    std::vector<Node> boxes_;

    static void check(IntPoint p) {
        constexpr I bound=1000000000;
        if (p.x < -bound || p.x > bound || p.y < -bound || p.y > bound)
            throw std::out_of_range("colored nearest coordinate out of range");
    }
    static Z mid(Z l,Z r) { return l+(r-l)/2; }
    Score lower(Z m,IntPoint p) const {
        const auto b=boxes_[m];
        const IntPoint q{std::clamp(p.x,b.lo.x,b.hi.x),std::clamp(p.y,b.lo.y,b.hi.y)};
        return {squared_distance(p,q),b.min_id};
    }
    void build(Z l,Z r,bool y) {
        const auto m=mid(l,r);
        std::nth_element(order_.begin()+l,order_.begin()+m,order_.begin()+r,[&](Z a,Z b) {
            const auto x=y?sites_[a].point.y:sites_[a].point.x;
            const auto w=y?sites_[b].point.y:sites_[b].point.x;
            return std::pair{x,a}<std::pair{w,b};
        });
        const auto id=order_[m];
        const auto [p,c]=sites_[id];
        auto& node=boxes_[m];
        node={p,p,id,true};
        auto child=[&](Z a,Z b) {
            if (a==b) return;
            build(a,b,!y);
            const auto q=mid(a,b);
            const auto x=boxes_[q];
            node.lo={std::min(node.lo.x,x.lo.x),std::min(node.lo.y,x.lo.y)};
            node.hi={std::max(node.hi.x,x.hi.x),std::max(node.hi.y,x.hi.y)};
            node.min_id=std::min(node.min_id,x.min_id);
            node.uniform=node.uniform && x.uniform && c==sites_[order_[q]].color;
        };
        child(l,m); child(m+1,r);
    }
    void nearby(Z l,Z r,IntPoint p,Color excluded,std::optional<Score>& best) const {
        if (l==r) return;
        const auto m=mid(l,r),id=order_[m];
        const auto s=sites_[id];
        if ((boxes_[m].uniform && s.color==excluded) || (best && lower(m,p)>=*best)) return;
        if (s.color!=excluded) {
            const Score k{squared_distance(p,s.point),id};
            if (!best || k<*best) best=k;
        }
        if (l<m && m+1<r && lower(mid(m+1,r),p)<lower(mid(l,m),p)) {
            nearby(m+1,r,p,excluded,best); nearby(l,m,p,excluded,best);
        } else {
            nearby(l,m,p,excluded,best); nearby(m+1,r,p,excluded,best);
        }
    }

public:
    explicit ColoredNearestNeighbors(std::span<const Site> sites)
        : sites_(sites.begin(),sites.end()),order_(sites.size()),boxes_(sites.size()) {
        for (auto s:sites_) check(s.point);
        std::iota(order_.begin(),order_.end(),Z{0});
        if (!sites_.empty()) build(0,sites_.size(),false);
    }
    std::optional<Neighbor> nearest_other(IntPoint p,Color excluded) const {
        check(p);
        std::optional<Score> best;
        nearby(0,sites_.size(),p,excluded,best);
        if (!best) return std::nullopt;
        return Neighbor{best->second,best->first};
    }
    std::optional<Neighbor> nearest_other(Z id) const {
        const auto s=sites_.at(id);
        return nearest_other(s.point,s.color);
    }
    std::optional<Pair> closest_pair() const {
        std::optional<std::tuple<I,Z,Z>> best;
        for (Z i=0;i<sites_.size();++i) if (auto p=nearest_other(i)) {
            const auto k=std::tuple{p->squared_distance,std::min(i,p->id),std::max(i,p->id)};
            if (!best || k<*best) best=k;
            if (std::get<0>(*best)==0) break; // The first endpoint of a zero pair has been reached.
        }
        if (!best) return std::nullopt;
        const auto [d,i,j]=*best;
        return Pair{i,j,d};
    }
};

} // namespace eez::daily
