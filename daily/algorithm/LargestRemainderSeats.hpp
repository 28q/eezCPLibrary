#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LargestRemainderSeats.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/LargestRemainderSeats.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <numeric>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline std::vector<std::uint32_t> largest_remainder_seats(std::span<const std::uint32_t> weights,std::uint32_t h){
    using U=std::uint64_t;std::vector<std::uint32_t> seats(weights.size());if(!h)return seats;U total=0;
    for(auto w:weights){if(w>std::numeric_limits<U>::max()-total)throw std::overflow_error("population");total+=w;}
    if(!total)throw std::invalid_argument("no population");
    std::vector<U> r(weights.size());std::vector<std::size_t> order(weights.size());std::iota(order.begin(),order.end(),std::size_t{0});auto left=h;
    for(std::size_t i=0;i<weights.size();++i){U product=U(weights[i])*h;seats[i]=std::uint32_t(product/total);r[i]=product%total;left-=seats[i];}
    std::sort(order.begin(),order.end(),[&](auto i,auto j){return r[i]!=r[j]?r[i]>r[j]:i<j;});
    for(std::size_t i=0;i<left;++i)++seats[order[i]];
    return seats;
}
} // namespace eez::daily
