#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/IntervalGraphColoring.hpp
// https://28q.github.io/eezCPLibrary/daily/graph/IntervalGraphColoring.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <numeric>
#include <optional>
#include <queue>
#include <span>
#include <stdexcept>
#include <tuple>
#include <utility>
#include <vector>

namespace eez::daily {
struct ColorInterval { std::int64_t left,right; };
enum class IntervalOverlap { HalfOpen, Closed };
struct IntervalGraphColoring {
    std::size_t color_count;
    std::vector<std::size_t> color,clique;
    std::optional<std::int64_t> overlap_point;
};

// Half-open empty intervals are isolated graph vertices.
inline IntervalGraphColoring color_interval_graph(std::span<const ColorInterval> intervals,
    IntervalOverlap mode=IntervalOverlap::HalfOpen) {
    using Id=std::size_t;
    using I=std::int64_t;
    using Room=std::pair<I,Id>;
    for(auto [l,r]:intervals) if(r<l) throw std::invalid_argument("reversed color interval");
    const bool closed=mode==IntervalOverlap::Closed;
    std::vector<Id> order(intervals.size());std::iota(order.begin(),order.end(),Id{0});
    std::sort(order.begin(),order.end(),[&](Id i,Id j) {
        const auto [li,ri]=intervals[i];const auto [lj,rj]=intervals[j];
        return std::tuple{li,ri,i}<std::tuple{lj,rj,j};
    });
    std::priority_queue<Room,std::vector<Room>,std::greater<Room>> occupied;
    std::priority_queue<Id,std::vector<Id>,std::greater<Id>> available;
    IntervalGraphColoring ans{0,std::vector<Id>(intervals.size()),{},std::nullopt};
    for(Id i:order) {
        const auto [l,r]=intervals[i];
        if(!closed && l==r) continue;
        while(!occupied.empty() && (closed?occupied.top().first<l:occupied.top().first<=l)) {
            available.push(occupied.top().second);occupied.pop();
        }
        Id c;
        if(available.empty()) {
            c=ans.color_count++;ans.overlap_point=l;
        } else { c=available.top();available.pop(); }
        ans.color[i]=c;
        occupied.emplace(r,c);
    }
    if(ans.overlap_point) {
        const I t=*ans.overlap_point;
        ans.clique.reserve(ans.color_count);
        for(Id i=0;i<intervals.size();++i) {
            auto [l,r]=intervals[i];
            if(l<=t && (closed?t<=r:t<r)) ans.clique.push_back(i);
        }
    } else if(!intervals.empty()) {
        ans.color_count=1;
        ans.clique.push_back(0);
    }
    return ans;
}

}  // namespace eez::daily
