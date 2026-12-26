#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FourDirectionPrescribedJumps.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/FourDirectionPrescribedJumps.hpp.html
#include "detail/TransportTree.hpp"
#include "../dp/BitsetSubsetSum.hpp"
#include <optional>
#include <string>

namespace eez::daily {
inline std::optional<std::string> prescribed_compass_jumps(std::span<const std::uint32_t>lengths,std::int32_t x,std::int32_t y,std::size_t sum_limit=4000000){
    using namespace transport_detail;size(lengths.size());U total=0;for(auto v:lengths)total+=v;
    std::int64_t z[2]={std::int64_t(x)+y,std::int64_t(x)-y};U want[2];bool flip[2];
    for(int i=0;i<2;++i){U mag=U(z[i]<0?-z[i]:z[i]);if(mag>total||((mag^total)&1))return {};
        want[i]=(total-mag)/2;flip[i]=z[i]>0;}
    U limit=std::max(want[0],want[1]);if(limit>sum_limit)throw std::length_error("jump subset state cap");
    BitsetSubsetSum dp(std::size_t(limit),true);for(auto v:lengths)dp.add(v);
    std::vector<unsigned char>pos(lengths.size(),(flip[0]?1:0)|(flip[1]?2:0));
    for(int dim=0;dim<2;++dim){auto got=dp.witness(std::size_t(want[dim]));if(!got)return {};for(auto j:*got)pos[j]^=1u<<dim;}
    std::string result;result.reserve(pos.size());for(auto p:pos)result+="LUDR"[p];return result;
}
} // namespace eez::daily
