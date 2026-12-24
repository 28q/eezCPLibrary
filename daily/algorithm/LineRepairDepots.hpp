#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LineRepairDepots.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/LineRepairDepots.hpp.html
#include "detail/TransportTree.hpp"
#include <deque>
#include <optional>
#include <utility>

namespace eez::daily {
// Assign robots to factories of fixed capacity on a line; minimize total distance.
inline std::optional<std::int64_t> line_repair_depots(std::span<const std::int32_t> robots,
        std::vector<std::pair<std::int32_t,int>> factories) {
    using namespace transport_detail;using I=std::int64_t;
    const int n=size(robots.size());std::vector<std::int32_t>a(robots.begin(),robots.end());
    std::sort(a.begin(),a.end());std::sort(factories.begin(),factories.end());
    const I inf=std::numeric_limits<I>::max();std::vector<I> dp(std::size_t(n)+1,inf),next(dp);dp[0]=0;
    for(auto [x,k]:factories){
        check(k>=0);if(!k) continue;
        std::deque<std::pair<std::size_t,I>> deq;I pref=0;
        for(std::size_t j=0;j<dp.size();++j){
            if(j){I d=I(x)-a[j-1];pref+=std::max(d,-d);}
            while(!deq.empty() && j-deq.front().first>static_cast<std::size_t>(k))deq.pop_front();
            if(dp[j]!=inf){I val=dp[j]-pref;while(!deq.empty() && deq.back().second>=val)deq.pop_back();
                deq.emplace_back(j,val);}
            next[j]=deq.empty()?inf:pref+deq.front().second;
        }
        dp.swap(next);
    }
    if(dp[n]==inf)return std::nullopt;
    return dp[n];
}
}
