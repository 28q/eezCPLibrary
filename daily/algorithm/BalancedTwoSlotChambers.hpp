#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BalancedTwoSlotChambers.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/BalancedTwoSlotChambers.hpp.html
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <map>
#include <numeric>
#include <optional>
#include <set>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct TwoSlotChambers{std::uint64_t numerator=0;std::vector<std::vector<std::size_t>> rooms;};
inline TwoSlotChambers balanced_two_slot_chambers(std::span<const std::uint32_t> mass,std::uint32_t chambers){
    using U=std::uint64_t;if(!chambers||chambers>1000000||mass.size()>2*std::size_t(chambers))throw std::invalid_argument("room capacity");std::vector<std::pair<std::uint32_t,std::size_t>> p(2*std::size_t(chambers),{0,mass.size()});
    U total=0;for(std::size_t i=0;i<mass.size();++i){p[i]={mass[i],i};total+=mass[i];}std::sort(p.begin(),p.end());TwoSlotChambers out;out.rooms.resize(chambers);
    for(std::size_t i=0;i<chambers;++i){auto [a,ja]=p[i];auto [b,jb]=p[p.size()-1-i];if(ja!=mass.size())out.rooms[i].push_back(ja);if(jb!=mass.size())out.rooms[i].push_back(jb);
        U scaled=(U(a)+b)*chambers,delta=scaled>=total?scaled-total:total-scaled;if(delta>std::numeric_limits<U>::max()-out.numerator)throw std::overflow_error("chamber deviation");out.numerator+=delta;}
    return out;
}
} // namespace eez::daily
