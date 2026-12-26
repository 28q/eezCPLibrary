#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/GiftExtremaAllocation.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/GiftExtremaAllocation.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <numeric>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline std::vector<std::vector<std::size_t>> allocate_gift_extrema(std::span<const std::uint32_t> values,std::span<const std::uint32_t> counts){
    const auto n=values.size(),k=counts.size();std::size_t total=0;
    for(auto t:counts){if(!t||t>n-total)throw std::invalid_argument("gift counts");total+=t;}
    if(total!=n)throw std::invalid_argument("gift total");
    std::vector<std::size_t> ids(n),rec(k);
    std::iota(ids.begin(),ids.end(),std::size_t{0});std::iota(rec.begin(),rec.end(),std::size_t{0});
    std::sort(ids.begin(),ids.end(),[&](auto i,auto j){return values[i]<values[j];});
    std::sort(rec.begin(),rec.end(),[&](auto i,auto j){return counts[i]<counts[j];});
    std::vector<std::vector<std::size_t>> out(k);std::size_t right=n,low=0;
    for(auto i:rec)out[i].push_back(ids[--right]);
    for(std::size_t p=k;p-->0;){auto i=rec[p];for(std::uint32_t j=1;j<counts[i];++j)out[i].push_back(ids[low++]);}
    return out;
}
} // namespace eez::daily
