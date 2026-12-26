#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RestStopLeadRewards.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/RestStopLeadRewards.hpp.html
#include "detail/TransportTree.hpp"
#include <utility>

namespace eez::daily {
struct RestLeadPlan{std::uint64_t reward=0;std::vector<std::pair<int,std::uint64_t>> rests;};
inline RestLeadPlan rest_stop_lead_rewards(std::span<const std::pair<std::uint32_t,std::uint32_t>> stops,
                                          std::uint32_t lead_per_unit){
    using namespace transport_detail;int n=size(stops.size());
    for(int i=1;i<n;++i)check(stops[i-1].first<stops[i].first);
    std::vector<int> selected;std::uint32_t high=0;
    for(int i=n;i-->0;)if(stops[i].second>high){high=stops[i].second;selected.push_back(i);}
    RestLeadPlan p;std::uint32_t prev=0;
    for(auto it=selected.rbegin();it!=selected.rend();++it){
        auto [x,price]=stops[*it];auto time=U(x-prev)*lead_per_unit;
        if(time>std::numeric_limits<U>::max()/price)throw std::overflow_error("rest stop reward");
        p.reward=add(p.reward,time*price);
        if(time)p.rests.emplace_back(*it,time);
        prev=x;
    }
    return p;
}
} // namespace eez::daily
