#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/ManhattanDistancePairs.hpp
// https://28q.github.io/eezCPLibrary/daily/geometry/ManhattanDistancePairs.hpp.html
#include "../data-structure/FenwickTree.hpp"
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

class ManhattanDistancePairs {
public:
    using I=std::int64_t;
    using U=std::uint64_t;
    struct Point { I x,y; };
private:
    struct Entry { I x; std::size_t y; };
    std::vector<Entry> by_x_;
    std::vector<I> ys_;
    U total_=0,diameter_=0;

    static U gap(I hi,I lo) { return U(hi)-U(lo); }
    U scan(U radius,U cutoff) const {
        if (radius>=diameter_) return total_;
        std::vector<std::pair<std::size_t,std::size_t>> ranges(ys_.size());
        for (std::size_t i=0,l=0,r=0;i<ys_.size();++i) {
            while (gap(ys_[i],ys_[l])>radius) ++l;
            while (r<ys_.size() && (r<=i || gap(ys_[r],ys_[i])<=radius)) ++r;
            ranges[i]={l,r};
        }
        FenwickTree<I> active(ys_.size());
        U ans=0;
        for (std::size_t l=0,r=0;r<by_x_.size();++r) {
            while (gap(by_x_[r].x,by_x_[l].x)>radius) active.add(by_x_[l++].y,-1);
            const auto j=by_x_[r].y;
            const auto [lo,hi]=ranges[j];
            ans+=U(active.sum(lo,hi));
            if (ans>=cutoff) return ans;
            active.add(j,1);
        }
        return ans;
    }
public:
    explicit ManhattanDistancePairs(std::span<const Point> points) {
        static_assert(std::numeric_limits<std::size_t>::digits<=64);
        const U n=points.size();
        if (n>1) {
            const U a=n%2?n:n/2,b=n%2?(n-1)/2:n-1;
            if (a>std::numeric_limits<U>::max()/b)
                throw std::length_error("too many Manhattan distance pairs");
            total_=a*b;
        }
        ys_.reserve(points.size());
        by_x_.reserve(points.size());
        for (auto [x,y]:points) {
            constexpr I bound=(I{1}<<62)-1;
            if (x < -bound || x > bound || y < -bound || y > bound)
                throw std::out_of_range("Manhattan distance coordinate out of range");
            ys_.push_back(x-y);
        }
        if (points.empty()) return;
        std::sort(ys_.begin(),ys_.end());
        ys_.erase(std::unique(ys_.begin(),ys_.end()),ys_.end());
        for (auto [x,y]:points) {
            const auto j=std::lower_bound(ys_.begin(),ys_.end(),x-y)-ys_.begin();
            by_x_.push_back({x+y,std::size_t(j)});
        }
        std::sort(by_x_.begin(),by_x_.end(),[](Entry x,Entry y){return x.x<y.x;});
        diameter_=std::max(gap(by_x_.back().x,by_x_.front().x),gap(ys_.back(),ys_.front()));
    }
    U pairs() const { return total_; }
    U count_at_most(U radius) const { return scan(radius,total_); }

    std::optional<U> kth(U k) const {
        if (k>=total_) return std::nullopt;
        U lo=0,hi=diameter_;
        while (lo<hi) {
            const U mid=lo+(hi-lo)/2;
            if (scan(mid,k+1)>k) hi=mid;
            else lo=mid+1;
        }
        return lo;
    }
};

} // namespace eez::daily
