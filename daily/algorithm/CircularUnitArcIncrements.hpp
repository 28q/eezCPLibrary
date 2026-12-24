#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CircularUnitArcIncrements.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/CircularUnitArcIncrements.hpp.html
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
struct CircularUnitArc {std::size_t start,length;std::int64_t times;};
struct CircularUnitArcAnswer {std::int64_t moves;std::vector<CircularUnitArc> arcs;};
// A move increments one contiguous nonempty circular arc, visiting no site twice.
inline std::optional<CircularUnitArcAnswer> circular_unit_arc_increments(
        std::span<const int> p,std::span<const int> q){
    const auto n=p.size();if(q.size()!=n)return std::nullopt;
    if(n>std::size_t(std::numeric_limits<int>::max()))throw std::length_error("sequence too long");
    CircularUnitArcAnswer ans{0,{}};if(!n)return ans;
    std::vector<std::pair<std::size_t,std::int64_t>> starts,ends;
    const auto last=std::int64_t(q.back())-p.back();auto prev=last;
    std::int64_t rises=0,peak=0;
    for(std::size_t i=0;i<n;++i){
        const auto h=std::int64_t(q[i])-p[i];if(h<0)return std::nullopt;
        peak=std::max(peak,h);const auto diff=h-prev;prev=h;
        if(diff>0){rises+=diff;starts.emplace_back(i,diff);}
        if(diff<0)ends.emplace_back(i,-diff);
    }
    ans.moves=std::max(peak,rises);const auto full=ans.moves-rises;
    if(full)ans.arcs.push_back({0,n,full});
    if(!rises)return ans;
    // Before site zero, the FIFO of currently open arcs has last-full tokens.
    auto skip=(rises-(last-full))%rises;
    std::size_t j=0;while(skip>=starts[j].second){skip-=starts[j].second;++j;}
    auto remaining=starts[j].second-skip;
    for(auto [end,c]:ends){
        while(c){
            const auto take=std::min(c,remaining);const auto begin=starts[j].first;
            const auto length=end>begin?end-begin:n-(begin-end);
            ans.arcs.push_back({begin,length,take});c-=take;remaining-=take;
            if(!remaining){if(++j==starts.size())j=0;remaining=starts[j].second;}
        }
    }
    return ans;
}
}  // namespace eez::daily
