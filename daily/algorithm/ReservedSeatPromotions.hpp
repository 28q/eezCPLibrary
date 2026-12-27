#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ReservedSeatPromotions.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ReservedSeatPromotions.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <map>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct SeatPromotionCounts{std::size_t rides,promotions;};
inline SeatPromotionCounts reserved_seat_promotions(std::size_t seats,std::span<const std::pair<std::size_t,std::uint32_t>> tickets){
    std::map<std::uint32_t,std::size_t> customer;std::vector<std::size_t> count(seats);std::size_t rides=0;
    for(auto [s,c]:tickets){if(s>=seats)throw std::out_of_range("seat");++count[s];rides=std::max(rides,++customer[c]);}std::size_t prefix=0;
    for(std::size_t i=0;i<seats;++i){prefix+=count[i];rides=std::max(rides,prefix/(i+1)+(prefix%(i+1)!=0));}
    std::size_t prom=0;for(auto v:count)if(v>rides)prom+=v-rides;return {rides,prom};
}
} // namespace eez::daily
