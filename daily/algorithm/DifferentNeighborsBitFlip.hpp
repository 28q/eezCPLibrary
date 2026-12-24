#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DifferentNeighborsBitFlip.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/DifferentNeighborsBitFlip.hpp.html
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>

namespace eez::daily {
// An interior bit can be flipped iff its left and right neighbors disagree.
inline std::optional<std::int64_t> different_neighbors_bit_flip_distance(
        std::span<const int> p,std::span<const int> q){
    const auto n=p.size();if(n!=q.size())return std::nullopt;
    if(n>std::size_t(std::numeric_limits<int>::max()))throw std::length_error("sequence too long");
    std::int64_t flow=0,ans=0;
    for(std::size_t i=0;i<n;++i){
        if((p[i]!=0 && p[i]!=1)||(q[i]!=0 && q[i]!=1))return std::nullopt;
        if(i){flow+=int(p[i]!=p[i-1])-int(q[i]!=q[i-1]);ans+=flow<0?-flow:flow;}
    }
    if(flow || (n && p.front()!=q.front()))return std::nullopt;
    return ans;
}
}  // namespace eez::daily
