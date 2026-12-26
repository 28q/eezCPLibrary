#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/GreedyCoinVariety.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/GreedyCoinVariety.hpp.html
#include <algorithm>
#include <cstdint>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
inline std::pair<std::uint64_t,std::vector<std::uint32_t>> greedy_coin_variety(std::span<const std::uint32_t> coins){
    std::vector<std::uint32_t> a(coins.begin(),coins.end()),keep;std::sort(a.begin(),a.end());
    if(a.empty() || a.front()!=1 || std::adjacent_find(a.begin(),a.end())!=a.end())throw std::invalid_argument("distinct denominations including one required");
    std::uint64_t sum=0;for(std::size_t i=0;i<a.size();++i)if(i+1==a.size() || sum+a[i]<a[i+1]){sum+=a[i];keep.push_back(a[i]);}
    return {sum,std::move(keep)};
}
} // namespace eez::daily
