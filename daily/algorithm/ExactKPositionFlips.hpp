#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ExactKPositionFlips.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ExactKPositionFlips.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>

namespace eez::daily {
// One move complements exactly k distinct positions; no free permutation.
inline std::optional<std::int64_t> exact_k_position_flip_distance(
        std::span<const int> p,std::span<const int> q,std::size_t k) {
    if(p.size()!=q.size() || k>p.size())return std::nullopt;
    if(p.size()>std::size_t(std::numeric_limits<int>::max()))throw std::length_error("sequence too long");
    std::int64_t d=0;
    for(std::size_t i=0;i<p.size();++i){
        if((p[i]!=0 && p[i]!=1)||(q[i]!=0 && q[i]!=1))return std::nullopt;
        d+=p[i]!=q[i];
    }
    if(!d)return 0;
    const auto n=std::int64_t(p.size()),w=std::int64_t(k);
    if(!w)return std::nullopt;
    if(w==n)return d==n?std::optional<std::int64_t>{1}:std::nullopt;
    std::optional<std::int64_t> best;
    for(int odd:{0,1}){
        if(((odd*w-d)%2)!=0)continue;
        const auto h=odd?n-d:d;
        auto m=std::max((d+w-1)/w,(h+n-w-1)/(n-w));
        if(m%2!=odd)++m;
        if(!best || m<*best)best=m;
    }
    return best;
}
}  // namespace eez::daily
