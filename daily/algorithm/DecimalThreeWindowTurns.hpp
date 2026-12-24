#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DecimalThreeWindowTurns.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/DecimalThreeWindowTurns.hpp.html
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>

namespace eez::daily {
// Independently select any interval of length 1, 2, or 3; advance or retreat
// every palette index on that interval by one modulo ten.
inline std::optional<std::int64_t> decimal_three_window_turns(
        std::span<const int> p,std::span<const int> q){
    const auto n=p.size();if(n!=q.size())return std::nullopt;
    if(n>std::size_t(std::numeric_limits<int>::max()))throw std::length_error("sequence too long");
    constexpr auto inf=std::numeric_limits<std::int64_t>::max()/4;
    using Table=std::array<std::array<std::int64_t,10>,10>;
    auto blank=[&](){Table x;for(auto& row:x)row.fill(inf);return x;};
    auto price=[](int r){return std::min(r,10-r);};
    auto dp=blank();dp[0][0]=0;
    for(std::size_t i=0;i<n;++i){
        if(p[i]<0 || p[i]>=10 || q[i]<0 || q[i]>=10)return std::nullopt;
        auto after=blank();
        // Free the point-turn variable via a distance transform on the 10-cycle.
        auto one=dp;
        for(int b=0;b<10;++b){
            for(int a=0;a<20;++a)one[(a+1)%10][b]=std::min(one[(a+1)%10][b],one[a%10][b]+1);
            for(int a=20;a>0;--a)one[(a-1)%10][b]=std::min(one[(a-1)%10][b],one[a%10][b]+1);
        }
        const int d=(q[i]-p[i]+10)%10;
        for(int b=0;b<10;++b)for(int y=0;y<(i+1<n?10:1);++y)for(int z=0;z<(i+2<n?10:1);++z){
            auto& cell=after[(b+y+z)%10][z];
            cell=std::min(cell,one[(d-y-z+20)%10][b]+price(y)+price(z));
        }
        dp=after;
    }
    return dp[0][0];
}
}  // namespace eez::daily
