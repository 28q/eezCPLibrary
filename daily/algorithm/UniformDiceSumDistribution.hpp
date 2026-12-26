#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/UniformDiceSumDistribution.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/UniformDiceSumDistribution.hpp.html
#include "detail/BagProbabilityRounding.hpp"
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <map>
#include <numeric>
#include <optional>
#include <set>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct UniformDiceDistribution{std::uint64_t lower;std::vector<long double> masses;
    long double between(std::uint64_t l,std::uint64_t r)const{if(l>r||r<lower)return 0;l=std::max(l,lower)-lower;r=std::min<std::uint64_t>(r-lower,masses.size()-1);
        long double total=0;for(auto i=l;i<=r;++i)total+=masses[i];return std::clamp(total,0.L,1.L);}
};
inline UniformDiceDistribution uniform_dice_sum_distribution(std::span<const std::uint32_t> sides,std::size_t limit=2000000){
    if(!limit)throw std::length_error("state limit");
    std::vector<long double> dp{1};for(auto s:sides){if(!s)throw std::invalid_argument("positive sides");if(s==1)continue;
        if(s-1>limit-dp.size())throw std::length_error("state limit");
    std::vector<long double> next(dp.size()+s-1);long double window=0;
        for(std::size_t t=0;t<=(next.size()-1)/2;++t){if(t<dp.size())window+=dp[t];if(t>=s)window-=dp[t-s];auto val=std::max(0.L,window/s);next[t]=val;next[next.size()-1-t]=val;}dp.swap(next);}
    if(sides.size()>std::numeric_limits<std::uint64_t>::max()-(dp.size()-1))throw std::overflow_error("sum support");
    return {sides.size(),std::move(dp)};
}
inline std::int64_t exact_dice_interval_millionths(std::span<const std::uint32_t> sides,std::uint64_t l,std::uint64_t r){
    using namespace bag_probability_detail;if(sides.size()>150)throw std::length_error("exact dice limit");
    std::vector<Big> dp{integer(1)};auto total=integer(1);for(auto s:sides){if(!s)throw std::invalid_argument("positive sides");if(s==1)continue;
        if(s-1>4096-dp.size())throw std::length_error("exact sum support");
        total=total*integer(s);std::vector<Big> next(dp.size()+s-1);Big window;
        for(std::size_t t=0;t<=(next.size()-1)/2;++t){if(t<dp.size())window=window+dp[t];if(t>=s)window=window-dp[t-s];next[t]=window;next[next.size()-1-t]=window;}dp.swap(next);}
    Big good;for(std::size_t i=0;i<dp.size();++i){auto v=i+sides.size();if(l<=v&&v<=r)good=good+dp[i];}
    return millionths(good,total,1);
}
} // namespace eez::daily
