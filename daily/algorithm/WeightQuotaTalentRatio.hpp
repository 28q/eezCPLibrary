#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/WeightQuotaTalentRatio.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/WeightQuotaTalentRatio.hpp.html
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
inline std::optional<std::uint64_t> weight_quota_talent_ratio(std::span<const std::pair<std::uint32_t,std::uint32_t>> items,std::uint32_t w,std::uint32_t scale=1000,std::size_t state_limit=2000000){
    using U=std::uint64_t;using W=std::int64_t;if(!w||!scale)throw std::invalid_argument("positive capacity and scale");if(U(w)+1>state_limit)throw std::length_error("weight quota table");
    U sw=0,sv=0,hi=0;constexpr U lim=std::numeric_limits<W>::max();for(auto [weight,v]:items){if(!weight)throw std::invalid_argument("positive weight");U points=U(scale)*v;
        if(weight>lim-sw||points>lim-sv)throw std::overflow_error("ratio arithmetic");
        sw+=weight;sv+=points;hi=std::max(hi,points/weight);}
    if(sw<w)return std::nullopt;
    if(hi>lim/sw)throw std::overflow_error("ratio comparison sum");
    auto can=[&](U r){constexpr auto low=std::numeric_limits<W>::min();std::vector<W> dp(std::size_t(w)+1,low);dp[0]=0;
        for(auto [weight,v]:items){W value=W(U(v)*scale)-W(r*weight);for(std::size_t j=dp.size();j--;)if(dp[j]!=low){auto to=std::min<U>(w,U(j)+weight);dp[to]=std::max(dp[to],dp[j]+value);}}return dp[w]>=0;};
    U lo=0;while(lo<hi){U diff=hi-lo,mid=lo+diff/2+diff%2;if(can(mid))lo=mid;else hi=mid-1;}return lo;
}
} // namespace eez::daily
