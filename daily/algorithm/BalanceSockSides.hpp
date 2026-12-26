#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BalanceSockSides.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/BalanceSockSides.hpp.html
#include <algorithm>
#include <cstdint>
#include <limits>
#include <map>
#include <optional>
#include <span>
#include <stdexcept>

namespace eez::daily {
inline std::optional<std::uint64_t> minimum_sock_side_edits(std::span<const std::uint32_t> left,std::span<const std::uint32_t> right){
    if(left.size()>std::numeric_limits<std::uint32_t>::max() || right.size()>std::numeric_limits<std::uint32_t>::max()) throw std::length_error("too many socks");
    if((left.size()^right.size())&1U) return std::nullopt;
    std::map<std::uint32_t,std::int64_t> diff;
    for(auto x:left) ++diff[x];
    for(auto x:right) --diff[x];
    const bool left_heavier=left.size()>=right.size();
    std::uint64_t heavy=0,light=0,pairs=0;
    for(auto [x,balance]:diff){
        (void)x; auto d=left_heavier?balance:-balance;
        if(d>0){heavy+=d; pairs+=d/2;} else light-=d;
    }
    const auto moves=(heavy-light)/2;
    return moves+(heavy+light)/2-std::min(moves,pairs);
}
} // namespace eez::daily
