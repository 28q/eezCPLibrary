#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/PolarSectorIndex.hpp
// https://28q.github.io/eezCPLibrary/daily/geometry/PolarSectorIndex.hpp.html
#include "../data-structure/WaveletMatrix.hpp"
#include "ArgumentSort.hpp"
#include "IntegerGeometry.hpp"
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

class PolarSectorIndex {
public:
    using U=std::uint64_t;
    struct Sector { IntPoint first,last; bool full_circle=false; };
private:
    using I=std::int64_t;
    using Z=std::size_t;
    struct Ranges { Z l,r,a,b; };
    std::vector<IntPoint> rays_;
    std::vector<U> distances_;
    std::optional<WaveletMatrix<U>> bands_;
    Z center_=0;

    static void check(IntPoint p,I bound) {
        if (p.x < -bound || p.x > bound || p.y < -bound || p.y > bound)
            throw std::out_of_range("polar coordinate out of range");
    }
    Ranges sectors(Sector s) const {
        if (s.full_circle) return {0,rays_.size(),0,0};
        check(s.first,2000000000); check(s.last,2000000000);
        if (s.first==IntPoint{} || s.last==IntPoint{})
            throw std::invalid_argument("zero polar sector direction");
        ArgumentLess less;
        const Z l=std::lower_bound(rays_.begin(),rays_.end(),s.first,less)-rays_.begin();
        const Z r=std::upper_bound(rays_.begin(),rays_.end(),s.last,less)-rays_.begin();
        if (less(s.last,s.first)) return {l,rays_.size(),0,r};
        return {l,r,0,0};
    }
    Z count(Ranges s,U lo,U hi) const {
        const auto central=lo==0 && hi>0?center_:0;
        return central+bands_->count(s.l,s.r,lo,hi)+bands_->count(s.a,s.b,lo,hi);
    }

public:
    PolarSectorIndex(IntPoint origin,std::span<const IntPoint> points) {
        check(origin,1000000000);
        rays_.reserve(points.size());
        for (auto p:points) {
            check(p,1000000000);
            if (p==origin) ++center_;
            else rays_.push_back({p.x-origin.x,p.y-origin.y});
        }
        std::sort(rays_.begin(),rays_.end(),ArgumentLess{});
        std::vector<U> radii;
        radii.reserve(rays_.size());
        for (auto d:rays_) radii.push_back(U(d.x*d.x)+U(d.y*d.y));
        bands_.emplace(radii);
        distances_=std::move(radii);
        if (center_) distances_.push_back(0);
        std::sort(distances_.begin(),distances_.end());
        distances_.erase(std::unique(distances_.begin(),distances_.end()),distances_.end());
    }
    Z count(Sector sector,U lower_squared,U upper_squared) const {
        if (lower_squared>upper_squared) throw std::invalid_argument("inverted polar radius interval");
        return count(sectors(sector),lower_squared,upper_squared);
    }
    std::optional<U> kth_squared_distance(Sector sector,Z k) const {
        const auto s=sectors(sector);
        if (k>=count(s,0,std::numeric_limits<U>::max())) return std::nullopt;
        Z l=0,r=distances_.size()-1;
        while (l<r) {
            const auto m=l+(r-l)/2;
            if (count(s,0,distances_[m]+1)>k) r=m;
            else l=m+1;
        }
        return distances_[l];
    }
};

} // namespace eez::daily
