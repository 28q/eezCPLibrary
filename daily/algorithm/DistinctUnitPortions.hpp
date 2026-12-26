#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DistinctUnitPortions.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/DistinctUnitPortions.hpp.html
#include <algorithm>
#include <cstdint>
#include <optional>
#include <stdexcept>
#include <utility>

namespace eez::daily {
inline std::optional<std::pair<std::uint64_t,std::uint64_t>> distinct_unit_portions(std::uint64_t total,std::uint64_t unit){
    if(!unit)throw std::invalid_argument("zero unit");
    if(total%unit)return std::nullopt;
    using U=std::uint64_t;const U units=total/unit;
    // sqrt(2*(2^64-1)) < 2^33.
    U lo=0,hi=std::min<U>(units,U(1)<<33);
    auto factors=[](U k){return k%2?std::pair{k,k/2+1}:std::pair{k/2,k+1};};
    while(lo<hi){U m=lo+(hi-lo+1)/2;auto [a,b]=factors(m);if(a<=units/b)lo=m;else hi=m-1;}
    if(!lo)return std::pair<U,U>{0,0};
    auto [a,b]=factors(lo-1);return std::pair<U,U>{lo,(units-a*b)*unit};
}
} // namespace eez::daily
