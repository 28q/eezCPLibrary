#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/HighRewardRestDays.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/HighRewardRestDays.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline std::uint64_t max_rest_day_rewards(std::span<const std::uint32_t> rewards,std::uint32_t days,std::uint32_t limit,std::uint32_t rest){
    using U=std::uint64_t;if(rewards.size()>std::numeric_limits<std::uint32_t>::max())throw std::length_error("too many rewards");
    std::vector<std::uint32_t> high,low;for(auto v:rewards)(v>limit?high:low).push_back(v);std::sort(high.rbegin(),high.rend());std::sort(low.rbegin(),low.rend());
    std::vector<U> prefix(low.size()+1);for(std::size_t i=0;i<low.size();++i)prefix[i+1]=prefix[i]+low[i];
    U sum=0,best=prefix[std::min<std::size_t>(low.size(),days)];
    for(U h=1;h<=high.size();++h){U needed=h+(h-1)*rest;if(needed>days)break;sum+=high[h-1];best=std::max(best,sum+prefix[std::min<U>(low.size(),days-needed)]);}
    return best;
}
} // namespace eez::daily
