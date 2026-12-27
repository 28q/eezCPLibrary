#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/WeeklyOverlapShopProfits.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/WeeklyOverlapShopProfits.hpp.html
#include <bit>
#include <cstdint>
#include <limits>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct OverlapProfitShop{std::uint32_t mask;std::vector<std::int32_t> profit;};
struct OverlapProfitResult{std::int64_t profit;std::uint32_t mask;};
inline OverlapProfitResult weekly_overlap_shop_profits(unsigned w,std::span<const OverlapProfitShop> shops){
    if(!w||w>20)throw std::invalid_argument("slots 1..20");
    if(shops.size()>std::numeric_limits<std::uint32_t>::max())throw std::length_error("shops");
    auto size=1u<<w;for(auto const&s:shops)if(s.mask>=size||s.profit.size()!=w+1)throw std::invalid_argument("shop schedule or table");
    OverlapProfitResult best{std::numeric_limits<std::int64_t>::min(),0};for(std::uint32_t m=1;m<size;++m){std::int64_t sum=0;for(auto const&s:shops)sum+=s.profit[std::popcount(s.mask&m)];if(sum>best.profit)best={sum,m};}return best;
}
} // namespace eez::daily
