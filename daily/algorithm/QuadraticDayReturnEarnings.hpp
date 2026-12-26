#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/QuadraticDayReturnEarnings.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/QuadraticDayReturnEarnings.hpp.html
#include "detail/TransportTree.hpp"
#include <optional>
#include <utility>

namespace eez::daily {
inline std::pair<std::uint64_t,std::uint64_t> quadratic_day_return(std::span<const std::uint32_t>reward,
        std::span<const std::pair<int,int>>arcs,int s,std::uint32_t c,std::uint64_t day_limit=1000000){
    using namespace transport_detail;int n=size(reward.size());check(s>=0&&s<n&&c>0);for(auto [u,v]:arcs)check(u>=0&&u<n&&v>=0&&v<n);
    U days=*std::max_element(reward.begin(),reward.end())/c;if(days>day_limit)throw std::length_error("quadratic return day cap");
    std::vector<std::optional<U>>d(n),next(n);d[s]=0;std::pair<U,U>ans{0,0};for(U day=1;day<=days;++day){
        std::fill(next.begin(),next.end(),std::nullopt);for(auto [u,v]:arcs)if(d[u]){U x=*d[u]+reward[v];if(!next[v]||x>*next[v])next[v]=x;}
        d.swap(next);U penalty=U(c)*day*day;if(d[s]&&*d[s]>penalty&&*d[s]-penalty>ans.first)ans={*d[s]-penalty,day};}
    return ans;
}
} // namespace eez::daily
