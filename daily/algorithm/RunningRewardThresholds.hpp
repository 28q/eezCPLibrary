#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RunningRewardThresholds.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/RunningRewardThresholds.hpp.html
#include <algorithm>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline std::uint32_t running_reward_thresholds(std::vector<std::uint32_t> values){
    if(values.empty())return 0;
    auto vmax=*std::max_element(values.begin(),values.end());if(vmax>1000000)throw std::length_error("reward cap");
    std::sort(values.begin(),values.end());values.erase(std::unique(values.begin(),values.end()),values.end());using U=std::uint64_t;
    std::vector<U> bits((2*vmax+63)/64+1);bits[0]=1;
    for(auto x:values)if(x){auto shift=x/64,off=x%64;for(std::size_t w=(x+63)/64;w-->0;){U v=bits[w];if(w==shift&&off)v&=(U(1)<<off)-1;
            bits[w+shift]|=v<<off;if(off)bits[w+shift+1]|=v>>(64-off);}}
    for(auto i=bits.size();i-->0;)if(bits[i])return static_cast<std::uint32_t>(64*i+63-std::countl_zero(bits[i]));
    return 0;
}
} // namespace eez::daily
