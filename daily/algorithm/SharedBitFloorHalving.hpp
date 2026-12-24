#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SharedBitFloorHalving.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/SharedBitFloorHalving.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <span>
#include <vector>

namespace eez::daily {
// Every step chooses b in {0,1} and simultaneously writes floor((x+b)/2).
inline std::optional<std::vector<int>> shared_bit_floor_halving(
        std::span<const std::uint32_t> p,std::span<const std::uint32_t> q){
    if(p.size()!=q.size())return std::nullopt;
    for(int k=0;k<=32;++k){
        const std::uint64_t d=std::uint64_t(1)<<k;std::uint64_t lo=0,hi=d-1;
        for(std::size_t i=0;i<p.size();++i){
            const auto y=std::uint64_t(q[i])*d;
            if(y>std::uint64_t(p[i])+d-1){lo=1;hi=0;break;}
            if(y+d-1<p[i]){lo=1;hi=0;break;}
            if(y>p[i])lo=std::max(lo,y-p[i]);
            hi=std::min(hi,y+d-1-p[i]);
        }
        if(lo<=hi){
            std::vector<int> ans;for(int t=0;t<k;++t)ans.push_back(int((lo>>t)&1));
            return ans;
        }
    }
    return std::nullopt;
}
}  // namespace eez::daily
