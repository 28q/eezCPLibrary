#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TimeBudgetedCityTolls.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/TimeBudgetedCityTolls.hpp.html
#include "detail/TransportTree.hpp"
#include <optional>
#include <utility>

namespace eez::daily {
struct TimedTollRoad{int a,b;std::uint32_t minutes;};
inline std::optional<std::uint64_t> time_budgeted_city_tolls(const std::vector<std::uint32_t>& fee,const std::vector<TimedTollRoad>& roads,
    int s,int t,int time_limit,std::size_t max_cells=8000000){
    using namespace transport_detail;int n=size(fee.size());check(s>=0&&s<n&&t>=0&&t<n&&time_limit>=0);std::size_t times=std::size_t(time_limit)+1;
    if(times>max_cells/std::size_t(n))throw std::length_error("city toll states");
    std::vector<std::vector<std::pair<int,std::uint32_t>>>g(n);for(auto e:roads){
        check(e.a>=0&&e.a<n&&e.b>=0&&e.b<n&&e.minutes>0);g[e.a].emplace_back(e.b,e.minutes);g[e.b].emplace_back(e.a,e.minutes);}
    constexpr U hi=std::numeric_limits<U>::max();std::vector<U>dp(times*n,hi);dp[s]=fee[s];U best=hi;
    for(std::size_t time=0;time<times;++time){for(int u=0;u<n;++u){auto x=dp[time*n+u];if(x==hi)continue;
        for(auto[v,dt]:g[u])if(dt<times-time){auto& a=dp[(time+dt)*n+v];a=std::min(a,x+fee[v]);}}
        best=std::min(best,dp[time*n+t]);}
    if(best==hi)return std::nullopt;
    return best;
}
} // namespace eez::daily
