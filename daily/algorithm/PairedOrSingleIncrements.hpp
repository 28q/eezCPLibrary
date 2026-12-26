#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PairedOrSingleIncrements.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/PairedOrSingleIncrements.hpp.html
#include <algorithm>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <utility>

namespace eez::daily {
inline std::pair<std::uint64_t,std::uint64_t> paired_increment_equalization(std::span<const std::uint32_t> values,std::uint32_t one,std::uint32_t two){
    using U=std::uint64_t;constexpr U lim=std::numeric_limits<U>::max();
    if(values.empty())return {0,0};
    const U n=values.size();if(n>std::numeric_limits<std::uint32_t>::max())throw std::length_error("too many values");
    const auto [mn_it,mx_it]=std::minmax_element(values.begin(),values.end());const U mn=*mn_it,mx=*mx_it;
    U sum=0;for(auto x:values)sum+=x;const U base=n*mx-sum;
    std::optional<std::pair<U,U>> best;
    auto consider=[&](U target){
        U need=base+n*(target-mx),high=target-mn,pairs=two<2*U(one)?std::min(need/2,need-high):0;
        U singles=need-2*pairs;if((pairs && two>lim/pairs)||(singles && one>(lim-pairs*two)/singles))return;
        auto entry=std::pair{pairs*two+singles*one,target};if(!best||entry<*best)best=entry;
    };
    consider(mx);
    if(n>2 && two<2*U(one)){
        U threshold=(sum-2*mn)/(n-2)+((sum-2*mn)%(n-2)!=0);
        U t=std::max(mx,threshold);if(t>mx)consider(t-1);consider(t);consider(t+1);
    }
    if(!best)throw std::overflow_error("equalization cost");
    return *best;
}
} // namespace eez::daily
