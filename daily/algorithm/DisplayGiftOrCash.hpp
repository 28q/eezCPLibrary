#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DisplayGiftOrCash.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/DisplayGiftOrCash.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <numeric>
#include <optional>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct GiftCashPlan{std::uint64_t cost;std::vector<std::optional<std::size_t>> gift;};
inline GiftCashPlan gift_or_cash(std::span<const std::uint32_t> prices,std::span<const std::size_t> requests){
    if(!std::is_sorted(prices.begin(),prices.end()))throw std::invalid_argument("sorted gift prices required");
    for(auto k:requests)if(k>=prices.size())throw std::out_of_range("gift index");
    std::vector<std::size_t> ids(requests.size());std::iota(ids.begin(),ids.end(),std::size_t{0});std::sort(ids.begin(),ids.end(),[&](auto i,auto j){return requests[i]>requests[j];});
    GiftCashPlan out{0,std::vector<std::optional<std::size_t>>(ids.size())};std::size_t j=0;
    for(auto i:ids){auto k=requests[i];auto cost=prices[k];if(j<=k && prices[j]<cost){cost=prices[j];out.gift[i]=j++;}
        if(cost>std::numeric_limits<std::uint64_t>::max()-out.cost)throw std::overflow_error("gift costs");
        out.cost+=cost;}
    return out;
}
} // namespace eez::daily
