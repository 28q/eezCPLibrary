#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BoundedTeamWidths.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/BoundedTeamWidths.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <deque>
#include <limits>
#include <numeric>
#include <optional>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct WidthTeamPlan { std::uint64_t cost; std::vector<std::vector<std::size_t>> teams; };
inline std::optional<WidthTeamPlan> minimum_bounded_team_widths(std::span<const std::uint32_t> skill, std::size_t lo,std::size_t hi) {
    if (!lo || lo>hi) throw std::invalid_argument("team size bounds");
    const auto n=skill.size();
    if(n>=std::numeric_limits<std::uint32_t>::max()) throw std::length_error("too many people");
    std::vector<std::size_t> order(n),parent(n+1);
    std::iota(order.begin(),order.end(),std::size_t{0});
    std::sort(order.begin(),order.end(),[&](auto i,auto j){return skill[i]<skill[j];});
    const auto inf=std::numeric_limits<std::int64_t>::max();
    std::vector<std::int64_t> dp(n+1,inf); dp[0]=0;
    std::deque<std::size_t> candidates;
    auto key=[&](auto i){return dp[i]-skill[order[i]];};
    for(std::size_t j=1;j<=n;++j){
        if(j>=lo && dp[j-lo]!=inf){
            const auto i=j-lo;
            while(!candidates.empty() && key(candidates.back())>=key(i)) candidates.pop_back();
            candidates.push_back(i);
        }
        while(!candidates.empty() && j-candidates.front()>hi) candidates.pop_front();
        if(!candidates.empty()){
            parent[j]=candidates.front();
            dp[j]=key(parent[j])+skill[order[j-1]];
        }
    }
    if(dp[n]==inf) return std::nullopt;
    WidthTeamPlan plan{static_cast<std::uint64_t>(dp[n]),{}};
    for(std::size_t j=n;j;j=parent[j]) plan.teams.emplace_back(order.begin()+parent[j],order.begin()+j);
    std::reverse(plan.teams.begin(),plan.teams.end());
    return plan;
}
} // namespace eez::daily
