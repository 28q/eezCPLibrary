#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NeighborSupportedGrowth.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/NeighborSupportedGrowth.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>

namespace eez::daily {
// Increment i iff it has an immediate neighbor j with A[j]>=A[i] at that time.
inline std::optional<std::int64_t> neighbor_supported_growth(
        std::span<const int> p,std::span<const int> q){
    if(p.size()!=q.size())return std::nullopt;
    if(p.size()>std::size_t(std::numeric_limits<int>::max()))throw std::length_error("sequence too long");
    std::int64_t moves=0;
    for(std::size_t i=0;i<p.size();++i){
        if(q[i]<p[i])return std::nullopt;
        if(q[i]==p[i])continue;
        const auto floor=std::int64_t(q[i])-1;
        if((!i || q[i-1]<floor) && (i+1==p.size() || q[i+1]<floor))return std::nullopt;
        moves+=std::int64_t(q[i])-p[i];
    }
    return moves;
}
}  // namespace eez::daily
