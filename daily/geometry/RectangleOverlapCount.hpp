#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/RectangleOverlapCount.hpp
// https://28q.github.io/eezCPLibrary/daily/geometry/RectangleOverlapCount.hpp.html
#include "../data-structure/FenwickTree.hpp"
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <span>
#include <stdexcept>
#include <tuple>
#include <vector>

namespace eez::daily {

struct OverlapRectangle { std::int64_t xl,xr,yl,yr; };
struct RectangleOverlapCounts {
    std::uint64_t pairs;
    std::vector<std::uint64_t> by_rectangle;
};

// Half-open rectangles. Touching edges or vertices do not count.
inline RectangleOverlapCounts rectangle_overlap_count(std::span<const OverlapRectangle> rectangles) {
    using I=std::int64_t;
    using U=std::uint64_t;
    struct Event { I x; bool open; std::size_t id; };
    std::vector<I> ys;
    std::vector<Event> events;
    for(std::size_t i=0;i<rectangles.size();++i){
        auto [xl,xr,yl,yr]=rectangles[i];
        if(xl>xr||yl>yr)throw std::invalid_argument("reversed rectangle bounds");
        if(xl==xr||yl==yr)continue;
        ys.push_back(yl);ys.push_back(yr);
        events.push_back({xl,true,i});events.push_back({xr,false,i});
    }
    std::sort(ys.begin(),ys.end());
    ys.erase(std::unique(ys.begin(),ys.end()),ys.end());
    std::sort(events.begin(),events.end(),[](auto a,auto b){
        return std::tie(a.x,a.open,a.id)<std::tie(b.x,b.open,b.id);
    });
    struct Counts {
        FenwickTree<U> lower,upper;
        explicit Counts(std::size_t n):lower(n),upper(n){}
        void add(std::size_t l,std::size_t r,U change){lower.add(l,change);upper.add(r,change);}
        U overlap(std::size_t l,std::size_t r)const{return lower.prefix_sum(r)-upper.prefix_sum(l+1);}
    };
    Counts active(ys.size()), seen(ys.size());
    RectangleOverlapCounts out{0,std::vector<U>(rectangles.size())};
    std::vector<U> at_open(rectangles.size());
    for(auto [x,open,id]:events){
        (void)x;
        const auto l=std::lower_bound(ys.begin(),ys.end(),rectangles[id].yl)-ys.begin();
        const auto r=std::lower_bound(ys.begin(),ys.end(),rectangles[id].yr)-ys.begin();
        if(open){
            auto v=active.overlap(l,r);
            if(v>std::numeric_limits<U>::max()-out.pairs)
                throw std::overflow_error("rectangle overlap count");
            out.pairs+=v;out.by_rectangle[id]=v;
            active.add(l,r,1);seen.add(l,r,1);
            at_open[id]=seen.overlap(l,r);
        }else{
            out.by_rectangle[id]+=seen.overlap(l,r)-at_open[id];
            active.add(l,r,U(0)-1);
        }
    }
    return out;
}

} // namespace eez::daily
