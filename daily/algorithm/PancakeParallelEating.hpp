#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PancakeParallelEating.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/PancakeParallelEating.hpp.html
#include <algorithm>
#include <cstdint>
#include <limits>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct PancakeFinishTime{std::uint64_t minutes,splits;std::uint32_t eating;};
inline PancakeFinishTime pancake_parallel_eating(std::span<const std::uint32_t> piles){
    if(piles.size()>std::numeric_limits<std::uint32_t>::max())throw std::length_error("pile count");
    std::uint32_t v=0;for(auto x:piles){if(x>1000000)throw std::length_error("pile size");v=std::max(v,x);}
    std::vector<std::uint32_t> larger(v+2);for(auto x:piles)++larger[x];
    for(auto j=v;j;--j)larger[j-1]+=larger[j];
    PancakeFinishTime out{v,0,v};for(std::uint32_t m=1;m<v;++m){std::uint64_t s=0;for(auto k=m;k<v;k+=m)s+=larger[k+1];
        if(s+m<out.minutes)out={s+m,s,m};}return out;
}
} // namespace eez::daily
