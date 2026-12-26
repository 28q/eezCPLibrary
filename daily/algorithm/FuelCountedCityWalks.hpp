#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FuelCountedCityWalks.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/FuelCountedCityWalks.hpp.html
#include "detail/TransportTree.hpp"
#include <array>
#include <utility>

namespace eez::daily {
inline std::uint32_t fuel_counted_city_walks(std::span<const std::int32_t> x,int s,int t,int fuel,std::uint32_t mod) {
    using namespace transport_detail; const int n=size(x.size());
    check(s>=0&&s<n&&t>=0&&t<n&&fuel>=0&&mod!=0);
    std::vector<std::pair<std::int32_t,int>> a;
    for(int i=0;i<n;++i)a.emplace_back(x[i],i);
    std::sort(a.begin(),a.end());
    std::vector<std::uint64_t> gap(n);int answer_index=-1;
    for(int i=0;i<n;++i){
        if(a[i].second==s) answer_index=i;
        if(i) {check(a[i-1].first!=a[i].first);gap[i]=static_cast<std::int64_t>(a[i].first)-a[i-1].first;}
    }
    const auto levels=static_cast<std::size_t>(fuel)+1;
    using Cell=std::array<std::uint32_t,3>;
    if(levels>std::vector<Cell>().max_size()/static_cast<std::size_t>(n))throw std::length_error("fuel DP");
    std::vector<Cell> dp(levels*n);
    for(std::size_t f=0;f<levels;++f) for(int i=0;i<n;++i) {
        auto& z=dp[f*n+i];
        if(i && gap[i]<=f) {
            const auto& p=dp[(f-static_cast<std::size_t>(gap[i]))*n+i-1];
            z[0]=(std::uint64_t(p[0])+p[2])%mod;
        }
        if(i+1<n && gap[i+1]<=f) {
            const auto& p=dp[(f-static_cast<std::size_t>(gap[i+1]))*n+i+1];
            z[1]=(std::uint64_t(p[1])+p[2])%mod;
        }
        z[2]=(std::uint64_t(z[0])+z[1]+(a[i].second==t))%mod;
    }
    return dp[(levels-1)*n+answer_index][2];
}
} // namespace eez::daily
