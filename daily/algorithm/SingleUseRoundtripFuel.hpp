#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SingleUseRoundtripFuel.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/SingleUseRoundtripFuel.hpp.html
#include "detail/TransportTree.hpp"
#include <optional>

namespace eez::daily {
struct FuelPackStop{std::uint32_t position,price,liters;};
inline std::optional<std::uint64_t> single_use_roundtrip_fuel(int h,std::uint32_t target,const std::vector<FuelPackStop>&stations,
    std::size_t max_cells=1000000){
    using namespace transport_detail;check(h>=0);int n=size(stations.size());std::uint32_t previous=0;for(auto p:stations){check(previous<p.position&&p.position<target);previous=p.position;}
    std::size_t side=std::size_t(h)+1;if(side>max_cells/side)throw std::length_error("roundtrip fuel cells");
    constexpr U hi=std::numeric_limits<U>::max();auto id=[side](std::size_t a,std::size_t b){return a*side+b;};
    std::vector<U>dp(side*side,hi),next(dp);for(std::size_t a=0;a<side;++a)dp[id(a,a)]=0;
    for(int j=n;j>=0;--j){FuelPackStop p=j==n?FuelPackStop{target,0,0}:stations[j];auto outer=j?stations[j-1].position:0u;
        auto gap=p.position-outer;if(gap>static_cast<unsigned>(h))return std::nullopt;
        std::fill(next.begin(),next.end(),hi);
        for(std::size_t a=gap;a<side;++a){auto left=a-gap;auto charged=std::size_t(std::min<U>(h,U(left)+p.liters));
            for(std::size_t z=0;z<side;++z){auto plain=dp[id(left,z)];
                if(z>=gap){auto&v=next[id(a,z-gap)];v=std::min(v,plain);auto paid=dp[id(charged,z)];if(paid!=hi)v=std::min(v,paid+p.price);}
                auto ret=std::size_t(std::min<U>(h,U(z)+p.liters));if(plain!=hi&&ret>=gap){auto&v=next[id(a,ret-gap)];v=std::min(v,plain+p.price);}}}
        dp.swap(next);}
    auto best=*std::min_element(dp.begin()+id(h,0),dp.end());if(best==hi)return std::nullopt;
    return best;
}
} // namespace eez::daily
