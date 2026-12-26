#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TradeForPrefixVolumes.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/TradeForPrefixVolumes.hpp.html
#include <cstddef>
#include <cstdint>
#include <limits>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline std::uint32_t longest_tradable_book_prefix(std::span<const std::uint32_t> volumes,std::uint32_t rate=2){
    if(!rate) throw std::invalid_argument("positive exchange rate");
    const auto n=volumes.size();if(n>=UINT32_MAX)throw std::length_error("too many books");
    std::vector<bool> have(n+1);for(auto v:volumes)if(v<=n)have[v]=true;
    std::uint32_t s=0,k=0;
    for(std::uint32_t t=1;t<=n;++t){s+=have[t];if(t-s>(n-s)/rate)break;k=t;}
    return k;
}
} // namespace eez::daily
