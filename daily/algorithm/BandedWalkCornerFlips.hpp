#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BandedWalkCornerFlips.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/BandedWalkCornerFlips.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>

namespace eez::daily {
// A corner height between equal neighbors is reflected by +/-2; all heights
// must stay within the closed per-position corridor [low[i],high[i]].
inline std::optional<std::int64_t> banded_walk_corner_flip_distance(
        std::span<const int> p,std::span<const int> q,std::span<const int> low,std::span<const int> high){
    const auto n=p.size();if(n!=q.size() || n!=low.size() || n!=high.size())return std::nullopt;
    if(n>std::size_t(std::numeric_limits<int>::max()))throw std::length_error("sequence too long");
    if(n && (p.front()!=q.front() || p.back()!=q.back()))return std::nullopt;
    auto absdiff=[](int a,int b){return a>b?std::int64_t(a)-b:std::int64_t(b)-a;};
    std::int64_t moves=0;
    for(std::size_t i=0;i<n;++i){
        if(std::min(p[i],q[i])<low[i] || std::max(p[i],q[i])>high[i])return std::nullopt;
        if(i && (absdiff(p[i],p[i-1])!=1 || absdiff(q[i],q[i-1])!=1))return std::nullopt;
        moves+=absdiff(p[i],q[i])/2;
    }
    return moves;
}
}  // namespace eez::daily
