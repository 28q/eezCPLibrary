#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/RectangleIntersectionPairs.hpp
// https://28q.github.io/eezCPLibrary/daily/geometry/RectangleIntersectionPairs.hpp.html
#include "../data-structure/SegmentTree.hpp"
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <queue>
#include <span>
#include <stdexcept>
#include <type_traits>
#include <utility>
#include <vector>

namespace eez::daily {

struct IntersectionRectangle { std::int64_t xl,xr,yl,yr; };
enum class RectangleIntersectionMode { closed, positive_area };

// emit(i,j) with i<j. Stop with a false return from emit; void always continues.
template<class Emit>
bool enumerate_rectangle_intersections(std::span<const IntersectionRectangle> boxes,Emit&& emit,
        RectangleIntersectionMode mode=RectangleIntersectionMode::closed) {
    using Z=std::size_t;
    using I=std::int64_t;
    const bool strict=mode==RectangleIntersectionMode::positive_area;
    std::vector<Z> by_x,by_y,pos(boxes.size());
    by_x.reserve(boxes.size());
    for (Z i=0;i<boxes.size();++i) {
        auto b=boxes[i];
        if (b.xl>b.xr || b.yl>b.yr) throw std::invalid_argument("inverted rectangle");
        if (!strict || (b.xl!=b.xr && b.yl!=b.yr)) by_x.push_back(i);
    }
    by_y=by_x;
    std::sort(by_x.begin(),by_x.end(),[&](Z a,Z b) { return boxes[a].xl<boxes[b].xl; });
    std::sort(by_y.begin(),by_y.end(),[&](Z a,Z b) { return boxes[a].yl<boxes[b].yl; });
    for (Z i=0;i<by_y.size();++i) pos[by_y[i]]=i;

    struct End { bool active=false; I value=0; };
    auto max=[](End a,End b) {
        return !a.active || (b.active && b.value>a.value)?b:a;
    };
    SegmentTree<End,decltype(max)> active(by_y.size(),End{},max);
    using Event=std::pair<I,Z>; // x-right, y-rank
    std::priority_queue<Event,std::vector<Event>,std::greater<>> expires;
    auto beyond=[strict](I lo,I hi) { return strict?lo>=hi:lo>hi; };
    for (auto i:by_x) {
        const auto b=boxes[i];
        while (!expires.empty() && beyond(b.xl,expires.top().first)) {
            active.set(expires.top().second,End{});
            expires.pop();
        }
        auto below=[&](End end) { return !end.active || beyond(b.yl,end.value); };
        for (Z y=0;;++y) {
            y=active.max_right(y,below);
            if (y==by_y.size()) break;
            const Z j=by_y[y];
            if (beyond(boxes[j].yl,b.yr)) break;
            const auto a=std::min(i,j), c=std::max(i,j);
            if constexpr (std::is_void_v<std::invoke_result_t<Emit&,Z,Z>>) std::invoke(emit,a,c);
            else if (!std::invoke(emit,a,c)) return false;
        }
        active.set(pos[i],End{true,b.yr});
        expires.emplace(b.xr,pos[i]);
    }
    return true;
}

} // namespace eez::daily
