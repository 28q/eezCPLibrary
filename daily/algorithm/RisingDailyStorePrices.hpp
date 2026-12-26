#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RisingDailyStorePrices.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/RisingDailyStorePrices.hpp.html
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
inline std::uint64_t rising_daily_purchase_count(std::span<const std::uint32_t> prices,std::uint32_t budget){
    using U=std::uint64_t;if(prices.size()>std::numeric_limits<std::uint32_t>::max())throw std::length_error("stores");
    std::vector<std::uint32_t>a(prices.begin(),prices.end());std::sort(a.begin(),a.end());U sum=0,out=0;for(std::size_t i=0;i<a.size();++i){sum+=a[i];if(sum>budget)break;out+=1+(budget-sum)/(i+1);}return out;
}
} // namespace eez::daily
