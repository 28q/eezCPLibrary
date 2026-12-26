#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TriggeredRebateShopping.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/TriggeredRebateShopping.hpp.html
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
struct RebateShoppingChoice{std::uint64_t value=0,listed=0;};
inline RebateShoppingChoice triggered_rebate_shopping(std::span<const std::pair<std::uint32_t,std::uint32_t>> items,std::uint32_t budget,std::uint32_t threshold,std::uint32_t rebate,std::size_t cap_limit=2000000){
    using U=std::uint64_t;if(items.size()>std::numeric_limits<std::uint32_t>::max())throw std::length_error("items");U listed=0;for(auto [p,v]:items){(void)v;listed+=p;}U cap=std::min(listed,U(budget)+rebate);
    if(cap>cap_limit||cap>=std::numeric_limits<std::size_t>::max())throw std::length_error("checkout table");
    std::vector<std::optional<U>> dp(std::size_t(cap)+1);dp[0]=0;for(auto [price,val]:items){for(std::size_t k=dp.size();k-->price;)if(dp[k-price]){U next=*dp[k-price]+val;if(!dp[k]||next>*dp[k])dp[k]=next;}}
    RebateShoppingChoice out;for(std::size_t k=0;k<dp.size();++k)if(dp[k] && (k<=budget||k>threshold) && *dp[k]>out.value)out={*dp[k],k};return out;
}
} // namespace eez::daily
