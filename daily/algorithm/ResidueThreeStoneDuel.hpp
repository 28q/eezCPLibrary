#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ResidueThreeStoneDuel.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ResidueThreeStoneDuel.hpp.html
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <span>

namespace eez::daily {
inline bool residue_three_stone_duel(std::span<const std::uint32_t> stones){
    std::array<std::size_t,3> c{};for(auto x:stones)++c[x%3];
    auto win=[&](std::size_t a,std::size_t b){if(!a)return false;--a;auto pairs=std::min(a,b);a-=pairs;b-=pairs;
        auto used=std::size_t(1)+2*pairs+(a>0);if(a)--a;
        return (a||b)&&((used%2+c[0]%2)%2==1);};return win(c[1],c[2])||win(c[2],c[1]);
}
} // namespace eez::daily
