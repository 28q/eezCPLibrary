#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ThreeNoteExactCount.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ThreeNoteExactCount.hpp.html
#include "../math/LinearDiophantineBox.hpp"
#include <algorithm>
#include <array>
#include <cstdint>
#include <optional>
#include <stdexcept>

namespace eez::daily {
struct ThreeNoteResult{std::uint64_t count;std::optional<std::array<std::uint32_t,3>> example;};
inline ThreeNoteResult three_note_count(const std::array<std::uint32_t,3>& denominations,std::uint32_t notes,std::uint64_t amount){
    using U=std::uint64_t;std::array<unsigned,3> p{0,1,2};std::sort(p.begin(),p.end(),[&](auto i,auto j){return denominations[i]<denominations[j];});
    const auto a=denominations[p[0]],b=denominations[p[1]],c=denominations[p[2]];
    if(!a||a==b||b==c||c>1000000000U||notes>1000000000U)throw std::invalid_argument("note bounds or equal denominations");
    U lower=U(a)*notes;if(amount<lower || amount>U(c)*notes)return {0,std::nullopt};
    LinearDiophantineBox box(b-a,c-a,std::int64_t(amount-lower),0,notes,0,notes);
    U lo=0,hi=box.count();while(lo<hi){auto m=lo+(hi-lo)/2;auto [x,y]=*box.kth(m);if(x+y<=notes)lo=m+1;else hi=m;}
    if(!lo)return {0,std::nullopt};
    auto [x,y]=*box.kth(0);std::array<std::uint32_t,3> witness{};witness[p[0]]=std::uint32_t(notes-x-y);witness[p[1]]=std::uint32_t(x);witness[p[2]]=std::uint32_t(y);return {lo,witness};
}
} // namespace eez::daily
