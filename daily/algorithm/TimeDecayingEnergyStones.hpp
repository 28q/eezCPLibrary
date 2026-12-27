#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TimeDecayingEnergyStones.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/TimeDecayingEnergyStones.hpp.html
#include <algorithm>
#include <cstdint>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct DecayingStone{std::uint32_t duration,reward,loss;};
inline std::uint64_t time_decaying_energy_stones(std::vector<DecayingStone>a){
    using U=std::uint64_t;unsigned total=0;for(auto x:a){if(!x.duration)throw std::invalid_argument("positive duration");if(x.duration>1000000-total)throw std::length_error("total time");total+=x.duration;}
    std::sort(a.begin(),a.end(),[](auto x,auto y){return U(x.duration)*y.loss<U(y.duration)*x.loss;});std::vector<U> dp(total+1);unsigned reach=0;
    for(auto x:a){for(unsigned t=reach+1;t-->0;){auto gone=U(t)*x.loss;auto gain=gone>=x.reward?0:x.reward-gone;dp[t+x.duration]=std::max(dp[t+x.duration],dp[t]+gain);}reach+=x.duration;}
    return *std::max_element(dp.begin(),dp.end());
}
} // namespace eez::daily
