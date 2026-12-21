#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/LargestEmptyRectangle.hpp
// https://28q.github.io/eezCPLibrary/daily/geometry/LargestEmptyRectangle.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <iterator>
#include <limits>
#include <set>
#include <span>
#include <stdexcept>
#include <tuple>
#include <utility>
#include <vector>

namespace eez::daily {

struct EmptyRectanglePoint { std::int64_t x,y; };
struct EmptyRectangleBox { std::int64_t xl,xr,yl,yr; };
struct LargestEmptyRectangle { EmptyRectangleBox box; std::uint64_t area; };

inline LargestEmptyRectangle largest_empty_rectangle(
    EmptyRectangleBox box,std::span<const EmptyRectanglePoint> points) {
    using I=std::int64_t;
    using U=std::uint64_t;
    auto gap=[](I hi,I lo){return U(hi)-U(lo);};
    if (box.xl>box.xr || box.yl>box.yr) throw std::invalid_argument("inverted empty-rectangle box");
    const auto width=gap(box.xr,box.xl),height=gap(box.yr,box.yl);
    if (height && width>std::numeric_limits<U>::max()/height)
        throw std::overflow_error("empty-rectangle bounding area exceeds uint64");
    std::vector<EmptyRectanglePoint> interior;
    std::vector<I> xs{box.xl,box.xr},ys{box.yl,box.yr};
    for (auto [x,y]:points) {
        if (x<box.xl || x>box.xr || y<box.yl || y>box.yr)
            throw std::invalid_argument("empty-rectangle point outside box");
        if (x==box.xl || x==box.xr || y==box.yl || y==box.yr) continue;
        interior.push_back({x,y}); xs.push_back(x); ys.push_back(y);
    }
    if (interior.empty()) return {box,width*height};
    auto sort_unique=[](std::vector<I>& v) {
        std::sort(v.begin(),v.end());
        v.erase(std::unique(v.begin(),v.end()),v.end());
    };
    sort_unique(xs); sort_unique(ys);
    const bool transpose=xs.size()>ys.size();
    if (transpose) {
        std::swap(xs,ys);
        std::swap(box.xl,box.yl); std::swap(box.xr,box.yr);
        for (auto& p:interior) std::swap(p.x,p.y);
    }

    std::vector<std::vector<I>> by_x(xs.size());
    for (auto p:interior) {
        const auto x=std::lower_bound(xs.begin(),xs.end(),p.x)-xs.begin();
        by_x[x].push_back(p.y);
    }
    using Gap=std::tuple<U,I,I>;
    auto segment=[&](I l,I r){return Gap{gap(r,l),l,r};};
    LargestEmptyRectangle best{ {box.xl,box.xl,box.yl,box.yr},0 };
    for (std::size_t i=0;i+1<xs.size();++i) {
        std::set<I> cuts{box.yl,box.yr};
        std::set<Gap> gaps{segment(box.yl,box.yr)};
        for (auto j=i+1;j<xs.size();++j) {
            if (j!=i+1) for (auto y:by_x[j-1]) {
                const auto [it,inserted]=cuts.insert(y);
                if (!inserted) continue;
                const auto lo=*std::prev(it),hi=*std::next(it);
                gaps.erase(segment(lo,hi));
                gaps.insert(segment(lo,y)); gaps.insert(segment(y,hi));
            }
            const auto [h,low,high]=*gaps.rbegin();
            const auto area=h*gap(xs[j],xs[i]);
            if (area>best.area) best={{xs[i],xs[j],low,high},area};
        }
    }
    if (transpose) {
        std::swap(best.box.xl,best.box.yl);
        std::swap(best.box.xr,best.box.yr);
    }
    return best;
}

} // namespace eez::daily
