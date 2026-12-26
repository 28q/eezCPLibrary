#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AnchorDistanceAllocation.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/AnchorDistanceAllocation.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <map>
#include <optional>
#include <queue>
#include <set>
#include <span>
#include <stdexcept>
#include <tuple>
#include <utility>
#include <vector>

namespace eez::daily {
struct AnchorAllocations{std::uint64_t count=0;std::vector<std::pair<std::int64_t,std::int64_t>> intervals;};
inline AnchorAllocations anchor_distance_allocation(std::span<const std::int64_t> points,std::span<const std::int64_t> limits){
    using W=std::int64_t;constexpr W bound=1000000000000000000LL;std::size_t n=points.size();if(!n||limits.size()!=n)throw std::invalid_argument("nonempty equal lengths");
    std::vector<W> ls(limits.begin(),limits.end());for(auto x:ls)if(x<0||x>bound)throw std::out_of_range("distance limit");std::sort(ls.begin(),ls.end());
    std::vector<std::tuple<W,std::size_t,bool>> event;for(auto x:points){if(x< -bound||x>bound)throw std::out_of_range("point");
        for(std::size_t j=0;j<n;++j){event.emplace_back(x-ls[j],j,true);event.emplace_back(x+ls[j]+1,j,false);}}
    std::sort(event.begin(),event.end());std::vector<std::size_t> inside(n);std::size_t bad=n;AnchorAllocations out;
    for(std::size_t i=0;i<event.size();){auto x=std::get<0>(event[i]);while(i<event.size()&&std::get<0>(event[i])==x){auto [pos,j,add]=event[i++];(void)pos;
            if(add){if(inside[j]++==j)--bad;}else{if(--inside[j]==j)++bad;}}
        if(!bad && i<event.size()){auto end=std::get<0>(event[i])-1;out.count+=std::uint64_t(end-x+1);if(!out.intervals.empty()&&out.intervals.back().second+1==x)out.intervals.back().second=end;else out.intervals.emplace_back(x,end);}}
    return out;
}
} // namespace eez::daily
