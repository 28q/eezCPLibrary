#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MarketClearingPrice.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/MarketClearingPrice.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <span>
#include <vector>

namespace eez::daily {
inline std::uint64_t smallest_clearing_price(std::span<const std::uint32_t> asks,std::span<const std::uint32_t> bids){
    if(bids.empty())return 0;
    std::vector<std::uint64_t> points;for(auto s:asks)points.push_back(s);for(auto b:bids)points.push_back(std::uint64_t(b)+1);
    std::sort(points.begin(),points.end());return points[bids.size()-1];
}
} // namespace eez::daily
