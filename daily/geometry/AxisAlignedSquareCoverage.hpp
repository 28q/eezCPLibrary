#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/AxisAlignedSquareCoverage.hpp
// https://28q.github.io/eezCPLibrary/daily/geometry/AxisAlignedSquareCoverage.hpp.html
#include "../data-structure/LazySegmentTree.hpp"
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {

class AxisAlignedSquareCoverage {
public:
    using I=std::int64_t;
    using U=std::uint64_t;
    struct Point { I x,y; };
    struct Square { I x,y; U side; std::size_t count; };

private:
    struct Entry { I x; std::size_t y; };
    std::vector<Entry> by_x_;
    std::vector<I> ys_;

    static U gap(I hi,I lo) { return U(hi)-U(lo); } // hi >= lo
    Square scan(U side,std::size_t cutoff) const {
        if (by_x_.empty()) return {0,0,side,0};
        std::vector<std::size_t> low(ys_.size());
        for (std::size_t i=0,l=0;i<ys_.size();++i) {
            while (gap(ys_[i],ys_[l])>side) ++l;
            low[i]=l;
        }
        struct Candidate { I count; std::size_t id; };
        std::vector<Candidate> initial(ys_.size());
        for (std::size_t i=0;i<ys_.size();++i) initial[i]={0,i};
        auto op=[](Candidate a,Candidate b) {
            if (a.count!=b.count) return a.count>b.count?a:b;
            return a.id<b.id?a:b;
        };
        auto add=[](I delta,Candidate a) { return Candidate{a.count+delta,a.id}; };
        auto compose=[](I a,I b) { return a+b; };
        const Candidate identity{std::numeric_limits<I>::min(),ys_.size()};
        auto tree=make_lazy_segment_tree<I>(std::move(initial),identity,op,add,compose);

        Square best{by_x_.front().x,ys_.front(),side,0};
        auto update=[&](std::size_t index,I weight) {
            const auto y=by_x_[index].y;
            tree.apply(low[y],y+1,weight);
        };
        for (std::size_t l=0,r=0;r<by_x_.size();++r) {
            while (gap(by_x_[r].x,by_x_[l].x)>side) update(l++,-1);
            update(r,1);
            auto [cnt,j]=tree.all_fold();
            if (std::size_t(cnt)>best.count) {
                best={by_x_[l].x,ys_[j],side,std::size_t(cnt)};
                if (best.count>=cutoff) return best; // Feasibility only unless counting all.
            }
        }
        return best;
    }

public:
    explicit AxisAlignedSquareCoverage(std::span<const Point> points) {
        if (points.size()>U(std::numeric_limits<I>::max()))
            throw std::length_error("too many points for square coverage");
        ys_.reserve(points.size());
        by_x_.reserve(points.size());
        for (auto p:points) ys_.push_back(p.y);
        std::sort(ys_.begin(),ys_.end());
        ys_.erase(std::unique(ys_.begin(),ys_.end()),ys_.end());
        for (auto p:points) {
            auto j=std::lower_bound(ys_.begin(),ys_.end(),p.y)-ys_.begin();
            by_x_.push_back({p.x,std::size_t(j)});
        }
        std::sort(by_x_.begin(),by_x_.end(),[](Entry a,Entry b) { return a.x<b.x; });
    }
    Square max_covered(U side) const {
        return scan(side,std::numeric_limits<std::size_t>::max());
    }
    std::optional<Square> minimum_cover(std::size_t k) const {
        if (k>by_x_.size()) return std::nullopt;
        if (k<=1) return max_covered(0);
        U lo=0,hi=std::max(gap(by_x_.back().x,by_x_.front().x),gap(ys_.back(),ys_.front()));
        while (lo<hi) {
            const U mid=lo+(hi-lo)/2;
            if (scan(mid,k).count>=k) hi=mid;
            else lo=mid+1;
        }
        return max_covered(lo);
    }
};

} // namespace eez::daily
