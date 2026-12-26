#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CappedUpgradeStaffing.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/CappedUpgradeStaffing.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct UpgradePlan{std::uint32_t cost;std::vector<std::uint32_t> gain;};
inline std::optional<std::uint64_t> capped_upgrade_staffing(std::span<const unsigned> targets,std::span<const UpgradePlan> plans,std::size_t state_limit=2000000){
    if(targets.empty()||targets.size()>5||!state_limit)throw std::invalid_argument("dimension 1..5, positive state limit");
    if(plans.size()>std::numeric_limits<std::uint32_t>::max())throw std::length_error("plan count");
    std::vector<std::size_t> stride;std::size_t s=1;for(auto t:targets){if(t>1000)throw std::invalid_argument("target <=1000");if(s>state_limit/(t+1))throw std::length_error("state limit");stride.push_back(s);s*=t+1;}
    using U=std::uint64_t;constexpr auto inf=std::numeric_limits<U>::max();std::vector<U> dp(s,inf);dp[0]=0;
    for(auto const&p:plans){if(p.gain.size()!=targets.size())throw std::invalid_argument("gain dimension");
        for(std::size_t i=s;i-->0;)if(dp[i]!=inf){auto next=i;for(std::size_t j=0;j<targets.size();++j){auto x=i/stride[j]%(targets[j]+1);next+=std::min<std::size_t>(targets[j]-x,p.gain[j])*stride[j];}dp[next]=std::min(dp[next],dp[i]+p.cost);}}
    return dp.back()==inf?std::nullopt:std::optional<U>(dp.back());
}
} // namespace eez::daily
