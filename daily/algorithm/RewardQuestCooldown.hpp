#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RewardQuestCooldown.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/RewardQuestCooldown.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <span>
#include <vector>

namespace eez::daily {
struct QuestCooldown{enum class Kind{impossible,finite,unlimited};Kind kind;std::uint32_t days;};
inline QuestCooldown longest_reward_cooldown(std::span<const std::uint32_t> rewards,std::uint32_t days,std::uint64_t target){
    using Kind=QuestCooldown::Kind;using U=std::uint64_t;if(!target)return {Kind::unlimited,0};
    if(!days||rewards.empty())return {Kind::impossible,0};
    std::vector<std::uint32_t> a(rewards.begin(),rewards.end());std::sort(a.rbegin(),a.rend());a.resize(std::min<std::size_t>(a.size(),days));
    std::vector<U> sum(a.size()+1);for(std::size_t i=0;i<a.size();++i)sum[i+1]=sum[i]+a[i];
    if(sum.back()>=target)return {Kind::unlimited,0};
    if(U(a.front())*days<target)return {Kind::impossible,0};
    auto enough=[&](U k){U cycle=k+1;return (days/cycle)*sum[std::min<U>(a.size(),cycle)]+sum[std::min<U>(a.size(),days%cycle)]>=target;};
    U lo=0,hi=days-1;while(lo<hi){auto mid=(lo+hi+1)/2;if(enough(mid))lo=mid;else hi=mid-1;}
    return {Kind::finite,std::uint32_t(lo)};
}
} // namespace eez::daily
