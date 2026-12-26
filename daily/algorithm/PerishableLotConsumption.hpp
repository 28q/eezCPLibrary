#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PerishableLotConsumption.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/PerishableLotConsumption.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <limits>
#include <queue>
#include <span>
#include <utility>
#include <vector>

namespace eez::daily {
struct PerishableLot{std::uint64_t arrival,expires,units;};
inline std::uint64_t consume_perishable_lots(std::span<const PerishableLot> lots){
    using U=std::uint64_t;using Node=std::pair<U,U>;std::vector<PerishableLot> sorted(lots.begin(),lots.end());
    std::sort(sorted.begin(),sorted.end(),[](auto a,auto b){return a.arrival<b.arrival;});
    std::priority_queue<Node,std::vector<Node>,std::greater<>> q;std::size_t i=0;U time=0,eaten=0;
    while(i<sorted.size()||!q.empty()){
        if(q.empty())time=std::max(time,sorted[i].arrival);
        while(i<sorted.size() && sorted[i].arrival<=time){auto x=sorted[i++];if(x.expires>time && x.units)q.emplace(x.expires,x.units);}
        if(q.empty())continue;
        auto [end,count]=q.top();q.pop();if(end<=time)continue;
        auto stop=i<sorted.size()?std::min(end,sorted[i].arrival):end;
        auto take=std::min(count,stop-time);time+=take;eaten+=take;
        if(count>take && time<end)q.emplace(end,count-take);
    }return eaten;
}
} // namespace eez::daily
