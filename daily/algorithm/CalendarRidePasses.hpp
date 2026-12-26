#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CalendarRidePasses.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/CalendarRidePasses.hpp.html
#include "detail/TransportTree.hpp"
#include <utility>

namespace eez::daily {
struct CalendarRidePlan {std::int64_t cost;std::vector<std::pair<int,int>> buys;};
inline CalendarRidePlan calendar_ride_passes(std::span<const int> days,std::span<const std::pair<int,int>> passes) {
    using namespace transport_detail;
    int n=size(days.size()),t=size(passes.size());check(t>0);
    for(int i=1;i<n;++i)check(days[i-1]<days[i]);
    for(auto [d,p]:passes)check(d>0&&p>=0);
    std::vector<int> end(t,n),chosen(n),next(n);
    std::vector<std::int64_t> dp(static_cast<std::size_t>(n)+1);
    for(int i=n;i-->0;){
        dp[i]=std::numeric_limits<std::int64_t>::max();
        for(int j=0;j<t;++j){
            auto [d,p]=passes[j];auto after=std::int64_t(days[i])+d;
            while(end[j]>i+1&&days[end[j]-1]>=after)--end[j];
            auto cost=p+dp[end[j]];
            if(cost<dp[i]){dp[i]=cost;chosen[i]=j;next[i]=end[j];}
        }
    }
    CalendarRidePlan ans{dp[0],{}}; for(int i=0;i<n;i=next[i])ans.buys.emplace_back(i,chosen[i]);
    return ans;
}
} // namespace eez::daily
