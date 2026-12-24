#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MenorahExceptOneFlips.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/MenorahExceptOneFlips.hpp.html
#include <algorithm>
#include <cstddef>
#include <optional>
#include <span>
#include <vector>

namespace eez::daily {
// Choose a lit bit and flip every other bit. A shortest sequence of chosen IDs.
inline std::optional<std::vector<std::size_t>> menorah_except_one_flips(
        std::span<const int> p,std::span<const int> q){
    if(p.size()!=q.size())return std::nullopt;
    std::size_t a=0,b=0,d=0,common=p.size();
    for(std::size_t i=0;i<p.size();++i){
        if((p[i]!=0 && p[i]!=1)||(q[i]!=0 && q[i]!=1))return std::nullopt;
        a+=std::size_t(p[i]);b+=std::size_t(q[i]);d+=p[i]!=q[i];
        if(p[i] && q[i])common=i;
    }
    const bool even=a==b,odd=common<p.size() && b-1==p.size()-a;
    if(!even && !odd)return std::nullopt;
    const bool first=odd && (!even || p.size()-d<d);
    std::vector<std::size_t> ans,off,on;if(first)ans.push_back(common);
    for(std::size_t i=0;i<p.size();++i){
        const int x=p[i]^int(first && i!=common);
        if(x!=q[i]){if(x)off.push_back(i);else on.push_back(i);}
    }
    for(std::size_t j=0;j<off.size();++j){ans.push_back(off[j]);ans.push_back(on[j]);}
    return ans;
}
}  // namespace eez::daily
