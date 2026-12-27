#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IsoscelesTrapezoidStickCounts.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/IsoscelesTrapezoidStickCounts.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <map>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline std::uint64_t isosceles_trapezoid_stick_count(std::span<const std::uint32_t> sticks){
    if(sticks.size()>100000)throw std::length_error("at most 100000 sticks");
    using U=std::uint64_t;std::map<U,U> freq;for(auto s:sticks){if(!s)throw std::invalid_argument("positive lengths");++freq[s];}
    std::vector<U> x,f,p{0};for(auto [s,n]:freq){x.push_back(s);f.push_back(n);p.push_back(p.back()+n);}U out=0;
    for(std::size_t h=0;h<x.size();++h)if(f[h]>=2){U pp=0;std::size_t r=0;for(std::size_t i=0;i<x.size();++i){while(r<x.size()&&x[r]<x[i]+2*x[h])++r;
            if(i==h)continue;
            auto cnt=p[r]-p[i+1];if(i<h&&h<r)cnt-=f[h];pp+=f[i]*cnt;}
        auto n=f[h];out+=n*(n-1)/2*pp;if(n>=3){auto t=std::size_t(std::lower_bound(x.begin(),x.end(),3*x[h])-x.begin());out+=n*(n-1)*(n-2)/6*(p[t]-n);}}
    return out;
}
} // namespace eez::daily
