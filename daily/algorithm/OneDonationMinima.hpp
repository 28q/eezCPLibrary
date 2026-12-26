#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OneDonationMinima.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/OneDonationMinima.hpp.html
#include <algorithm>
#include <cstdint>
#include <limits>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline std::uint64_t maximum_one_donation_minima(std::span<const std::vector<std::uint32_t>> bags){
    if(bags.empty())return 0;
    if(bags.size()>std::numeric_limits<std::uint32_t>::max())throw std::length_error("too many bags");
    std::uint32_t least=UINT32_MAX,second=UINT32_MAX;std::uint64_t sum=0;
    for(const auto& b:bags){
        if(b.size()<2)throw std::invalid_argument("two items required per bag");
        std::uint32_t x=UINT32_MAX,y=UINT32_MAX;
        for(auto z:b){if(z<x){y=x;x=z;}else if(z<y)y=z;}
        least=std::min(least,x);second=std::min(second,y);sum+=y;
    }
    return sum-second+least;
}
} // namespace eez::daily
