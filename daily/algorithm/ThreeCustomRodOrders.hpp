#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ThreeCustomRodOrders.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ThreeCustomRodOrders.hpp.html
#include <array>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct CustomRodOrders{std::uint64_t cost;std::vector<unsigned> assignment;};
inline std::optional<CustomRodOrders> three_custom_rod_orders(std::span<const std::uint32_t> rods,std::array<std::uint32_t,3> targets,std::uint16_t join=10,std::uint16_t unit=1){
    if(rods.size()>12)throw std::length_error("at most twelve rods");
    if(rods.size()<3)return std::nullopt;
    std::array<std::uint64_t,3> sum{};std::array<unsigned,3> count{};unsigned chosen=0;CustomRodOrders best{std::numeric_limits<std::uint64_t>::max(),{}};
    auto enumerate=[&](auto&& self,std::size_t i,unsigned code)->void{if(i==rods.size()){std::uint64_t cost=0;for(unsigned g=0;g<3;++g){if(!count[g])return;auto t=std::uint64_t(targets[g]);cost+=std::uint64_t(join)*(count[g]-1)+std::uint64_t(unit)*(sum[g]>t?sum[g]-t:t-sum[g]);}
            if(cost<best.cost){best.cost=cost;chosen=code;}
            return;}self(self,i+1,code);for(unsigned g=0;g<3;++g){++count[g];sum[g]+=rods[i];self(self,i+1,code|((g+1)<<(2*i)));sum[g]-=rods[i];--count[g];}};
    enumerate(enumerate,0,0);for(std::size_t i=0;i<rods.size();++i)best.assignment.push_back((chosen>>(2*i))&3);return best;
}
} // namespace eez::daily
