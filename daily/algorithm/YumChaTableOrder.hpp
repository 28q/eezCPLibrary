#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/YumChaTableOrder.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/YumChaTableOrder.hpp.html
#include <algorithm>
#include <cstdint>
#include <optional>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
inline std::optional<std::uint64_t> yum_cha_table_order(unsigned people,std::uint32_t per_budget,std::uint32_t tea,std::span<const std::pair<std::uint32_t,std::uint32_t>> dishes){
    using U=std::uint64_t;if(!people||people>50)throw std::invalid_argument("table size 1..50");
    U total=U(people)*per_budget*10/11,charge=U(people)*tea;if(total<charge)return std::nullopt;
    U room=total-charge;if(room>10000)throw std::length_error("available food budget");auto b=unsigned(room),h=people*2;
    std::vector<std::vector<U>> d(h+1,std::vector<U>(b+1));for(auto [price,score]:dishes)if(price<=b){
        for(unsigned repeat=0;repeat<2;++repeat)for(unsigned c=h;c>0;--c)for(unsigned j=b+1;j-->price;)d[c][j]=std::max(d[c][j],d[c-1][j-price]+score);}
    return d[h][b];
}
} // namespace eez::daily
