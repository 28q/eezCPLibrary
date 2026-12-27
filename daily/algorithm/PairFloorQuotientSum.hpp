#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PairFloorQuotientSum.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/PairFloorQuotientSum.hpp.html
#include <algorithm>
#include <cstdint>
#include <numeric>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline std::uint64_t pair_floor_quotient_sum(std::span<const std::uint32_t> a){
    if(a.size()>1000000)throw std::length_error("bag size");
    std::uint32_t v=0;for(auto x:a){if(!x||x>1000000)throw std::invalid_argument("values 1..1000000");v=std::max(v,x);}
    std::vector<std::uint32_t> pref(v+2);for(auto x:a)++pref[x+1];std::partial_sum(pref.begin(),pref.end(),pref.begin());std::uint64_t ans=0;
    for(std::uint32_t d=1;d<=v;++d){std::uint64_t f=pref[d+1]-pref[d];if(!f)continue;ans+=f*(f-1)/2;
        for(auto l=d;l<=v;l+=d)ans+=f*(l/d)*(pref[std::min(v+1,l+d)]-pref[l+(l==d)]);}
    return ans;
}
} // namespace eez::daily
