#pragma once

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <optional>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

struct FrechetPoint {
    long double x, y;
};

// Strong continuous Fréchet threshold, with nondecreasing motion and pauses.
inline bool continuous_frechet_within(std::span<const FrechetPoint> a,
                                      std::span<const FrechetPoint> b,
                                      long double radius) {
    constexpr long double bound = 1e100L;
    if (!(0 <= radius && radius <= bound))
        throw std::invalid_argument("continuous Frechet invalid radius");
    const auto valid = [](FrechetPoint p) {
        return std::abs(p.x) <= bound && std::abs(p.y) <= bound;
    };
    if (!std::all_of(a.begin(), a.end(), valid) || !std::all_of(b.begin(), b.end(), valid))
        throw std::invalid_argument("continuous Frechet invalid coordinate");
    if (a.empty() || b.empty()) return a.empty() && b.empty();
    if (a.size() < b.size()) std::swap(a,b);

    const auto near = [=](FrechetPoint p, FrechetPoint q) {
        return std::hypot(p.x-q.x,p.y-q.y) <= radius;
    };
    if (!near(a.front(),b.front()) || !near(a.back(),b.back())) return false;
    if (b.size()==1)
        return std::all_of(a.begin(),a.end(),[&](FrechetPoint p) { return near(p,b[0]); });

    struct Interval { long double lo, hi; };
    using Maybe = std::optional<Interval>;
    const auto window = [=](FrechetPoint p, FrechetPoint q, FrechetPoint c) -> Maybe {
        const long double dx=q.x-p.x, dy=q.y-p.y, len=std::hypot(dx,dy);
        const bool first=near(p,c), last=near(q,c);
        if (first && last) return Interval{0,1};
        if (len==0) return std::nullopt;
        const long double x=c.x-p.x, y=c.y-p.y;
        const long double ux=dx/len, uy=dy/len;
        const long double gap=std::abs(x*uy-y*ux);
        if (gap>radius) {
            if (first) return Interval{0,0};
            if (last) return Interval{1,1};
            return std::nullopt;
        }
        const long double mid=x*ux+y*uy;
        const long double width=std::sqrt(radius-gap)*std::sqrt(radius+gap);
        const long double lo=first?0:std::max(0.0L,(mid-width)/len);
        const long double hi=last?1:std::min(1.0L,(mid+width)/len);
        if (lo<=hi) return Interval{lo,hi};
        return std::nullopt;
    };
    const auto onward = [](Maybe free, const Maybe& across, const Maybe& parallel) -> Maybe {
        if (!free || (!across && !parallel)) return std::nullopt;
        if (!across) free->lo=std::max(free->lo,parallel->lo);
        if (free->lo>free->hi) return std::nullopt;
        return free;
    };
    std::vector<Maybe> right(b.size()-1);
    right[0]=Interval{0,0};
    Maybe top;
    for (std::size_t i=0; i+1<a.size(); ++i) {
        top=i==0?Maybe{Interval{0,0}}:std::nullopt;
        for (std::size_t j=0; j+1<b.size(); ++j) {
            const auto left=right[j];
            right[j]=onward(window(b[j],b[j+1],a[i+1]),top,left);
            top=onward(window(a[i],a[i+1],b[j+1]),left,top);
        }
    }
    return (right.back() && right.back()->hi==1) || (top && top->hi==1);
}

} // namespace eez::daily
