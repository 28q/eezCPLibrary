#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PositiveBlankSum.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/PositiveBlankSum.hpp.html
#include <algorithm>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <utility>

namespace eez::daily {
inline std::optional<std::uint64_t> minimum_positive_blank_sum(std::span<const std::uint32_t> a,std::span<const std::uint32_t> b){
    auto bounds=[](std::span<const std::uint32_t> x){
        if(x.size()>std::numeric_limits<std::uint32_t>::max()) throw std::length_error("too many cells");
        std::uint64_t sum=0;bool free=false;
        for(auto t:x){free|=t==0;sum+=t?t:1;}return std::pair{sum,free};
    };
    auto [u,fu]=bounds(a);auto [v,fv]=bounds(b);
    if((u<v&&!fu)||(v<u&&!fv))return std::nullopt;
    return std::max(u,v);
}
} // namespace eez::daily
