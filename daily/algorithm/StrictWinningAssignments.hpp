#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/StrictWinningAssignments.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/StrictWinningAssignments.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <limits>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline std::uint32_t strict_winning_assignments(std::span<const std::int32_t> own,std::span<const std::int32_t> opponent,std::uint32_t mod=1000000007){
    if(!mod)throw std::invalid_argument("positive modulus");
    if(own.size()!=opponent.size())return 0;
    if(own.size()>std::numeric_limits<std::uint32_t>::max())throw std::length_error("deck size");
    std::vector<std::int32_t> a(own.begin(),own.end()),b(opponent.begin(),opponent.end());std::sort(a.rbegin(),a.rend());std::sort(b.rbegin(),b.rend());
    std::uint64_t ways=1%mod;std::size_t strong=0;for(std::size_t used=0;used<b.size();++used){
        while(strong<a.size() && a[strong]>b[used])++strong;
        if(strong<=used)return 0;
        ways=ways*(strong-used)%mod;
    }
    return std::uint32_t(ways);
}
} // namespace eez::daily
